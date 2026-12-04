/* Day 4, part 2 = 1684 */

#include "../../aoc.h"
#include "barcodes.h"

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);

    FILE *inputFile = fopen(aoc.input, "r");
    int answer = 0;

    if (inputFile) {
        char piece[16];
        int barcodeLength = 0;

        while (fscanf(inputFile, "%s", piece) == 1) {
            barcodeLength += strlen(piece);
        }

        fseek(inputFile, 0, SEEK_SET); 

        char *barcode = (char *)calloc(barcodeLength + 1, sizeof(char));

        while (fscanf(inputFile, "%s", piece) == 1) {
            strcat(barcode, piece);
        }

        fclose(inputFile);

        answer = instructionCount(barcode);

        free(barcode);
    }

    print(aoc, INT, &answer);

    return 0;
}
