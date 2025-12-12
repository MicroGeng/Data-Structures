#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct data{
	int num;
	char quote[101];
	struct data* left;
	struct data* right;
	int height;
};

struct data* newNode(int num, char* quote){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	curr->num = num;
	strcpy(curr->quote, quote);
	curr->left = NULL;
	curr->right = NULL;
	curr->height = 1;
	return curr;
}

int height(struct data* N){
	if(N == NULL){
		return 0;
	}else{
		return N->height;
	}
}

int getBalance(struct data* N){
	if(N == NULL){
		return 0;
	}else{
		return height(N->left) - height(N->right);
	}
}

struct data* rightRotate(struct data* y){
	struct data* x = y->left;
	struct data* T2 = x->right;
	
	x->right = y;
	y->left = T2;
	
	if(height(y->left) > height(y->right)){
		y->height = height(y->left);
	}else{
		y->height = height(y->right) + 1;
	}
	
	if(height(x->left) > height(x->right)){
		x->height = height(x->left);	
	}else{
		x->height = height(x->right) + 1;
	}
	return x;
}

struct data* leftRotate(struct data* x){
	struct data* y = x->right;
	struct data* T2 = y->left;
	
	y->left = x;
	x->right = T2;
	
	if(height(x->left) > height(x->right)){
		x->height = height(x->left);
	}else{
		x->height = height(x->right) + 1;
	}
	
	if(height(y->left) > height(y->right)){
		y->height = height(y->left);
	}else{
		y->height = height(y->right) + 1;
	}
	
	return y;
}

struct data* insert(struct data* node, int num, char* quote){
	if(node == NULL){
		return newNode(num, quote);
	}
	
	if(num < node->num){
		node->left = insert(node->left, num, quote);
	}else if(num > node->num){
		node->right = insert(node->right, num, quote);
	}else{
		return node;
	}
	
	node->height = (height(node->left) > height(node->right) ? height(node->left) : height(node->right)) + 1;
	
	int balance = getBalance(node);
	if(balance > 1 && num < node->left->num){
		return rightRotate(node);
	}
	
	if(balance > 1 && num > node->left->num){
		node->left = leftRotate(node->left);
		return rightRotate(node);
	}
	
	if(balance < -1 && num > node->right->num){
		return leftRotate(node);
	}
	
	if(balance < -1 && num < node->right->num){
		node->right = rightRotate(node->right);
		return leftRotate(node);
	}
	return node;
}

struct data* minValueNode(struct data* node){
	struct data* curr = node;
	while(curr->left != NULL){
		curr = curr->left;
	}
	return curr;
}

struct data* pop(struct data* root, int num){
	if(root == NULL){
		return root;
	}
	
	if(num < root->num){
		root->left = pop(root->left, num);
	}else if(num > root->num){
		root->right = pop(root->right, num);
	}else{
		if(root->left == NULL || root->right == NULL){
			struct data* temp = root->left ? root->left : root->right;
			
			if(temp == NULL){
				temp = root;
				root = NULL;
			}else{
				*root = *temp;
			}
			free(temp);
		}else{
			struct data* temp = minValueNode(root->right);
			root->num = temp->num;
			root->right = pop(root->right, temp->num);
		}
	}
	
	if(root == NULL){
		return root;
	}
	
	if(height(root->left) > height(root->right)){
		root->height = height(root->left);
	}else{
		root->height = height(root->right) + 1;
	}
	
	int balance = getBalance(root);
	
	if(balance > 1 && getBalance(root->left) >= 0){
		return rightRotate(root);
	}
	
	if(balance > 1 && getBalance(root->left) < 0){
		root->left = leftRotate(root->left);
		return rightRotate(root);
	} 
	
	if(balance < -1 && getBalance(root->right) <= 0){
		return leftRotate(root);
	}
	
	if(balance < -1 && getBalance(root->right) > 0){
		root->right = rightRotate(root->right);
		return leftRotate(root);
	}
	return root;
}

void preorder(struct data* curr){
	if(curr != NULL){
		printf("%d ", curr->num);
		preorder(curr->left);
		preorder(curr->right);
	}
}

int count(const char* str){
	int count = 0;
	const char* p = str;
	while(*p){
		while(*p == ' '){
			p++;
		}
		if(*p) count++;
		while(*p && *p != ' ') p++;
	}
	return count;
}

void findMax(struct data* root, int* maxWords, int* nodeNum){
	if(root == NULL){
		return;
	}
	
	int words = count(root->quote);
	if(words > *maxWords){
		*maxWords = words;
		*nodeNum = root->num;
	}
	findMax(root->left, maxWords, nodeNum);
	findMax(root->right, maxWords, nodeNum);
}

void findMin(struct data* root, int* minWords, int* nodeNum){
	if(root == NULL){
		return;
	}
	
	int words = count(root->quote);
	if(words < *minWords){
		*minWords = words;
		*nodeNum = root->num;
	}
	findMin(root->left, minWords, nodeNum);
	findMin(root->right, minWords, nodeNum);
}

int main(){
	struct data* root = NULL;
	
	int n, num;
	scanf("%d", &n);
	
	char s[200];
	
	for(int i = 0; i < n; i++){
		scanf("%d %[^\n]", &num, s);
		root = insert(root, num, s);
	}
	
	printf("Setelah di insert AVL Tree akan menjadi: ");
	preorder(root);
	
	printf("\n\n");
	
	int maxWords = -1, maxNum = -1;
	findMax(root, &maxWords, &maxNum);
	
	int minWords = 1e9, minNum = -1;
	findMin(root, &minWords, &minNum);
	
//	int del;
//	scanf("%d", &del);
	
	root = pop(root, maxNum);
	
	if(minNum != maxNum){
		root = pop(root, minNum);
	}
	
	printf("Seteleah di delete akan menjadi: ");
	preorder(root);
	printf("\n");
	
}


