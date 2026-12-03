#include<stdio.h>
#define N 15
int display(int r[],int n){
int i;
	for(i=0;i<n;i++){
		printf("%4d",r[i]);
	}
	printf("\n");
}


//easysort
void inserSort(int a[],int n){
	int i,j;
	for(i=1;i<n;i++){
		if(a[i]<a[i-1]){
			int temp=a[i];
			for(j=i-1;j>=0 && a[j]>temp;j--){
				a[j+1]=a[j];
			}
			a[j+1]=temp;
		}
	}
}

//1/2 sort
void BInsertSort1(int r[],int n){
	int i,low,high,mid,j;
	int t;
	for(i=1;i<n;++i){
		t=r[i];
		low=0;
		high=i-1;
		while(low<=high){
			mid=(low+high)/2;
			if(t<r[mid])high=mid-1;
			else low=mid+1;
		}
		for(j=i-1;j>=low;--j){
			r[j+1]=r[j];
		}
		r[low]=t;
	}
}



//shersort
void shellInsert(int r[],int n){
	int d,i,j;
	int t;
	d=n/2;
	while(d>0){
		for(i=d;i<n;i++){
			t=r[i];
			j=i-d;
			while(j>=0 && t<r[j]){
				r[j+d]=r[j];
				j=j-d;
			}
			r[j+d]=t;
		}
		d=d/2;
	}
}

int main(){
	int i;
	int r[N]={2,4,1,5,7,3,45,23,12,56,44,33,2,70,13};
	int r1[N]={2,4,1,5,7,3,45,23,12,56,44,33,2,70,13};
	int r2[N]={2,4,1,5,7,3,45,23,12,56,44,33,2,70,13};
	
	printf("\n**************************************************************\n\n");
	printf("\t\t\t交换排序\n");
	printf("\n**************************************************************\n\n");
	inserSort(r,N);
	printf("简单直接插入排序结果：\n");
	display(r,N);
	
	BInsertSort1(r1,N);
	printf("\n折半排序结果:\n");
	display(r1,N);
	
	shellInsert(r2,N);
	printf("\n希尔排序结果：\n");
	display(r2,N);  
	return 0;
}

