#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS  365
#define STATES 3

enum State {SUNNY, CLOUDY, RAINY};

double P[STATES][STATES] = {

    {0.7, 0.2, 0.1},
    {0.3, 0.4, 0.3},
    {0.2, 0.3, 0.5} // sum 1 for each line -> {prop: sum of all X [P(X)] = 1 }

};


char* switchStateToString ( int state ) {


    switch (state)  {
        
        case SUNNY: {return "SUNNY"; }
        case CLOUDY: {return "CLOUDY"; }
        case RAINY: {return "RAINY"; }
        default: {return "-"; }
    }
    // "-" represents UNKNOWN State (is not a valid state from our enum State)
}

int nextState ( int currentState ) {

    int standardValue = STATES - 1;
    double flagValue = (double) rand() / RAND_MAX;
    double sumFromP = 0;

    for ( int st = 0; st < STATES; st++ ) {
        
        sumFromP += P[currentState][st];
        if (flagValue <= sumFromP) {
            return st;
        }
    }

    return standardValue;
}

void simulateYear ( int count[], int history[] ) {

    int state = SUNNY;
    for (int i = 0; i < DAYS; i++ )  {
        history[i] = state;
        count[state]++;
        state = nextState(state);
    }
}

void printSummary ( int count[]) {

    printf("\n\n Summary \n\n");
    
    double sumOfP = 0.0;
    for ( int i = 0; i < STATES; i++ ) {
        
        double p = (double) count[i] / DAYS * 100;
        sumOfP += p;
        printf("%s  :   %d days (%.3f%%)\n", switchStateToString(i), count[i], p);
    }
    printf("Sum of rates: %.3lf%%\n", sumOfP);
}

void interpretResults (int count[]) {


    double chanceOfRain = (double) count[RAINY] / DAYS;

    if (chanceOfRain > 0.4)
        printf("The climate is predominantly rainy.\n");
    else if (chanceOfRain < 0.2)
        printf("The climate is mostly dry and sunny.\n");
    else 
        printf("The climate is moderate with mixed conditions.\n");

    
}

void printDiagram (int count[]) {

    printf("\n\n Chart \n\n");
    for ( int i = 0; i < STATES; i++ ) {

        int progDiagram = (count[i] * 50) / DAYS;
        printf("%s  :   ", switchStateToString(i));
        for (int prog = 0; prog < progDiagram; prog++ ) 
            printf("#");

        printf("\n"); //newline for every bar
    }
}

void exportCSV ( int history[]) {

    FILE* f  = fopen("weather.csv", "w"); //creates weather.csv -> for data
    fprintf(f, "Day,State\n");
    for (int row = 0; row < DAYS; row++ ) {
        fprintf(f, "%d,%d\n", 1 + row, history[row]);
    }

    fclose(f);

    printf("CSV exported! (Name: weather.csv)\n");

}

void initTime () {

    srand(time(NULL));
    //reset clock
}
int main () {

    initTime();
    int count[STATES] = {0};
    int history[DAYS];
    simulateYear(count, history);
    printSummary(count);
    interpretResults(count);
    printDiagram(count);
    exportCSV(history);

    return 0;
}