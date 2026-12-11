
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// CONSTANTS
#define MAX_HISTORY 50
#define HOT_LIMIT 60
#define FILTER_LIMIT 300
#define COOLDOWN_SECONDS 10

// ENUMS
typedef enum {
    MODE_OFF,
    MODE_READY,
    MODE_BLOWING,
    MODE_SAFETY_STOP
} Mode;

typedef enum {
    TEMP_COOL,
    TEMP_WARM,
    TEMP_HOT
} Temperature;

typedef enum {
    SAFE_OK,
    SAFE_OVERHEAT,
    SAFE_FILTER
} SafetyStatus;

// STRUCTURES
typedef struct {
    char name[30];
    int powerWatt;
    Mode mode;
    int speed;
    Temperature temp;
    int remainingTime;
    int sessionTime;
    int hotSeconds;
    int cooldownLeft;
    int totalUse;
    SafetyStatus safety;
} HairDryer;

typedef struct {
    Mode mode;
    int speed;
    Temperature temp;
    int duration;
} UsageRecord;

// EXTERNAL VARIABLES FROM TEAMMATES' FILES
extern const int tempWatts[];
extern const char *tempNames[];

// ========================================
// 1. INPUT VALIDATION
// ========================================

int readInt(const char *prompt, int min, int max) {

    char input[100];
    char *end;
    long value;

    while (1) {

        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return min;
        }

        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Invalid input!\n");
            continue;
        }

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end == input || *end != '\0' ||
            value < min || value > max) {

            printf("Invalid input! Enter %d-%d.\n", min, max);

        } else {
            return (int)value;
        }
    }
}

// ========================================
// 2. SAFETY CHECK
// ========================================

SafetyStatus checkSafety(HairDryer *d) {

    if (d == NULL) {
        return SAFE_OK;
    }

    // OVERHEATING
    if (d->mode == MODE_BLOWING &&
        d->hotSeconds > HOT_LIMIT) {

        d->safety = SAFE_OVERHEAT;
        d->mode = MODE_SAFETY_STOP;
        d->cooldownLeft = COOLDOWN_SECONDS;

        printf("\n!!! OVERHEATING !!!\n");
        printf("Hair dryer stopped for safety.\n");

        return SAFE_OVERHEAT;
    }

    // FILTER CLOGGING
    if (d->totalUse >= FILTER_LIMIT &&
        d->mode == MODE_BLOWING) {

        d->safety = SAFE_FILTER;
        d->mode = MODE_SAFETY_STOP;

        printf("\n!!! FILTER CLOGGED !!!\n");
        printf("Please clean the filter.\n");

        return SAFE_FILTER;
    }

    // OVERHEATING COOLDOWN
    if (d->mode == MODE_SAFETY_STOP &&
        d->safety == SAFE_OVERHEAT) {

        if (d->cooldownLeft > 0) {
            d->cooldownLeft--;

            printf("Cooling down: %d seconds left.\n",
                   d->cooldownLeft);
        }

        if (d->cooldownLeft <= 0) {

            d->safety = SAFE_OK;
            d->mode = MODE_READY;

            printf("\nCooling completed!\n");
            printf("Hair dryer is READY.\n");
        }

        return d->safety;
    }

    return d->safety;
}

// ========================================
// 3. USAGE HISTORY
// ========================================

void showHistory(const UsageRecord h[], int count) {

    int totalTime = 0;
    double totalEnergy = 0;

    if (h == NULL || count <= 0) {

        printf("\nNo usage history available.\n");
        return;
    }

    if (count > MAX_HISTORY) {
        count = MAX_HISTORY;
    }

    printf("\n========================================\n");
    printf("              USAGE HISTORY\n");
    printf("========================================\n");

    printf("%-10s %-10s %-10s %-10s\n",
           "Session", "Speed", "Temp", "Duration");

    printf("----------------------------------------\n");

    for (int i = 0; i < count; i++) {

        int temp = h[i].temp;
        double energy = 0;

        if (temp >= TEMP_COOL && temp <= TEMP_HOT) {

            energy = (double)tempWatts[temp] *
                     h[i].duration / 3600.0;
        }

        printf("%-10d %-10d %-10s %-10d\n",
               i + 1,
               h[i].speed,
               tempNames[temp],
               h[i].duration);

        totalTime += h[i].duration;
        totalEnergy += energy;
    }

    printf("----------------------------------------\n");

    printf("Total Sessions   : %d\n", count);
    printf("Total Usage      : %d seconds\n", totalTime);
    printf("Total Energy     : %.4f Wh\n", totalEnergy);

    printf("========================================\n");
}
