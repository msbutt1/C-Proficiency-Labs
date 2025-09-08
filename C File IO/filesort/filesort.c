#include <stdio.h>


int main() {  
    char filepath[256];
    char numcharacter = 0;
    int numbefore = -2147483648;
    int allnumdone = 0;
    int sign = 1;
    int minimum = 2147483647;

    scanf("%s", filepath);
  
    

    FILE *f = fopen(filepath, "r");


    while (allnumdone == 0) {
        
        if ((numcharacter = fgetc(f)) == EOF) {
            if (numbefore == minimum) {
                allnumdone = 1;
                printf("\n");
                break; 
            } else {
                
                fseek(f, 0, SEEK_SET);
                char character;
                
                while ((character = fgetc(f)) != EOF) {
                    int tempnum = 0;
                    if (character == ' ') {
                        continue;
                    }
                    
                    if (character == '-') {
                        sign = -1;
                        while ((character = fgetc(f)) >= '0' && character <= '9') {
                            tempnum = tempnum * 10 + (character - '0');
                        }

                        tempnum = sign * tempnum;

                        if (tempnum == minimum) {
                            printf("%d ", tempnum);
                        }
                    } else {
                        while (character >= '0' && character <= '9') {
                            tempnum = tempnum * 10 + (character - '0');
                            character = fgetc(f);
                        }
                        if (tempnum == minimum) {
                            printf("%d ", tempnum);
                        }
                    }
                }
                numbefore = minimum;  
                minimum = 2147483647;
                fseek(f, 0, SEEK_SET);
            }
        }

        int num = 0;
        if (numcharacter == ' ') {
            continue;
        }

        
        
        if (numcharacter == '-') {
            sign = -1;
            while ((numcharacter = fgetc(f)) >= '0' && numcharacter <= '9') {
                num = num * 10 + (numcharacter - '0');
            }

            num = sign * num;

            if (num < minimum && num > numbefore) {
                minimum = num;
            }
            
        } else {
            while (numcharacter >= '0' && numcharacter <= '9') {
                num = num * 10 + (numcharacter - '0');
                numcharacter = fgetc(f);
            }

            if (num < minimum && num > numbefore) {
                minimum = num;
            }
        }
    }
    
    fclose(f);

    return 0;
}