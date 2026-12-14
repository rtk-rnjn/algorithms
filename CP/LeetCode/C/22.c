// 22. Generate Parentheses
#include <stdlib.h>
#include <string.h>
static void build(char**result,int*size,char*current,int left,int right,int n){
    if((int)strlen(current)==2*n){result[*size]=malloc((size_t)(2*n+1));strcpy(result[*size],current);(*size)++;return;}
    if(left<n){current[strlen(current)]='(';current[strlen(current)+1]='\0';build(result,size,current,left+1,right,n);current[strlen(current)-1]='\0';}
    if(right<left){current[strlen(current)]=')';current[strlen(current)+1]='\0';build(result,size,current,left,right+1,n);current[strlen(current)-1]='\0';}
}
char** generateParenthesis(int n,int*returnSize){
    char**result=calloc((size_t)1000,sizeof(char*));char*current=calloc((size_t)(2*n+1),1);*returnSize=0;build(result,returnSize,current,0,0,n);free(current);return result;
}
