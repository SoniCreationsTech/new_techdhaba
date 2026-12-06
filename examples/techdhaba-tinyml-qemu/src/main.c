#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#ifdef __ZEPHYR__
#include <zephyr/sys/printk.h>
#define report printk
#else
#include <stdio.h>
#define report printf
#endif

#include "model.h"

#define WINDOW_SIZE 16

static void extract_features(const int16_t samples[WINDOW_SIZE], int output[2])
{
    int sum = 0;
    int deviation = 0;
    int step = 0;

    for (int i = 0; i < WINDOW_SIZE; ++i) {
        sum += samples[i];
    }

    /* Match Python floor division for negative means too. */
    int mean = sum / WINDOW_SIZE;
    if (sum % WINDOW_SIZE < 0) {
        --mean;
    }

    for (int i = 0; i < WINDOW_SIZE; ++i) {
        deviation += abs(samples[i] - mean);
    }
    for (int i = 1; i < WINDOW_SIZE; ++i) {
        step += abs(samples[i] - samples[i - 1]);
    }

    output[0] = deviation / WINDOW_SIZE;
    output[1] = step / (WINDOW_SIZE - 1);
}

static int64_t squared_distance(const int features[2], const int center[2])
{
    int64_t x = features[0] - center[0];
    int64_t y = features[1] - center[1];

    return x * x + y * y;
}

int main(void)
{
    static const struct {
        const char *name;
        int16_t samples[WINDOW_SIZE];
        bool expected_unusual;
    } examples[] = {
        { "steady",
          { 998, 1011, 1025, 1013, 1001, 987, 976, 988,
            1002, 1013, 1024, 1010, 997, 989, 977, 989 }, false },
        { "strong vibration",
          { 1001, 1037, 1076, 1039, 998, 962, 925, 963,
            999, 1036, 1074, 1040, 1003, 964, 924, 961 }, true },
    };
    int failures = 0;

    report("TechDhaba TinyML motor demo [SIMULATED]\n");
    for (unsigned int i = 0; i < sizeof(examples) / sizeof(examples[0]); ++i) {
        int features[2];

        extract_features(examples[i].samples, features);
        bool unusual = squared_distance(features, unusual_center) <
                       squared_distance(features, normal_center);
        bool correct = unusual == examples[i].expected_unusual;
        failures += !correct;
        report("%s | features=(%d,%d) | %s | virtual LED %s | %s\n",
               examples[i].name, features[0], features[1],
               unusual ? "UNUSUAL" : "NORMAL", unusual ? "ON" : "OFF",
               correct ? "PASS" : "FAIL");
    }
    report("Demo self-check: %s\n", failures == 0 ? "PASS" : "FAIL");
    return failures != 0;
}
