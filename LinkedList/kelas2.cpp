#include<stdio.h>
#include<string.h>

struct Student{
	char id[11];
	int age[100];
	float gpa[100];
	char name[101];
};

int main(){
	struct Student murid;
	
	int T;
	scanf("%d", &T);
	
	for(int i = 0; i < T; i++){
		scanf("%d", &murid.age[i]);
		scanf("%s", murid.id);
		scanf("%f", &murid.gpa[i]);
		
		
		printf("%d %s %.2f\n", murid.age[i], murid.id, murid.gpa[i]);
	}
	
	
	
//	char S[100];
//	scanf("%[^\n]", S);
//	
//	int len = strlen(S);
//	int j = 0;
//	char Y[100];
//	for(int i = 0; i < len; i++){
//		if(S[i] != 'a' && S[i] != 'i' && S[i] != 'u' && S[i] != 'e' && S[i] != 'o'){
//			Y[j] = S[i];
//			j++;
//		}
//		Y[j] = '\0';
//	}
//	printf("%s\n", Y);
	return 0;
}
