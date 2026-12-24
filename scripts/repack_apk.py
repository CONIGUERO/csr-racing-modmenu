#!/usr/bin/env python3
"""Raw-copy APK repacker: replace/add entries while preserving every other
entry's compressed byte stream and compression method.

Usage:
  repack_apk.py SRC.apk DST.apk [entry_path=local_file ...]

Existing entries keep their original compression method (ZIP_STORED stays
stored, e.g. resources.arsc). New entries are deflated.
"""
import struct
import sys
import zlib
from pathlib import Path
from zipfile import ZipFile

LOCAL = struct.Struct("<IHHHHHIIIHH")
CENTRAL = struct.Struct("<IHHHHHHIIIHHHHHII")
EOCD = struct.Struct("<IHHHHIIH")


def deflate(data: bytes) -> bytes:
    c = zlib.compressobj(9, zlib.DEFLATED, -15)
    return c.compress(data) + c.flush()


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
        replacements[name] = Path(path).read_bytes()

    seen = set()
    with open(src, "rb") as fsrc, ZipFile(src) as zin, open(dst, "wb") as out:
        central = []
        count = 0
        for info in zin.infolist():
            name_bytes = info.filename.encode("utf-8")
            flags = info.flag_bits & ~0x08
            if info.filename in replacements:
                seen.add(info.filename)
                new = replacements[info.filename]
                crc = zlib.crc32(new) & 0xFFFFFFFF
                if info.compress_type == 0:
                    method, cdata, usize = 0, new, len(new)
                else:
                    method, cdata, usize = info.compress_type, deflate(new), len(new)
                csize = len(cdata)
                data = cdata
            else:
                fsrc.seek(info.header_offset)
                hdr = fsrc.read(30)
                if len(hdr) != 30:
                    raise RuntimeError(f"short local header for {info.filename}")
                sig, _ver, _flags, _method, _mt, _md, _crc, _cs, _us, nlen, elen = LOCAL.unpack(hdr)
                if sig != 0x04034B50:
                    raise RuntimeError(f"bad local header for {info.filename}")
                fsrc.seek(info.header_offset + 30 + nlen + elen)
                data = fsrc.read(info.compress_size)
                if len(data) != info.compress_size:
                    raise RuntimeError(f"short data for {info.filename}")
                method, crc, csize, usize = info.compress_type, info.CRC, info.compress_size, info.file_size

            off = out.tell()
            mtime = info.date_time[3] << 11 | info.date_time[4] << 5 | info.date_time[5] // 2
            mdate = (info.date_time[0] - 1980) << 9 | info.date_time[1] << 5 | info.date_time[2]
            out.write(LOCAL.pack(0x04034B50, max(20, info.extract_version), flags, method,
                                 mtime, mdate, crc, csize, usize, len(name_bytes), 0))
            out.write(name_bytes)
            out.write(data)
            central.append(CENTRAL.pack(0x02014B50, info.create_version, max(20, info.extract_version),
                                        flags, method, mtime, mdate, crc, csize, usize,
                                        len(name_bytes), 0, 0, 0, 0, info.external_attr, off))
            central.append(name_bytes)
            count += 1

        for filename, new in replacements.items():
            if filename in seen:
                continue
            name_bytes = filename.encode("utf-8")
            crc = zlib.crc32(new) & 0xFFFFFFFF
            cdata = deflate(new)
            method, csize, usize = 8, len(cdata), len(new)
            mtime = (12 << 11) | (0 << 5) | (0 // 2)
            mdate = ((2026 - 1980) << 9) | (12 << 5) | 15
            off = out.tell()
            out.write(LOCAL.pack(0x04034B50, 20, 0, method, mtime, mdate,
                                 crc, csize, usize, len(name_bytes), 0))
            out.write(name_bytes)
            out.write(cdata)
            central.append(CENTRAL.pack(0x02014B50, 20, 20, 0, method, mtime, mdate,
                                        crc, csize, usize, len(name_bytes), 0, 0, 0, 0,
                                        0, off))
            central.append(name_bytes)
            count += 1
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
