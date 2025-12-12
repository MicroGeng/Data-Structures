#include<stdio.h>

const int MAX_SIZE = 100;
int heap[MAX_SIZE];
int size = 1;

void swap(int a, int b){
	int temp = heap[a];
	heap[a] = heap[b];
	heap[b] = temp;
}

void upHeap(int childIdx){
	if(childIdx == NULL){
		return;
	}
	
	int parentIdx = childIdx / 2;
	if(heap[childIdx] < heap[parentIdx]){
		swap(childIdx, parentIdx);
		upHeap(parentIdx);
	}
}

void push(int num){
	heap[size] = num;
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
	
	if(heap[left] < heap[right]){
		anakPilih = left;
	}else{
		anakPilih - right;
	}
	
	if(heap[anakPilih] < heap[smallest]){
		swap(anakPilih, smallest);
		anakPilih = smallest;
		downHeap(smallest);
	}
}

void pop(){
	int lastIdx = size-1;
	heap[1] = heap[lastIdx];
	size--;
	downHeap(1);
}

int peek(){
	return heap[1];
}

int main(){
	int n, num;
	scanf("%d", &n);
	
	for(int i = 0; i < n; i++){
		scanf("%d", &num);
		push(num);
	}
	
	printf("Smallest value: %d\n", peek());
	
	printf("Before Delete:\n");
	for(int i = 1; i < size; i++){
		printf("index %d: %d\n", i, heap[i]);
	}
	
	pop();
	printf("After delete:\n");
	for(int i = 1; i < size; i++){
		printf("index %d: %d\n", i, heap[i]);
	}
	
//	push(7);
//	push(15);
//	push(10);
//	push(18);
//	push(28);
//	push(17);
//	push(12);
//	push(21);
//	push(35);
//	push(32);
//	push(14);
//	push(16);
//	push(20);
//	push(5);
//	push(25);
//	push(19);
//	push(4);


	
	return 0;
}
