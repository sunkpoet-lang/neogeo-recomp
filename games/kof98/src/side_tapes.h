// SPDX-License-Identifier: GPL-3.0-only
// Independent native implementation, this port's own.
//
// What each training slot recorded besides the dummy's (P2's) tape, which runtime/training_recordings.h keeps and
// whose cursor, loop and random choice drive playback: the slot's side (Dummy: P1's controls drove P2, as the first
// slice; P1: player 1's own inputs, P2 left to controller 2; Both: both controllers) and, for P1 and Both, player 1's
// tape, a frame for each frame of the dummy's (stored relative to P1's facing: forward/back, not left/right).
#pragma once
#include "../../../runtime/training_recordings.h"
#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace cps2recomp::kof98::training {
struct SideTapes {
    enum Side : uint8_t { Dummy, P1, Both };
    using Tapes = cps2recomp::training::Recordings;
    std::array<std::vector<uint16_t>, Tapes::Slots> p1{};
    std::array<uint8_t, Tapes::Slots> side{};

    static bool Valid(int slot) { return slot >= 0 && slot < int(Tapes::Slots); }
    void Record(int slot, int how) {
        if (!Valid(slot)) return;
        p1[slot].clear();
        side[slot] = uint8_t(how == P1 || how == Both ? how : Dummy);
    }
    void Clear(int slot) { if (Valid(slot)) { p1[slot].clear(); side[slot] = Dummy; } }
    // Player 1's pad this frame, kept beside the dummy tape's frame just captured
    void Push(int slot, uint16_t pad, bool left) {
        if (Valid(slot) && side[slot] != Dummy && p1[slot].size() < Tapes::Limit) p1[slot].push_back(Tapes::Relative(pad, left));
    }
    // Player 1's pad for the dummy tape's frame `at` of `slot`, if the slot recorded player 1
    std::optional<uint16_t> At(int slot, uint32_t at, bool left) const {
        if (!Valid(slot) || side[slot] == Dummy || at >= p1[slot].size()) return {};
        return Tapes::Relative(p1[slot][at], left);
    }
    template <class Ar> void Serialize(Ar& ar) {
        for (auto& tape : p1) ar.BoundedVec(tape, Tapes::Limit);
        ar.Pod(side);
        if (!ar.Saving()) for (auto& tape : p1) for (auto& pad : tape) pad &= 0xff;
    }
    // Each slot's side known, and player 1's tape as long as the dummy's (none for a Dummy slot)
    bool Matches(const Tapes& tapes) const {
        for (int s = 0; s < int(Tapes::Slots); ++s) {
            if (side[s] > Both) return false;
            if (side[s] == Dummy ? !p1[s].empty() : p1[s].size() != tapes.Length(s)) return false;
        }
        return true;
    }
};
} // namespace cps2recomp::kof98::training
