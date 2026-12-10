#ifndef HAIRDRYER_H
#define HAIRDRYER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 50
#define HOT_LIMIT 60
#define FILTER_LIMIT 300
#define COOLDOWN_SECONDS 10
#define MIN_DURATION 1
#define MAX_DURATION 600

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

extern const char *modeNames[];
extern const char *tempNames[];
extern const int tempWatts[];
extern UsageRecord history[MAX_HISTORY];
extern int historyCount;

/* Hadiyanto */
void initDryer(HairDryer *d);
void displayStatus(const HairDryer *d);

/* Zahra */
void setSpeed(HairDryer *d, int speed);
void setTemperature(HairDryer *d, Temperature t);
void cleanFilter(HairDryer *d);

/* Kemal */
void startBlowing(HairDryer *d);
void runOneSecond(HairDryer *d, UsageRecord h[], int *count);
void stopBlowing(HairDryer *d, UsageRecord h[], int *count);

/* Aldwindra */
int readInt(const char *prompt, int min, int max);
SafetyStatus checkSafety(HairDryer *d);
void showHistory(const UsageRecord h[], int count);

#endif