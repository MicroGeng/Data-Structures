#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define size 26

struct DATA{
	char nama[101];
	int key = -1;
};

struct DATA data[size];

int hashFunction(char first, char last){
	return ((first-97) + (last-97)) / 2;
}

void insert(char nama[]){
	int index = hashFunction(nama[0], nama[strlen(nama)-1]);
	
	printf("%s - %d\n", nama, index);
	
	for(int i = index; i < size; i++){
		if(data[i].key == -1){
			strcpy(data[i].nama, nama);
			data[i].key = i;
			printf("%s insert to index %d\n", nama, i);
			break;
		}
	}
}

void Print(){
	for(int i = 0; i < size; i++){
		printf("%d | %s\n", i, data[i].nama);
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
