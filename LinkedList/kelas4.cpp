#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct node{
	char nama[100];
	int score;
	struct node* next;
};

struct node* head = NULL;
struct node* tail  = NULL;

void pushDepan(char nama[], int score){
	struct node* temp = (struct node*)malloc(sizeof(struct node));
	strcpy(temp->nama, nama);
	temp->score = score;
	temp->next  = NULL;
	
	if(head == NULL){
		head = tail = temp;
	}else{
		temp->next = head;
		head = temp;
	}
}

struct node* reverse(struct node* head){
	struct node *current, *prev, *next;
	
	current = head;
	prev = NULL;
	
	while(current != NULL){
		next = current->next;
		current->next = prev;
		prev = current;
		current = next;
	}
	return prev;
}

void Print(struct node* head){
	if(head == NULL){
		return;
	}
	else{
		struct node* temp = head;
		while(temp != NULL){
			printf("%s %d\n", temp->nama, temp->score);
			temp = temp->next;
		}
		printf("\n");
	}
}

int main(){

	
	pushDepan("David", 50);
	pushDepan("Budi", 20);
	pushDepan("Mamank", 10);
	
	Print(head);
	
	head = reverse(head);
	Print(head);
}
