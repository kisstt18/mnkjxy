#include<stdio.h>
int main(){
	int arr[10];
	int i,j,t;
	printf("请输入10个数：");
	for(i=0;i<10;i++){
		scanf("%3d",&arr[i]);
	}
	printf("\n");
	for(j=0;j<9;j++){
		for(i=0;i<9-j;i++){
			if(arr[i]>arr[i+1]){
				{t=arr[i];
				arr[i]=arr[i+1];
				arr[i+1]=t;
				}
			}
		}
	}
	printf("排序后的结果为：");
	for(i=0;i<10;i++){
		printf("%3d",arr[i]);
	}
	return 0;
}
