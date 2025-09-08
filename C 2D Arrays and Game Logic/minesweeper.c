#include <stdio.h>
#include <stdlib.h>

int main() {
    int width, height;
    scanf("%d %d", &width, &height);
    

    char **grid = malloc(height * sizeof(char *));
    
    for (int i = 0; i < height; i++) {
        grid[i] = malloc(width * sizeof(char));
    }


    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            char ch;
            
                
            while ((ch = getchar()) == ' ' || ch == '\n' || ch == '\t' || ch == '\r');

            grid[i][j] = ch;
        }
    }


    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }


    int x, y;
    while (scanf("%d %d", &x, &y) == 2) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            continue; 
        }

        if (grid[y][x] == 'X') {
            printf("BOMB!\n");
        } else {
            int bomb_count = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dx == 0 && dy == 0) continue;
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                        if (grid[ny][nx] == 'X') {
                            bomb_count++;
                        }
                    }
                }
            }
            printf("%d bombs\n", bomb_count);
        }
    }


    for (int i = 0; i < height; i++) {
        free(grid[i]);
    }
    free(grid);

    return 0;
}
