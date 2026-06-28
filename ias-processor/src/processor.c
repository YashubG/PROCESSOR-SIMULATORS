#include<stdio.h>
#include<string.h>
#include<stdlib.h>
char* ctr_decoded_inst;
char* inst_to_pc;
char* inst_to_mar;
char* inst_to_memory;
char* inst_to_mbr;
char* inst_to_ir;
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int pc[12];
int mar[12];
int mbr[40];
int ibr[20];
int ir[8];
int value[40];
int alu[80];
int ac[40];
int mq[40];
int empty[40] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

FILE* fptr;
char memory[1000][50];
char MEM_FILE[256] = "memory.txt";  // memory image to load/run; overridable via argv[1]

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void increment(int*);
void decrement(int*);
void fetch_and_decode();
int is_ibr_empty();
void decoder(int* );
void execute_load();
void execute_jump_left();
void execute_jump_right();
void execute_store();
void execute_load_in_mq();
void execute_load_mq();
void execute_load_negative();
void execute_load_absolute();
void execute_load_negative_absolute();
void fetch_left_inst();
void fetch_right_inst();
void store_in_mar(int*);
void store_in_mbr(int*);
void store_in_ibr(int*);
void store_in_ac(int*);
void store_in_mq(int*);
void store_in_ir(int*);
void read_from_memory();
void control();
void PC();
void MAR();
void MBR();
void IBR();
void IR();
void ALU();
void AC();
void MQ();
void print_to_memory(int* ,int*);
int* sub(int*, int*);
void print(int*);
long int bin_to_dec(int*);
int* dec_to_bin(long int);


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void increment(int* x){
	for(int t=11;t>=0;t--){
		if (x[t] == 0){
			x[t] = 1;
			break;
		}
		else
			pc[t] = 0;

	}
}

void decrement(int* x){
	for (int t = 11; t>=0; t--){
		if (x[t] == 1){
			x[t] = 0;
			break;
		}
		else
			pc[t] = 1;
	}
}

