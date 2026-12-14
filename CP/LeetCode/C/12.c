// 12. Integer to Roman
#include <assert.h>
#include <stdlib.h>
char* intToRoman(int num){
    const int values[]={1000,900,500,400,100,90,50,40,10,9,5,4,1};
    const char* symbols[]={ "M","CM","D","CD","C","XC","L","XL","X","IX","V","IV","I"};
    char* result=(char*)calloc(32,sizeof(char));assert(result!=NULL);int position=0;
    for(int i=0;i<13;i++)while(num>=values[i]){for(const char*p=symbols[i];*p;p++)result[position++]=*p;num-=values[i];}
    result[position]='\0';return result;
}
