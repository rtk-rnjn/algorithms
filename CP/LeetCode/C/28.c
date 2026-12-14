// 28. Find the Index of the First Occurrence in a String
#include <stddef.h>
#include <string.h>
int strStr(char*haystack,char*needle){
    if(!*needle)
    {
        return 0;
    }
    char*match=strstr(haystack,needle);
    return match==NULL?-1:(int)(match-haystack);
}
