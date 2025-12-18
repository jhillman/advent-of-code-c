#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

struct Buttons {
    int count;
    int capacity;
    int *data;
};

void addButton(struct Buttons *buttons, int button) {
    if (buttons->count == buttons->capacity) {
        buttons->capacity += 5;
        buttons->data = (int *)realloc(buttons->data, buttons->capacity * sizeof(int));
    }

    buttons->data[buttons->count++] = button;
}

struct Joltages {
    int count;
    int capacity;
    int *data;
};

void addJoltage(struct Joltages *joltages, int joltage) {
    if (joltages->count == joltages->capacity) {
        joltages->capacity += 5;
        joltages->data = (int *)realloc(joltages->data, joltages->capacity * sizeof(int));
    }

    joltages->data[joltages->count++] = joltage;
}

struct Machine {
    int lights;
    struct Buttons *buttons;
    struct Joltages *joltages;
};

struct Machines {
    int count;
    int capacity;
    struct Machine *data;
};

void addMachine(struct Machines *machines, struct Machine machine) {
    if (machines->count == machines->capacity) {
        machines->capacity += 50;
        machines->data = (struct Machine *)realloc(machines->data, machines->capacity * sizeof(struct Machine));
    }

    machines->data[machines->count++] = machine;
}

struct Pattern {
    int *values;
    int cost;
};

struct Patterns {
    int count;
    int capacity;
    struct Pattern *data;
};

struct MachineData {
    struct Machines *machines;
    struct Patterns *patterns;
    int parityCount;
    int joltageCount;
};

void addPattern(struct MachineData *data, int parity, int *values, int cost) {
    struct Patterns *patterns = &data->patterns[parity];

    for (int i = 0; i < patterns->count; i++) {
        bool matchFound = true;

        for (int j = 0; j < data->joltageCount; j++) {
            if (patterns->data[i].values[j] != values[j]) {
                matchFound = false;

                break;
            }
        }

        if (matchFound) {
            if (cost < patterns->data[i].cost) {
                patterns->data[i].cost = cost;
            }

            free(values);
            
            return;
        }
    }

    if (patterns->count == patterns->capacity) {
        patterns->capacity += 50;
        patterns->data = (struct Pattern *)realloc(patterns->data, patterns->capacity * sizeof(struct Pattern));
    }

    patterns->data[patterns->count].values = values;
    patterns->data[patterns->count++].cost = cost;
}

int bitCount(int number, int maxBits) {
    int count = 0;
    
    for (int i = 0; i < maxBits; i++) {
        if (number & (1 << i)) {
            ++count;
        }
    }

    return count;
}

struct MachineData *getMachineData(char *input) {
    FILE *inputFile = fopen(input, "r");
    struct MachineData *data = NULL;

    if (inputFile) {
        char buffer[64];
        char *ptr;
        int lights;
        struct Buttons *buttons;
        int button;
        int bit;

        data = (struct MachineData *)calloc(1, sizeof(struct MachineData));
        data->machines = (struct Machines *)calloc(1, sizeof(struct Machines));

        while (fscanf(inputFile, "[%[^] ]] ", buffer) == 1) {
            ptr = buffer;
            lights = 0;
            bit = 1;

            while (*ptr) {
                lights += (*ptr == '#') ? bit : 0;

                ++ptr;
                bit <<= 1;
            }

            buttons = (struct Buttons *)calloc(1, sizeof(struct Buttons));

            while (fscanf(inputFile, "(%[^) ]) ", buffer) == 1) {
                ptr = strtok(buffer, ",");
                button = 0;

                while (ptr) {
                    button += 1 << atoi(ptr);

                    ptr = strtok(NULL, ",");
                }

                addButton(buttons, button);
            }

            struct Machine machine = {
                lights,
                buttons,
                (struct Joltages *)calloc(1, sizeof(struct Joltages))
            };

            if (fscanf(inputFile, "{%[^} ]}%*c", buffer) == 1) {
                ptr = strtok(buffer, ",");
                
                while (ptr) {
                    addJoltage(machine.joltages, atoi(ptr));

                    ptr = strtok(NULL, ",");
                }
            }

            addMachine(data->machines, machine);
        }

        fclose(inputFile);
    }

    return data;
}

void freeMachineData(struct MachineData *data) {
    for (int i = 0; i < data->machines->count; i++) {
        free(data->machines->data[i].buttons->data);
        free(data->machines->data[i].buttons);
        free(data->machines->data[i].joltages->data);
        free(data->machines->data[i].joltages);
    }

    free(data->machines->data);
    free(data->machines);

    if (data->patterns) {
        for (int i = 0; i < data->parityCount; i++) {
            for (int j = 0; j < data->patterns[i].count; j++) {
                free(data->patterns[i].data[j].values);
            }

            free(data->patterns[i].data);
        }

        free(data->patterns);
    }

    free(data);
}
