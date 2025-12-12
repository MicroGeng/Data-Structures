#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct data{
	char nama[101];
	int priority;
	struct data* next;
	struct data* prev;
};

struct data* head;
struct data* tail;

void pushPriority(char nama[], int priority){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	strcpy(curr->nama, nama);
	curr->priority = priority;
	curr->next = NULL;
	curr->prev = NULL;
	
	if(head == NULL){
		head = tail = curr;
	}else{
		if(priority < head->priority){
			head->prev = curr;
			curr->next = head;
			head = curr;
		}else if(priority >= tail->priority){
			tail->next = curr;
			curr->prev = tail;
			tail = curr;
		}else{
			struct data* temp = head;
			while(temp->next->priority <= curr->priority){
				temp = temp->next;
			}
			curr->next = temp->next;
			temp->next->prev = curr;
			temp->next = curr;
			curr->prev = temp;
		}
	}
}

void Print(){
	if(head == NULL){
		printf("kosong\n");
	}else{
		struct data* curr = head;
		while(curr != NULL){
			printf("%s %d\n", curr->nama, curr->priority);
			curr = curr->next;
		}
	}
}

void popAll(){
	while(head != NULL){
		struct data* curr = head;
		head = head->next;
		free(curr);
	}
}

int main(){
	pushPriority("Budi", 2);
	pushPriority("David", 2);
	pushPriority("Danu", 3);
	pushPriority("Ani", 1);
	pushPriority("Joko", 1);
	pushPriority("Anwar", 1);
	pushPriority("Sucipto", 2);
	
	popAll();
	
	Print();
}
