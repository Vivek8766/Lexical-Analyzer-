#include<stdio.h>
#include<ctype.h>
#include<string.h>

char *keywords[] =
{
    "auto", "break", "case", "char", "const",
    "continue", "default", "do", "double", "else",
    "enum", "extern", "float", "for", "goto",
    "if", "int", "long", "register", "return",
    "short", "signed", "sizeof", "static", "struct",
    "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while"
};

//passing every word from input.c and compare with all 32 keywords
int is_keyword(char word[]){

    for(int i=0;i<32;i++){

        if(strcmp(word,keywords[i])==0){
            return 1;
        }
    }
    return 0;
}

char *operators[] =
{
    "++", "--", "==", "!=", "<=", ">=",
    "&&", "||", "+=", "-=", "*=", "/=",
    "%=", "<<", ">>", "&=", "|=", "^=",
    "->"
};

//passing the two_operators from input.c and compare with the all 19 operators
int is_two_operator(char op[]){

    for(int i=0;i<19;i++){

        if(strcmp(op,operators[i])==0){

            return 1;
        }
    }
    return 0;
}

char *three_operators[] =
    {
        "<<=", ">>="
    };

//passing the three_operators;    
int is_three_operator(char op[])
{

    int i;

    for (i = 0; i < 2; i++)
    {
        if (strcmp(op, three_operators[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

//checking the special_symbols
int is_special_symbol(char ch)
{
    if (ch == '(' || ch == ')' ||
        ch == '{' || ch == '}' ||
        ch == '[' || ch == ']' ||
        ch == ';' || ch == ',' ||
        ch == '.' || ch == ':')
    {
        return 1;
    }

    return 0;
}

void analyze_file(FILE *fp){

    int ch;
    int next;
    int third;

    char word[100];
    char op[4];


    while((ch = fgetc(fp))!=EOF){

        //1.ignore spaces
        if(isspace(ch))
        {
            continue;
        }

        //2.Preprocessor directive

        if(ch == '#'){

            printf("PREPROCESSOR DIRECTIVE : #");

            while((ch = fgetc(fp))!=EOF && ch !='\n'){

                printf("%c",ch);
            }
            printf("\n");
        }
        //Identifier or keyword
        else if(isalpha(ch) || ch == '_'){

            //read first charecter and do i++
            int i=0;
            word[i++] = ch;

            //run from second charecter of word
            //valid identifier
            //_vivek
            //student12 
            while((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch =='_')){

                // word[100] and 100 = \0
                if(i < 99){


                    word[i++] = ch;
                }
            }
                //End of a string            
                word[i]='\0';

                //push back the delimeter
                if(ch != EOF){
                     ungetc(ch,fp);
                }

                //check keyword or identifier
                if (is_keyword(word))
                {
                    printf("KEYWORD          : %s\n", word);
                }
                else
                {
                    printf("IDENTIFIER       : %s\n", word);
                }
            
        }
        //Integer or floating-point constant
        // first charecter has to be digit
        else if(isdigit(ch)){

            int i=0;
            word[i++]= ch;

            int is_float = 0;

            while((ch = fgetc(fp)) != EOF){

                if(isdigit(ch)){

                    if(i < 99){

                        word[i++] = ch;
                    }
                }
                else if(ch == '.' && !is_float){

                    is_float = 1;
                    
                    if( i< 99){
                        word[i++] = ch;
                    }
                }
                else{
                    break;
                }
            }
            word[i] = '\0';

            if(ch != EOF){

                ungetc(ch, fp);
            }

            if (is_float)
            {
                printf("FLOAT CONSTANT   : %s\n", word);
            }
            else
            {
                printf("INTEGER CONSTANT : %s\n", word);
            }
        }
        //storing string literal
        else if(ch=='"'){

            int i=0;
    
            while((ch = fgetc(fp))!=EOF && ch !='"'){

                //storing the escape charecter \,\t ,\n
                if(ch =='\\'){//if ch = \

                    //98? => because we have stored the first char previously
                    if(i < 98){

                        word[i++] = ch;
                    }
                    
                    //read the charecter after \ ,for\n ,n will became ch  
                    ch = fgetc(fp);

                    if(ch == EOF){

                        break;
                    }
                }
                if(i<99){

                    word[i++]=ch;
                }
            }
            word[i]= '\0';

            if(ch=='"'){

                printf("STRING LITERAL  : \"%s\"\n",word);
            }else{

                printf("INVALID STRING LITERAL\n");
            }
        }
        //storing charecter literal
        else if(ch == '\''){

            int i=0;
            ch = fgetc(fp);

            if(ch !=EOF && ch!='\n'){

                word[i++]= ch;
                //for escape charecter
                if(ch=='\\'){

                    ch = fgetc(fp);

                    if(ch != EOF && ch !='\n'){
                        word[i++] = ch;
                    }
                }
            
            }
            //this will add \0 at the end to charecter ex=> A\0
            word[i]='\0';

            next = fgetc(fp);

            if(next == '\''){
                printf("CHARACTER LITERAL: '%s'\n",word);
            }else{
                printf("INVALID CHARACTER LITERAL\n");

                if(next !=EOF){

                    ungetc(next,fp);
                }
            }

        }
        //store operators
        else if (strchr("+-*/=<>!&|%^~", ch) != NULL)
        {
        op[0] = ch;
        op[1] = '\0';

        next = fgetc(fp);

        if (next != EOF)
        {
            op[1] = next;
            op[2] = '\0';

            if (is_two_operator(op))
            {
                third = fgetc(fp);

                if (third != EOF)
                {
                    op[2] = third;
                    op[3] = '\0';

                    if (is_three_operator(op))
                    {
                        printf("OPERATOR         : %s\n", op);
                    }
                    else
                    {
                        printf("OPERATOR         : %c%c\n", op[0], op[1]);
                        ungetc(third, fp);
                    }
                }
                else
                {
                    printf("OPERATOR         : %c%c\n", op[0], op[1]);
                }
            }
            else
            {
                printf("OPERATOR         : %c\n", ch);
                ungetc(next, fp);
            }
        }
        else
        {
            printf("OPERATOR         : %c\n", ch);
        }
        }
        // Special symbols
        else if(is_special_symbol(ch))
        {
            printf("SPECIAL SYMBOL   : %c\n", ch);
        }

        // Invalid symbols
        else
        {
            printf("INVALID SYMBOL   : %c\n", ch);
        }
    }
}
