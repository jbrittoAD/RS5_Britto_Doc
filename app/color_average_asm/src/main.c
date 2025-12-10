#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb_t;

#ifdef __riscv
extern void avg_sum_div3_asm(const rgb_t *src, uint8_t *dst, size_t count);
extern void avg_div_each_asm(const rgb_t *src, uint8_t *dst, size_t count);
#else
/* Implementações de fallback para rodar os testes no host. */
static void avg_sum_div3_asm(const rgb_t *src, uint8_t *dst, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        const uint16_t sum = (uint16_t)src[i].r + (uint16_t)src[i].g + (uint16_t)src[i].b;
        dst[i] = (uint8_t)(sum / 3u);
    }
}

static void avg_div_each_asm(const rgb_t *src, uint8_t *dst, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        dst[i] = (uint8_t)((src[i].r / 3u) + (src[i].g / 3u) + (src[i].b / 3u));
    }
}
#endif

static const rgb_t image[] = {
    {255, 0,   0  },  /* vermelho puro */
    {0,   255, 0  },  /* verde puro */
    {0,   0,   255},  /* azul puro */
    {12,  34,  56 },  /* valores baixos */
    {120, 130, 140}   /* valores médios */
};

enum { PIXEL_COUNT = sizeof(image) / sizeof(image[0]) };

static void print_values(const char *label, const uint8_t *values, size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; ++i) {
        printf(" %u", values[i]);
    }
    printf("\n");
}

int main(void) {
    uint8_t out_sum_div3[PIXEL_COUNT];
    uint8_t out_div_each[PIXEL_COUNT];

    avg_sum_div3_asm(image, out_sum_div3, PIXEL_COUNT);
    avg_div_each_asm(image, out_div_each, PIXEL_COUNT);

    printf("Processamento ASM de %zu pixels\n", (size_t)PIXEL_COUNT);
    print_values("ASM 1) (R+G+B)/3", out_sum_div3, PIXEL_COUNT);
    print_values("ASM 2) R/3 + G/3 + B/3", out_div_each, PIXEL_COUNT);

    return 0;
}
