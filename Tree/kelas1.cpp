#include<stdio.h>
#include<stdlib.h>

//binary tree

char s[] = "*+ab/-cde";
int i = 0;

struct data{
	int chr;
	struct data* left;
	struct data* right;
//	struct data* parent;
};

//struct data* root = NULL;

bool isOperator(char x){
	//masukkan operatornya
	if(x == '+' || x == '-' || x == '/' || x == '*'){
		return true;
	}else{
		return false;
	}
}

struct data* newNode(char x){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	curr->chr = x;
	curr->left = NULL;
	curr->right = NULL;
	
	return curr;
}

void f(struct data* curr){
	if(isOperator(s[i])){
		i++;
		curr->left = newNode(s[i]);
		f(curr->left);
		
		i++;
		curr->right = newNode(s[i]);
		f(curr->right);
	}
}

void prefix(struct data* curr){
	if(curr != NULL){
		printf("%c", curr->chr);
		prefix(curr->left);
		prefix(curr->right);
	}
}

void infix(struct data* curr){
	if(curr != NULL){
		infix(curr->left);
		printf("%c", curr->chr);
		infix(curr->right);
	}
}

void postfix(struct data* curr){
	if(curr != NULL){
		postfix(curr->left);
		postfix(curr->right);
		printf("%c", curr->chr);
	}
}

int main(){
	struct data* root = newNode(s[0]);
	f(root);
	
	printf("Prefix: "); prefix(root);
	printf("\nInfix: "); infix(root);
	printf("\nPostfix: "); postfix(root);
	
}
