#include<stdio.h>

void store_binary(unsigned int x, char *binary) {
    for (int i = 31; i >= 0; i--) {
        binary[i] = (x % 2) + '0';
        x /= 2; 
    }
    binary[32] = '\0'; 
}

int main() {
    unsigned int num1;
    unsigned int num2;
    char binarystr1[33];
    char binarystr2[33];
    int hamming_distance = 0;


    scanf("%d", &num1);
    scanf("%d", &num2);

    store_binary(num1, binarystr1);
    store_binary(num2, binarystr2);



    for (int i = 0; i < 32; i++) {
        if (binarystr1[i] != binarystr2[i]) {
            hamming_distance++;
        }
    }

    printf("%d\n", hamming_distance);
    
    return 0;
}