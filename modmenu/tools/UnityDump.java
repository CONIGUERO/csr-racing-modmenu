import java.io.File;
import org.jf.dexlib2.DexFileFactory;
import org.jf.dexlib2.Opcodes;
import org.jf.dexlib2.iface.*;
import org.jf.dexlib2.iface.instruction.*;

public class UnityDump {
    public static void main(String[] args) throws Exception {
        DexFile dex = DexFileFactory.loadDexFile(new File(args[0]), Opcodes.getDefault());
        for (ClassDef cd : dex.getClasses()) {
            if (!cd.getType().equals("Lcom/unity3d/player/UnityPlayer;")) continue;
            for (Method m : cd.getMethods()) {
                int np=0; StringBuilder sig=new StringBuilder();
                for (MethodParameter p : m.getParameters()) { np++; sig.append(p.getType()); }
                if (np==1 && sig.toString().equals("Landroid/content/Context;") && m.getReturnType().equals("Ljava/lang/String;")) {
                    System.out.println("METHOD " + m.getName() + "(" + sig + ")" + m.getReturnType());
                    MethodImplementation impl = m.getImplementation();
                    if (impl == null) continue;
                    for (Instruction ins : impl.getInstructions()) {
                        String extra = "";
                        if (ins instanceof ReferenceInstruction) {
                            try { extra = " ref=" + ((ReferenceInstruction) ins).getReference(); } catch (Throwable t) {}
                        }
                        if (ins instanceof OffsetInstruction) extra += " off=" + ((OffsetInstruction) ins).getCodeOffset();
                        System.out.println("  " + ins.getOpcode().name + extra);
                    }
                }
            }
        }
    }
}
