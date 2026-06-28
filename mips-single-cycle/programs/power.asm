.data
      

.text
.globl main
    main:
        lw $t0 0($s7)           
        lw $t1 4($s7)
        slt $t5 $t1 $0
        addi $t2, $0, 1
        addi $t4 $0 2
        bne $t2 $t5 loop
        addi $t6 $0 -1
        mult $t1 $t6
        mflo $t1

        loop:
            beq     $t1, $0, target
            andi    $t3, $t1, 1      
            beq     $t3, $0, even
            mult     $t2, $t0
            mflo $t2

            even:
                mult    $t0, $t0
                mflo $t0
                div $t1 $t4
                mflo $t1     
                j      loop

	target:
		beq $t5 $0 end
		div $t5 $t2
		mflo $t2
        end:
            add $s0, $t2, $0
            sw $s0, 8($s7)
