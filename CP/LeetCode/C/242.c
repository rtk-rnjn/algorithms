// 242. Valid Anagram
#include <stdbool.h>
#include <string.h>
bool isAnagram(char*s,char*t){
    if(strlen(s)!=strlen(t))
    {
        return false;
    }
    int counts[26]={0};
    for(int i=0;s[i];i++)
    {
        counts[s[i]-'a']++;
        counts[t[i]-'a']--;
    }
    for(int i=0;i<26;i++)
    {
        if(counts[i])
        {
            return false;
        }
    }
    return true;
}
