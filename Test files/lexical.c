/*  Title: Lexical Analyzer - Project 2
    Name: Yadhu Krishnan
    Date: 29/11/25
    Description: basic lexical analyzer for C-like source code. 
    identifies keywords, identifiers, numeric constants, string/character literals, operators, symbols, and preprocessor directives.
*/

#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include <ctype.h>

#define RESET   "\033[0m"
#define RED     "\033[1;91m"
#define YELLOW  "\033[1;93m"

void scan_token(const char *);
int ispreprocess(const char *);
int iskeyword(const char *);
int numeric(const char *);
int isoperator(const char *);
static int twoop(char ,char );

int lc=0;
int linecount=0;
int flag_curlbrac=0;

int main(int argc,char *argv[])
{
    FILE *fp;//char ch;char buff[1024];
    fp=fopen(argv[1],"r");
    if(fp==NULL)
    {
        printf(RED"FILE OPENING ERROR\n"RESET);return 0;
    }
    static char line[1024];
    
    
    while (fgets(line, sizeof(line), fp) != NULL)  //each line is copied to buffer (fgets will get till \n)
    { 
        linecount++;
        if(line[0]=='#'){
        line[strlen(line)-1]='\0';
        if (ispreprocess(line)){
            printf("%-25s =  %s\n","HEADER FILE",line);
        } 
        else {
            printf(RED"%-25s =  %-25s LINE %d\n"RESET,"INVALID HEADER FILE",line,linecount);
        }
       }
      else
      {
            scan_token(line);
      }
    }
    fclose(fp);
    if(flag_curlbrac != 0) 
    {
        if(flag_curlbrac > 0)
        printf(RED"ERROR: MISSING CLOSING BRACES\n"RESET);
        else
        printf(RED"ERROR: EXTRA CLOSING BRACES \n"RESET);
    }
    return 0;
}

