LOAD M(13)
STOR M(14)				//Copy the no. to its next memory location
LOAD M(13)				//load no. from Mem. to AC
DIV M(10)				//div. by ten
STOR (12)				//store remainder in memory
LOAD MQ				//transfer quotient MQ->AC
STOR M(13)				//store quotient in place of X
LOAD M(11)				//do: M(Y) = M(Y)*10 + rem
MUL M(10)
LOAD MQ				//tranfer LSB of multiplication from MQ to AC
ADD M(12)
STOR (11)				//done
LOAD M(13)				//checking if M(X)==0
JUMPP (2,0:19)				//checking done
LOAD M(11)				//checking if reverse number is same as original number
COMP M(14)
STOR M(15)				//M(X+2) is -1 or +1 if not palindrome, and 0 if palindrome
HALT
10
0
0
549787945
