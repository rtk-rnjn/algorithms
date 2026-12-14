// 16. 3Sum Closest
#include <stdlib.h>
static int compareClosest(const void*a,const void*b){int x=*(const int*)a,y=*(const int*)b;return(x>y)-(x<y);}
int threeSumClosest(int*nums,int numsSize,int target){
    qsort(nums,(size_t)numsSize,sizeof(int),compareClosest);int closest=nums[0]+nums[1]+nums[2];
    for(int i=0;i<numsSize-2;i++){int left=i+1,right=numsSize-1;while(left<right){int total=nums[i]+nums[left]+nums[right];int difference=target>total?target-total:total-target;int closestDifference=target>closest?target-closest:closest-target;if(difference<closestDifference)closest=total;if(total<target)left++;else right--;}}
    return closest;
}
