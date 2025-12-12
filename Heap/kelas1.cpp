#include<stdio.h>

const int MAX_SIZE = 100;
int heap[MAX_SIZE];
int size = 1; //Karena insert di mulai dari index 1

void swap(int a, int b){
	int temp = heap[a];
	heap[a] = heap[b];
	heap[b] = temp;
}

void upheap(int childIdx){ //Idx = index
	if(childIdx == 0){
		return;
	}
	
	int parentIdx = childIdx / 2; //Mencari index dari parent
	if(heap[childIdx] < heap[parentIdx]){
		swap(childIdx, parentIdx);
		upheap(parentIdx);
	}
}

void push(int value){
	heap[size] = value;
	size++;
	upheap(size-1);		
}

void downHeap(int parentIdx){
	int left = parentIdx * 2;
	int right = parentIdx * 2 + 1;
	
	int smallest = parentIdx;
	int anakPilih;
	
	if(left >= size && right >= size){
		return;
	}
	
	if(heap[left] < heap[right]){
		anakPilih = left;
	}else{
		anakPilih = right;
	}
	if(heap[anakPilih] < heap[smallest]){
		swap(anakPilih, smallest);
		smallest = anakPilih;
		downHeap(smallest);
	}
}

void pop(){
	int lastIndex = size-1;
	heap[1] = heap[lastIndex];
	size--;
	downHeap(1);
}

int peek(){
	return heap[1];
}

int main(){
	push(7);
	push(15);
	push(10);
	push(18);
	push(28);
	push(17);
	push(12);
	push(21);
	push(35);
	push(32);
	push(14);
	push(16);
	push(20);
	push(5);
	push(25);
	push(19);
	push(4);

	printf("Min: %d", peek());
	printf("\nBefore: \n");
	for(int i = 1; i < size; i++){
		printf("Index %d: %d\n", i, heap[i]);
	}
	pop();
	printf("\nAfter: \n");
	for(int i = 1; i < size; i++){
		printf("Index %d: %d\n", i, heap[i]);
	}
	return 0;
}
