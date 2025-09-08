#include <stdio.h>
#include <stdlib.h>

int isWhitespace(char ch) {
    return (ch == ' ' || ch == '\t' || ch == '\n');
}

char *readString() {
    int buffersize = 256;                    
    char *buffer = malloc(buffersize * sizeof(char));       
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    int ch;
    int len = 0;


    while ((ch = getchar()) != EOF && isWhitespace(ch)) {
 
    }


    if (ch == EOF) {
        free(buffer);
        return NULL;
    }


    if (ch == '"') {

        while ((ch = getchar()) != EOF && ch != '"') {


            if (len >= buffersize - 1) {
                buffersize *= 2;
                char *newBuffer = malloc(buffersize*sizeof(char));
                if (newBuffer == NULL) {
                    fprintf(stderr, "Memory reallocation failed\n");
                    free(buffer);
                    return NULL;
                }
                for (int i = 0; i < len; i++) {
                    newBuffer[i] = buffer[i];
                }

                free(buffer);
                buffer = newBuffer;
            }

            buffer[len++] = ch;
        }


        if (ch == EOF) {
            free(buffer);
            return NULL;
        }
   
    }
    else {

        buffer[len++] = ch;


        while ((ch = getchar()) != EOF && !isWhitespace(ch)) {
            if (len >= buffersize - 1) {
                buffersize *= 2;
                char *newBuffer = malloc(buffersize*sizeof(char));
                if (newBuffer == NULL) {
                    fprintf(stderr, "Memory reallocation failed\n");
                    free(buffer);
                    return NULL;
                }

                for (int i = 0; i < len; i++) {
                    newBuffer[i] = buffer[i];
                }

                free(buffer);
                buffer = newBuffer;
            }
            buffer[len++] = ch;
        }
  
    }


    buffer[len] = '\0';


    if (len == 0) {
        free(buffer);
        return NULL;
    }

    

    return buffer;
}

int main(void) {
    char *p;


    while ((p = readString()) != NULL) {
        printf("%s\n", p);
        free(p);  
    }

    
    return 0;
}
