# Decompiles one function by symbol name or address.
# Usage:
#   DecompileFunction.py <function-name-or-address> <output.c>

from ghidra.app.decompiler import DecompInterface

args = getScriptArgs()
if len(args) < 2:
    raise Exception("target and output path are required")

target = args[0]
output_path = args[1]
program = currentProgram
fm = program.getFunctionManager()

def parse_address(text):
    try:
        value = text
        if value.startswith("0x") or value.startswith("0X"):
            value = value[2:]
        return program.getAddressFactory().getDefaultAddressSpace().getAddress(value)
    except:
        return None

def find_function(text):
    addr = parse_address(text)
    if addr is not None:
        func = fm.getFunctionAt(addr)
        if func is None:
            func = fm.getFunctionContaining(addr)
        if func is not None:
            return func

    funcs = fm.getFunctions(True)
    for func in funcs:
        if func.getName() == text or func.getName(True) == text:
            return func

    # Last resort: substring match for long mangled names.
    funcs = fm.getFunctions(True)
    for func in funcs:
        if text in func.getName(True):
            return func

    return None

func = find_function(target)
if func is None:
    raise Exception("function not found: " + target)

ifc = DecompInterface()
ifc.openProgram(program)
result = ifc.decompileFunction(func, 60, monitor)

with open(output_path, "w") as f:
    f.write("/*\n")
    f.write("Program: %s\n" % program.getName())
    f.write("Function: %s\n" % func.getName(True))
    f.write("Entry: %s\n" % func.getEntryPoint())
    f.write("Signature: %s\n" % str(func.getSignature()))
    f.write("*/\n\n")

    if result.decompileCompleted():
        f.write(str(result.getDecompiledFunction().getC()))
    else:
        f.write("/* Decompile failed: %s */\n" % result.getErrorMessage())

ifc.dispose()
print("Decompiled " + func.getName(True) + " to " + output_path)
