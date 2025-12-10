#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb_t;

static const rgb_t image[] = {
    {255, 0,   0  },  /* vermelho puro */
    {0,   255, 0  },  /* verde puro */
    {0,   0,   255},  /* azul puro */
    {12,  34,  56 },  /* valores baixos */
    {120, 130, 140}   /* valores médios */
};

enum { PIXEL_COUNT = sizeof(image) / sizeof(image[0]) };

static uint8_t avg_sum_div3(const rgb_t *p) {
    const uint16_t sum = (uint16_t)p->r + (uint16_t)p->g + (uint16_t)p->b;
    return (uint8_t)(sum / 3u);
}

static uint8_t avg_div_each(const rgb_t *p) {
    return (uint8_t)((p->r / 3u) + (p->g / 3u) + (p->b / 3u));
}

static void apply_sum_div3(const rgb_t *src, uint8_t *dst, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        dst[i] = avg_sum_div3(&src[i]);
    }
}

static void apply_div_each(const rgb_t *src, uint8_t *dst, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        dst[i] = avg_div_each(&src[i]);
    }
}

static void print_values(const char *label, const uint8_t *values, size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; ++i) {
        printf(" %u", values[i]);
    }
    printf("\n");
}

int main(void) {
    const size_t pixel_count = PIXEL_COUNT;
    uint8_t out_sum_div3[PIXEL_COUNT];
    uint8_t out_div_each[PIXEL_COUNT];

    apply_sum_div3(image, out_sum_div3, pixel_count);
    apply_div_each(image, out_div_each, pixel_count);

    printf("Processamento de %zu pixels\n", pixel_count);
    print_values("1) (R+G+B)/3", out_sum_div3, pixel_count);
    print_values("2) R/3 + G/3 + B/3", out_div_each, pixel_count);

    return 0;
}
