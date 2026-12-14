// 198. House Robber
#include <algorithm>
#include <vector>
class Solution {public:int rob(std::vector<int>&nums){int previous=0,current=0;for(int num:nums){int next=std::max(current,previous+num);previous=current;current=next;}return current;}};
