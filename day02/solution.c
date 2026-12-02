#define OK 0
#define MAX 100

#include <stdio.h>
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

    char target[MAX] = "noel\0";
    int targetLen = strlen(target);

    char label[MAX];
    int currentLine = 1;
    int r = fscanf(fd, "%s", label);

    int count = 0;
    while(r > 0) {
        int labelLen = strlen(label);
        int i = 0, j = 0;

        while (i < targetLen && j < labelLen) {
            if (target[i] == label[j]) {
                i++;
                j++;
            }
            else j++;
        }

        if (i == targetLen) count += currentLine;

        currentLine += 1;
        r = fscanf(fd, "%s", label);
    }

    printf("%d\n", count);

    return OK;
}