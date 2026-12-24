import java.io.File;
import org.jf.dexlib2.DexFileFactory;
import org.jf.dexlib2.Opcodes;
import org.jf.dexlib2.iface.*;
import org.jf.dexlib2.iface.instruction.*;

public class DexCheck {
    static void dumpMethod(DexFile dex, String cls, String name, String ret) {
        for (ClassDef cd : dex.getClasses()) {
            if (!cd.getType().equals(cls)) continue;
            for (Method m : cd.getMethods()) {
                if (!m.getName().equals(name)) continue;
                StringBuilder sig = new StringBuilder();
                for (MethodParameter p : m.getParameters()) sig.append(p.getType()).append(",");
                if (!sig.toString().equals(ret)) continue;
                System.out.println("METHOD " + cls + "->" + name + "(" + sig + ")");
                MethodImplementation impl = m.getImplementation();
                if (impl == null) { System.out.println("  <no code>"); return; }
                for (Instruction ins : impl.getInstructions()) {
                    String ref = "";
                    if (ins instanceof ReferenceInstruction) {
                        try { ref = " ref=" + ((ReferenceInstruction) ins).getReference(); } catch (Throwable t) {}
                    }
                    if (ins instanceof OffsetInstruction) ref += " off=" + ((OffsetInstruction) ins).getCodeOffset();
                    if (ins instanceof RegisterRangeInstruction) ref += " regs=" + ((RegisterRangeInstruction) ins).getStartRegister() + "+" + ((RegisterRangeInstruction) ins).getRegisterCount();
                    else if (ins instanceof OneRegisterInstruction) ref += " v" + ((OneRegisterInstruction) ins).getRegisterA();
                    System.out.println("  " + ins.getOpcode().name + ref);
                }
                return;
            }
        }
        System.out.println("NOT FOUND " + cls + "->" + name);
    }
    public static void main(String[] args) throws Exception {
        String dexPath = args[0];
        DexFile dex = DexFileFactory.loadDexFile(new File(dexPath), Opcodes.getDefault());
        int count = 0; ClassDef mod = null, csr = null;
        for (ClassDef cd : dex.getClasses()) {
            count++;
            if (cd.getType().equals("Lcom/bossalien/racer01/ModMenu;")) mod = cd;
            if (cd.getType().equals("Lcom/bossalien/racer01/CSRPlayerActivity;")) csr = cd;
        }
        System.out.println(dexPath + ": classes=" + count + " ModMenu=" + (mod != null) + " CSR=" + (csr != null));
        if (mod != null) {
            int nf=0; for (Field f : mod.getFields()) nf++; System.out.println("ModMenu fields=" + nf);
            for (Method m : mod.getMethods()) {
                StringBuilder sig = new StringBuilder();
                for (MethodParameter p : m.getParameters()) sig.append(p.getType());
                if (m.getName().startsWith("native") || m.getName().equals("attach") || m.getName().equals("onClick") || m.getName().equals("onTouch") || m.getName().equals("run") || m.getName().equals("<clinit>"))
                    System.out.println("  method " + m.getName() + "(" + sig + ")" + m.getReturnType() + " access=" + Integer.toHexString(m.getAccessFlags()));
            }
        }
        if (args.length > 1 && args[1].equals("unity")) {
            dumpMethod(dex, "Lcom/unity3d/player/UnityPlayer;", "a", "Landroid/content/Context;");
        }
        if (args.length > 1 && args[1].equals("csr")) {
            for (ClassDef cd : dex.getClasses()) {
                if (!cd.getType().equals("Lcom/bossalien/racer01/CSRPlayerActivity;")) continue;
                for (Method m : cd.getMethods()) {
                    if (!m.getName().equals("onCreate")) continue;
                    MethodImplementation impl = m.getImplementation();
                    for (Instruction ins : impl.getInstructions()) {
                        if (ins instanceof ReferenceInstruction) {
                            String ref = "";
                            try { ref = String.valueOf(((ReferenceInstruction) ins).getReference()); } catch (Throwable t) {}
                            if (ref.contains("ModMenu")) System.out.println("  onCreate calls " + ref);
                        }
                    }
                }
            }
        }
    }
}
