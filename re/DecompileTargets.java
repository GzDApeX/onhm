// Ghidra headless post-script: decompile target functions to C.
// Args: <outfile> <addr> [addr...]
import java.io.PrintWriter;
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class DecompileTargets extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(args[0]);
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        for (int i = 1; i < args.length; i++) {
            Address addr = currentProgram.getAddressFactory().getAddress(args[i]);
            Function fn = getFunctionContaining(addr);
            if (fn == null) { out.println("// no function at " + args[i] + "\n"); continue; }
            out.println("// ==== " + fn.getName() + " @ " + fn.getEntryPoint() + " ====");
            DecompileResults res = dec.decompileFunction(fn, 180, monitor);
            if (res != null && res.decompileCompleted())
                out.println(res.getDecompiledFunction().getC());
            else
                out.println("// decompile failed: " + (res != null ? res.getErrorMessage() : "null"));
            out.println();
        }
        out.close();
        println("wrote " + args[0]);
    }
}
