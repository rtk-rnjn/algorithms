// 242. Valid Anagram
#include <array>
#include <string>
class Solution {public:bool isAnagram(std::string s,std::string t){if(s.size()!=t.size())return false;std::array<int,26>counts{};for(int i=0;i<(int)s.size();i++){counts[s[i]-'a']++;counts[t[i]-'a']--;}for(int count:counts){if(count)return false;}return true;}};
