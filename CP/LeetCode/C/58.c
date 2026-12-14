// 58. Length of Last Word
#include <string.h>
int lengthOfLastWord(char*s){
    int end=(int)strlen(s)-1,length=0;while(end>=0&&s[end]==' ')end--;while(end>=0&&s[end]!=' '){length++;end--;}return length;
}
