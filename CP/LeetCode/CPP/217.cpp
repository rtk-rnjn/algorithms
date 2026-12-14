// 217. Contains Duplicate
#include <unordered_set>
#include <vector>
class Solution {public:bool containsDuplicate(std::vector<int>&nums){std::unordered_set<int>values;for(int num:nums){if(!values.insert(num).second)return true;}return false;}};
