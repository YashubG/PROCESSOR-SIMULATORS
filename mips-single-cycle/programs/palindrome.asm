.data 


.text 
.globl main     
  
main:        
     lw $s1, 0($s7)
     slt $t1, $0, $s1
     bne $0, $t1, target
     addi $t2 $0 -1
     mult $s1 $t2
     mflo $s1
target:
     add $s3, $s1, $0

     add $s2, $0, $0
     addi $t1, $0, 10
     beq $s1,$0, is_palindrome
     
loop:
     div $s1, $t1       
     mflo $s1
     mfhi $t2           
     mult $s2, $t1  
     mflo $s2
     add $s2, $s2, $t2   
     slt $s0, $0, $s1
     addi $t0, $0, 1
     beq $t0, $s0, loop

add $s0, $s2, $0

beq, $s0, $s3, is_palindrome
bne, $s0, $s3, not_palindrome

is_palindrome:
	addi $s0, $0 ,1
	j end

not_palindrome:
	addi $s0, $0 ,-1
	j end

end:
	sw $s0 4($s7)
