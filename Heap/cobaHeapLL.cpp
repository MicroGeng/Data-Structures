#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct data* root = NULL;

struct data{
	int num;
	struct data* left;
	struct data* right;
	struct data* parent;
};

struct queue{
	struct data* element;
	struct queue* next;
};

struct data* newNode(int num, struct data* parent){
	struct data* curr = (struct data*)malloc(sizeof(struct data));
	curr->num = num;
	curr->left = NULL;
	curr->right = NULL;
	curr->parent = parent;
	return curr;
}

struct queue* getQueue(struct data* element){
	struct queue* curr = (struct queue*)malloc(sizeof(struct queue));
	curr->element = element;
	curr->next = NULL;
	return curr;
}

struct queue* putQueue(struct data* n, struct queue* last){
	if(n->left != NULL){
		last->next = getQueue(n->left);
		last = last->next;
	}
	
	if(n->right != NULL){
		last->next = getQueue(n->right);
		last = last->next;
	}
	return last;
}

void insert(struct data* curr, int num){
	if(curr == NULL){
		root = newNode(num, NULL);
	}else{
		struct queue* q = getQueue(curr);
		struct queue* currQ= q;
		struct queue* lastQ = q;
		struct data* currNode;
		
		while(currQ != NULL){
			currNode = currQ->element;
			
			if(currNode->left == NULL){
				currNode->left = newNode(num, currNode);
				currNode = currNode->left;
			}else if(currNode->right == NULL){
				currNode->right = newNode(num, currNode);
				currNode = currNode->right;
			}else{
				lastQ = putQueue(currNode, lastQ);
				currQ = currQ->next;
				continue;
			}
			
			while(currNode->parent != NULL && currNode->num < currNode->parent->num){
				int temp = currNode->parent->num;
				currNode->parent->num = currNode->num;
				currNode->num = temp;
				currNode = currNode->parent;
			}
			break;
		}
	}
}

void deleteMin(struct data* curr){
	if(curr != NULL){
		struct queue* q = getQueue(curr);
		struct queue* currQ = q;
		struct queue* prevQ = q;
		struct queue* lastQ = q;
		struct data* currNode;
		
		while(currQ != NULL){
			currNode = currQ->element;
			lastQ = putQueue(currNode, lastQ);
			prevQ = currQ;
			currQ = currQ->next;
		}
		
		if(currNode->parent == NULL){
			free(currNode);
			root = NULL;
		}else{
			root->num = currNode->num;
			currNode = currNode->parent;
			
			if(currNode->right != NULL){
				free(currNode->right);
				currNode->right = NULL;
			}else{
				free(currNode->left);
				currNode->left = NULL;
			}
			
			currNode = root;
			while(true){
				if(currNode->left == NULL){
					break;
				}else if(currNode->right == NULL){
					if(currNode->left->num < currNode->num){
						int temp = currNode->left->num;
						currNode->left->num = currNode->num;
						currNode->num = temp;
						currNode = currNode->left;
					}else{
						break;
					}
				}else{
					if(currNode->num <= currNode->left->num && currNode->num <= currNode->right->num){
						break;
					}else if(currNode->left->num < currNode->num && currNode->left->num <= currNode->right->num){
						int temp = currNode->left->num;
						currNode->left->num = currNode->num;
						currNode->num = temp;
						currNode = currNode->left;
					}else{
						int temp = currNode->right->num;
						currNode->right->num = currNode->num;
						currNode->num = temp;
						currNode = currNode->right;
					}
				}
			}
		}
	}
}

void inorder(struct data* curr){
	if(curr != NULL){
		inorder(curr->left);
		printf("%d ", curr->num);
		inorder(curr->right);
	}
}

int main(){
	insert(root, 50);
    insert(root, 25);
    insert(root, 10);
    insert(root, 20);
    insert(root, 5);
    insert(root, 15);
    
    deleteMin(root);
    deleteMin(root);
    
    inorder(root);
}
