#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define size 10

struct DATA{
	char nama[101];
};

int count = 0;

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
		return;
	}
}

void search(char find[]){
	if(count == 0){
		printf("Kosong\n");
	}
	
	for(int i = 0; i < size; i++){
		if(data[i] != NULL && strcmp(data[i]->nama, find) == 0){
			printf("%s insert to index %d\n", find, i);
			return;
		}
	}
	
	printf("%s is not available\n", find);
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
	int available = popSearch(del);
	
	if(data[available] == NULL){
		printf("%s is not available\n", del);
		return;
	}else{
		free(data[available]);
		data[available] = NULL;
		count--;
		printf("%s has been removed\n", del);
		return;
	}
}

void Print(){
	for(int i = 0; i < size; i++){
		printf("%d | ", i);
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
	
	search("azJ");
	pop("aJz");
	pop("azJ");
	
	Print();
	
}
