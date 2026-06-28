#include <stdio.h>
#include <string.h>
FILE *Assem;
FILE *Bin;
//---------------------------------------------------------------------------------------------------------------------
void Print_in_binary(char *Data){//Converts decimal to binary prints to Machine_Code file
	long int data;
	sscanf(Data,"%ld",&data);
	fprintf(Bin,"%d",(data<0));//Sign  bit is 1 if data<0, otherwise 0.
	if(data<0)
		data*=-1;
	short int binNo[39];
	int index = 40;
	while(data){
		binNo[--index]=data%2;
		data/=2;
	}
	for(int i=1; i<index; i++)//Padding with zeroes
		binNo[i]=0;
	for(int i=1; i<40; i++)
		fprintf(Bin,"%d",binNo[i]);
}
//---------------------------------------------------------------------------------------------------------------------
void Print_address_in_binary(int x){//Prints decimal address in binary
	short int binNo[12];
	short int index=11;
	if(x<0)
		printf("Invalid Address!! Address field cannot be negative.\n");
	if(x>4095)
		printf("Overflow error!! Address field can take values upto 4095.\n");
	while(x>0){
		binNo[index--]= x%2;
		x/=2;
	}
	for(int i=0; i<=index; i++)//Padding LHS with zeroes
		binNo[i]=0;
	for(int i=0; i<12; i++)
		fprintf(Bin,"%d",binNo[i]);
}
//---------------------------------------------------------------------------------------------------------------------
void Instruction(char *ins){//Prints the binary code of the instruction read.
	char oper[5];//To store only the operation in decimal
	int X;//To store only the address in decimal
	sscanf(ins,"%5s", oper);
//-------------------------------------------------------
//LSH and RSH are written seperately bcs they don't have address field.
	if(!strcmp(oper,"LSH")){
		fprintf(Bin,"00010100000000000000");
		return;
	}
        if(!strcmp(oper,"RSH")){
		fprintf(Bin,"00010101000000000000");
		return;
	}
//-------------------------------------------------------
	sscanf(ins,"%*[^0123456789]%d",&X);
	if(!strcmp(oper,"NOP")){
		fprintf(Bin,"00000000000000000000");
		return;
	}
	//--------------All load operations--------------
	if(!strcmp(oper,"LOAD")){
		if(ins[5]=='M'){
			if(ins[6]=='Q'){
				if(ins[7]==','){//LOAD MQ,M(X)
					fprintf(Bin,"00001001");
					Print_address_in_binary(X);
					return;
				}
				else{//LOAD MQ
                                        fprintf(Bin,"00001010000000000000");
                                        return;
				}
			}
			if(ins[6]=='('){//LOAD M(X)
				fprintf(Bin,"00000001");
				Print_address_in_binary(X);
				return;
			}
		}
		if(ins[5]=='-'){
			if(ins[6]=='|'){//LOAD -|M(X)|
				fprintf(Bin,"00000100");
				Print_address_in_binary(X);
				return;
			}
			if(ins[6]=='M'){//LOAD -M(X)
				fprintf(Bin,"00000010");
				Print_address_in_binary(X);
				return;
			}
		}
		if(ins[5]=='|'){//LOAD |M(X)|
			fprintf(Bin,"00000011");
			Print_address_in_binary(X);
			return;
		}
	}	
	//-----------------------------------------------
	if(!strcmp(oper,"STOR")){
		short int j;
		if(sscanf(ins,"%*[^0123456789]%*d,%hd",&j)==0){//STOR M(X)
			fprintf(Bin,"00100001");
			Print_address_in_binary(X);
			return;
		}
		else{
			if(j==8){//STOR M(X,8:19)
				fprintf(Bin,"00010010");
				Print_address_in_binary(X);
				return;
			}
			if(j==28){//STOR M(X,28:39)
				fprintf(Bin,"00010011");
				Print_address_in_binary(X);
				return;
			}
		}
	}
	if(!strcmp(oper,"JUMP+")){
		short int j;
		sscanf(ins,"%*[^0123456789]%*d,%hd",&j);//Takes the second no, only
		if(j==0){//JUMP+ M(X,0:19)
			fprintf(Bin,"00001111");
			Print_address_in_binary(X);
			return;
		}
		if(j==20){//JUMP+ M(X,20:39)
			fprintf(Bin,"00010000");
			Print_address_in_binary(X);
			return;
		}
	}
	if(!strcmp(oper, "JUMPP")){
		short int j;
                sscanf(ins,"%*[^0123456789]%*d,%hd",&j);//Takes the second no, only
                if(j==0){//JUMPP M(X,0:19)
                        fprintf(Bin,"11000000");
                        Print_address_in_binary(X);
                        return;
                }
                if(j==20){//JUMPP M(X,20:39)
                        fprintf(Bin,"11100000");
                        Print_address_in_binary(X);
                        return;
                }
	}
        if(!strcmp(oper,"JUMP")){
		short int j;
		sscanf(ins,"%*[^0123456789]%*d,%hd",&j);//Takes the second no only
		if(j==0){//JUMP M(X,0:19)
			fprintf(Bin,"00001101");
			Print_address_in_binary(X);
			return;
		}
		if(j==20){//JUMP M(X,20:39)
			fprintf(Bin,"00001110");
			Print_address_in_binary(X);
			return;
		}
	}
	if(!strcmp(oper,"ADD")){
		if(ins[4]=='M'){//ADD M(X)
			fprintf(Bin,"00000101");
			Print_address_in_binary(X);
			return;
		}
		if(ins[4]=='|'){//ADD |M(X)|
			fprintf(Bin,"00000111");
			Print_address_in_binary(X);
			return;
		}
	}
	if(!strcmp(oper,"SUB")){
		if(ins[4]=='M'){//SUB M(X)
			fprintf(Bin,"00000110");
			Print_address_in_binary(X);
			return;
		}
		if(ins[4]=='|'){//SUB |M(X)|
			fprintf(Bin,"00001000");
			Print_address_in_binary(X);
			return;
		}
	}
        if(!strcmp(oper,"MUL")){
		fprintf(Bin,"00001011");
		Print_address_in_binary(X);
		return;
	}
	if(!strcmp(oper,"DIV")){
		fprintf(Bin,"00001100");
		Print_address_in_binary(X);
		return;
	}
	if(!strcmp(oper,"HALT")){
		fprintf(Bin,"11111111000000000000");
		return;
	}
	if(!strcmp(oper,"COMP")){
		fprintf(Bin,"00010110");
		Print_address_in_binary(X);
		return;
	}

}
//---------------------------------------------------------------------------------------------------------------------
// Reads an assembly source file and emits the binary IAS memory image.
// Usage: assembler [input.asm] [output.txt]
//   input.asm  - IAS assembly source   (default: program.asm)
//   output.txt - binary memory image   (default: memory.txt, read by the processor)
int main(int argc, char *argv[]){
	const char *in_path  = (argc > 1) ? argv[1] : "program.asm";
	const char *out_path = (argc > 2) ? argv[2] : "memory.txt";
	Assem = fopen(in_path,"r");
	Bin   = fopen(out_path,"w");
	if(Bin==NULL){
		fprintf(stderr,"ERROR: could not open output file '%s'.\n", out_path);
		return 1;
	}
	if(Assem==NULL){
		fprintf(Bin,"ERROR, Could not access the Assembly Code");
		fprintf(stderr,"ERROR: could not open input file '%s'.\n", in_path);
		return 1;
	}
	char line[100];
	char substr[10];
	int c=0;
	while(fgets(line,sizeof(line),Assem)!=NULL){
		int x = line[0];//Ascii value of the first char of the line
		if((x>=(int)'A' && x<=(int)'Z') || (x>=(int)'a' && x<=(int)'z')){//If the fist char of the line read is an alphabet, treat it as an instruction.
			c++;//Counts the no. of instructions read
			Instruction(line);
			if(!(c%2))//Go to the next line after every 2nd instruction
				fprintf(Bin,"\n");
		}
		else{//Otherwise, treat it as data, i.e., a signed binary number.
			if(c%2){//If c is still at odd numbered line and current line is data
				fprintf(Bin,"00000000000000000000\n");//We fill the gap with NOP
				c--;
			}
			Print_in_binary(line);
			fprintf(Bin,"\n");
		}
	}
	fclose(Assem);
	fclose(Bin);
	return 0;
}
