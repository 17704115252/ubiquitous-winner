#include "filters.h"

void lowpass_init(lowpass_filter_t *f, float alpha)
{
    f->y = 0.0f;
    f->alpha = alpha;
    f->ready = 0;
}

float lowpass_update(lowpass_filter_t *f, float x)
{
    if (!f->ready) {
        f->y = x;
        f->ready = 1;
    } else {
        f->y += f->alpha * (x - f->y);
    }
    return f->y;
}

void feature_window_init(feature_window_t *w)
{
    size_t i;
    w->sum = 0.0f;
    w->sum_sq = 0.0f;
    w->index = 0U;
    w->count = 0U;
    for (i = 0U; i < 64U; ++i) {
        w->buf[i] = 0.0f;
    }
}

void feature_window_push(feature_window_t *w, float x)
{
    float old = w->buf[w->index];

    if (w->count < 64U) {
        w->count++;
    } else {
        w->sum -= old;
        w->sum_sq -= old * old;
    }

    w->buf[w->index] = x;
    w->sum += x;
    w->sum_sq += x * x;
    w->index = (w->index + 1U) % 64U;
}

float feature_window_mean(const feature_window_t *w)
{
    if (w->count == 0U) {
        return 0.0f;
    }
    return w->sum / (float)w->count;
}

float feature_window_var(const feature_window_t *w)
{
    float mean;
    float second;

    if (w->count < 2U) {
        return 0.0f;
    }

    mean = feature_window_mean(w);
    second = w->sum_sq / (float)w->count;
    return second - mean * mean;
}
