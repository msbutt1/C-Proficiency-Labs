#include <stdio.h>
#include <string.h>

int count_bulls_forchar(char guess[], const char *codeword, char character) {
  int bulls = 0;
  for (int i = 0; i < strlen(guess); i++) {
      if (guess[i] == codeword[i] && guess[i] == character) {
          bulls++;
      }
  }
  return bulls;
}

int count_bulls(char guess[], const char *codeword) {
    int bulls = 0;
    for (int i = 0; i < strlen(guess); i++) {
      if (guess[i] == codeword[i]) {
          bulls++;
      }
  }

  return bulls;
}

int character_occurrences(const char *string, char character) {
    int occurrences = 0;
    for (int i = 0; i < strlen(string); i++) {
        if (string[i] == character) {
            occurrences++;
        }
    }

    return occurrences;
}

int count_cows_at_index(char guess[], const char *codeword, int index) {
    char character = guess[index];

    int max_cows_for_char = character_occurrences(codeword, character) - count_bulls_forchar(guess, codeword, character);


    int already_counted = 0;
    for (int j = 0; j < index; j++) {
        if (guess[j] == character && guess[j] != codeword[j]) {
            already_counted++;
        }
    }


    if (already_counted < max_cows_for_char) {
        return 1; 
    } else {
        return 0;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <codeword>\n", argv[0]);
        return 1;
    }
    if (strlen(argv[1]) > 10) {
        fprintf(stderr, "Error: codeword can be at most 10 characters\n");
        return 1; 
    }
    const char *codeword = argv[1];

    int turns = 0;
    char guess[11];
    int guessedcorrect = 0;
    int bulls = 0;
    int cows = 0;

    while (turns < 6 && guessedcorrect == 0) {
        if (scanf("%10s", guess) == EOF) {
            printf("EOF reached. Ending early\n");
            break;
        };
        if (strlen(guess) != strlen(codeword)) {
            printf("Error: length of guess must always match codeword\n       Invalid Guess was %s and codeword is %s\n", guess, codeword);
            break;
        }

        bulls = 0;
        cows = 0;

        bulls = count_bulls(guess, codeword);
        
        for (int i = 0; i < strlen(guess); i++) {
            if (guess[i] != codeword[i]) { 
                cows += count_cows_at_index(guess, codeword, i);
            }
        }


        printf("%d Bulls, %d Cows\n", bulls, cows);

        if (strcmp(guess, codeword) == 0) {
            printf("Congratulations, you won!\n");
            guessedcorrect = 1;
        }

        turns++;
    }
    
    if(guessedcorrect == 0 && turns == 6){
        printf("Sorry, you lost. The codeword was %s\n", codeword);
    }

    return 0;
}