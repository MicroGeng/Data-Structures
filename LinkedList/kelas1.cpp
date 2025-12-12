#include<stdio.h>
#include<string.h>
#include<ctype.h>

int main(){
	
//	int x;
//	int *ptr;
//	ptr = &x;
//	
//	scanf("%d", &x);
//	
//	printf("Num: %d\n", x);
//	printf("ptr: %d\n", &x);
//	
//	int y = *ptr + x;
//	
//	int *ptrr = &y;
//	
//	printf("%d\n", &y);
//	printf("%d", *ptrr);

//	int x = 2347, y= 2346, z = 2345;
//	int *ptr1, *ptr2;
//	
//	ptr2 = &y;
//	ptr1 = &x;
//	*ptr2 = 50;
//	
//	printf("%d\n", ptr1);
//	printf("%d", *ptr2);

//	int x[6];
//	int score[5] = {1,2,3,4,5};
//	score[3] = 200;
//	
//	char name[5][10];
//	
//	for(int i = 1; i <= 5; i++){
//		scanf("%d %s", &x[i], name[i]);
//		printf("Score %d: %s dan umurnya %d\n", i, name[i], x[i]);
//	}

	char S[100];
	scanf("%s", S);
	
	int len = strlen(S);
	char Y[100];
	int j = 0;
	for(int i = 0; i < len; i++){
//		if((S[i] >= 'a' && S[i] <= 'z') || (S[i] >= 'A' && S[i] <= 'Z')){
//			Y[j] = S[i];
//			j++;
//		}
//		Y[j]= '\0';
		if(isalpha(S[i])){
			printf("%c", S[i]);
		}
	}
	
//	printf("%s", Y);
	
	
	return 0;
}
