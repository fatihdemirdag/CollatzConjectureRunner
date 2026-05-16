#include <stdio.h>
#include <time.h>
#include <omp.h>

typedef unsigned __int128 uint128;

unsigned long long globalMaxHop = 0;
uint128 globalMaxHopNum = 0;

void printU128(uint128 n) {
    char buffer[40];
    int i = 0;
    if (n == 0) { printf("0"); return; }
    while (n > 0) { buffer[i++] = (char)(n % 10) + '0'; n /= 10; }
    while (i--) { putchar(buffer[i]); }
}


void report_record(int id, unsigned long long hop, uint128 checkNum) {
#pragma omp critical (UpdateGlobalRecord)
    {
        if (hop > globalMaxHop) {
            globalMaxHop = hop;
            globalMaxHopNum = checkNum;

            time_t rawTime;
            struct tm *timeInfo;
            char timeBuffer[20];
            time(&rawTime);
            timeInfo = localtime(&rawTime);
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);

            // Single line reporting format
            printf("[%s] [Thread %2d] NEW RECORD: %llu hops | Num: ", timeBuffer, id, globalMaxHop);
            printU128(globalMaxHopNum);
            printf("\n");
        }
    }
}



void tryThread(int id, uint128 checkNum, uint128 limit, int skip) {
    do {
        uint128 temp = checkNum;
        unsigned long long hop = 0;

        while (temp >= checkNum) {
            if ((temp & 1) == 1) {
                temp = (temp << 1) + temp;
                temp++;
            }
            else
                temp >>= 1;

            hop++;

            if (hop > globalMaxHop) {
                report_record(id, hop, checkNum);
            }
        }
        checkNum += skip;
    } while (checkNum < limit);
}

int main(void) {
    int ctx_threads = 32;
    uint128 checkNum = 1;
    checkNum <<= 69;
    checkNum |= 1;

    uint128 limit = 1;
    limit <<= 70;

    printf("Starting to check from ");
    printU128(checkNum);
    printf(" to ");
    printU128(limit);
    printf("\n\n");
    printf("Starting parallel threads...\n");

    omp_set_num_threads(ctx_threads);

    #pragma omp parallel for firstprivate(checkNum, limit)
    for (int i = 0; i < ctx_threads; i++) {
        tryThread(i + 1, checkNum + (2 * i), limit, ctx_threads * 2);
    }

    time_t rawTime;
    struct tm *timeInfo;
    char timeBuffer[20];
    time(&rawTime);
    timeInfo = localtime(&rawTime);
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);

    printf("\n[%s] Execution finished. Ultimate Max Hop: %llu\n", timeBuffer, globalMaxHop);
    return 0;
}