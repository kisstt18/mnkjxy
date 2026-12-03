#include<stdio.h>
int main(){
	int a[10]={1,2,3,4,5,6,7,8,9,10};
	int i=0,max=a[0],j,contex;
	for(i=0;i<10;i++){
		printf("%3d",a[i]);
		if(a[i]>max){
			max=a[i];
			contex=i;
		}
	}
	printf("\n");
	for(j=contex;j<9;j++){
		a[j]=a[j+1];
	}
	a[9]='\0';
	for(i=0;i<9;i++){
		printf("%3d",a[i]);
	}
	return 0;
}