int dec(int* a){
	int decimel = 0;
	int k = 1;
	for (int i = 11; i>=0; i--){
		if (a[i] == 1)
			decimel = decimel + k;
		k = k*2;
	}
	return decimel;
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void fetch_and_decode(){
	if (is_ibr_empty()){
		fetch_left_inst();
		decoder(ir);
        }
        else{
		fetch_right_inst();
                store_in_ibr(empty);
                decoder(ir);
        }

}

int is_ibr_empty(){
	for (int i = 0; i<20; i++){
		if (ibr[i] != 0)
			return 0;
	
	}
	return 1;
}

int compare(int* a, char* b){
	for (int i = 0; i<8; i++){
		if (a[i]!=(int)(b[i]-'0'))
			return 0;

	}
	return 1;
}

void decoder(int* inst){
	if (compare(inst, "00000000"))
		ctr_decoded_inst = "null";
	else if (compare(inst, "11111111"))
		ctr_decoded_inst = "end";
	else if (compare(inst, "00001010"))
		ctr_decoded_inst = "load_mq";
	else if (compare(inst, "00001001"))
		ctr_decoded_inst = "load_in_mq";
	else if (compare(inst, "00100001"))
		ctr_decoded_inst = "store";
	else if (compare(inst, "00000001"))
		ctr_decoded_inst = "load";
	else if (compare(inst, "00000010"))
		ctr_decoded_inst = "load_negative";
	else if (compare(inst, "00000011"))
                ctr_decoded_inst = "load_absolute";
        else if (compare(inst, "00000100"))
                ctr_decoded_inst = "load_absolute_negative";
        else if (compare(inst, "00001101"))
                ctr_decoded_inst = "jump_left";
        else if (compare(inst, "00001110"))
                ctr_decoded_inst = "jump_right";
        else if (compare(inst, "00001111"))
                ctr_decoded_inst = "jump_left_if_positive";
        else if (compare(inst, "00010000"))
                ctr_decoded_inst = "jump_right_if_positive";
	else if (compare(inst, "00000101"))
                ctr_decoded_inst = "add";
        else if (compare(inst, "00000110"))
                ctr_decoded_inst = "sub";
        else if (compare(inst, "00000111"))
                ctr_decoded_inst = "add_absolute";
        else if (compare(inst, "00001000"))
                ctr_decoded_inst = "sub_absolute";
        else if (compare(inst, "00001011"))
                ctr_decoded_inst = "mul";
        else if (compare(inst, "00000010"))
                ctr_decoded_inst = "load_negative";
	else if (compare(inst, "00001100"))
                ctr_decoded_inst = "div";
	else if (compare(inst, "00010110"))
		ctr_decoded_inst = "compare";
	else if (compare(inst, "11000000"))
		ctr_decoded_inst = "jump_p_left";
	else if (compare(inst, "11100000"))
		ctr_decoded_inst = "jump_p_right";
/*
        else if (compare(inst, "00100001"))
                ctr_decoded_inst = "store";
        else if (compare(inst, "00000001"))
                ctr_decoded_inst = "load";
        else if (compare(inst, "00000010"))
                ctr_decoded_inst = "load_negative";
*/



}


int is_ac_zero(){
	for (int i=0; i<40;i++){
		if (ac[i]!=0)
			return 1;
	}
	return 0;
}

void execute_load(){
	MAR();
}

void execute_jump_left(){
	MAR();
	store_in_ibr(empty);
}

void execute_jump_right(){
	MAR();
	ctr_decoded_inst = "null";
	fetch_left_inst();
	return;
}

void execute_store(){
	AC();
}

void execute_load_mq(){
	AC();
}

void execute_load_negative(){
	execute_load();
	if (ac[0]==0)
		ac[0]=1;
	else
		ac[0]=0;
	
}

void execute_load_absolute(){
	execute_load();
	ac[0] = 0;
}

void execute_load_absolute_negative(){
	execute_load();
	ac[0]=1;
}

void execute_jump_left_if_positive(){
	if (ac[0]==0){
		ctr_decoded_inst = "jump_left";
		execute_jump_left();

	}
}

void execute_jump_p_left(){
	if (ac[0]==0){
		if (is_ac_zero()){
			ctr_decoded_inst = "jump_left_if_positive";
			execute_jump_left_if_positive();
			ctr_decoded_inst = "jump_p_left";
		}
	}
}

void execute_jump_right_if_positive(){
	if (ac[0]==0)
		execute_jump_right();
}


void execute_jump_p_right(){
        if (ac[0]==0){
                if (is_ac_zero()){
                        ctr_decoded_inst = "jump_left_if_positive";
                        execute_jump_right_if_positive();
                        ctr_decoded_inst = "jump_p_right";
                }
        }
}



void execute_load_in_mq(){
	MAR();
}

void execute_add(){
	MAR();
}

void execute_add_absolute(){
	MAR();
}

void execute_sub(){
	MAR();
}

void execute_sub_absolute(){
	MAR();
}

void execute_mul(){
	MAR();
}

void execute_div(){
	MAR();
}

void execute_compare(){
	MAR();
}

void fetch_left_inst(){
	inst_to_mar = "store_pc";
	PC();
	inst_to_ir = "store_mbr";
	IR();
	inst_to_mar = "store_mbr";
	MAR();
}

void fetch_right_inst(){
	inst_to_ir = "store_ibr";
	IR();
	inst_to_mar = "store_ibr";
	MAR();
	
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void store_in_mar(int* a){
	for(int t=0; t<12;t++)
		mar[t]=a[t];
}

void store_in_mbr(int* a){
	for (int t=0; t<40; t++){
		mbr[t] = a[t];
	}

}

void store_in_ibr(int* a){
        for(int t=0; t<20;t++)
                ibr[t]=a[t];
}

void store_in_ir(int* a){
        for(int t=0; t<8;t++)
                ir[t]=a[t];
}

void read_from_memory(){ // assign value to the array value[40] from the memory.
	for (int i=0; i<40; i++){
		value[i] = (int) (memory[dec(mar)-1][i]-'0');
	}
}

void store_in_ac(int* x){
	for (int t=0; t<40; t++)
		ac[t] = x[t];
}

void store_in_mq(int* x){
        for (int t=0; t<40; t++)
                mq[t] = x[t];
}

void store_in_pc(int* x){
	for (int t = 0; t<12; t++)
		pc[t] = x[t];
}

void store_in_alu(int* n){
	for (int i=0; i<80; i++)
		alu[i] = n[i];
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

int* dec_to_bin(long int n) {
    int* bin = malloc(80 * sizeof(int));
    
    for (int i = 0; i < 80; i++) {
        bin[i] = 0;
    }

    int i = 79;
    while (n) {
        bin[i] = n % 2;
        n /= 2;
        i--;
    }
    if (n>=0)
	    bin[0] = 0;
    else
	    bin[0] = 1;
    return bin;
}

long int bin_to_dec(int* x){
	long int dec = 0;
	long int m = 1;
	for (int i=39; i>0; i--){
		if (x[i]==1)
			dec +=m;
		m = m*2;
	}
	if (x[0] == 1)
		dec *=-1;
	return dec;
}

int compare_mag(int* n1, int* n2){
        for(int t =1;t<40;t++){
                if (n1[t]>n2[t])
                        return 0;
                else if (n1[t]<n2[t])
                        return 2;
        }
        return 1;

}
int xor(int n1, int n2, int n3){
        if ((n1+n2+n3)%2==0)
                return 0;
        return 1;
}
/*
int* add(int* n1, int* n2){
        int* sum = malloc(80*sizeof(int));
        int* final_value;
        if (n1[0]==n2[0]){
                for (int i = 39, carry = 0; i>0; i--){
                        sum[i+40] = xor(n1[i], n2[i], carry);
                        if (n1[i]+n2[i]+carry<=1)
                                carry = 0;
                        else
                                carry = 1;
                }
                sum[0] = n1[0];
                final_value = &sum[0];
        }
        else{
                if (n2[0]==0)
                        n2[0]=1;
                else
                        n2[0]=0;
                final_value = sub(n1,n2);
                if (n2[0]==0)
                        n2[0]=1;
                else
                        n2[0]=0;
        }
        return final_value;
}

int* add_mul(int* n1, int* n2){
        int* sum = malloc(80*sizeof(int));
        for (int i=0; i<80; i++)
                sum[i] = 0;
        int carry = 0;
        for (int i = 79; i>0; i--){
                sum[i] = xor(n1[i], n2[i], carry);
                if (n1[i]+n2[i]+carry<=1)
                        carry = 0;
                else
                        carry = 1;
}
        sum[0] = n1[0];

        return &sum[0];

}


int* sub(int* n1, int* n2){
        int* sum = malloc(80*sizeof(int));
        int* final_value;
        int temp[40];
        int comp = compare_mag(n1,n2);
        if (n1[0]==n2[0]){
                if (comp ==1){
                        for (int t = 0; t<80; t++)
                                sum[t]=0;
                }
                else if (compare_mag(n1,n2) == 0){
                        for (int u = 0; u<40; u++)
                                temp[u] = n1[u];
                        sum[0] = n1[0];
                        for (int t=39;t>0;t--){
                                if (temp[t] >= n2[t])
                                        sum[t+40] = temp[t]-n2[t];
                                else{
                                        for(int k = t-1;;k-- ){
                                                if (temp[k]==0)
                                                        temp[k] =1;
                                                else{
                                                        temp[k] = 0;
                                                        break;
                                                }
                                        }
                                        sum[t+40] = 1;
                                }
                        }

                }
                else{
                        for (int u = 0; u<40; u++)
                                temp[u] = n2[u];
                        if (n2[0]==0)
				sum[0] =1;
			else
				sum[0] = 0;
                        for (int t=39;t>0;t--){
                                if (temp[t] >= n1[t])
                                        sum[t+40] = temp[t]-n1[t];
                                else{
                                        for(int k = t-1;;k-- ){
                                                if (temp[k]==0)
                                                        temp[k] =1;
                                                else{
                                                        temp[k] = 0;
                                                        break;
                                                }
                                        }
                                        sum[t+40] = 1;
                                }
                        }


                }
                final_value = &sum[0];
        }


        else{
                if (n2[0]==0)
                        n2[0]=1;
                else
                        n2[0]=0;
                final_value = add(n1,n2);
                if (n2[0]==0)
                        n2[0]=1;
                else
                        n2[0]=0;
        }

        return final_value;
}

void left_shift(int* x){
        for (int i=0; i<79; i++)
                x[i] = x[i+1];
        x[79]=0;
}

void left_shift_short(int* x){
        for (int i=0; i<39; i++)
                x[i] = x[i+1];
        x[39]=0;
}


int* mul(int* n1, int* n2){
	int temp1[80];
        int temp2[80];
        int sign;
        if (n1[0]==n2[0])
                sign = 0;
        else
                sign =1;
        for (int i = 0; i<41; i++){
                temp1[i] = 0;
                temp2[i] = 0;
        }

	for (int i=1; i<40; i++){
                temp1[i+40] = n1[i];
                temp2[i+40] = n2[i];
        }
        int* ptr = temp1;
        static int zero[80];
        for (int i=0; i<80; i++){
                zero[i]=0;
        }
        int* mult = zero;
        if (temp2[79] ==1)
                mult = add_mul(mult, ptr);
        for (int i = 78; i>=0; i--){
                left_shift(ptr);
                if (temp2[i]==1){
                        mult=add_mul(mult,ptr);
}
        }
        mult[0] = sign;
        return mult;

}
*/
int* divide(int* x, int* y){
	long int a = bin_to_dec(x);
	long int b = bin_to_dec(y);
	long int q = a/b;
	long int r = a%b;
	int * ans = malloc(80*sizeof(int));
	int* q_bin = dec_to_bin(q);
	int* r_bin = dec_to_bin(r);
	
	for (int i=0; i<40; i++){
		ans[i] = r_bin[i+40];
		ans[i+40] = q_bin[i+40];
	}
	int sign;
        if (x[0]==y[0])
                sign = 0;
        else
                sign =1;
	ans[40] = sign;
	return ans;

}




int* compare_with_sign(int* x, int* y){
	int* ans = malloc(80* sizeof(int));
	for (int i=0; i<80; i++)
		ans[i]=0;
	if (x[0]==1 && y[0]==0){
		ans[79] = 1;
		return ans;
	}
	else if (x[0]==0 && y[0]==1){
		ans[79] = 1;
		ans[0] = 1;
		return ans;
	}
	else if (x[0] == 1 && y[0] == 1){
		if (compare_mag(x,y)==0){
			ans[79] = 1;
			return ans;
		}
		else if (compare_mag(x,y)==1){
			return ans;
		}
		else{
			ans[79] = 1;
			ans[0] = 1;
			return ans;
		}
	}
	else{
		if (compare_mag(x,y)==0){
			ans[0]=1;
			ans[79]=1;
			return ans;
		}
		else if (compare_mag(x,y)==1){
			return ans;
		}
		else{
			ans[79] = 1;
			return ans;
		}
	}
}

int* add (int* x, int* y){
	long int a = bin_to_dec(x);
	long int b = bin_to_dec(y);
	long int c = a+b;
	int* ans = malloc(80* sizeof(int));
	ans = dec_to_bin(c);
	return ans;
}

int* sub (int* x, int* y){
	long int a = bin_to_dec(x);
	long int b = bin_to_dec(y);
	long int c = a-b;
	int* ans = malloc(80*sizeof(int));
	ans = dec_to_bin(c);
	return ans;
}

int* mul (int* x, int* y){
        long int a = bin_to_dec(x);
        long int b = bin_to_dec(y);
        long int c = a*b;
        int* ans = malloc(80*sizeof(int));
        ans = dec_to_bin(c);
        return ans;
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void print_to_memory(int* contents, int* address){
	for (int i=0; i<40; i++)
		memory[dec(address)-1][i]=(char) (contents[i]+'0');
	memory[dec(address)-1][40] = '\n';
	memory[dec(address)-1][41] = '\0';
	}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void print(int* x){
	for (int i=0; i<40; i++){
		printf("%d ",x[i]);
	}
	printf("\n");
}


void test(){
	printf("pc----->");
	for (int i=0; i<12; i++)
		printf("%d ",pc[i]);
	printf("\nmar--->");
	for (int i=0; i<12; i++)
		printf("%d ", mar[i]);
	printf("\n");
	printf("mbr--->");
	print(mbr);
	printf("ir--->");
	for (int i=0; i<8; i++)
		printf("%d ",ir[i]);
	printf("\nibr--->");
	for (int i=0; i<20; i++)
		printf("%d ",ibr[i]);
	printf("\n");
	printf("ac--->");
	print(ac);
	printf("ctr_decoded_inst--->");
	printf("%s\n",ctr_decoded_inst);
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void control(){
	for (int k=0; k<1000; k++)
		memory[k][0]='\n';
	fptr=fopen(MEM_FILE,"r");
	for (int k = 0; k<1000 && fptr != NULL; k++){
		fgets(memory[k],42,fptr);
	}
	ctr_decoded_inst = "null";
	for (int k1 = 0; k1<12; k1++){
		pc[k1]=0;
	}
	fetch_left_inst();
	decoder(ir);
	while (1){
		if (strcmp(ctr_decoded_inst,"end")==0)
                        break;
		else if (strcmp(ctr_decoded_inst,"null")==0){
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst,"load")==0){
			execute_load();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst,"jump_left")==0){
			execute_jump_left();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "jump_right")==0){
			execute_jump_right();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst,"load_mq")==0){
			execute_load_mq();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "load_in_mq")==0){
			execute_load_in_mq();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "store")==0){
			execute_store();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "load_negative")==0){
			execute_load_negative();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "load_absolute")==0){
                        execute_load_absolute();
                        ctr_decoded_inst = "null";
                        fetch_and_decode();
                }
		else if (strcmp(ctr_decoded_inst, "load_absolute_negative")==0){
                        execute_load_absolute_negative();
                        ctr_decoded_inst = "null";
                        fetch_and_decode();
                }
		else if (strcmp(ctr_decoded_inst, "jump_left_if_positive")==0){
			execute_jump_left_if_positive();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "add")==0){
			execute_add();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "add_absolute")==0){
                        execute_add_absolute();
                        ctr_decoded_inst = "null";
                        fetch_and_decode();
                }
		else if (strcmp(ctr_decoded_inst, "sub")==0){
                        execute_sub();
                        ctr_decoded_inst = "null";
                        fetch_and_decode();
                }
		else if (strcmp(ctr_decoded_inst, "sub_absolute")==0){
                        execute_sub_absolute();
                        ctr_decoded_inst = "null";
                        fetch_and_decode();
                }
		else if (strcmp(ctr_decoded_inst, "mul")==0){
			execute_mul();
                        ctr_decoded_inst = "null";
                        fetch_and_decode();
                }
		else if (strcmp(ctr_decoded_inst, "div")==0){
                        execute_div();
                        ctr_decoded_inst = "null";
                        fetch_and_decode();
                }   
		else if (strcmp(ctr_decoded_inst, "compare")==0){
			execute_compare();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "jump_p_left")==0){
			execute_jump_p_left();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}
		else if (strcmp(ctr_decoded_inst, "jump_p_right")==0){
			execute_jump_p_right();
			ctr_decoded_inst = "null";
			fetch_and_decode();
		}

		
}
}

