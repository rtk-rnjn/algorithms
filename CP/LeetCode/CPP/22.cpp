// 22. Generate Parentheses
#include <string>
#include <vector>
class Solution {
public:
    std::vector<std::string> generateParenthesis(int n){
        std::vector<std::string> result;build(result,"",0,0,n);return result;
    }
private:
    void build(std::vector<std::string>&result,std::string current,int left,int right,int n){
        if((int)current.size()==2*n){result.push_back(current);return;}
        if(left<n)build(result,current+"(",left+1,right,n);
        if(right<left)build(result,current+")",left,right+1,n);
    }
};
