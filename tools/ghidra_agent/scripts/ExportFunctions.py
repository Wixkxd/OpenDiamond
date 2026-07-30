# Exports a compact function table for agent-side lookup.
# Usage:
#   ExportFunctions.py <output.tsv>

from ghidra.program.model.symbol import SourceType

args = getScriptArgs()
if len(args) < 1:
    raise Exception("output path is required")

output_path = args[0]
program = currentProgram
fm = program.getFunctionManager()

with open(output_path, "w") as f:
    f.write("entry\tname\tnamespace\tsignature\tbody_min\tbody_max\n")
    for func in fm.getFunctions(True):
        body = func.getBody()
        namespace = func.getParentNamespace()
        namespace_name = namespace.getName(True) if namespace else ""
        signature = str(func.getSignature())
        f.write("%s\t%s\t%s\t%s\t%s\t%s\n" % (
            func.getEntryPoint(),
            func.getName(),
            namespace_name,
            signature.replace("\t", " "),
            body.getMinAddress(),
            body.getMaxAddress()
        ))

print("Exported functions to " + output_path)