void PC(){
	printf("pc\n");
	if (strcmp(ctr_decoded_inst,"null")==0){
		increment(pc);
		MAR();
	}
	else if (strcmp(ctr_decoded_inst,"jump_left")==0){
		store_in_pc(mar);
		decrement(pc);
		return;
	}
	else if (strcmp(ctr_decoded_inst,"jump_right")==0){
		store_in_pc(mar);
		decrement(pc);
		return;
	}

}

void MAR(){
	printf("MAR\n");
	if (strcmp(ctr_decoded_inst,"null")==0){
		if (strcmp(inst_to_mar,"store_mbr")==0){
			store_in_mar(&mbr[8]);
			return;
		}
		else if(strcmp(inst_to_mar,"store_ibr")==0){
			store_in_mar(&ibr[8]);
			return;
		}
		store_in_mar(pc);
		read_from_memory();//take value at the given adress from memory and store it in value
		MBR();
		}
	else if (strcmp(ctr_decoded_inst,"load")==0|| strcmp(ctr_decoded_inst, "load_in_mq")==0 || strcmp(ctr_decoded_inst,"load_negative")==0 || strcmp(ctr_decoded_inst,"load_absolute")==0 || strcmp(ctr_decoded_inst, "load_absolute_negative")==0){
		read_from_memory();
		MBR();
	}
	else if (strcmp(ctr_decoded_inst,"jump_left")==0 || strcmp(ctr_decoded_inst,"jump_right")==0){
		PC();
	}
	else if (strcmp (ctr_decoded_inst,"add")==0 || strcmp(ctr_decoded_inst, "mul")==0 || strcmp(ctr_decoded_inst, "sub")==0 || strcmp(ctr_decoded_inst, "div")==0 || strcmp(ctr_decoded_inst, "compare")==0){
		read_from_memory();
		MBR();
	}
	else if (strcmp(ctr_decoded_inst, "add_absolute")==0 || strcmp(ctr_decoded_inst, "sub_absolute")==0){
		read_from_memory();
		value[0] = 0;
		MBR();
	}
	else if(strcmp(ctr_decoded_inst, "add_negative")==0 || strcmp(ctr_decoded_inst, "sub_negative")==0){
		read_from_memory();
		value[0] = 1;
		MBR();
	}


}

