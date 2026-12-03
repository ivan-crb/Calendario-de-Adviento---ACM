#define OK 0
#define MAX_BUFFER 100
#define MAX_LEN 5000

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {

    if (argc < 2) {
        fprintf(stderr, "Error: No input file provided\n");
        return OK;
    }

    FILE *fd = fopen(argv[1], "r");

    if (fd == NULL) {
        fprintf(stderr, "Error: Couldn't open input file\n");
        return OK;
    }

    int towerCurrent = 0;
    int tower[MAX_LEN] = {0};

    char instruction[MAX_BUFFER];
    int r = fscanf(fd, "%s", instruction);

    while(r > 0) {
        if (strcmp(instruction, "APILAR") == 0) {
            int n;
            r = fscanf(fd, "%d", &n);
            tower[towerCurrent] = n;
            towerCurrent++;
        }
        else if (strcmp(instruction, "RETIRAR") == 0 && towerCurrent > 0) {
            towerCurrent--;
        }
        else if (strcmp(instruction, "DUPLICAR") == 0 && towerCurrent > 0) {
            tower[towerCurrent] = tower[towerCurrent-1];
            towerCurrent++;
        }
        else if (strcmp(instruction, "INTERCAMBIAR") == 0 && towerCurrent >= 2) {
            int aux = tower[towerCurrent-1];
            tower[towerCurrent-1] = tower[towerCurrent-2];
            tower[towerCurrent-2] = aux;
        }
        else if (strcmp(instruction, "FUNDIR") == 0 && towerCurrent >= 2) {
            tower[towerCurrent-2] = tower[towerCurrent-1] + tower[towerCurrent-2];
            towerCurrent--;
        }

        r = fscanf(fd, "%s", instruction);
    }

    int sum = 0;
    for (int i = 0; i < towerCurrent; i++) {
        sum += (i+1)*tower[i];
    }

    printf("%d\n", sum);

    fclose(fd);
    return OK;
}