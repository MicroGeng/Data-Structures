#include<stdio.h>
#include<stdlib.h>

//binary search tree

struct data{
	int num;
	struct data* left;
	struct data* right;
	struct data* parent;
};

struct data* root = NULL;

struct data* newNode(int num){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	curr->num = num;
	curr->left = NULL;
	curr->right = NULL;
	curr->parent = NULL;
	
	return curr;
}

void push(struct data* curr, int num){
	//Jika BST masih kosong, maka isi data di root
	if(root == NULL){
		root = newNode(num);
	}else{
		if(num < curr->num){
			if(curr->left == NULL){
				curr->left = newNode(num);
				curr->left->parent = curr;
			}else{
				push(curr->left, num);
			}
		}else if(num > curr->num){
			if(curr->right == NULL){
				curr->right = newNode(num);
				curr->right->parent = curr;
			}else{
				push(curr->right, num);
			}
		}else{
			printf("Data sudah ada\n");
		}
	}
}

void preOrder(struct data* curr){
	if(curr != NULL){
		printf("%d ", curr->num);
		preOrder(curr->left);
		preOrder(curr->right);
	}
}

void inOrder(struct data* curr){
	if(curr != NULL){
		inOrder(curr->left);
		printf("%d ", curr->num);
		inOrder(curr->right);
	}
}

void postOrder(struct data* curr){
	if(curr != NULL){
		postOrder(curr->left);
		postOrder(curr->right);
		printf("%d ", curr->num);
	}
}

struct data* search(struct data* curr, int num){
	if(curr != NULL){
		if(num == curr->num){
			return curr;
		}else{
			if(num < curr->num){
				search(curr->left, num);
			}else if(num > curr->num){
				search(curr->right, num);
			}
		}
	}
}

void pop(struct data* curr, int num){
	struct data* del = search(curr, num);
	
	if(del != NULL){
		if(del->left == NULL && del->right == NULL){//1. data yg mau di delete merupakan leaf
			if(del == root){
				root = NULL;
			}else{
				if(del->parent->left == del){	//a. yg didelete merupakan anak kiri
					del->parent->left = NULL;
				}else if(del->parent->right == del){//b. yg didelete merupakan anak kanan
					del->parent->right = NULL;
				}
			}
			free(del);
		}else if(del->left != NULL && del->right != NULL){//2. data yg mau didelete memiliki 2 anak
			//mencari pengganti subtree kiri, cari yg plg kanan/yg plg besar
			struct data* temp = del->left;
			while(temp->right != NULL){
				temp = temp->right;
			}
		
			del->num = temp->num; 	//ganti node
			pop(del->left, temp->num); //rekursiv dari subtree kiri
			
		}else{//3. data yang mau didelete memiliki 1 anak
			//mencari child;
			struct data* child;
			if(del->left != NULL){ //dia anak kiri atau kanan
				child = del->left;
			}else{
				child = del->right;
			}
			
			if(del == root){
				root = child;
			}else if(del->parent->left == del){
				del->parent->left = child;
			}else if(del->parent->right == del){
				del->parent->right = child;
			}
			free(del);
		}
	}else{
		printf("Data no found\n");
	}
	
}

int main(){
	push(root, 50);
	push(root, 25);
	push(root, 75);
	push(root, 30);
	push(root, 60);
	
	pop(root, 30);
	pop(root, 50);
	pop(root, 75);
	
	printf("PreOrder: "); preOrder(root);
	printf("\nInOrder: "); inOrder(root);
	printf("\nPostOrder: "); postOrder(root);
	
}