void MBR(){
	printf("MBR\n");
	if (strcmp(ctr_decoded_inst,"null")==0){
		store_in_mbr(value);
		IBR();
	}
	else if (strcmp(ctr_decoded_inst,"load")==0 || strcmp(ctr_decoded_inst, "load_negative")==0 || strcmp(ctr_decoded_inst, "load_absolute")==0 ||strcmp(ctr_decoded_inst, "load_absolute_negative")==0){
		store_in_mbr(value);
		AC();
	}
	else if (strcmp(ctr_decoded_inst, "load_in_mq")==0){
		store_in_mbr(value);
		MQ();
	}
	else{
		store_in_mbr(value);
		ALU();
	}

}

void IBR(){
	printf("IBR\n");
	if (strcmp(ctr_decoded_inst,"null")==0){
		store_in_ibr(&mbr[20]);
        }

}

void IR(){
	printf("IR\n");
	if (strcmp(ctr_decoded_inst,"null")==0){
		if (strcmp(inst_to_ir,"store_mbr")==0){
			store_in_ir(mbr);
			return;
		}
		else if (strcmp(inst_to_ir,"store_ibr")==0){
			store_in_ir(ibr);
		}
        }

}

void ALU(){
	printf("ALU\n");
        if (strcmp(ctr_decoded_inst, "add")==0){
                store_in_alu(add(ac,mbr));
                AC();
        }
        else if (strcmp(ctr_decoded_inst,"sub")==0){
                store_in_alu(sub(ac,mbr));
                AC();
        }
	else if (strcmp(ctr_decoded_inst,"mul")==0){
                store_in_alu(mul(ac,mbr));
		AC();
		MQ();
        }
        else if (strcmp(ctr_decoded_inst, "div")==0){
                store_in_alu(divide(ac,mbr));
		AC();
		MQ();
        }
	else if (strcmp(ctr_decoded_inst,"compare")==0){
		store_in_alu(compare_with_sign(ac, mbr));
		AC();
	}

}


