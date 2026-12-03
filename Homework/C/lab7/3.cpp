#include<stdio.h>
int main()
{
	char str[18],c;
	char s[]={"I am a good boy"};
	int num=0,i=0;
	printf("\nPlease input a number:");
	scanf("%c",&c);
	while(s[i]!='\n'){
		if(s[i]==c){
			num++;
		}
		i++;
	}
	printf("Have %d character %c in str",num,c);
	return 0;
}
