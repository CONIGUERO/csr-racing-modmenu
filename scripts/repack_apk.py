#!/usr/bin/env python3
"""Raw-copy APK repacker: replace/add entries while preserving every other
entry's compressed byte stream and compression method.

Usage:
  repack_apk.py SRC.apk DST.apk [entry_path=local_file ...]

Existing entries keep their original compression method (ZIP_STORED stays
stored, e.g. resources.arsc). New entries are deflated. All data is streamed
in fixed-size chunks so peak memory does not scale with entry size.

ZIP_STORED entries are padded with a valid Android alignment extra field
(0xD935) so their file data starts on a 4-byte boundary.
"""
import struct
import sys
import tempfile
import zlib
from pathlib import Path
from zipfile import ZipFile

LOCAL = struct.Struct("<IHHHHHIIIHH")
CENTRAL = struct.Struct("<IHHHHHHIIIHHHHHII")
EOCD = struct.Struct("<IHHHHIIH")

CHUNK_SIZE = 1024 * 1024
ALIGNMENT = 4
ALIGN_EXTRA_ID = 0xD935
ALIGN_EXTRA_DATA = struct.Struct("<HHH")  # id, data size, alignment


def alignment_extra(offset: int, name_len: int) -> bytes:
    """Return an extra field making the local file data start 4-byte aligned."""
    if (offset + 30 + name_len) % ALIGNMENT == 0:
        return b""
    rem = (-(offset + 30 + name_len)) % ALIGNMENT
    # Alignment field is id(2) + size(2) + alignment(2) + padding.
    pad = (rem - 2) % ALIGNMENT
    return ALIGN_EXTRA_DATA.pack(ALIGN_EXTRA_ID, 2 + pad, ALIGNMENT) + b"\0" * pad


def copy_chunks(src, dst, size: int, name: str) -> None:
    """Copy exactly `size` bytes from src to dst in bounded chunks."""
    remaining = size
    while remaining:
        chunk = src.read(min(CHUNK_SIZE, remaining))
        if not chunk:
            raise RuntimeError(f"short data for {name}")
        dst.write(chunk)
        remaining -= len(chunk)


def copy_stream(src, dst) -> int:
    total = 0
    while True:
        chunk = src.read(CHUNK_SIZE)
        if not chunk:
            return total
        dst.write(chunk)
        total += len(chunk)


def scan_stored(path: Path, name: str):
    crc = 0
    size = 0
    with open(path, "rb") as fin:
        while True:
            chunk = fin.read(CHUNK_SIZE)
            if not chunk:
                break
            crc = zlib.crc32(chunk, crc)
            size += len(chunk)
    if size > 0xFFFFFFFF or crc > 0xFFFFFFFF:
        raise RuntimeError(f"entry too large for ZIP32: {name}")
    return crc & 0xFFFFFFFF, size


def deflate_to_temp(path: Path, name: str, tmp_dir: Path):
    """Deflate `path` into an unnamed temp file, streaming both directions."""
    crc = 0
    usize = 0
    tmp = tempfile.TemporaryFile(dir=tmp_dir)
    proc = zlib.compressobj(9, zlib.DEFLATED, -15)
    try:
        with open(path, "rb") as fin:
            while True:
                chunk = fin.read(CHUNK_SIZE)
                if not chunk:
                    break
                crc = zlib.crc32(chunk, crc)
                usize += len(chunk)
                out = proc.compress(chunk)
                if out:
                    tmp.write(out)
        tail = proc.flush()
        if tail:
            tmp.write(tail)
        csize = tmp.tell()
        if usize > 0xFFFFFFFF or csize > 0xFFFFFFFF:
            raise RuntimeError(f"entry too large for ZIP32: {name}")
        tmp.seek(0)
        return tmp, crc & 0xFFFFFFFF, csize, usize
    except BaseException:
        tmp.close()
        raise


