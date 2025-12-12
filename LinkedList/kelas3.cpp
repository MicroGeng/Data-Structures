#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct node{
	char nama[100];
	int score;
	struct node* next;
};

struct node* head;
struct node* tail;

void pushDepan(char nama[], int score){
	struct node* temp = (struct node*)malloc(sizeof(struct node));
	strcpy(temp->nama, nama);
	temp->score = score;
	
	if(head == NULL){
		head = tail = temp;
	}else{
		temp->next = head;
		head = temp;
	}
}


void pushBelakang(char nama[], int score){
	struct node* temp = (struct node*)malloc(sizeof(struct node));
	strcpy(temp->nama, nama);
	temp->score = score;
	
	if(head == NULL){
		head = tail = temp;
	}else{
		tail->next = temp;
		tail = temp;
	}
}

void pushMid(char nama[], int score){
	struct node* temp = (struct node*)malloc(sizeof(struct node));
	strcpy(temp->nama, nama);
	temp->score = score;
	
	if(head == NULL){
		head = tail = temp;
	}else if(score < head->score){
		temp->next = head;
		head = temp;
	}else if(score >= tail->score){
		tail->next = temp;
		temp = tail;
	}else{
		struct node* curr = head;
		while(curr->next->score <= temp->score){
			curr = curr->next;
		}
		temp->next = curr->next;
		curr->next = temp;
	}
}

void popBelakang(){
	if(head == NULL) return;
	
	if(head == tail){
		free(head);
		head = tail = NULL;
	}else{
		struct node* curr = tail;
		struct node* temp = head;
		while(temp->next != tail){
			temp = temp->next;
		}
		tail = temp;
		tail->next = NULL;
		free(curr);
	}
}

void popDepan(){
	if(head == NULL) return;
	
	if(head == tail){
		free(head);
		head = tail = NULL;
	}else{
		struct node* curr = head;
		head = head->next;
		free(curr);
	}
}

void popMid(char key[]){
	struct node* curr = head;
	while(strcmp(curr->nama, key) != 0 && curr != NULL){
		curr = curr->next;
	}
	if(curr != NULL){
		if(strcmp(key, head->nama) == 0){
		popDepan();
	}else if(strcmp(key, tail->nama) == 0){
		popBelakang();
	}else{
		struct node* temp = head;
		while(temp->next != curr){
			temp = temp->next;
		}
		temp->next = curr->next;
		free(curr);
	}
}else{
	printf("Data not found");
}
}

void Print(){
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
//	pushDepan("David", 50);
//	pushDepan("Budi", 20);
//	pushDepan("Mamank", 10);
//	
//	pushBelakang("David", 50);
//	pushBelakang("Budi", 20);
//	pushBelakang("Mamank", 10);
//	
	pushMid("David", 50);
	pushMid("Don", 30);
	pushMid("Din", 34);
	pushMid("Kon", 21);
	pushMid("kan", 10);
	
//	popDepan(); //hapus plg depan
//	
//	popBelakang();
	
	popMid("Don");
	
	Print();
}
