// ============================================================================
// Name        : Kemal Gani Wiryawan
// NPM         : 2606779054
// Description : Implements the hair dryer operation and session lifecycle
//               functions: startBlowing() to validate state and initialize
//               blowing duration, runOneSecond() to handle per-second countdown
//               ticks, safety checks, and auto-completion, and stopBlowing()
//               to handle manual stops, session summaries, and usage history.
// ============================================================================

#include "hairdryer.h"

// Helper to print readable temperature names
static const char* getTempName(Temperature t) {
    switch (t) {
        case TEMP_COOL: return "COOL";
        case TEMP_WARM: return "WARM";
        case TEMP_HOT:  return "HOT";
        default:        return "UNKNOWN";
    }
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

void startBlowing(HairDryer *d) {
    // Only allow starting from READY mode
    if (d->mode != MODE_READY) {
        printf("Cannot start: Hair dryer must be in READY mode first.\n");
        return;
    }

    // Refuse to start if filter is clogged
    if (d->safety == SAFE_FILTER || d->totalUse >= FILTER_LIMIT) {
        printf("Cannot start: Filter is clogged! Please clean the filter first.\n");
        return;
    }

    printf("\n================================\n");
    printf("          START HAIR DRYER\n");
    printf("================================\n\n");

    // Read and validate duration (1-600 seconds)
    int duration = readInt("Enter duration (1-600 seconds): ", 1, 600);

    // Initialize session counters and switch mode to BLOWING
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

void runOneSecond(HairDryer *d, UsageRecord h[], int *count) {
    // Delegate cooldown tick to checkSafety() if currently in SAFETY STOP
    if (d->mode == MODE_SAFETY_STOP) {
        checkSafety(d);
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

    // 2. Check safety limits every second
    checkSafety(d);

    // If checkSafety() triggered a safety stop, save the partial session once and exit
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