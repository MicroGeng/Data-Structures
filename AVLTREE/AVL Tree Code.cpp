#include <stdio.h>
#include <stdlib.h>

//the minimal height of a BST with N Nodes is 0(log n)

//balance factor is -1, 0, +1 -> if more than it = not balanced (-2, 0, +2)

//AVL concept
//1. 

/*AVL operations and rebalancing
violation adalah factor yang tidak balanced misalnya 2 -> ini lebih dari -1,0,+1
insertion:
1.insert setiap binary tree biasa, yang kecil di kiri, besar di kanan
2. kalo ada rules yang violated, restore AVL property

Rebalancing:
|-> jika ketemu violation kayak 2 atau -2, kita harus rebalancing dengan cara rotation
seperti cara dibawah, misalkan ada beberapa tree yang ketemu 2 atau -2 berarti kita harus
kotakin dari angka 2 atau -2, bikin 3 node saja yang dikotakin, penjelasannya ada di noted catatan
Single - Rotation, karna lurus ke kiri
LL(left-left)
        A                                   B
       /                                   / \
      B       kita rotasi kekanan         C   A
     /              -->
    C

RR(right-right)
    A                               B
     \                             / \
      B         RR                A   C
       \        -->
        C

Double - Rotation
LR(left-right)
    A          A            C
   /          /            / \
  B     ->   C     ->     B   A
   \        /
    C      B

RL(right-left)
    A
     \
      B   ->  
     /
    C

DELETION
1. delete node sama seperti delete bst
2. if ada collision / violation, sama kayak insert
*/


// Definisi Node
struct data {
    int num;
    data *left;
    data *right;
    int height;
};

// Fungsi untuk membuat node baru
data* newNode(int num) {
    data* curr = (struct data*)malloc(sizeof(struct data));
    curr->num = num;
    curr->left = NULL;
    curr->right = NULL;
    curr->height = 1; // Tinggi awal node baru adalah 1
    return curr;
}

// Fungsi untuk mendapatkan ketinggian (height) dari sebuah node
int height(data *N) {
    if (N == NULL){
        return 0;
    }else{
	    return N->height;
	}
}

// Fungsi untuk menghitung keseimbangan (balance factor) dari sebuah node
int getBalance(data *N) {
    if (N == NULL){
        return 0;
    }else{
    	return height(N->left) - height(N->right);
	}
}

// Fungsi untuk melakukan rotasi ke kanan (right rotate) pada subtree yang di-root di 'y'
data *rightRotate(data *y) {
    data *x = y->left;
    data *T2 = x->right;

    // Lakukan rotasi
    x->right = y;
    y->left = T2;

    // Update tinggi node y
    if(height(y->left) > height(y->right)){
    	y->height = height(y->left);
	}else{
		y->height = height(y->right) + 1;
	}
	
	// Update tinggi node x
	if(height(x->left) > height(x->right)){
    	x->height = height(x->left);
	}else{
		x->height = height(x->right) + 1;
	}
    
    // Return node baru yang telah di-rotate
    return x;
}

// Fungsi untuk melakukan rotasi ke kiri (left rotate) pada subtree yang di-root di 'x'
data *leftRotate(data *x) {
    data *y = x->right;
    data *T2 = y->left;

    // Lakukan rotasi
    y->left = x;
    x->right = T2;

	// Update tinggi node x
	if(height(x->left) > height(x->right)){
    	x->height = height(x->left);
	}else{
		x->height = height(x->right) + 1;
	}
	
	// Update tinggi node y
    if(height(y->left) > height(y->right)){
    	y->height = height(y->left);
	}else{
		y->height = height(y->right) + 1;
	}
	
    // Return node baru yang telah di-rotate
    return y;
}

// Fungsi utama untuk menambahkan node baru ke dalam AVL Tree
data* insert(data* node, int num) {
    // Langkah 1: Tambahkan node seperti pada BST
    if (node == NULL)
        return(newNode(num));

    if (num < node->num)
        node->left = insert(node->left, num);
    else if (num > node->num)
        node->right = insert(node->right, num);
    else // num sudah ada dalam tree
        return node;

    // Langkah 2: Update tinggi node
    node->height = (height(node->left) > height(node->right) ? height(node->left) : height(node->right)) + 1;

    // Langkah 3: Dapatkan keseimbangan dari node ini untuk memeriksa apakah perlu melakukan rotasi
    int balance = getBalance(node);

    // Jika node tidak seimbang, ada empat kasus rotasi

    // Kasus Kiri-Kiri (LL)
    if (balance > 1 && num < node->left->num)
        return rightRotate(node);

    // Kasus Kiri-Kanan (LR)
    if (balance > 1 && num > node->left->num) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Kasus Kanan-Kanan (RR)
    if (balance < -1 && num > node->right->num)
        return leftRotate(node);

    // Kasus Kanan-Kiri (RL)
    if (balance < -1 && num < node->right->num) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // Jika node seimbang, kembalikan node tanpa perlu rotasi
    return node;
}

// Fungsi untuk menemukan node dengan nilai terkecil (node paling kiri)
data * minValueNode(data* node) {
    data* current = node;

    // Cari node paling kiri
    while (current->left != NULL)
        current = current->left;

    return current;
}

// Fungsi utama untuk menghapus node dari AVL Tree
data* deleteNode(data* root, int num) {
    // Langkah 1: Lakukan operasi seperti pada BST
    if (root == NULL){
        return root;
	}

    if (num < root->num){
        root->left = deleteNode(root->left, num);
    }else if (num > root->num){
        root->right = deleteNode(root->right, num);
    }else {
        // Node dengan satu anak atau tanpa anak
        if ((root->left == NULL) || (root->right == NULL)) {
            data *temp = root->left ? root->left : root->right;

            // Tanpa anak
            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else { // Satu anak
                *root = *temp;
			}
            free(temp);
        } else {
            // Node dengan dua anak: Dapatkan node terkecil di subtree kanan
            data* temp = minValueNode(root->right);

            // Salin nilai dari node terkecil ke node saat ini
            root->num = temp->num;

            // Hapus node terkecil
            root->right = deleteNode(root->right, temp->num);
        }
    }

    // Jika pohon memiliki hanya satu node
    if (root == NULL){
        return root;
    }

    // Langkah 2: Update tinggi node
	if(height(root->left) > height(root->right)){
		root->height = height(root->left);
	}else{
		root->height =  height(root->right) + 1;
 	}	

    // Langkah 3: Dapatkan keseimbangan dari node ini untuk memeriksa apakah perlu melakukan rotasi
    int balance = getBalance(root);

    // Jika node tidak seimbang, ada empat kasus rotasi

    // Kasus Kiri-Kiri (LL)
    if (balance > 1 && getBalance(root->left) >= 0){
        return rightRotate(root);
    }

    // Kasus Kiri-Kanan (LR)
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Kasus Kanan-Kanan (RR)
    if (balance < -1 && getBalance(root->right) <= 0){
        return leftRotate(root);
    }

    // Kasus Kanan-Kiri (RL)
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Fungsi untuk mencetak inorder traversal dari AVL Tree
void inorder(data *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->num);
        inorder(root->right);
    }
}

int main() {
    data *root = NULL;

    root = insert(root, 15);
    root = insert(root, 23);
    root = insert(root, 36);
    root = insert(root, 47);
    root = insert(root, 59);
    root = insert(root, 27);

    printf("Inorder traversal dari AVL Tree setelah insert: ");
    inorder(root);
    printf("\n");


    root = deleteNode(root, 23);

    printf("Inorder traversal dari AVL Tree setelah delete: ");
    inorder(root);
    printf("\n");

    return 0;
}
