#include "stdlib.h"
#include "scheme.h"
#include "utils.h"

static void update_bank(const Scheme *s, Bank *bank);
static void update_scheme(Scheme *s, uint8_t *mem);
static uint32_t int_log2(uint32_t val);

static uint32_t int_log2(uint32_t n) {
    uint32_t log = 0;

    if (n >= (1U << 16)) { n >>= 16; log += 16; }
    if (n >= (1U << 8))  { n >>= 8;  log += 8;  }
    if (n >= (1U << 4))  { n >>= 4;  log += 4;  }
    if (n >= (1U << 2))  { n >>= 2;  log += 2;  }
    if (n >= (1U << 1))  {           log += 1;  }

    return log;
}

int init_scheme(Scheme *scheme, uint8_t *mem, size_t size, uint16_t slot_size, uint16_t bank_size, uint16_t base) {
    size = next_power_of_2(size);
    scheme->bank_count = slot_size / bank_size;
    if (scheme->bank_count > 8) {
        LOG(ERROR, "Scheme requires more than the maximum 8 banks");
        return -1;
    }

    scheme->mem_mask = size - 1;
    scheme->slot_mask = bank_size - 1;
    scheme->base_mask = base - 1;
    scheme->shift = int_log2(bank_size);
    update_scheme(scheme, mem);
    return 0;
}

int bind_scheme(Scheme *parent, Scheme *child, uint8_t index) {
    if (index >= parent->bank_count) {
        LOG(ERROR, "Scheme index out of bounds");
        return -1;
    }
    parent->banks[index].scheme = child;
    return 0;
}

uint8_t read_scheme(Scheme* s, uint16_t addr) {
    return s->banks[(addr & s->base_mask) >> s->shift].mem[addr & s->slot_mask];
}

static void update_bank(const Scheme *s, Bank *bank) {
    // update memory pointed to by bank
    bank->mem = s->mem + (bank->reg << s->shift & s->mem_mask);
    if (bank->scheme != NULL)
        update_scheme(bank->scheme, bank->mem);
}

static void update_scheme(Scheme *s, uint8_t *mem) {
    // recalculates bank pointers
    s->mem = mem;
    for (size_t i = 0; i < s->bank_count; i++)
        update_bank(s, &s->banks[i]);
}

void select_bank(Scheme *s, uint8_t index, uint8_t val) {
    Bank *bank = &s->banks[index];
    bank->reg = val;
    update_bank(s, bank);
}