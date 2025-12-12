#include<stdio.h>
#include<string.h>

//a = 0, b = 1, c = 2, ..
//Vallue key 1
//Anton = 0, Coki = 2, David = 3
//key 2 = huruf awal dan akhir / 2
//Anton = 0 + 13 / 2 = 6

//MID-SQUARE
//DIkaudarat lalu ambil nilai tengah
//COBB = (67+79+66+66) = 278^2 = 77,284 -> nilai tengahnya 2

//Division
//HIKE = (72 + 73 + 75 + 69) % 97 = 95
//Input Key		Hash key
//1234 % 13 = 12		
//5021 % 13 = 3 
//7423 % 13 = 0
//2000 % 13 = 11
//9043 % 13 = 8
//6296 % 13 = 4
//0013 % 13 = 0

//Folding
//Kalau keynya < 100 langsung taro, hanya untuk > 100 dikurang 100
//5678 = 56 + 78 = 134 -> 134-100 = 34

//Digit Extraction
//Key before  | Digit Extarct    | Hash Key
//14568 			1, 3, 5			158

//Rotating Hash

//Collision

#define size 26

struct DATA{
	char kata[100];
	int key = -1;
};

struct DATA data[size];

int hashFunction(char x, char y){
	return x-97;
	
}

int hashFunction2(char first, char last){
	return ((first-97)+(last-97)) / 2;
}

void insert(char kata[]){

	int index = hashFunction2(kata[0], kata[strlen(kata)-1]);
	
	printf("%s - %d\n", kata, index);
	
	for(int i = index; i < size; i++){
		if(data[i].key == -1){
			strcpy(data[i].kata, kata);
			data[i].key = i;
			printf("%s insert to index %d\n", kata, i);
			break;
		}
	}
	printf("\n");
}


void Print(){
	for(int i = 0; i < size; i++){
		printf("%d | %s\n", i, data[i].kata);
	}
}

int main(){
//	for(int i = 0; i <= 200; i++){
//		printf("%d - %c\n", i, i);
//	}

	insert("define");
	insert("float");
	insert("exp");
	insert("char");
	insert("atan");
	insert("ceil");
	insert("floor");
	insert("acos");
	
	printf("Hash Table:\n");
	Print();

	
	return 0;
}


