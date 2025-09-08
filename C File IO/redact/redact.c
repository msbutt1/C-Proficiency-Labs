#include <stdio.h>
#include <string.h>


int is_whitespace(char ch) {
    return (ch == ' ' || ch == '\n' || ch == '\t');
}

int main(int argc, char *argv[]) {
    
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    char *filename = argv[1];
    
  
    char redactions[10][256];
    int redCount = 0;
    
    while (redCount < 10 && fscanf(stdin, "%255s", redactions[redCount]) == 1) {
        redCount++;
    }
    
    
    FILE *fp = fopen(filename, "r+");

    char filebuffer[10000];
    int i = 0;
    int ch;

    while ((ch = fgetc(fp)) != EOF && i < 10000 - 1) {
        filebuffer[i++] = (char)ch;
    }

    filebuffer[i] = '\0'; 
 
    for (int r = 0; r < redCount; r++) {
        int len = strlen(redactions[r]);
        char *p = filebuffer;
        while ((p = strstr(p, redactions[r])) != NULL) {
            int valid = 1;
            

            if (p != filebuffer) {
                char prev = *(p - 1);
                if (!is_whitespace(prev)) {
                    valid = 0;
                }
            }

            if (*(p + len) != '\0') {
                char next = *(p + len);
                if (!is_whitespace(next)) {
                    valid = 0;
                }
            }
            
            if (valid) {
                for (int j = 0; j < len; j++) {
                    p[j] = 'X';
                }
                p += len;  
            } else {
                p++;  
            }
        }
    }

    fseek(fp, 0, SEEK_SET);
    fprintf(fp, "%s", filebuffer);
    fclose(fp);
    
    return 0;
}