void AC(){
	printf("AC\n");
        if (ctr_decoded_inst=="store")
                print_to_memory(ac,mar);
	else if (strcmp(ctr_decoded_inst,"load")==0 || strcmp(ctr_decoded_inst,"load_negative")==0 || strcmp(ctr_decoded_inst, "load_absolute")==0 || strcmp(ctr_decoded_inst, "load_absolute_negative")==0){
		store_in_ac(mbr);
	}
	else if (strcmp(ctr_decoded_inst,"load_mq")==0){
		store_in_ac(mq);
	}
        else if (strcmp(ctr_decoded_inst,"add")==0 || strcmp(ctr_decoded_inst,"sub")==0 || strcmp(ctr_decoded_inst, "compare")==0){
                store_in_ac(&alu[40]);
		ac[0] = alu[0];
		
	}
	else if (strcmp(ctr_decoded_inst,"mul")==0){
		store_in_ac(&alu[1]);
	}
	else if(strcmp(ctr_decoded_inst,"div")==0){
		store_in_ac(&alu[0]);
		ac[0] = 0;
	}

}


void MQ(){
	printf("MQ\n");
        if (ctr_decoded_inst=="store_mq")
                print_to_memory(ac,mar);
        else if (strcmp(ctr_decoded_inst,"mul")==0 ){
                store_in_mq(&alu[40]);
		mq[0] = alu[0];
	}
	else if (strcmp(ctr_decoded_inst, "load_in_mq")==0){
		store_in_mq(mbr);
	}
	else if (strcmp(ctr_decoded_inst, "div")==0){
		store_in_mq(&alu[40]);
		mq[0] = alu[0];
	}

}


// Simulates the IAS machine on a binary memory image.
// Usage: processor [memory.txt]
// The file is loaded as the initial memory, executed, and overwritten
// with the final memory state on completion.
int main(int argc, char *argv[]){
	if (argc > 1)
		snprintf(MEM_FILE, sizeof(MEM_FILE), "%s", argv[1]);
	control();
	fclose(fptr);
	fptr = fopen(MEM_FILE,"w");
	for (int i=0;i<1000; i++){
		fprintf(fptr, "%s",memory[i]);
	}
	fclose(fptr);
	printf("\nDone. Final memory state written to %s\n", MEM_FILE);
	return 0;
}
