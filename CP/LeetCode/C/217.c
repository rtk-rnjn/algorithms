// 217. Contains Duplicate
#include <stdbool.h>
#include <stdlib.h>
static int compareDuplicate(const void*a,const void*b){int x=*(const int*)a,y=*(const int*)b;return(x>y)-(x<y);}
bool containsDuplicate(int*nums,int numsSize){qsort(nums,(size_t)numsSize,sizeof(int),compareDuplicate);for(int i=1;i<numsSize;i++)if(nums[i]==nums[i-1])return true;return false;}
