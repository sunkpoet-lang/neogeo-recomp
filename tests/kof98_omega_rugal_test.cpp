// SPDX-License-Identifier: GPL-3.0-only
#include "../games/kof98/src/omega_rugal.h"
#include <cassert>
#include <cstdint>
#include <map>

struct Board { // the board calls the check uses, on a map of RAM
    std::map<uint32_t, uint8_t> ram; bool running = true;
    bool GameRunning() const { return running; }
    uint8_t Peek8(uint32_t a) const { auto i = ram.find(a); return i == ram.end() ? 0 : i->second; }
    void Poke8(uint32_t a, uint8_t v) { ram[a] = v; }
};

// Player 1 (side 0) or 2 (side 1) has picked these cells; the button held this frame and the one before, Start held
static Board Picked(int side, std::initializer_list<uint8_t> cells, bool held, bool start, bool newPress = false) {
    Board b;
    const uint32_t at = 0x10a84d + 0x11 * side;
    b.ram[at] = uint8_t(cells.size());
    for (int i = 0; i < 3; ++i) b.ram[at + 1 + i] = 0xff;
    int i = 0; for (auto c : cells) b.ram[at + 1 + i++] = c;
    const uint32_t in = side ? 0x10fd9b : 0x10fd95;
    if (held) { b.ram[in] = 0x10; b.ram[in + 1] = 0x10; }
    if (newPress) b.ram[in + 2] = 0x20;
    if (start) b.ram[0x10fdac] = side ? 4 : 1;
    return b;
}

int main() {
    using cps2recomp::kof98::OpenOmegaRugal;
    { auto b = Picked(0, {0x24}, true, true); OpenOmegaRugal(b); assert(b.Peek8(0x10a85a) == 1); }        // first pick
    { auto b = Picked(0, {0x00, 0x02, 0x24}, true, true); b.ram[0x10a85a] = 1; OpenOmegaRugal(b);
      assert(b.Peek8(0x10a85a) == 5); }                                                                  // third, kept
    { auto b = Picked(1, {0x03, 0x24}, true, true); OpenOmegaRugal(b);
      assert(b.Peek8(0x10a86b) == 2 && b.Peek8(0x10a85a) == 0); }                                       // player 2
    { auto b = Picked(0, {0x24}, true, false); OpenOmegaRugal(b); assert(b.Peek8(0x10a85a) == 0); }        // no Start
    { auto b = Picked(0, {0x24}, false, true); OpenOmegaRugal(b); assert(b.Peek8(0x10a85a) == 0); }        // let go
    { auto b = Picked(0, {0x24}, true, true, true); OpenOmegaRugal(b); assert(b.Peek8(0x10a85a) == 0); }   // next pick
    { auto b = Picked(0, {0x04}, true, true); OpenOmegaRugal(b); assert(b.Peek8(0x10a85a) == 0); }         // not Rugal
    { auto b = Picked(1, {0x24}, true, true); b.ram[0x10fdac] = 1; OpenOmegaRugal(b);
      assert(b.Peek8(0x10a86b) == 0); }                                                                  // P1's Start
    { auto b = Picked(0, {0x24}, true, true); b.running = false; OpenOmegaRugal(b); assert(b.Peek8(0x10a85a) == 0); }
    { Board b; OpenOmegaRugal(b); assert(b.ram.size() == 0 || b.Peek8(0x10a85a) == 0); }                // no picks
}
