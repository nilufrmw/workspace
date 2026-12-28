.data
.align 2                # Align to 4-byte boundary (2^2)
.globl score
score:
    .word 10            # Initialized global variable (stored in .data)

.bss
.align 2                # Align to 4-byte boundary (2^2)
.globl lives
lives:
    .zero 4             # Uninitialized global variable (4 bytes zeroed in .bss)

.text
.globl add_one
add_one:
    addi a0, a0, 1      # x is passed in a0; add 1 and leave result in a0
    ret                 # Return to caller (pseudo-instruction for jalr zero, 0(ra))

.globl main
main:
    # Prologue: Save return address (ra) on the stack
    addi sp, sp, -16    # Allocate 16 bytes (keeps stack 16-byte aligned)
    sw   ra, 12(sp)     # Save ra onto the stack

    # Call add_one(score)
    la   t0, score      # Load address of 'score' into temporary register t0
    lw   a0, 0(t0)      # Load value of 'score' (10) into argument register a0
    call add_one        # Call add_one; return value is placed in a0

    # Store result back into score
    la   t0, score      # Reload address of 'score' (t0 is caller-saved, so don't assume it survived)
    sw   a0, 0(t0)      # Store updated value (11) back into 'score'

    # Return 42
    li   a0, 42         # Load return value 42 into a0

    # Epilogue: Restore ra and deallocate stack frame
    lw   ra, 12(sp)     # Restore return address
    addi sp, sp, 16     # Deallocate stack frame
    ret                 # Return from main
