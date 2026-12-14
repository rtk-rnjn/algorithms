// 58. Length of Last Word
#include <string>
class Solution {
public:
    int lengthOfLastWord(std::string s){
        int end=(int)s.size()-1,length=0;
        while(end>=0&&s[end]==' ')end--;
        while(end>=0&&s[end]!=' '){length++;end--;}
        return length;
    }
};
