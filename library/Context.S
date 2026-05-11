
# SYSTEM V x86_84 ABI
#   https://uclibc.org/docs/psABI-x86_64.pdf

# ARGUMENT PASSING
#   First six integer arguments of functions are in the:
#       %rdi, %rsi, %rdx, %rcx, %r8, %r9
#   All next arguments are in the
#       16(%rbp), 24(%rbp), 32(%rbp), ... 

# CALLEE-SAVED REGISTERS
#   %rbp, %rbx, %r12, %r13, %r14, %r15

.global SetupContext
.global SwitchContext
.global SetupContextWithABIWrapper


#define stack %rdi
#define func  %rsi
SetupContext:
    movq    %rsp, %r11
    movq    stack, %rsp

    subq    $64, %rsp

    andq    $-16, %rsp
    addq    $8,   %rsp

    pushq   func
    pushq   $0
    pushq   $0
    pushq   $0
    pushq   $0
    pushq   $0
    pushq   $0

    movq    %rsp, %rax
    movq    %r11, %rsp

    retq 
#undef stack
#undef func


#define stack           %rdi
#define abi_wrapper     %rsi
#define fiber           %rdx
SetupContextWithABIWrapper:
    movq    %rsp, %r11
    movq    stack, %rsp

    subq    $64, %rsp

    andq    $-16, %rsp
    addq    $8,   %rsp

    movq    fiber, 8(%rsp)

    pushq   abi_wrapper
    pushq   $0
    pushq   $0
    pushq   $0
    pushq   $0
    pushq   $0
    pushq   $0

    movq    %rsp, %rax
    movq    %r11, %rsp

    retq 
#undef stack
#undef abi_wrapper
#undef fiber

#define from %rdi
#define to   %rsi
SwitchContext:

    pushq   %rbp
    pushq   %rbx
    pushq   %r12
    pushq   %r13
    pushq   %r14
    pushq   %r15

    movq    %rsp, (from)
    movq    (to), %rsp

    popq    %r15
    popq    %r14
    popq    %r13
    popq    %r12
    popq    %rbx
    popq    %rbp
    
    retq
#undef from
#undef to