#include "mapper.h"

static uint8_t read_PRG(Mapper *mapper, uint16_t address);
static void write_ROM(Mapper *mapper, uint16_t address, uint8_t value);

int load_NSF31(Mapper *mapper) {
    // Mapper #2
    mapper->read_PRG = read_PRG;
    mapper->write_ROM = write_ROM;
    // last bank offset
    mapper->PRG_ptrs[7] = mapper->PRG_ROM + mapper->PRG_size - 0x1000;
    return 0;
}

static void write_ROM(Mapper* mapper, uint16_t addr, uint8_t val) {
    if((addr & 0xf000) == 0x5000)
        mapper->PRG_ptrs[addr & 7] = mapper->PRG_ROM + (val * 0x1000 & mapper->clamp);
}

static uint8_t read_PRG(Mapper* mapper, uint16_t addr) {
    return mapper->PRG_ptrs[addr >> 12 & 7][addr & 0xfff];
}
