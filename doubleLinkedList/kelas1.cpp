#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct data{
	int score;
	char nama[101];
	struct data* next;
	struct data* prev;	
};

struct data* head;
struct data* tail;

void pushDepan(char nama[], int score){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	strcpy(curr->nama, nama);
	curr->score = score;
	curr->next = NULL;
	curr->prev = NULL;
	
	if(head == NULL){
		head = tail = curr;
	}else{
		head->prev = curr;
		curr->next = head;
		head = curr;
	}
}

void pushBelakang(char nama[], int score){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	strcpy(curr->nama, nama);
	curr->score = score;
	curr->next = NULL;
	curr->prev = NULL;
	
	if(head == NULL){
		head = tail = curr;
	}else{
		tail->next = curr;
		curr->prev = tail;
		tail = curr;
	}
}

void pushMid(char nama[], int score){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	strcpy(curr->nama, nama);
	curr->score = score;
	curr->next = NULL;
	curr->prev = NULL;
	
	if(head == NULL){
		head = tail = curr;
	}else if(strcmp(nama, head->nama) < 0){
		head->prev = curr;
		curr->next = head;
		head = curr;
	}else if(strcmp(nama, tail->nama) > 0){
		tail->next = curr;
		curr->prev = tail;
		tail = curr;
	}else{
		struct data* temp = head;
		while(strcmp(temp->next->nama, curr->nama) < 0){
			temp = temp->next;
		}
		curr->next = temp->next;
		temp->next->prev = curr;
		temp->next = curr;
		curr->prev = temp;
	}
}

void popDepan(){
	if(head == NULL){
		printf("Kosong\n");
	}else{
		if(head == tail){
			free(head);
			head=tail=NULL;
		}else{
			struct data* curr = head;
			head = head->next;
			head->prev = NULL;
			curr->next = NULL;
			free(curr);
		}
	}
}

void popBelakang(){
	if(head == NULL){
		printf("Kosong\n");
	}else{
		if(head == tail){
			free(head);
			head=tail=NULL;
		}else{
			struct data* curr = tail;
			tail = tail->prev;
			tail->next = NULL;
			curr->prev = NULL;
			free(curr);
		}
	}
}

void popMid(char key[]){
	struct data* curr = head;
	while(curr != NULL && strcmp(key, curr->nama) != 0){ //searching
		curr = curr->next;
	}
	if(curr == NULL){
		printf("Cant delete\n");
	}
	else{
		if(curr == head){
			popDepan();
		}else if(curr == tail){
			popBelakang();
		}else{
			curr->prev->next = curr->next;
			curr->next->prev = curr->prev;
		}
	}
}

void viewAll(){
	if(head == NULL){
		printf("Kosong\n");
	}else{
		struct data* curr = head;
		while(curr != NULL){
			printf("%s %d\n", curr->nama, curr->score);
			curr = curr->next;
		}
		
	}
}

int main(){
	pushMid("Budi", 50);
	pushMid("Mamank", 30);
	pushMid("Septia", 20);
	pushMid("Ronaldo", 7);
	pushMid("Jovin", 6);

//	popDepan();	
//	popBelakang();
	
	popMid("Budi");

	viewAll();
	
}
