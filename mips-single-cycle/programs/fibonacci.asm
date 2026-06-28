.text
.globl main
    
main:
    addi $t1, $0, 0
    addi $t2, $0, 1
    lw $t0, 0($s7)

    beq $t0, 0, result
    beq $t0, 1, result

    loop:
        add $t3, $t1, $t2
        add $t1, $t2, $0
        add $t2, $t3, $0
        addi $t0, $t0, -1
        beq $t0, $0, result
        j loop

result:
     sw $t1 4($s7)

	
