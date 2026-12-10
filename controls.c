/*
Name: Zahra Anindya
NPM: 2606780150
Assignment: PA - Final Project
Description: Functions for hair dryer speed, temperature control, and filter cleaning.
*/

#include <stdio.h>
#include "hairdryer.h"

// Function to set the speed of the hair dryer
void setSpeed(HairDryer *d, int speed) {

    // Check whether the dryer is READY or BLOWING
    if (d->mode != MODE_READY &&
        d->mode != MODE_BLOWING) {

        printf("Cannot change speed right now!\n");
        return;
    }

    // Check whether the selected speed is valid
    if (speed != 1 && speed != 2) {

        printf("Invalid speed! Choose 1 or 2.\n");
        return;
    }

    // Update the fan speed
    d->speed = speed;

    printf("\nFan speed successfully changed!\n");

    if (speed == 1) {
        printf("Current Speed: LOW\n");
    } else {
        printf("Current Speed: HIGH\n");
    }
}

// Function to set the temperature of the hair dryer
void setTemperature(HairDryer *d, Temperature t) {

    // Only allow temperature changes in READY or BLOWING
    if (d->mode != MODE_READY &&
        d->mode != MODE_BLOWING) {

        printf("Cannot change temperature right now!\n");
        return;
    }

    // Check the selected temperature
    switch (t) {

        case TEMP_COOL:
            d->temp = TEMP_COOL;
            d->powerWatt = 100;
            printf("\nTemperature changed to COOL.\n");
            printf("Power consumption: 100 W\n");
            break;

        case TEMP_WARM:
            d->temp = TEMP_WARM;
            d->powerWatt = 1000;
            printf("\nTemperature changed to WARM.\n");
            printf("Power consumption: 1000 W\n");
            break;

        case TEMP_HOT:
            d->temp = TEMP_HOT;
            d->powerWatt = 1800;
            printf("\nTemperature changed to HOT.\n");
            printf("Power consumption: 1800 W\n");
            break;

        default:
            printf("Invalid temperature!\n");
            return;
    }
printf("Temperature setting updated successfully!\n"); 
} 


// Function to clean the filter of the hair dryer
void cleanFilter(HairDryer *d) {

    // Check whether cleaning is allowed
    if (d->mode != MODE_READY &&
        d->mode != MODE_SAFETY_STOP) {

        printf("\nCannot clean filter while blowing!\n");
        return;
    }

    // Reset the filter usage
    d->totalUse = 0;

    // Clear filter safety only
    if (d->safety == SAFE_FILTER) {

        d->safety = SAFE_OK;
        d->mode = MODE_READY;

        printf("\nFilter safety condition cleared.\n");
    }

    printf("\n================================\n");
    printf("       FILTER CLEANING\n");
    printf("================================\n");

    printf("Filter successfully cleaned!\n");
    printf("Filter usage: 0 seconds\n");

    if (d->safety == SAFE_OVERHEAT) {
        printf("Warning: Overheat cooldown is still active.\n");
        printf("Status: SAFETY STOP\n");
    } else {
        printf("Status: READY\n");
    }
}
