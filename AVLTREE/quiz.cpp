#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct data{
	int num;
	struct data* left;
	struct data* right;
	int height;
};

struct data* newNode(int num){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	curr->num = num;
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

struct data* insert(struct data* node, int num){
	if(node == NULL){
		return newNode(num);
	}
	if(num < node->num){
		node->left = insert(node->left, num);
	}else if(num > node->num){
		node->right = insert(node->right, num);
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
	
	if(curr->left != NULL){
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

void inorder(struct data* curr){
	if(curr != NULL){
		inorder(curr->left);
		printf("%d ", curr->num);
		inorder(curr->right);
	}
}

int cari(struct data* root, int num){
	if(root == NULL){
		return 0;
	}
	
	if(root->num == num){
		return 1;
	}else if(num < root->num){
		return cari(root->left, num);
	}else{
		return cari(root->right, num);
	}
}

int main(){
	struct data* root = NULL;
	
	int in, del, search;
	
	scanf("%d %d %d", &in, &del, & search);
	
	int num[in];
	for(int i = 0; i < in; i++){
		scanf("%d", &num[i]);
		root = insert(root, num[i]);
	}
	
	int hapus[del];
	for(int i = 0; i < del; i++){
		scanf("%d", &hapus[i]);
		root = pop(root, hapus[i]);
	}
	int find[search];
	for(int i = 0; i < search; i++){
		scanf("%d", &find[i]);
		printf("%d ", cari(root, find[i]));
	}
	
	printf("\n");
	
	inorder(root);
}
