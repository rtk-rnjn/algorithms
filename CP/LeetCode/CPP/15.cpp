// 15. 3Sum
#include <algorithm>
#include <vector>
class Solution {
public:
    std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {
        std::sort(nums.begin(), nums.end());
        std::vector<std::vector<int>> result;
        for (int i=0;i<(int)nums.size()-2;i++) {
            if (i>0&&nums[i]==nums[i-1]) continue;
            int left=i+1,right=(int)nums.size()-1;
            while(left<right){
                int total=nums[i]+nums[left]+nums[right];
                if(total<0)left++;
                else if(total>0)right--;
                else{
                    result.push_back({nums[i],nums[left],nums[right]});
                    while(left<right&&nums[left]==nums[left+1])left++;
                    left++;
                }
            }
        }
        return result;
    }
};
