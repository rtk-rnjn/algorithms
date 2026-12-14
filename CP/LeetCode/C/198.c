// 198. House Robber
int rob(int*nums,int numsSize){int previous=0,current=0;for(int i=0;i<numsSize;i++){int next=previous+nums[i]>current?previous+nums[i]:current;previous=current;current=next;}return current;}
