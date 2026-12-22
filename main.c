#include<stdio.h>
#include "lexical.h"

int main(){

    FILE *fp;

    fp = fopen("input.c","r");

    if(fp ==NULL){

        printf("ERROR : UNABLE TO OPEN FILE\n");
        return 1;
    }

    analyze_file(fp);

    fclose(fp);

    return 0;
}