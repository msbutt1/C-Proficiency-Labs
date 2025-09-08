#include <stdio.h>
int hammingDistance(unsigned int num1, unsigned int num2) {
    int hamming_distance = 0;
    int len = 0;
    unsigned int temp1 = num1;

    while (temp1 > 0) {
        len++;
        temp1 /= 10;
    }


    for (int i = len; i > 0; i--) {

        int digit1 = num1 % 10;
        int digit2 = num2 % 10;


        if (digit1 != digit2) {
            hamming_distance++;
        }

  
        num1 /= 10;
        num2 /= 10;

    }

    return hamming_distance;
}

int main() {
    unsigned int num1;
    unsigned int num2;
    int hamming_distance = 0;
    
    scanf("%d", &num1);
    scanf("%d", &num2);

    hamming_distance = hammingDistance(num1, num2);

    printf("%d\n", hamming_distance);
    return 0;
}