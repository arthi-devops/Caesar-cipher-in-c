#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 4096

void encrypt(char text[], int key, char result[]){
    
    for(int i=0; text[i] != '\0'; i++){
        
        char c = text[i];

        if(isupper(c))
            result[i] = ((c - 'A' + key) % 26) + 'A';

        else if(islower(c))
            result[i] = ((c - 'a' + key) % 26) + 'a';

        else
            result[i] = c;
    }

    result[strlen(text)] = '\0';
}

int main(){

char text[MAX];
char keyStr[10];
int key;

fgets(text, sizeof(text), stdin);
fgets(keyStr, sizeof(keyStr), stdin);

sscanf(keyStr,"%d",&key);

char result[MAX];

encrypt(text,key,result);

printf("\n============================\n");
printf("Encrypted Text:\n");
printf("============================\n\n");

printf("%s\n",result);

return 0;
}