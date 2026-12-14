// 238. Product of Array Except Self
#include <vector>
class Solution {public:std::vector<int> productExceptSelf(std::vector<int>&nums){std::vector<int>result(nums.size(),1);int left=1;for(int i=0;i<(int)nums.size();i++){result[i]=left;left*=nums[i];}int right=1;for(int i=(int)nums.size()-1;i>=0;i--){result[i]*=right;right*=nums[i];}return result;}};
