//Linear Probing

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define size 10

int count = 0;

struct DATA{
	char nama[101];
};

struct DATA* data[size];

struct DATA* newNode(char nama[]){
	struct DATA* curr = (struct DATA*)malloc(sizeof(struct DATA));
	
	strcpy(curr->nama, nama);
	
	return curr;
}

int hushFunction(char nama[]){
	int key = 0;
	
	for(int i = 0; i < strlen(nama); i++){
		key += nama[i];
	}
	return key % size;
}

void insert(char nama[]){
	struct DATA* newData = newNode(nama);
	int index = hushFunction(nama);
	
	if(count == size){
		printf("Table full\n");
		return;
	}
	
	if(data[index] == NULL){
		data[index] = newData;
		count++;
		return;
	}else{
		while(data[index] != NULL){
			index = (index + 1) % size;
		}
		data[index] = newData;
		count++;
	}
}

void search(char find[]){
	if(count == 0){
		printf("Kosong\n");
		return;
	}
	
	for(int i = 0; i < size; i++){
		if(data[i] != NULL && strcmp(data[i]->nama, find) == 0){
			printf("%s insert to index %d\n", find, i+1);
			return;
		}
	}
	printf("%s not avaible\n", find);
	return; 
}

int popSearch(char find[]){
	if(count == 0){
		return -1;
	}
	
	for(int i = 0; i < size; i++){
		if(data[i] != NULL && strcmp(data[i]->nama, find) == 0){
			return i;
		}
	}
	return -1;
}

void pop(char del[]){
	int avaiable = popSearch(del);
	
	if(avaiable == -1){
		printf("%s is not avaiable\n", del);
		return;
	}else{
		free(data[avaiable]);
		data[avaiable] = NULL;
		count--;
		printf("%s has been removed\n", del);
	}
	
}

void Print(){
	if(count == 0){
		printf("Kosong\n");
		return;
	}
	for(int i = 0; i < size; i++){
		printf("%d | ", i+1);
		if(data[i] == NULL){
			printf("NULL\n");
		}else{
			printf("%s\n", data[i]->nama);
		}
	}
}

int main(){
	
	insert("Jaz");
	insert("aJz");
	insert("azJ");
	
	Print();
	
	search("Jaz");
	pop("Jaz");
	pop("azJ");
	
	Print();
	
}
