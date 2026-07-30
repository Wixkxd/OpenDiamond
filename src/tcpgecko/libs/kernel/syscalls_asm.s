# Syscalls for kernel that we use

     .globl SC0x25_KernelCopyData
SC0x25_KernelCopyData:
    li 0, 0x2500
    sc
    blr
