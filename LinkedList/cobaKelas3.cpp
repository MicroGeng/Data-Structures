#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct data{
	char nama[101];
	int score;
	struct data* next;
};

struct data* head;
struct data* tail;

void pushDepan(char nama[], int score){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	strcpy(curr->nama, nama);
	curr->score = score;
	
	if(head == NULL){
		head = tail = curr;
	}else{
		curr->next = head;
		head = curr;
	}
}

void pushBelakang(char nama[], int score){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	strcpy(curr->nama, nama);
	curr->score = score;
	
	if(head == NULL){
		head = tail = curr;
	}else{
		tail->next = curr;
		tail = curr;
	}
}

void pushMid(char nama[], int score){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	strcpy(curr->nama, nama);
	curr->score = score;
	
	if(head == NULL){
		head = tail = curr;
	}else{
		if(score < head->score){
			curr->next = head;
			head = curr;
		}else if(score >= tail->score){
			tail->next = curr;
			tail = curr;
		}else{
			struct data* temp = head;
			while(temp->next->score <= curr->score){
				temp = temp->next;
			}
			curr->next = temp->next;
			temp->next = curr;
		}
	}
}

void popDepan(){
	if(head == NULL){
		printf("Kosong\n");
	}else{
		if(head == tail){
			free(head);
			head = tail = NULL;
		}else{
			struct data* curr = head;
			head = head->next;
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
			struct data* temp = head;
			struct data* curr = tail;
			
			while(temp->next != tail){
				temp = temp->next;
			}
			tail = temp;
			tail->next = NULL;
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
		if(strcmp(key, head->nama) == 0){
			popDepan();
		}else if(strcmp(key, tail->nama) == 0){
			popBelakang();
		}else{
			struct data* temp = head;
			while(temp->next != curr){
				temp = temp->next;
			}
			temp->next = curr->next;
			free(curr);
		}
	}
}

void Print(){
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