def main() -> None:
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    dst.parent.mkdir(parents=True, exist_ok=True)
    replacements = {}
    for spec in sys.argv[3:]:
        name, sep, path = spec.partition("=")
        if not sep:
            raise SystemExit(f"bad replacement spec: {spec!r}")
        rep_path = Path(path)
        if not rep_path.is_file():
            raise SystemExit(f"replacement file not found for {name!r}: {path}")
        replacements[name] = rep_path

    seen = set()
    with open(src, "rb") as fsrc, ZipFile(src) as zin, open(dst, "wb") as out:
        central = []
        count = 0
        tmp_dir = dst.parent

        def write_local_and_central(name_bytes, flags, method, create_version,
                                    extract_version, mtime, mdate, crc, csize,
                                    usize, external_attr, write_data):
            nonlocal count
            off = out.tell()
            extra = (alignment_extra(off, len(name_bytes))
                     if method == 0 else b"")
            out.write(LOCAL.pack(0x04034B50, max(20, extract_version), flags,
                                 method, mtime, mdate, crc, csize, usize,
                                 len(name_bytes), len(extra)))
            out.write(name_bytes)
            out.write(extra)
            write_data()
            central.append(CENTRAL.pack(
                0x02014B50, create_version, max(20, extract_version), flags,
                method, mtime, mdate, crc, csize, usize, len(name_bytes),
                0, 0, 0, 0, external_attr, off))
            central.append(name_bytes)
            count += 1

        for info in zin.infolist():
            name_bytes = info.filename.encode("utf-8")
            flags = info.flag_bits & ~0x08
            mtime = info.date_time[3] << 11 | info.date_time[4] << 5 | info.date_time[5] // 2
            mdate = (info.date_time[0] - 1980) << 9 | info.date_time[1] << 5 | info.date_time[2]

            if info.filename in replacements:
                seen.add(info.filename)
                rep_path = replacements[info.filename]
                if info.compress_type == 0:
                    crc, usize = scan_stored(rep_path, info.filename)
                    method, csize = 0, usize

                    def write_data(path=rep_path, size=usize, fname=info.filename):
                        with open(path, "rb") as fin:
                            copy_chunks(fin, out, size, fname)

                    write_local_and_central(
                        name_bytes, flags, method, info.create_version,
                        info.extract_version, mtime, mdate, crc, csize, usize,
                        info.external_attr, write_data)
                else:
                    tmp, crc, csize, usize = deflate_to_temp(
                        rep_path, info.filename, tmp_dir)
                    try:
                        method = info.compress_type

                        def write_data(tmpf=tmp, size=csize, fname=info.filename):
                            copy_chunks(tmpf, out, size, fname)

                        write_local_and_central(
                            name_bytes, flags, method, info.create_version,
                            info.extract_version, mtime, mdate, crc, csize,
                            usize, info.external_attr, write_data)
                    finally:
                        tmp.close()
            else:
                fsrc.seek(info.header_offset)
                hdr = fsrc.read(30)
                if len(hdr) != 30:
                    raise RuntimeError(f"short local header for {info.filename}")
                sig, _ver, _flags, _method, _mt, _md, _crc, _cs, _us, nlen, elen = LOCAL.unpack(hdr)
                if sig != 0x04034B50:
                    raise RuntimeError(f"bad local header for {info.filename}")
                data_off = info.header_offset + 30 + nlen + elen
                fsrc.seek(data_off)
                method = info.compress_type
                crc, csize, usize = info.CRC, info.compress_size, info.file_size

                def write_data(offset=data_off, size=csize, fname=info.filename):
                    fsrc.seek(offset)
                    copy_chunks(fsrc, out, size, fname)

                write_local_and_central(
                    name_bytes, flags, method, info.create_version,
                    info.extract_version, mtime, mdate, crc, csize, usize,
                    info.external_attr, write_data)

        for filename, rep_path in replacements.items():
            if filename in seen:
                continue
            name_bytes = filename.encode("utf-8")
            tmp, crc, csize, usize = deflate_to_temp(rep_path, filename, tmp_dir)
            try:
                mtime = (12 << 11) | (0 << 5) | (0 // 2)
                mdate = ((2026 - 1980) << 9) | (12 << 5) | 15

                def write_data(tmpf=tmp, size=csize, fname=filename):
                    copy_chunks(tmpf, out, size, fname)

                write_local_and_central(
                    name_bytes, 0, 8, 20, 20, mtime, mdate, crc, csize, usize,
                    0, write_data)
            finally:
                tmp.close()
            seen.add(filename)

        missing = set(replacements) - seen
        if missing:
            raise RuntimeError(f"replacements not added: {missing}")

        cdir = out.tell()
        for item in central:
            out.write(item)
        csize = out.tell() - cdir
        out.write(EOCD.pack(0x06054B50, 0, 0, count, count, csize, cdir, 0))
    print(f"wrote {dst} ({Path(dst).stat().st_size:,} bytes, {count} entries)")


if __name__ == "__main__":
    main()
