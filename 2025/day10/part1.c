/* Day 10, part 1 = 494 */

#include "../../aoc.h"
#include "machines.h"

int minPresses(struct Machine machine) {
    int maxButtons = 1 << machine.buttons->count;
    int buttonCount = 1;

    while (buttonCount <= machine.buttons->count) {
        for (int buttons = 0; buttons < maxButtons; buttons++) {
            if (bitCount(buttons, machine.buttons->count) == buttonCount) {
                int lights = 0;

                for (int i = 0; i < machine.buttons->count; i++) {
                    if (buttons & (1 << i)) {
                        lights ^= machine.buttons->data[i];
                    }
                }

                if (lights == machine.lights) {
                    return buttonCount;
                }
            }
        }

        ++buttonCount;
    }

    return -1;
}

int main(int argc, char **argv) {
    struct AoC aoc = init(argc, argv);
    struct MachineData *data = getMachineData(aoc.input);
    int answer = 0;

    if (data) {
        int buttonPresses = 0;

        for (int i = 0; i < data->machines->count; i++) {
            buttonPresses += minPresses(data->machines->data[i]);
        }

        freeMachineData(data);

        answer = buttonPresses;
    }

    print(aoc, INT, &answer);

    return 0;
}
