// 16. 3Sum Closest
#include <algorithm>
#include <cstdlib>
#include <vector>
class Solution {
public:
    int threeSumClosest(std::vector<int>& nums,int target) {
        std::sort(nums.begin(),nums.end());
        int closest=nums[0]+nums[1]+nums[2];
        for(int i=0;i<(int)nums.size()-2;i++){
            int left=i+1,right=(int)nums.size()-1;
            while(left<right){
                int total=nums[i]+nums[left]+nums[right];
                if(std::abs(target-total)<std::abs(target-closest))closest=total;
                if(total<target)left++;else right--;
            }
        }
        return closest;
    }
};
