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
	
	if(count == size){
		printf("Table full\n");
		return;
	}
	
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
	printf("%s is not avaiable\n", find);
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
	int avaiable = popSearch(del);
	
	if(avaiable == -1){
		printf("%s is not avaiable\n", del);
		return;
	}
	
	if(data[avaiable] != NULL && strcmp(data[avaiable]->nama, del) == 0){
		if(data[avaiable]->next == NULL){
			free(data[avaiable]);
			data[avaiable] = NULL;
			count--;
			printf("%s has been removed\n", del);
			return;
		}else{
			struct DATA* toDel = data[avaiable];
			data[avaiable] = data[avaiable]->next;
			free(toDel);
			toDel = NULL;
			count--;
			printf("%s has been removed\n");
			return;
		}
	}else{
		struct DATA* curr = data[avaiable];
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
	if(count == 0){
		printf("Kosong\n");
		return;
	}
	
	for(int i = 0; i < size; i++){
		printf("%d | ", i);
		if(data[i] != NULL){
			printf("%s -> ", data[i]->nama);
			struct DATA* curr = data[i]->next;
			while(curr != NULL){
				printf("%s -> ", curr->nama);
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
	
	pop("aJz");
	
	Print();
}