void scan_token(const char *tok) 
{
    int i=0,n=strlen(tok);char c;int flag_brac=0;//int flag_curlbrac=0;
    while(i<n)
    {
    c=tok[i];
        if(c==' ' || c=='\n' || c=='\t'){
            i++;continue;
        }

        if(c=='/' && tok[i+1]=='/')
        {
           while(i<n) i++;
           continue;
        }

        if(c=='0' && i+1<n && (  (tok[i+1]=='x' || tok[i+1]=='X')  ||  (tok[i+1]=='b' || tok[i+1]=='B') )) //binary and hex checking
        {
            int start=i++;
            while(i<n && isalnum(tok[i])) i++;
            int len=i-start;
            char buff[256];
            strncpy(buff,tok+start,len); buff[len]='\0';
            int flag1=0,flag2=0;int j;
            if(buff[1]=='x' || buff[1]=='X')
            {
                for(j=2;j<len;j++)
                {
                    if(isdigit(buff[j]) || (buff[j]>=65 && buff[j]<=70) || (buff[j]>=97 && buff[j]<=102))
                    {
                        flag1++;
                    }
                }
            }
            if((buff[1]=='b' || buff[1]=='B')){
                for(j=2;j<len;j++)
                {
                    if( (buff[j])=='0' || (buff[j])=='1' )
                    {
                        flag2++;
                    }
                }
            }
            if((buff[1]=='x' || buff[1]=='X') && flag1==len-2)
            {
            printf("%-25s =  %s\n","NUMERIC CONSTANT", buff);
            }
            else if((buff[1]=='b' || buff[1]=='B') && flag2==len-2)
            {
            printf("%-25s =  %s\n","NUMERIC CONSTANT", buff);
            }
            else{
                printf(RED"%-25s =  %-25s LINE %d\n"RESET,"INVALID NUMERIC CONSTANT", buff,linecount);
            }continue;
        }

        if(isdigit(c) || (c=='.' && isdigit(tok[i+1] && i+1<n)))
        {
            if(isalpha(tok[i+1])){goto loop1;}  //cheking invalid identifier
            int start=i;
            if(tok[i]=='.'){i++;}
            while(i<n && isalnum(tok[i])) i++;
            if(i<n && tok[i]=='.'){
                i++;
                while(i<n && isalnum(tok[i]))i++;
            }
            int len=i-start;
            char buff[256];
            strncpy(buff,tok+start,len);buff[len]='\0';  // if(len>=sizeof(buff {len=sizeof(buff)-1})

            //if((buff[len-1])==f || isdigit(buff[len-1])){printf(RED"%-25s = %-25s LINE %d\n"RESET,"INVALID NUMERIC CONSTANT", buff,linecount);continue;}

            //if( ( (buff[len-1]!='f' ) && (isalpha(buff[len-1])) ) || isalpha(buff[len-2]) || isalpha(buff[len-3]) )
            if( ( ((buff[len-1]!='f') && (buff[len-1]!='F' ) ) && (isalpha(buff[len-1])) ) || isalpha(buff[len-2]) || isalpha(buff[len-3]) )
            {printf(RED"%-25s = %-25s LINE %d\n"RESET,"INVALID NUMERIC CONSTANT", buff,linecount);continue;}
            int flag=0;
            if(buff[0]=='0')
            {
                for(int j=1;j<len;j++)
                {
                    if(buff[j]=='8' || buff[j]=='9')
                    {
                        flag=1;
                    }
                }
                if(flag==1)printf(RED"%-25s =  %-25s LINE %d\n"RESET,"INVALID NUMERIC CONSTANT", buff,linecount);
            }
            if(flag==0 && numeric(buff)) {printf("%-25s =  %s\n","NUMERIC CONSTANT", buff);}
            //else {printf("%s = \n", buff);}
            continue;
        }   

        loop1:
        if(isalnum(c) || c=='_')
        {
            int start=i++;
            while(i<n && (isalnum(tok[i]) || tok[i]=='_'))i++;
            int len=i-start;
            char buff[256];
            strncpy(buff,tok+start,len);buff[len]='\0';  // if(len>=sizeof(buff {len=sizeof(buff)-1})
            if(iskeyword(buff)) {printf("%-25s =  %s\n","KEYWORD", buff);}
            else {
                if(isdigit(buff[0]))
                    printf(RED"%-25s =  %-25s LINE %d\n"RESET,"INVALID IDENTIFIER",buff,linecount);
                else
                printf("%-25s =  %s\n","IDENTIFIER", buff);}
            continue;
        }

        if(c==')')
        {
            if(flag_brac==0)
            {
                printf(RED"%-25s =  %-25c LINE %d\n"RESET,"ERROR: MISSING BRACKET",c,linecount);
                i++;continue;
            }
            flag_brac--;
        }
        
        if(c=='(')
        {
            flag_brac++;
            int start=i;i++;
            while(i<n)
            {
                if (tok[i] == ')') { 
                    i++;
                    break;
                    }
             i++;    
            }
            int len=i-start;
            char buff[512];
            strncpy(buff,tok+start,len);buff[len]='\0';  // if(len>=sizeof(buff {len=sizeof(buff)-1})
            int count=0;
            for(int i=0;i<len;i++)
            {
                if(buff[i]==')'){count++;}
            }
            if(count%2==0){
                buff[len-1]='\0';
                printf(RED"%-25s =  %-25s LINE %d\n"RESET,"ERROR: MISSING BRACKET", buff,linecount);continue;
            }
            else{
                printf("%-25s =  %c\n","SYMBOL", buff[0]);
           }
            i=++start;
            continue;
        }

        if(c=='"')
        {
            int start=i;i++;
            while(i<n)
            {
                if (tok[i] == '"') { 
                    i++;
                    break;
                    }
             i++;    
            }
            int len=i-start;
            char buff[512];
            strncpy(buff,tok+start,len);buff[len]='\0';  // if(len>=sizeof(buff {len=sizeof(buff)-1})
            int count=0;
            for(int i=0;i<len;i++)
            {
                if(buff[i]=='"'){count++;}
            }
            if(count%2!=0){
                buff[len-1]='\0';
                printf(RED"%-25s =  %-25s LINE %d\n"RESET,"ERROR: MISSING QUOTE", buff,linecount);continue;
            }
            {printf("%-25s =  %s\n","STRING LITERAL", buff);}
            continue;
        }

        if(c==39)   //  ascii for single quote
        {
            int start=i;i++;int sglflag=0;
            while(i<n)
            {
                if (tok[i] == 39) { 
                    i++;
                    sglflag=1;
                    break;
                    }
             i++;    
            }

            int len=i-start;
            char buff[512];
            strncpy(buff,tok+start,len);buff[len]='\0';  // if(len>=sizeof(buff {len=sizeof(buff)-1})
            //if(!((buff[1]=='\') && (buff[2]=='0') && (buff[3]==39)))
            if(len>=4 && buff[1]!='\\'){buff[len-1]='\0';
            printf(RED"%-25s =  %-25s LINE %d\n"RESET,"ERROR SIZE: SINGLE QUOTE", buff,linecount);continue;}
            /*if(count%2!=0){
                buff[len-1]='\0';
                printf(RED"%-25s =  %-25s LINE %d\n"RESET,"ERROR: MISSING SINGLE QUOTE", buff,linecount);continue;
            }*/
            if(sglflag==0){
                buff[len-1]='\0';  //to remove '\n' in last
                printf(RED"%-25s =  %-25s LINE %d\n"RESET,"ERROR: MISSING SINGLE QUOTE", buff,linecount);continue;
            }
            {printf("%-25s =  %s\n","CHARACTER LITERAL", buff);}
            //i=++start;
            continue;
        }

        if(c=='{')
        {
            flag_curlbrac++;
            printf("%-25s =  %c\n","SYMBOL", c);
            i++;continue;
        }

        if(c=='}')
        {
            flag_curlbrac--;
            if(flag_curlbrac<0)
            {
                printf(RED"%-25s =  %-25c LINE %d\n"RESET,"ERROR:MISSING OPEN BRACES", c,linecount);
                i++;
                continue;
            }
            printf("%-25s =  %c\n","SYMBOL", c);
            i++;continue;
        }

        if(i+1<n && twoop(c,tok[i+1]))
        {
            char op2[3]={tok[i],tok[i+1],'\0'};
            printf("%-25s =  %s\n","OPERATOR",op2);
            i+=2;
            continue;
        }
        {
            char op1[2]={tok[i],'\0'};
            if(isoperator(op1)){
                printf("%-25s =  %s\n","OPERATOR",op1);i++;
                continue;
            }
        }
        {
            char symbol[2]={tok[i],'\0'};
            printf("%-25s =  %s\n","SYMBOL",symbol);
            i++;
        }
    }
    /* if(linecount==lc && (flag_curlbrac>0 || flag_curlbrac<0))
    {
        printf("%-10c = Erorr : Missing Braces\n", c);
    }   */ 
}

