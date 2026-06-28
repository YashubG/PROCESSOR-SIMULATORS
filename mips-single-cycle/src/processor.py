ctr_decoded_inst = "NIL"
extra_inst = "NIL"
Reg_File = {}
for i in range(0,32):
    Reg_File[i] = "00000000000000000000000000000000"
Reg_File["hi"] = "00000000000000000000000000000000"
Reg_File["lo"] = "00000000000000000000000000000000"
Reg_File[29] = "01111111111111111110111111111100"
Reg_File[28] = "00010000000000001000000000000000"
Reg_File[23] = "00010000000000010000000000000000"
INST_MEM = {}
DATA_MEM = {}
pc = 0b00000000010000000000000000000000

n = 268500992

# ---------------------------------------------------------------------------
# File locations are resolved relative to this script, so the simulator runs
# from any working directory. Instruction memory can be selected on the CLI:
#   python3 src/processor.py                 -> memory/InstructionMemory.txt
#   python3 src/processor.py palindrome      -> memory/imem/palindrome.txt
#   python3 src/processor.py fibonacci
#   python3 src/processor.py power
# Results are written to memory/output/ so the input files stay untouched.
# ---------------------------------------------------------------------------
import os
import sys

BASE_DIR   = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MEMORY_DIR = os.path.join(BASE_DIR, "memory")
OUTPUT_DIR = os.path.join(MEMORY_DIR, "output")
os.makedirs(OUTPUT_DIR, exist_ok=True)

if len(sys.argv) > 1:
    prog = sys.argv[1]
    IMEM_PATH = os.path.join(MEMORY_DIR, "imem", prog + ".txt")
    DMEM_PATH = os.path.join(MEMORY_DIR, "dmem", prog + ".txt")
else:
    IMEM_PATH = os.path.join(MEMORY_DIR, "InstructionMemory.txt")
    DMEM_PATH = os.path.join(MEMORY_DIR, "DataMemory.txt")

with open(IMEM_PATH, 'r') as file:
    for line in file:
        INST_MEM[hex(pc)] = line.strip()
        pc+=4

pc = 0b00000000010000000000000000000000

with open(DMEM_PATH, 'r') as file:
    for line in file:
        DATA_MEM[hex(n)] = line.strip()
        n+=4

def print_rf():
    print("REGISTER FILE:")
    for i in Reg_File:
        if (type(i) == int and i<10):
            print(f'{i}  -> {Reg_File[i]}')
        else:
            print(f'{i} -> {Reg_File[i]}')


def PC_INC():
    global pc
    pc+=4

def str_to_dec(mystr):#converts the binary string to a decimel no
    ans = 0
    for i in mystr[1:]:
        ans = ans*2
        if i == '1':
            ans+=1
    if mystr[0] == '1':
        ans -= (2**(len(mystr)-1))
    return (ans)

def dec_to_str(n):#converts the decimel no to binary string of 32 bits
    if (n<0):
        ans = '1'
        n+=2**31
    else:
        ans = '0'
    temp = str(bin(n))[2:]
    while (len(temp)<31):
        temp = '0'+temp
    ans = ans+temp
    return ans

def dec_to_str_64bit(n):#converts the decimel no to binary string of 64 bits
    if (n<0):
        ans = '1'
        n+=2**63
    else:
        ans = '0'
    temp = str(bin(n))[2:]
    while (len(temp)<63):
        temp = '0'+temp
    ans = ans+temp
    return ans


def sign_extend(mystr):
    while (len(mystr)<32):
        mystr = mystr[0] + mystr
    return mystr

def add(x1,y1):
    (x,y) = (str_to_dec(x1), str_to_dec(y1))
    return dec_to_str(x+y)

def left_shift_2(x):
    x = x+'0'+'0'
    return x[2:]

def left_shift_2_modified(x): #returns an ans containing 2 extra bits.
    x = x+'0'+'0'
    return x

