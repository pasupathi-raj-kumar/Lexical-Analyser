#include "main.h"

int error_checking(char *buffer)
{
    int len = strlen(buffer);
    int j = 0, flag = 0;
    while(buffer[j])
    {
        if(isdigit(buffer[j]))
           j++;
        else
        {
            flag = 1;
           break;//No Error
        }
    }
    if(flag == 0)
    {
        return 0; //ERROR NOT FOUND
    }

    int i = 0;
        if (buffer[0] == '0')
        {   
            //for binary numbers
            if(buffer[1] == 'b' || buffer[1] == 'B')
            {
                for (int j = 2; buffer[j] != '\0'; j++)
                {
                    if (!(buffer[j] == '0' || buffer[j] == '1'))
                    {
                        printf("\033[0;31mERROR : Invalid binary number: %s\033[0m\n", buffer);
                        return 1; // Error found       
                    }
                }
            } 
            //for hexadecimal numbers
            else if(buffer[1] == 'x' || buffer[1] == 'X')
            {
                for (int j = 2; buffer[j] != '\0'; j++)
                {
                    if (!((buffer[j] >= '0' && buffer[j] <= '9') ||
                        (buffer[j] >= 'a' && buffer[j] <= 'f') ||
                        (buffer[j] >= 'A' && buffer[j] <= 'F')))
                    {
                        printf("\033[0;31mERROR : Invalid hexadecimal number: %s\033[0m\n", buffer);
                        return 1; // Error found            
                    }
                
                }

            }
            else if((buffer[1] >= 'A' && buffer[1] <= 'Z') || (buffer[1] >= 'a' && buffer[1] <= 'z'))
            {
                printf( "\033[0;31mERROR : Invalid Constant value: %s\033[0m\n", buffer);
                return 1; //Error found
            }
            else
            {
                //for octal numbers
                for (int j = 1; buffer[j] != '\0'; j++)
                {
                    if (!(buffer[j] >= '0' && buffer[j] <= '7'))
                    {
                        printf("\033[0;31mERROR : Invalid octal number: %s\033[0m\n", buffer);
                        return 1; // Error found       
                    }
                
                }
            }
            return 0;
        }
        else if((strchr(buffer,'.'))!= NULL)
        { 
            //for floating point numbers
            int dot_count = 0;
            int len = strlen(buffer);
            for (int j = 0; buffer[j] != '\0'; j++)
            {  
                if((buffer[j] >= 'a' && buffer[j] <= 'z') || (buffer[j] >= 'A' && buffer[j] <= 'z'))
                {
                    if(buffer[len-1] != 'f' && buffer[len-1] != 'F')
                    {
                        printf("\033[0;31mERROR : Invalid floating point number: %s\033[0m\n", buffer);
                        return 1; // Error found 
                    }
                }
                else if(buffer[j] == '.' || (buffer[j] >= '0' && buffer[j] <= '9') )
                { 
                    if (buffer[j] == '.')
                    {
                        dot_count++;        
                    }
                    if (dot_count > 1)
                    {
                        printf("\033[0;31mERROR : Invalid floating point number: %s\033[0m\n", buffer);
                        return 1; // Error found       
                    }
                }
                else
                {
                   printf("\033[0;31mERROR : Invalid floating point number: %s\033[0m\n", buffer);
                    return 1; // Error found       
                }
            }
        }
        else if(number(buffer) == 0)
        {
            printf("\033[0;31mERROR : Invalid Constant value: %s\033[0m\n", buffer);
            return 1;
        }
              
}


int error_checking_variables(char buffer[])
{
    
    //for variable names
        if(buffer[0] >= '0' && buffer[0] <= '9')
        {
            printf("\033[0;31mERROR : Invalid variable name: cannot start with a digit\033[0m\n");
            return 1; // Error found
        }

    if(buffer[0] >= 'a' && buffer[0] <= 'z' || buffer[0] >= 'A' && buffer[0] <= 'Z' || buffer[0] == '_')
    {
        //valid variable name
        return 0; // No error
    }
  
}
                               