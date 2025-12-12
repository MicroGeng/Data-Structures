#include<stdio.h>
#include<string.h>
#include<stdlib.h>

const int MAX_SIZE = 100;
char heap[MAX_SIZE][101];
int size = 1;

void swap(int a, int b){
	char temp[101];
	strcpy(temp, heap[a]);
	strcpy(heap[a], heap[b]);
	strcpy(heap[b], temp);
}

void upHeap(int childIdx){
	if(childIdx == NULL){
		return;
	}
	
	int parentIdx = childIdx / 2;
	if(strcmp(heap[childIdx], heap[parentIdx]) < 0){
		swap(childIdx, parentIdx);
		upHeap(parentIdx);
	}
}

void push(char* str){
	strcpy(heap[size], str);
	size++;
	upHeap(size-1);
}

void downHeap(int parentIdx){
	int left = parentIdx * 2;
	int right = parentIdx * 2 + 1;
	
	if(left >= size && right >= size){
		return;
	}
	
	int smallest = parentIdx;
	int anakPilih;
	
	if(strcmp(heap[left], heap[right]) < 0){
		anakPilih = left;
	}else{
		anakPilih = right;
	}
	
	if(strcmp(heap[anakPilih], heap[smallest]) < 0){
		swap(anakPilih, smallest);
		anakPilih = smallest;
		downHeap(smallest);
	}
}

void pop(){
	int lastIdx = size-1;
	strcpy(heap[1], heap[lastIdx]);
	size--;
	downHeap(1);
}

int main(){
	int n;
	scanf("%d", &n);
	
	char str[101];
	
	for(int i = 0; i < n; i++){
		scanf("%s", str);
		push(str);
	}
	
	printf("Before delete:\n");
	for(int i = 1; i < size; i++){
		printf("Index %d: %s\n", i, heap[i]);
	}
	
	pop();
	printf("After deleted:\n");
	for(int i = 1; i < size; i++){
		printf("index %d: %s\n", i, heap[i]);
	}
}
