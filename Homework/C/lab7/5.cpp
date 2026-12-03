#include<stdio.h>
int main(){
	int a[]={12,5,7,8,4};
	int n=sizeof(a)/sizeof(a[0]);
	int i,temp;
	for(i=0;i<n/2;i++){
		temp=a[i];
		a[i]=a[n-1-i];
		a[n-1-i]=temp;
	}	
	for(i=0;i<n;i++){
		printf("%3d",a[i]);
	}
	return 0;
}
