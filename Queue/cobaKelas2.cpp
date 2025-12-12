#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define size 26

struct DATA{
	char nama[101];
	struct DATA* next;
};

struct DATA* head[size];
struct DATA* tail[size];

struct DATA data[size];

int hushFunction(char x){
	return x-97;
}

void pushBelakang(char nama[], int index){
	struct DATA* curr = (struct DATA*)malloc(sizeof(struct DATA));
	strcpy(curr->nama, nama);
	curr->next = NULL;
	
	if(head[index] == NULL){
		head[index] = tail[index] = curr;
	}else{
		tail[index]->next = curr;
		tail[index] = curr;
	}
}

void insert(char nama[]){
	int index = hushFunction(nama[0]);
	
	printf("%s %d\n", nama, index);
	
	pushBelakang(nama, index);
}

void Print(){
	for(int i = 0; i < size; i++){
		printf("%d | ", i);
		struct DATA* curr = head[i];
		while(curr != NULL){
			printf("%s -> ", curr->nama);
			curr = curr->next;
		}
		printf("\n");
	}
}

int main(){
	insert("define");
	insert("float");
	insert("exp");
	insert("char");
	insert("atan");
	insert("ceil");
	insert("floor");
	insert("acos");
	
	Print();
}
