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

// Helper to save a finished or stopped session to history once without exceeding MAX_HISTORY
static void saveSessionToHistory(const HairDryer *d, UsageRecord h[], int *count) {
    if (*count >= MAX_HISTORY || d->sessionTime <= 0) {
        return;
    }
    h[*count].mode = d->mode;
    h[*count].speed = d->speed;
    h[*count].temp = d->temp;
    h[*count].duration = d->sessionTime;
    (*count)++;
}

// Self-contained safety check (replaces Aldwindra's checkSafety so your code compiles standalone)
// Note: If Aldwindra later pushes checkSafety(d), you can swap this call back to checkSafety(d)
static void checkDryerSafetyLocal(HairDryer *d) {
    if (d->hotSeconds >= HOT_LIMIT) {
        d->safety = SAFE_OVERHEAT;
        d->mode = MODE_SAFETY_STOP;
        d->powerWatt = 0;
        printf("\n[SAFETY STOP] Overheat detected! Continuous HOT usage reached %d seconds.\n", HOT_LIMIT);
    } else if (d->totalUse >= FILTER_LIMIT) {
        d->safety = SAFE_FILTER;
        d->mode = MODE_SAFETY_STOP;
        d->powerWatt = 0;
        printf("\n[SAFETY STOP] Filter clogged! Total usage reached %d seconds. Clean filter required.\n", FILTER_LIMIT);
    }
}

void runOneSecond(HairDryer *d, UsageRecord h[], int *count) {
    // Handle cooldown tick if dryer is currently in SAFETY STOP
    if (d->mode == MODE_SAFETY_STOP) {
        if (d->cooldownLeft > 0) {
            d->cooldownLeft--;
            printf("Cooling down... %d second(s) left.\n", d->cooldownLeft);
        } else {
            printf("Dryer is in SAFETY STOP. Clean filter or reset safety condition.\n");
        }
        return;
    }

    // Do nothing if dryer is not actively blowing
    if (d->mode != MODE_BLOWING) {
        printf("Hair dryer is not running. Start blowing first.\n");
        return;
    }

    // 1. Update timers for 1 second of operation
    d->remainingTime--;
    d->sessionTime++;
    d->totalUse++;

    // Track consecutive HOT seconds (resets immediately if Cool Shot or Warm is active)
    if (d->temp == TEMP_HOT) {
        d->hotSeconds++;
    } else {
        d->hotSeconds = 0;
    }

    // 2. Check safety every second
    checkDryerSafetyLocal(d);

    // If safety stop triggered, save the partial session once and exit
    if (d->mode == MODE_SAFETY_STOP) {
        saveSessionToHistory(d, h, count);
        d->remainingTime = 0;
        return;
    }

    // 3. Display live countdown status
    printf("\nHair Dryer: BLOWING\n\n");
    printf("Remaining Time: %d second%s\n", d->remainingTime, d->remainingTime == 1 ? "" : "s");
    printf("Session Time  : %d second%s\n", d->sessionTime, d->sessionTime == 1 ? "" : "s");
    printf("Total Usage   : %d second%s\n", d->totalUse, d->totalUse == 1 ? "" : "s");

    // 4. Finish session when timer hits 0
    if (d->remainingTime <= 0) {
        saveSessionToHistory(d, h, count);
        d->mode = MODE_READY;
        printf("\nFinished!\n");
        printf("Hair dryer returned to READY.\n");
    }
}

void stopBlowing(HairDryer *d, UsageRecord h[], int *count) {
    // Only stop if currently blowing
    if (d->mode != MODE_BLOWING) {
        printf("Hair dryer is not currently blowing.\n");
        return;
    }

    // Save actual duration used so far to history and return to READY
    saveSessionToHistory(d, h, count);
    d->mode = MODE_READY;
    d->remainingTime = 0;

    printf("\nHair dryer stopped!\n\n");
    printf("Session Summary:\n");
    printf("Temperature : %s\n", getTempName(d->temp));
    printf("Speed       : %d\n", d->speed);
    printf("Duration    : %d seconds\n\n", d->sessionTime);
    printf("Status: READY\n");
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