#include<stdio.h>
#include<string.h>
#include<stdlib.h>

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

void preorder(struct data* curr){
	if(curr != NULL){
		printf("%d ", curr->num);
		preorder(curr->left);
		preorder(curr->right);
	}
}

void inorder(struct data* curr){
	if(curr != NULL){
		inorder(curr->left);
		printf("%d ", curr->num);
		inorder(curr->right);
	}
}

void postorder(struct data* curr){
	if(curr != NULL){
		postorder(curr->left);
		postorder(curr->right);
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
		if(del->left == NULL && del->right == NULL){
			if(del == root){
				root = NULL;
			}else{
				if(del->parent->left == del){
					del->parent->left = NULL;
				}else if(del->parent->right == del){
					del->parent->right = NULL;
				}
			}
			free(del);
		}else if(del->left != NULL && del->right != NULL){
			struct data* temp = del->left;
			while(temp->right != NULL){
				temp = temp->right;
			}
			
			del->num = temp->num;
			pop(del->left, temp->num);
		}else{
			struct data* child;
			
			if(del->left != NULL){
				child = del->left;
			}else{
				child = del->right;
			}
			
			if(del == root){
				root = NULL;
			}else{
				if(del->parent->left == del){
					del->parent->left = child;
				}else if(del->parent->right == del){
					del->parent->right = child;
				}
			}
			free(del);
		}
	}
}


int main(){
	push(root, 50);
	push(root, 25);
	push(root, 75);
	push(root, 30);
	push(root, 60);

	pop(root, 30);
	pop(root, 75);
	pop(root, 50);
	
	printf("Preorder: "); preorder(root);
	printf("\nInorder: "); inorder(root);
	printf("\nPostorder: "); postorder(root);
	
}
