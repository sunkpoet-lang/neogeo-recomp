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
#pragma once
#include <cstdint>

namespace cps2recomp::kof98::training {
inline int RefillStep(int choice) {
    constexpr int steps[] = {4, 0x80, 8, 1};
    return steps[choice >= 0 && choice < 4 ? choice : 0];
}

template <class Board> void Refill(Board& b, int health, int meter, int side, int speed) {
    const int step = RefillStep(speed);
    for (int p = 0; p < 2; ++p) {
        if (side != 0 && side != p + 1) continue;
        const uint32_t at = p ? 0x108439u : 0x108239u;
        const uint8_t hp = b.Peek8(at);
        if (health == 1 && hp > 0 && hp <= 0x68) b.Poke8(at, 0x67);
        if (health == 2 && hp > 0 && hp < 0x67 && b.Peek8(p ? 0x1084b0u : 0x1082b0u) == 0)
            b.Poke8(at, uint8_t(hp + step > 0x67 ? 0x67 : hp + step));
        const uint32_t pow = p ? 0x1083e8u : 0x1081e8u;
        const uint8_t now = b.Peek8(pow);
        if (meter == 1) b.Poke8(pow, 0x80);
        if (meter == 2 && now < 0x80) b.Poke8(pow, uint8_t(now + step > 0x80 ? 0x80 : now + step)); // (the game takes a full gauge as it would)
    }
}
} // namespace cps2recomp::kof98::training
