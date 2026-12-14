// 15. 3Sum
#include <stdlib.h>
static int compare(const void*a,const void*b){int x=*(const int*)a,y=*(const int*)b;return(x>y)-(x<y);}
int** threeSum(int*nums,int numsSize,int*returnSize,int**returnColumnSizes){
    qsort(nums,(size_t)numsSize,sizeof(int),compare);
    int capacity=numsSize*numsSize;int**result=(int**)calloc((size_t)capacity,sizeof(int*));*returnColumnSizes=(int*)calloc((size_t)capacity,sizeof(int));*returnSize=0;
    for(int i=0;i<numsSize-2;i++){if(i>0&&nums[i]==nums[i-1])continue;int left=i+1,right=numsSize-1;while(left<right){int total=nums[i]+nums[left]+nums[right];if(total<0)left++;else if(total>0)right--;else{result[*returnSize]=(int*)malloc(3*sizeof(int));result[*returnSize][0]=nums[i];result[*returnSize][1]=nums[left];result[*returnSize][2]=nums[right];(*returnColumnSizes)[*returnSize]=3;(*returnSize)++;while(left<right&&nums[left]==nums[left+1])left++;left++;}}}return result;
}
