// 238. Product of Array Except Self
#include <stdlib.h>
int* productExceptSelf(int*nums,int numsSize,int*returnSize){
    int*result=(int*)malloc((size_t)numsSize*sizeof(int));int left=1;for(int i=0;i<numsSize;i++){result[i]=left;left*=nums[i];}int right=1;for(int i=numsSize-1;i>=0;i--){result[i]*=right;right*=nums[i];}*returnSize=numsSize;return result;
}