int ispreprocess(const char *line)
{
    const char *l=line;int ppflag=0;
    if(*l!='#')return 0;
    l++;
    while (*l == ' ')
        l++;
    if (strncmp(l, "include", 7) == 0){l+=7;ppflag=1;}
    if(strncmp(l, "define", 6) == 0){l+=6; ppflag=1;}
    if(ppflag==0)return 0;
    //l+=7;
    while (*l == ' ')
        l++;
    if(*l=='<')
    {
        if (*l != '<' ) return 0;
        while(*l!='\0'){l++;}
        if (*(l-1) != '>' ) return 0;
    }
    return 1;
    
}
int iskeyword(const char *line)
{
    char *keyworddata[]={"const","volatile","extern","auto","register","static","signed","unsigned","short","long","double","char","int","float","struct","enum","union","void","typedef","","goto","return","continue","break","if","else","for","while","do","switch","case","default","sizeof"};
    int keycount= (int)(sizeof(keyworddata) / sizeof(keyworddata[0]));
    for(int i=0;i<keycount;i++)
    {
    if(strcmp(line,keyworddata[i])==0){
        return 1;
     }
    }
    return 0;
}

int numeric(const char *s)
{
    if(s==NULL || *s=='\0') return 0;
    if(*s=='+' || *s=='-') s++;
    int count=0;
    while(isdigit((unsigned)*s))
    {
        count++;s++;
    }
    if(*s=='.')
    {
        s++;
        while (isdigit((unsigned char)*s)) 
        { 
            count++; s++; 
        }
    }
    if(count==0) return 0;
    return 1;
}
int isoperator(const char *o)
{
    char *opr[]={"==","!=","<=",">=","++","--","+=","-=","*=","/=","%=","&&","||","<<",">>","->","+","-","*","/","%","=","<",">","!","&","|",":"};
    int opcount= (sizeof(opr) / sizeof(opr[0]));
     for (int i = 0; i<opcount; i++) {
        if (strcmp(o, opr[i]) == 0) return 1;
    }
    return 0;
}

static int twoop(char a, char b)
{
    char tmp[3] = {a,b,'\0'};
    return isoperator(tmp);
}