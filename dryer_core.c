#include "hairdryer.h"

const char *modeNames[] = {
    "Off", "Ready", "Blowing", "Safety stop"
};

const char *tempNames[] = {
    "Cool", "Warm", "Hot"
};

const int tempWatts[] = {
    100, 1000, 1800
};

UsageRecord history[MAX_HISTORY];
int historyCount = 0;

void initDryer(HairDryer *d) {
    if (d == NULL) {
        return;
    }
    snprintf(d->name, sizeof(d->name), "Group 10 Hair Dryer");
    d->mode = MODE_READY;
    d->speed = 1;
    d->temp = TEMP_WARM;
    d->powerWatt = tempWatts[TEMP_WARM];
    d->remainingTime = 0;
    d->sessionTime = 0;
    d->hotSeconds = 0;
    d->cooldownLeft = 0;
    d->totalUse = 0;
    d->safety = SAFE_OK;
}

void displayStatus(const HairDryer *d) {
    if (d == NULL) {
        return;
    }

    printf("\n========================================\n");
    printf(" %s - Status\n", d->name);
    printf("========================================\n");
    printf(" Mode         : %s\n", modeNames[d->mode]);
    printf(" Speed        : %d\n", d->speed);
    printf(" Temperature  : %s (%d W)\n", tempNames[d->temp], d->powerWatt);
    printf(" Time Left    : %d s (Session: %d s)\n", d->remainingTime, d->sessionTime);
    printf(" Hot Streak   : %d / %d s\n", d->hotSeconds, HOT_LIMIT);
    printf(" Filter Usage : %d / %d s\n", d->totalUse, FILTER_LIMIT);

    if (d->mode == MODE_SAFETY_STOP) {
        if (d->safety == SAFE_OVERHEAT) {
            printf(" Safety Alert : OVERHEAT (Cooldown left: %d s)\n", d->cooldownLeft);
        } else if (d->safety == SAFE_FILTER) {
            printf(" Safety Alert : FILTER CLOGGED (Choose 8 to clean filter)\n");
        }
    }

    printf("----------------------------------------\n");
    printf(" Menu:\n");
    printf("  1. Power on\n");
    printf("  2. Speed (1-2)\n");
    printf("  3. Temperature (1=Cool, 2=Warm, 3=Hot)\n");
    printf("  4. Start\n");
    printf("  5. Cool shot\n");
    printf("  6. Run one second (Enter)\n");
    printf("  7. Stop\n");
    printf("  8. Clean filter\n");
    printf("  9. History\n");
    printf("  0. Power off\n");
    printf("========================================\n");
}