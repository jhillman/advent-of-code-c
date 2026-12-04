/* Day 4, part 1 = 7934 */

#include "../../aoc.h"
#include "barcodes.h"

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);

    FILE *inputFile = fopen(aoc.input, "r");
    int answer = 0;

    if (inputFile) {
        char barcode[16];
        int total = 0;

        while (fscanf(inputFile, "%s", barcode) == 1) {
            total += instructionCount(barcode);
        }

        fclose(inputFile);

        answer = total;
    }

    print(aoc, INT, &answer);

    return 0;
}
