/* Day 10, part 2 = 19235 */
/* https://www.reddit.com/r/adventofcode/comments/1pk87hl/2025_day_10_part_2_bifurcate_your_way_to_victory/ */

#include "../../aoc.h"
#include "machines.h"

int getParity(struct MachineData *data, int *values) {
    int parity = 0;

    for (int i = 0; i < data->joltageCount; i++) {
        if (values[i] % 2) {
            parity |= (1 << i);
        }
    }
    
    return parity;
}

void buildPatterns(struct MachineData *data, struct Machine machine) {
    data->joltageCount = machine.joltages->count;
    data->parityCount = 1 << data->joltageCount;

    data->patterns = (struct Patterns *)calloc(data->parityCount, sizeof(struct Patterns));

    int numSubsets = 1 << machine.buttons->count;

    for (int subset = 0; subset < numSubsets; subset++) {
        int *pattern = (int *)calloc(machine.joltages->count, sizeof(int));
        int cost = 0;

        for (int b = 0; b < machine.buttons->count; b++) {
            if (subset & (1 << b)) {
                cost++;

                int buttonMask = machine.buttons->data[b];

                for (int c = 0; c < data->joltageCount; c++) {
                    if (buttonMask & (1 << c)) {
                        pattern[c]++;
                    }
                }
            }
        }

        int parity = getParity(data, pattern);

        addPattern(data, parity, pattern, cost);
    }
}

int minPresses(struct MachineData *data, int *joltages) {
    bool allZero = true;

    for (int i = 0; allZero && i < data->joltageCount; i++) {
        allZero = joltages[i] == 0;
    }

    if (allZero) {
        return 0;   
    }

    int joltagesParity = getParity(data, joltages);

    struct Patterns *patterns = &data->patterns[joltagesParity];
    int result = 1000000000;

    for (int i = 0; i < patterns->count; i++) {
        struct Pattern *pattern = &patterns->data[i];
        bool valid = true;

        for (int j = 0; valid && j < data->joltageCount; j++) {
            valid = pattern->values[j] <= joltages[j];
        }

        if (valid) {
            int *updatedJoltages = (int *)malloc(data->joltageCount * sizeof(int));

            for (int j = 0; j < data->joltageCount; j++) {
                updatedJoltages[j] = (joltages[j] - pattern->values[j]) / 2;
            }

            int subAnswer = pattern->cost + 2 * minPresses(data, updatedJoltages);
            
            if (subAnswer < result) {
                result = subAnswer;
            }

            free(updatedJoltages);
        }
    }

    return result;
}

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);
    struct MachineData *data = getMachineData(aoc.input);
    int answer = 0;

    if (data) {
        int buttonPresses = 0;

        for (int i = 0; i < data->machines->count; i++) {
            buildPatterns(data, data->machines->data[i]);

            buttonPresses += minPresses(data, data->machines->data[i].joltages->data);
        }

        freeMachineData(data);

        answer = buttonPresses;
    }

    print(aoc, INT, &answer);

    return 0;
}
