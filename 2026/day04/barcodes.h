#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

int instructionCount(char *barcode) {
    int barcodeLength = strlen(barcode);
    char *match = (char *)malloc(barcodeLength);
    int count = 0;
    bool matching = false;

    while (!matching) {
        memset(match, '?', ++count);
        matching = true;

        for (int i = 0; matching && i < barcodeLength; i++) {
            if (barcode[i] != '?') {
                if (match[i % count] == '?') {
                    match[i % count] = barcode[i];
                } else {
                    matching = match[i % count] == barcode[i];
                }
            }
        }
    }

    free(match);

    return count;
}
