#include <stdio.h>
#include <stdlib.h>


int countNeighbors(int **grid, int n, int r, int c) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;  
            int nr = r + i, nc = c + j;
            if (nr >= 0 && nr < n && nc >= 0 && nc < n)
                count += grid[nr][nc];
        }
    }
    return count;
}

void printGrid(int **grid, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", grid[i][j]);
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Error: please give the input filename.\nUsage: %s input.txt\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }

    int n, gens;
    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &gens);


    int **curr_grid = malloc(n * sizeof(int *));
    int **next_grid = malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        curr_grid[i] = malloc(n * sizeof(int));
        next_grid[i] = malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fscanf(fp, "%d", &curr_grid[i][j]);
    fclose(fp);

    printf("Generation 0:\n");
    printGrid(curr_grid, n);

    for (int g = 1; g <= gens; g++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int alive = countNeighbors(curr_grid, n, i, j);

                if (curr_grid[i][j] == 1)
                    next_grid[i][j] = (alive == 2 || alive == 3);  // survives
                else
                    next_grid[i][j] = (alive == 3);                // reproduction
            }
        }

        
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printf("Generation %d:\n", g);
        printGrid(curr_grid, n);
    }

   
    for (int i = 0; i < n; i++) {
        free(curr_grid[i]);
        free(next_grid[i]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}
