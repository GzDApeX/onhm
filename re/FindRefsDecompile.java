// Find references to target addresses, print containing functions, and decompile them.
// Args: <outfile> <addr> [addr...]
import java.io.PrintWriter;
import java.util.LinkedHashSet;
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;

public class FindRefsDecompile extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(args[0]);
        ReferenceManager rm = currentProgram.getReferenceManager();
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        LinkedHashSet<Function> fns = new LinkedHashSet<>();
        for (int i = 1; i < args.length; i++) {
            Address addr = currentProgram.getAddressFactory().getAddress(args[i]);
            out.println("// refs to " + args[i] + ":");
            for (Reference r : rm.getReferencesTo(addr)) {
                Address from = r.getFromAddress();
                Function fn = getFunctionContaining(from);
                out.println("//   from " + from + (fn != null ? "  in " + fn.getName() + " @ " + fn.getEntryPoint() : "  (no fn)"));
                if (fn != null) fns.add(fn);
            }
        }
        out.println();
        for (Function fn : fns) {
            out.println("// ==== " + fn.getName() + " @ " + fn.getEntryPoint() + " ====");
            DecompileResults res = dec.decompileFunction(fn, 180, monitor);
            out.println(res != null && res.decompileCompleted() ? res.getDecompiledFunction().getC() : "// decompile failed");
            out.println();
        }
        out.close();
        println("wrote " + args[0]);
    }
}
