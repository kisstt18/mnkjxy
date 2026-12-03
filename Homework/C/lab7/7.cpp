#include<stdio.h>
int main(){
	int arr[6]={12,17,25,34,56};
	int i,j,n=5,num;
	printf("请输入要插入的数字：");
	scanf("%3d",&num);
	j=0;
	while(j<n && arr[j]<num)
	{
		j++;
	}
	for(i=n;i>j;i--){
		arr[i]=arr[i-1];
	}
	arr[j]=num;
	n++;
	printf("插入之后的数据：");
	for(i=0;i<n;i++){
		printf("%3d",arr[i]);
	}
	return 0;
}
