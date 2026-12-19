import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;

public class ExportSelectedDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        PrintWriter pw = new PrintWriter(new FileWriter("/tmp/decomp_selected.txt"));
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        int count = 0;
        for (Function f : fm.getFunctions(true)) {
            String name = f.getName();
            if (name.contains("Java_com_mlxingc_solstice")
                || name.contains("ModernGui")
                || name.contains("registerSolsticeModules")
                || name.contains("drawHudEditor")
                || name.contains("drawFloatingMenuButton")
                || name.contains("solsticePlaySound")) {
                pw.println("// ===== " + name + " @ " + f.getEntryPoint() + " =====");
                DecompileResults res = decomp.decompileFunction(f, 120, monitor);
                if (res.decompileCompleted()) {
                    pw.println(res.getDecompiledFunction().getC());
                } else {
                    pw.println("// decompile failed: " + res.getErrorMessage());
                }
                pw.println();
                count++;
            }
        }
        pw.println("// total functions: " + count);
        pw.close();
        decomp.dispose();
    }
}
