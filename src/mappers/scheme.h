#pragma once

#include <stdint.h>
#include <stddef.h>


typedef struct Bank {
    uint8_t *mem;
    uint8_t reg;
    struct Scheme *scheme;
} Bank;

typedef struct Scheme {
    uint8_t *mem;
    Bank banks[8];
    uint8_t bank_count;
    uint16_t slot_mask;
    uint16_t base_mask;
    uint8_t shift;
    size_t mem_mask;
} Scheme;

int init_scheme(Scheme *scheme, uint8_t *mem, size_t size, uint16_t slot_size, uint16_t bank_size, uint16_t base);
int bind_scheme(Scheme *parent, Scheme *child, uint8_t index);
void select_bank(Scheme *s, uint8_t index, uint8_t val);
uint8_t read_scheme(Scheme* s, uint16_t addr);