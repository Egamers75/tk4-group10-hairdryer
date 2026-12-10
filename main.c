#include "hairdryer.h"

static void handlePowerOn(HairDryer *d) {
    if (d->mode == MODE_OFF) {
        initDryer(d);
        printf("Power on. Dryer is Ready.\n");
    } else {
        printf("Dryer is already powered on (%s).\n", modeNames[d->mode]);
    }
}

static void handleSpeedMenu(HairDryer *d) {
    int spd = readInt("Enter speed (1 or 2): ", 1, 2);
    setSpeed(d, spd);
}

static void handleTempMenu(HairDryer *d) {
    printf("Select temperature: 1 = Cool, 2 = Warm, 3 = Hot\n");
    int choice = readInt("Enter temperature choice (1-3): ", 1, 3);
    setTemperature(d, (Temperature)(choice - 1));
}

static void handleCoolShot(HairDryer *d) {
    if (d->mode != MODE_BLOWING) {
        printf("Cool shot is only available while Blowing.\n");
        return;
    }
    setTemperature(d, TEMP_COOL);
    printf("Cool shot\n");
}

static void handlePowerOff(HairDryer *d, UsageRecord h[], int *count) {
    if (d->mode == MODE_BLOWING) {
        stopBlowing(d, h, count);
    }
    d->mode = MODE_OFF;
    d->powerWatt = 0;
    printf("\nPower off. Final statistics:\n");
    showHistory(h, *count);
}

// Helper to print readable temperature names 
static const char* getTempName(Temperature t) {
    switch (t) {
        case TEMP_COOL: return "COOL";
        case TEMP_WARM: return "WARM";
        case TEMP_HOT:  return "HOT";
        default:        return "UNKNOWN";
    }
}

void startBlowing(HairDryer *d) {
    if (d->mode != MODE_READY) {
        printf("Cannot start: Hair dryer must be in READY mode first.\n");
        return;
    }

    if (d->safety == SAFE_FILTER || d->totalUse >= FILTER_LIMIT) {
        printf("Cannot start: Filter is clogged! Please clean the filter first.\n");
        return;
    }

    printf("\n================================\n");
    printf("          START HAIR DRYER\n");
    printf("================================\n\n");

    int duration = readInt("Enter duration (1-600 seconds): ", 1, 600);

    d->remainingTime = duration;
    d->sessionTime = 0;
    d->hotSeconds = 0;
    d->mode = MODE_BLOWING;

    printf("\nHair dryer started!\n\n");
    printf("Temperature : %s\n", getTempName(d->temp));
    printf("Speed       : %d\n", d->speed);
    printf("Power       : %d W\n", d->powerWatt);
    printf("Time        : %d seconds\n", d->remainingTime);
}


int main(void) {
    HairDryer dryer;
    dryer.mode = MODE_OFF;
    dryer.powerWatt = 0;
    dryer.speed = 1;
    dryer.temp = TEMP_WARM;
    dryer.remainingTime = 0;
    dryer.sessionTime = 0;
    dryer.hotSeconds = 0;
    dryer.cooldownLeft = 0;
    dryer.totalUse = 0;
    dryer.safety = SAFE_OK;
    snprintf(dryer.name, sizeof(dryer.name), "Group 10 Hair Dryer");

    char line[128];

    while (1) {
        if (dryer.mode != MODE_OFF) {
            displayStatus(&dryer);
        } else {
            printf("\n=== Hair Dryer (OFF) ===\n");
            printf("1. Power on\n");
            printf("0. Exit / Power off\n");
        }

        printf("Choose option: ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        if (line[0] == '\n' || line[0] == '\r') {
            if (dryer.mode == MODE_OFF) {
                printf("Invalid input\n");
                continue;
            }
            runOneSecond(&dryer, history, &historyCount);
            continue;
        }

        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        char extra;
        int choice;
        if (sscanf(line, " %d %c", &choice, &extra) != 1 || choice < 0 || choice > 9) {
            printf("Invalid input\n");
            continue;
        }

        if (dryer.mode == MODE_OFF && choice != 1 && choice != 0) {
            printf("Dryer is OFF. Choose 1 to Power on or 0 to exit.\n");
            continue;
        }

        switch (choice) {
            case 1:
                handlePowerOn(&dryer);
                break;
            case 2:
                handleSpeedMenu(&dryer);
                break;
            case 3:
                handleTempMenu(&dryer);
                break;
            case 4:
                startBlowing(&dryer);
                break;
            case 5:
                handleCoolShot(&dryer);
                break;
            case 6:
                runOneSecond(&dryer, history, &historyCount);
                break;
            case 7:
                stopBlowing(&dryer, history, &historyCount);
                break;
            case 8:
                cleanFilter(&dryer);
                break;
            case 9:
                showHistory(history, historyCount);
                break;
            case 0:
                handlePowerOff(&dryer, history, &historyCount);
                return 0;
            default:
                printf("Invalid input\n");
                break;
        }
    }

    return 0;
}