#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define size 10

struct DATA{
	char nama[101];
	struct DATA* next;
};

int count = 0;

struct DATA* data[size];

struct DATA* newNode(char nama[]){
	struct DATA* curr = (struct DATA*)malloc(sizeof(struct DATA));
	strcpy(curr->nama, nama);
	curr->next = NULL;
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
		struct DATA* curr = data[index];
		while(curr->next != NULL){
			curr = curr->next;
		}
		curr->next = newData;
		count++;
		return;
	}
}

void search(char find[]){
	if(count == 0){
		printf("Kosong\n");
		return;
	}
	
	for(int i = 0; i < size; i++){
		if(data[i] != NULL){
			if(strcmp(data[i]->nama, find) == 0){
				printf("%s insert to index %d\n", find, i);
				return;
			}else{
				struct DATA* curr = data[i]->next;
				while(curr != NULL){
					if(strcmp(curr->nama, find) == 0){
						printf("%s insert to index %d\n", find, i);
						return;
					}
					curr = curr->next;
				}
			}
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
		if(data[i] != NULL){
			if(strcmp(data[i]->nama, find) == 0){
				return i;
			}else{
				struct DATA* curr = data[i]->next;
				while(curr != NULL){
					if(strcmp(curr->nama, find) == 0){
						return i;
					}
					curr = curr->next;
				}
			}
		}
	}
	return -1;
}

void pop(char del[]){
	int available = popSearch(del);
	
	if(data[available] != NULL && strcmp(data[available]->nama, del) == 0){
		if(data[available]->next == NULL){
			free(data[available]);
			data[available] = NULL;
			count--;
			printf("%s has been removed\n", del);
			return;
		}else{
			struct DATA* toDel = data[available];
			data[available] = data[available]->next;
			free(toDel);
			toDel = NULL;
			count--;
			printf("%s has been removed\n", del);
			return;
		}
	}else{
		struct DATA* curr = data[available];
		while(curr->next != NULL && strcmp(curr->next->nama, del) != 0){
			curr = curr->next;
		}
		struct DATA* toDel = curr->next;
		curr->next = toDel->next;
		free(toDel);
		toDel = NULL;
		count--;
		printf("%s has been removed\n", del);
		return;
	}
}

void Print(){
	for(int i = 0; i < size; i++){
		printf("%d | ", i);
		if(data[i] != NULL){
			printf("%s->", data[i]->nama);
			struct DATA* curr = data[i]->next;
			while(curr != NULL){
				printf("%s->", curr->nama);
				curr = curr->next;
			}
		}else{
			printf("NULL");
		}
		printf("\n");
	}
}

int main(){
	insert("Jaz");
	insert("aJz");
	insert("azJ");
	
	Print();
	
	pop("Jaz");
	pop("azJ");
	
	Print();
}
