// SPDX-License-Identifier: GPL-3.0-only
// Independent native implementation. KOF98 RAM facts, read on the board in this port: each side's member select
// keeps a pick count (0x10a84d for player 1, 0x10a85e for player 2) and the cells picked in order after it (0xff:
// not picked yet); Rugal is cell 0x24; a byte per side (0x10a85a, 0x10a86b) has a bit per pick for its alternate
// version, which the game adds when Start is held as the pick is made (it never clears one), except for Rugal on the
// MVS. With the bit set for a Rugal pick the fight has Omega Rugal (the address as TCRF documents it). The game
// takes a pick the frame after the button goes down. The BIOS's input bytes: 0x10fd95/0x10fd96 a player's buttons
// the frame before and now, 0x10fd97 the newly pressed ones (player 2: 0x10fd9b-0x10fd9d), 0x10fdac Start held
// (bit 0 player 1, bit 2 player 2).
//
// Opens Omega Rugal as the home versions do: hold Start and pick Rugal with any button. Called before each frame,
// on the RAM the frame before left, and keeping nothing of its own: the side's last pick is Rugal, its picks are not
// confirmed yet, Start is held and the button that picked him is still down with none newly pressed (a new press is
// the next pick). Not covered: a button tapped for a single frame; Rugal picked without Start and Start pressed while
// that button is still held gives Omega Rugal too.
#pragma once
#include <cstdint>

namespace cps2recomp::kof98 {
constexpr uint8_t kRugalCell = 0x24;

template <class Board> void OpenOmegaRugal(Board& b) {
    if (!b.GameRunning()) return;
    for (int side = 0; side < 2; ++side) {
        const uint32_t at = 0x10a84d + 0x11 * side;
        const uint8_t count = b.Peek8(at);
        if (count == 0 || count > 3 || b.Peek8(at + count) != kRugalCell) continue;
        const uint32_t in = side ? 0x10fd9b : 0x10fd95;
        const bool held = (b.Peek8(in) & b.Peek8(in + 1) & 0xf0) != 0 && (b.Peek8(in + 2) & 0xf0) == 0;
        const bool start = (b.Peek8(0x10fdac) & (side ? 4 : 1)) != 0;
        if (!held || !start) continue;
        const uint32_t mask = 0x10a85a + 0x11 * side;
        b.Poke8(mask, uint8_t(b.Peek8(mask) | (1u << (count - 1))));
    }
}
} // namespace cps2recomp::kof98
