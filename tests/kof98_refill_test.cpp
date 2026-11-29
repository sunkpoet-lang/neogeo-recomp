// SPDX-License-Identifier: GPL-3.0-only
#include "../games/kof98/src/refill.h"
#include <cassert>
#include <cstdint>
#include <map>

struct Board { // the board calls the refills use, on a map of RAM
    std::map<uint32_t, uint8_t> ram;
    uint8_t Peek8(uint32_t a) const { auto i = ram.find(a); return i == ram.end() ? 0 : i->second; }
    void Poke8(uint32_t a, uint8_t v) { ram[a] = v; }
};
constexpr uint32_t HP1 = 0x108239, HP2 = 0x108439, POW1 = 0x1081e8, POW2 = 0x1083e8, HIT_ON_P1 = 0x1082b0, HIT_ON_P2 = 0x1084b0;

static Board Hurt(uint8_t hp1, uint8_t hp2, uint8_t pow1 = 0, uint8_t pow2 = 0) {
    Board b; b.ram[HP1] = hp1; b.ram[HP2] = hp2; b.ram[POW1] = pow1; b.ram[POW2] = pow2; return b;
}

int main() {
    using cps2recomp::kof98::training::Refill;
    { auto b = Hurt(0x30, 0x40); Refill(b, 1, 0, 0, 0); assert(b.Peek8(HP1) == 0x67 && b.Peek8(HP2) == 0x67); }  // always full
    { auto b = Hurt(0x30, 0x40); Refill(b, 1, 0, 1, 0); assert(b.Peek8(HP1) == 0x67 && b.Peek8(HP2) == 0x40); }  // P1 only
    { auto b = Hurt(0x30, 0x40); Refill(b, 1, 0, 2, 0); assert(b.Peek8(HP1) == 0x30 && b.Peek8(HP2) == 0x67); }  // P2 only
    { auto b = Hurt(0x30, 0x40); Refill(b, 2, 0, 0, 0); assert(b.Peek8(HP1) == 0x34 && b.Peek8(HP2) == 0x44); }  // normal: 4
    { auto b = Hurt(0x30, 0x40); Refill(b, 2, 0, 0, 1); assert(b.Peek8(HP1) == 0x67 && b.Peek8(HP2) == 0x67); }  // instant
    { auto b = Hurt(0x30, 0x40); Refill(b, 2, 0, 0, 2); assert(b.Peek8(HP1) == 0x38); }                           // fast: 8
    { auto b = Hurt(0x30, 0x40); Refill(b, 2, 0, 0, 3); assert(b.Peek8(HP1) == 0x31); }                           // slow: 1
    { auto b = Hurt(0x65, 0x40); Refill(b, 2, 0, 0, 0); assert(b.Peek8(HP1) == 0x67); }                           // capped
    { auto b = Hurt(0x30, 0x40); b.ram[HIT_ON_P2] = 2; Refill(b, 2, 0, 0, 0);
      assert(b.Peek8(HP2) == 0x40 && b.Peek8(HP1) == 0x34); }                                                      // in a combo
    { auto b = Hurt(0x30, 0x40); b.ram[HIT_ON_P1] = 1; Refill(b, 2, 0, 0, 0); assert(b.Peek8(HP1) == 0x30); }
    { auto b = Hurt(0, 0x40); Refill(b, 1, 0, 0, 0); assert(b.Peek8(HP1) == 0); }                                 // KO'd: left
    { auto b = Hurt(0x30, 0x40, 0x10, 0x7e); Refill(b, 0, 1, 0, 0); assert(b.Peek8(POW1) == 0x80 && b.Peek8(POW2) == 0x80); }
    { auto b = Hurt(0x30, 0x40, 0x10, 0x7e); Refill(b, 0, 2, 0, 0); assert(b.Peek8(POW1) == 0x14 && b.Peek8(POW2) == 0x80); }
    { auto b = Hurt(0x30, 0x40, 0x10, 0x7e); Refill(b, 0, 2, 2, 0); assert(b.Peek8(POW1) == 0x10 && b.Peek8(POW2) == 0x80); }
    { auto b = Hurt(0x30, 0x40, 0x10, 0x10); Refill(b, 0, 0, 0, 0); assert(b.Peek8(HP1) == 0x30 && b.Peek8(POW1) == 0x10); } // off
}
