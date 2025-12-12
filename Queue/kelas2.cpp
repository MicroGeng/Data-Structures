#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define size 26

struct DATA{
	char kata[100];
	struct DATA *next;
};

struct DATA* head[size];
struct DATA* tail[size];

struct DATA data[size];

int hashFunction(char x){
	return x-97;
}

void pushBelakang(char kata[], int index){
	struct DATA* curr = (struct DATA*)malloc(sizeof(struct DATA));
	strcpy(curr->kata, kata);
	curr->next = NULL;
	if(head[index] == NULL){
		head[index] = tail[index] = curr;
	}else{
		tail[index]->next = curr;
		tail[index] = curr;
	}
}

void insert(char kata[]){

	int index = hashFunction(kata[0]);
	
	printf("%s - %d\n", kata, index);
	
	pushBelakang(kata, index);
}

//chain
void Print(){
	for(int i = 0; i < size; i++){
		printf("%d | ", i);
		struct DATA* curr = head[i];
		while(curr != NULL){
			printf("%s -> ", curr->kata);
			curr = curr->next;
		}

		printf("\n");
	}
}


int main(){
//	for(int i = 0; i <= 200; i++){
//		printf("%d - %c\n", i, i);
//	}

	insert("define");
	insert("float");
	insert("exp");
	insert("char");
	insert("atan");
	insert("ceil");
	insert("floor");
	insert("acos");
	
	printf("Hash Table:\n");
	
	Print();

	
	return 0;
}


