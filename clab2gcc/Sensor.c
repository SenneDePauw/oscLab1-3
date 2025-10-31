#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // voor sleep()

#define FREQUENCY 1
#define MAX_TEMP 35
#define MIN_TEMP -10

int main(void)
{
    srand(time(NULL));

    while (1)
    {

        float temp = MIN_TEMP + ((float)rand() / RAND_MAX) * (MAX_TEMP - MIN_TEMP);
        time_t now = time(NULL);
        struct tm *local = localtime(&now);
        
        printf("Temperature = %1.2f @ %s", temp, asctime(local));
      fflush(stdout);  // Zorgt dat het direct op het scherm verschijnt
        sleep(FREQUENCY); // wacht de ingestelde frequentie (in seconden)
    }

    return 0;
}