class ALU:
    inst = "NIL"
    def add(x1,y1):
        (x,y) = (str_to_dec(x1), str_to_dec(y1))
        ans = dec_to_str(x+y)
        if (str_to_dec(ans)==0):
            return ans
        else:
            return ans
    def sub(x,y):
        (x,y) = (str_to_dec(x1), str_to_dec(y1))
        return (dec_to_str(x-y))
    def mul(x,y):  #returns a tuple of msb, lsb
        (x,y) = (str_to_dec(x), str_to_dec(y))
        ans = (dec_to_str_64bit(x*y))
        return (ans[0:32], ans[32:])
    def div(x,y):  #returns a tuple of remainder, quotient
        (x,y) = (str_to_dec(x), str_to_dec(y))
        if (x*y<0):
            return (dec_to_str(x%y), dec_to_str(x//y +1))
        return (dec_to_str(x%y), dec_to_str(x//y))
    def compare(x,y):
        (x,y) = (str_to_dec(x), str_to_dec(y))
        if (x<y):
            return (dec_to_str(1))
        elif (x==y):
            return (dec_to_str(0))
        else:
            return (dec_to_str(-1))
    def And(x,y):
        ans = ""
        for i in range(0,32):
            if (x[i]=='0' or y[i] == '0'):
                ans = ans + '0'
            else:
                ans = ans + '1'
        return ans
    def srl(x,y):
        k = str_to_dec(y)
        while (k):
            x = '0'+ x
            x = x[0:32]
            k = k-1
        return x

    def exe(x1,y1):
        ans = ""
        if (ALU.inst == "add"):# change these to binary codes
            ans = ALU.add(x1,y1)
        elif (ALU.inst == "sub"):
            ans = ALU.sub(x1,y1)
        elif (ALU.inst == "mul"):
            ans = ALU.mul(x1,y1)
            ALU.inst = "NIL"
            if (str_to_dec(ans[0])==0 and str_to_dec(ans[1])==0):
                return (ans,'1')
            else:
                return (ans, '0')
        elif (ALU.inst=="div"):
            ans = ALU.div(x1,y1)
            ALU.inst = "NIL"
            if (str_to_dec(ans[0])==0 and str_to_dec(ans[1])==0):
                return (ans,'1')
            else:
                return (ans, '0')

        elif (ALU.inst == "compare"):
            ans = ALU.compare(x1,y1)
        elif (ALU.inst == "less_than"):
            if (str_to_dec(x1)<str_to_dec(y1)):
                ans = dec_to_str(1)
            else:
                ans = dec_to_str(0)
        elif (ALU.inst == "And"):
            ans = ALU.And(x1, y1)
        elif (ALU.inst == "shift_right_logical"):
            ans = ALU.srl(x1,y1)
        else:
            ALU.inst = "NIL"
            return ("dont_care", "dont_care")
        ALU.inst = "NIL"

        if (str_to_dec(ans)==0):
            return (ans,'1')
        else:
            return (ans, '0')
class ALU_control:
    def __init__(self, ALU_op):
        funct = INST_MEM[hex(pc-4)][26:]
        if(ALU_op == '01'):
            if(funct=='011010'):
                ALU.inst = 'div'
            elif(funct=='011000'):
                ALU.inst = 'mul'
            elif(funct=='010000'):
                ALU.inst = 'mfhi'
            elif(funct=='010010'):
                ALU.inst = 'mflo'
            elif(funct=='100000'):
                ALU.inst = 'add'
            elif(funct=='101010'):
                ALU.inst = 'less_than'
            elif(funct=='000010'):
                ALU.inst = 'shift_right_logical'
        elif(ALU_op == '10'):
            ALU.inst = 'compare'
        elif(ALU_op == '11'):
            ALU.inst = 'And'
        elif(ALU_op == '00'):
            ALU.inst = 'add'

class Main_Control:
    def fetch():
        global pc, INST_MEM, DATA_MEM, Reg_File
        i = INST_MEM[hex(pc)] # pc is a global var; INST_MEM is a global dict...
        PC_INC()
        return i
    def decode(a):
        global pc, INST_MEM, DATA_MEM, Reg_File, ctr_decoded_inst, extra_inst
        if (a[0:6]=="000000"):
            ctr_decoded_inst = "arithmetic"
            if (a[26:] == "011010"):
                #ALU.inst = "div"
                extra_inst = "div"
            elif (a[26:] == "011000"):
                #ALU.inst = "mul"
                extra_inst = "mul"
            elif (a[26:] == "010000"):
                extra_inst = "mfhi"
            elif (a[26:] == "010010"):
                extra_inst = "mflo"
            elif (a[26:] == "100000"):
                #ALU.inst = "add"
                pass
            elif (a[26:] == "101010"):
                pass
                #ALU.inst = "less_than"
            elif (a[26:] == "000010"):
                ALU.inst = "shift_right_logical"
        elif (a[0:6]=="000100"):
            #ALU.inst = "compare"
            ctr_decoded_inst = "beq"
        elif (a[0:6]=="000101"):
            #ALU.inst = "compare"
            ctr_decoded_inst = "bne"
        elif (a[0:6] == "000010"):
            ctr_decoded_inst = "jump"
        elif (a[0:6] == "001000"):
            #ALU.inst = "add"
            ctr_decoded_inst = "addi"
        elif (a[0:6] == "001100"):
            #ALU.inst = "And"
            ctr_decoded_inst = "andi"
        elif (a[0:6] == "101011"):
            #ALU.inst = "add"
            ctr_decoded_inst = "store"
        elif (a[0:6]=="100011"):
            #ALU.inst = "add"
            ctr_decoded_inst = "load"


        if (ctr_decoded_inst == "load" or ctr_decoded_inst == "store"): #temp1=alu ka 1st input; temp2 = ALU k second input; temp3 = where to write back in reg file.
            temp1 = Reg_File[str_to_dec('0'+a[6:11])]
            temp2 = sign_extend(('0'+a[16:32]))
            temp3 = str_to_dec('0'+a[11:16])
            #ALU.inst = "add"
            ALU_control("00") #Main_Control is sending the ALUOP to the ALU_Control. ALU_Control will change the instruction to alu (inside alu) to the required inst...
            return (temp1, temp2, Reg_File[str_to_dec('0'+a[11:16])],temp3)
        elif (ctr_decoded_inst == "arithmetic"):
            temp1 = Reg_File[str_to_dec('0'+a[6:11])]
            if (a[26:] == "000010"):
                temp1 = Reg_File[str_to_dec('0'+a[11:16])]
                temp2 = sign_extend(a[21:26])
            else:
                temp2 = Reg_File[str_to_dec('0'+a[11:16])]
            temp3 = str_to_dec('0'+a[16:21])
            ALU_control("01") #Main_Control is sending the ALUOP to the ALU_Control. ALU_Control will change the instruction to alu (inside alu) to the required inst...
            return (temp1, temp2, Reg_File[str_to_dec('0'+a[11:16])],temp3)
        elif (ctr_decoded_inst == "addi"):
            #ALU.inst = "add"
            temp1 = Reg_File[str_to_dec('0'+a[6:11])]
            temp2 = sign_extend(a[16:])
            temp3 = str_to_dec('0'+ a[11:16])
            ALU_control("00")
            return (temp1, temp2, "dont_care",temp3)
        elif (ctr_decoded_inst == "andi"):
            temp1 = Reg_File[str_to_dec('0'+a[6:11])]
            temp2 = sign_extend(a[11:])
            temp3 = str_to_dec('0'+a[11:16])
            ALU_control("11")
            return (temp1, temp2, "dont_care", temp3)
        elif (ctr_decoded_inst == "beq" or ctr_decoded_inst == "bne"):
            temp1 = Reg_File[str_to_dec('0'+a[6:11])]
            temp2 = Reg_File[str_to_dec('0'+a[11:16])]
            ALU_control("10") #Main_Control is sending the ALUOP to the ALU_Control. ALU_Control will change the instruction to alu (inside alu) to the required inst...
            return (temp1, temp2, Reg_File[str_to_dec('0'+a[11:16])],"dont_care")
        elif (ctr_decoded_inst =="jump"):
            return ("dont_care", "dont_care", "dont_care", "dont_care")

    def execute(temp1, temp2, a):
        global pc, INST_MEM, DATA_MEM, Reg_File, ctr_decoded_inst, extra_inst
        if (ctr_decoded_inst == "beq"):   #resolving branches in the execute stage.
            result = ALU.exe(temp1, temp2)
            zero_flag = result[1]
            if (zero_flag=='1'):
                temp3 = left_shift_2(a[16:32])
                pc = pc + str_to_dec(temp3)
            return ("dont_care", "dont_care")

        if (ctr_decoded_inst == "beq"):   #resolving branches in the execute stage.
            result = ALU.exe(temp1, temp2)
            zero_flag = result[1]
            if (zero_flag=='1'):
                temp3 = left_shift_2(a[16:32])
                pc = pc + str_to_dec(temp3)
            return ("dont_care", "dont_care")
        if (ctr_decoded_inst == "bne"):   #resolving branches in the execute stage.
            result = ALU.exe(temp1, temp2)
            zero_flag = result[1]
            if (zero_flag=='0'):
                temp3 = left_shift_2(a[16:32])
                pc = pc + str_to_dec(temp3)
            return ("dont_care", "dont_care")

        elif (ctr_decoded_inst == "jump"):
            temp1 = left_shift_2_modified(a[6:])
            temp1 = "0000" + temp1
            pc = str_to_dec(temp1)
            return ("dont_care", "dont_care")
        else:
            x = ALU.exe(temp1, temp2)
            return x
    def mem_access(result,a):           #returns whatever is coming out of memory.... 
        global pc, INST_MEM, DATA_MEM, Reg_File, ctr_decoded_inst, extra_inst
        if (ctr_decoded_inst == "load"):
            return DATA_MEM[hex(str_to_dec('0'+result))]
        elif ctr_decoded_inst == "store":
            DATA_MEM[hex(str_to_dec('0'+result))] = a
            return "dont_care"
        else:
            return result
    def write_back(a,dest):
        global pc, INST_MEM, DATA_MEM, Reg_File, ctr_decoded_inst, extra_inst
        if (ctr_decoded_inst == "arithmetic" and (extra_inst == "div" or extra_inst == "mul")): #In case of division, ALU returns a tuple (quotient, remainder)
            Reg_File["hi"] = a[0]
            Reg_File["lo"] = a[1]
        elif (ctr_decoded_inst == "arithmetic" and (extra_inst == "mflo")):
            Reg_File[dest] = Reg_File["lo"]
        elif (ctr_decoded_inst == "arithmetic" and extra_inst == "mfhi"):
            Reg_File[dest] = Reg_File["hi"]
        elif (ctr_decoded_inst == "arithmetic" or ctr_decoded_inst == "load" or ctr_decoded_inst == "addi" or ctr_decoded_inst == "andi"):
            Reg_File[dest] = a
        ctr_decoded_inst = "NIL"
        extra_inst = "NIL"


def PROCESSOR():
    global pc, INST_MEM, DATA_MEM, Reg_File, ctr_decoded_inst, extra_inst
    while (hex(pc) in INST_MEM):
        a=Main_Control.fetch()
        (ALU_i1, ALU_i2, DM_i2, A3) = Main_Control.decode(a) #ALU_i1, ALU_i2 are the inputs to the ALU, DM_i2 is what to write back to Data mem.
        result = Main_Control.execute(ALU_i1,ALU_i2,a)   #ALU returns a tuple of result and zero flag...
        what_to_wb = Main_Control.mem_access(result[0],DM_i2)   #returns what to write back
        Main_Control.write_back(what_to_wb, A3)

PROCESSOR()
print("REGISTER FILE:")
for i in Reg_File:
    if (type(i) == int and i<10):
        print(f'{i}  -> {Reg_File[i]}')
    else:
        print(f'{i} -> {Reg_File[i]}')

# Write the final data memory to the output directory (inputs are preserved).
with open(os.path.join(OUTPUT_DIR, 'DataMemory.txt'), 'w') as data_mem:
    for i in DATA_MEM:
        data_mem.write(f'{DATA_MEM[i]}\n')
with open(os.path.join(OUTPUT_DIR, 'hex_data_mem.txt'), 'w') as a:
    for i in DATA_MEM:
        a.write(f'{hex(str_to_dec(DATA_MEM[i]))}\n')
