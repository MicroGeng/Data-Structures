#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct data{
	char nama[101];
	int score;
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
	}else{
		if(strcmp(nama, head->nama) < 0){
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
}

void popDepan(){
	if(head == NULL){
		printf("Kosong\n");
		return;
	}else{
		if(head == tail){
			free(head);
			head = tail = NULL;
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
			head = tail = NULL;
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
	while(curr != NULL && strcmp(key, curr->nama) != 0){
		curr = curr->next;
	}
	
	if(head == NULL){
		printf("Kosong\n");
	}else{
		if(curr == head){
			popDepan();
		}else if(curr == tail){
			popBelakang();
		}else{
			curr->next->prev = curr->prev;
			curr->prev->next = curr->next;
		}
	}
}

void Print(){
	if(head == NULL){
		printf("Kosong\n");
		return;
	}else{
		struct data* curr = head;
		while(curr != NULL){
			printf("%s %d\n", curr->nama, curr->score);
			curr = curr->next;
		}
	}
}

int main(){
	struct data curr[51];
	int n;
	scanf("%d", &n);
	
	for(int i = 0; i < n; i++){
		scanf("%s %d", curr[i].nama, &curr[i].score);
	}
	printf("\n");
	for(int i = 0; i < n; i++){
		pushMid(curr[i].nama, curr[i].score);
	}

	
	char key[101];
	scanf("%s", key);
	
	popMid(key);
	
	Print();

	
//	pushMid("David", 15);
//	pushMid("Kano", 12);
//	pushMid("Joko", 18);
//	pushMid("Badak", 17);
//	
//	popMid("Kano");
//		
//	Print();
}
