// SPDX-License-Identifier: GPL-3.0-only
// Independent native implementation. KOF98 RAM facts as peon2's fbneo-training-mode kof98 script documents them
// (health 0x108239/0x108439, 0x68 at most, refilled to 0x67; power gauge 0x1081e8/0x1083e8, 0x80 full; each side's
// combo counter on the other, 0x1084b0 and 0x1082b0); the logic is this port's own.
//
// The training's health and meter refills, a frame at a time, for either player or both:
//   health  Off, Always full, After combo (a side out of hitstun, its attacker's counter on it at 0, fills up)
//   meter   Off, Always full, Fill up
//   side    Both, P1, P2
//   speed   points a frame for the after-combo refill and the meter's fill up: Normal 4 (the first slice's), Instant,
//           Fast 8, Slow 1
//   cap     the health the refills fill up to: Full (0x67), 75%, 50%, 25%, 10%; a side above it is brought down to it
// and, in Advanced only (read in this port's RAM: each fighter's mode 0x1082d5/0x1084d5, 0 Advanced, 1 Extra), the
// stocks (0x1082e3/0x1084e3, three at most) kept full and an activated MAX (A+B+C: the flag 0x10 in 0x1081ed/0x1083ed,
// its timer the word at 0x1081ea/0x1083ea, from 0x4000 down) kept from running out. fbneo-training-mode's kof98
// script writes MAX at other offsets (+4 and +8 from the gauge); this port's own reading is used.
#pragma once
#include <cstdint>

namespace cps2recomp::kof98::training {
inline int RefillStep(int choice) {
    constexpr int steps[] = {4, 0x80, 8, 1};
    return steps[choice >= 0 && choice < 4 ? choice : 0];
}

inline uint8_t HealthCap(int choice) {
    constexpr uint8_t caps[] = {0x67, 0x67 * 3 / 4, 0x67 / 2, 0x67 / 4, 0x67 / 10};
    return caps[choice >= 0 && choice < 5 ? choice : 0];
}

template <class Board> void Refill(Board& b, int health, int meter, int side, int speed, int cap = 0) {
    const int step = RefillStep(speed);
    const uint8_t top = HealthCap(cap);
    for (int p = 0; p < 2; ++p) {
        if (side != 0 && side != p + 1) continue;
        const uint32_t at = p ? 0x108439u : 0x108239u;
        const uint8_t hp = b.Peek8(at);
        if (health == 1 && hp > 0 && hp <= 0x68) b.Poke8(at, top);
        if (health == 2 && hp > 0 && b.Peek8(p ? 0x1084b0u : 0x1082b0u) == 0) {
            if (hp > top && hp <= 0x68) b.Poke8(at, top);
            else if (hp < top) b.Poke8(at, uint8_t(hp + step > top ? top : hp + step));
        }
        const uint32_t pow = p ? 0x1083e8u : 0x1081e8u;
        const uint8_t now = b.Peek8(pow);
        if (meter == 1) b.Poke8(pow, 0x80);
        if (meter == 2 && now < 0x80) b.Poke8(pow, uint8_t(now + step > 0x80 ? 0x80 : now + step)); // (the game takes a full gauge as it would)
    }
}
template <class Board> void Stocks(Board& b, bool full, bool keepMax, int side) {
    for (int p = 0; p < 2; ++p) {
        if (side != 0 && side != p + 1) continue;
        const uint32_t base = p ? 0x108200u : 0x108000u;
        if (b.Peek8(base + 0x2d5) != 0) continue; // (Extra: no stocks)
        if (full) b.Poke8(base + 0x2e3, 3);
        if (keepMax && (b.Peek8(base + 0x1ed) & 0x10)) { b.Poke8(base + 0x1ea, 0x40); b.Poke8(base + 0x1eb, 0x00); }
    }
}
} // namespace cps2recomp::kof98::training
