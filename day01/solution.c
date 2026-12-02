#define OK 0

#include <stdio.h>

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

    int nInput;
    fscanf(fd, "%d", &nInput);

    for (int i = 0; i < nInput; i++) {
        int year;
        fscanf(fd, "%d", &year);
        
        int count = 0;
        int isLeapYear = 0;
        while (!isLeapYear) {
            year += 1;
            count += 1;
            if ( year % 4 == 0 && (year % 100 != 0 || year % 400 == 0) ) isLeapYear = 1;
        }
        
        fprintf(stdout, "%d, ", count);
    }

    return OK;
}