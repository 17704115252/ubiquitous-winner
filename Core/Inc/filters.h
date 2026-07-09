#ifndef FILTERS_H
#define FILTERS_H

#include <stddef.h>

typedef struct {
    float y;
    float alpha;
    int ready;
} lowpass_filter_t;

typedef struct {
    float sum;
    float sum_sq;
    float buf[64];
    size_t index;
    size_t count;
} feature_window_t;

void lowpass_init(lowpass_filter_t *f, float alpha);
float lowpass_update(lowpass_filter_t *f, float x);

void feature_window_init(feature_window_t *w);
void feature_window_push(feature_window_t *w, float x);
float feature_window_mean(const feature_window_t *w);
float feature_window_var(const feature_window_t *w);

#endif
