// SPDX-License-Identifier: GPL-3.0-only
#include "../games/kof98/src/side_tapes.h"
#include <cassert>
#include <vector>

using cps2recomp::Archive;
using cps2recomp::kof98::training::SideTapes;
using Tapes = cps2recomp::training::Recordings;

int main() {
    Tapes tapes; SideTapes sides;
    assert(sides.Matches(tapes));                                     // nothing recorded

    // A P1 slot: the dummy's tape (zeros) and player 1's, a frame each
    assert(tapes.Record(0)); sides.Record(0, SideTapes::P1);
    for (uint16_t pad : {0x08, 0x08, 0x40, 0x02}) {                   // right, right, C, down
        const auto before = tapes.Length(0);
        tapes.Capture(0, false);
        if (tapes.Length(0) > before) sides.Push(0, pad, false);
    }
    tapes.Stop();
    assert(sides.Matches(tapes) && sides.p1[0].size() == 4);
    assert(*sides.At(0, 0, false) == 0x08 && *sides.At(0, 2, false) == 0x40);
    assert(*sides.At(0, 0, true) == 0x04);                            // facing the other way: forward is left
    assert(!sides.At(0, 4, false));                                    // past the end
    assert(!sides.At(1, 0, false));                                    // a Dummy slot has no player 1 tape

    // Both: the dummy's tape is controller 2's
    assert(tapes.Record(1)); sides.Record(1, SideTapes::Both);
    tapes.Capture(0x10, false); sides.Push(1, 0x20, false); tapes.Stop();
    assert(sides.Matches(tapes) && sides.side[1] == SideTapes::Both);

    // Saved and loaded with the dummy's tapes, as the training state does
    std::vector<uint8_t> data;
    { Archive save(data, true); tapes.Serialize(save); sides.Serialize(save); assert(save.Ok()); }
    Tapes tapes2; SideTapes sides2;
    { Archive load(data, false); tapes2.Serialize(load); sides2.Serialize(load); assert(load.Complete()); }
    assert(sides2.Matches(tapes2) && sides2.p1[0] == sides.p1[0] && sides2.side == sides.side);

    // A state whose player 1 tape does not match its dummy tape is refused
    sides2.p1[0].pop_back(); assert(!sides2.Matches(tapes2));
    SideTapes bad; bad.side[2] = 7; assert(!bad.Matches(Tapes{}));
    SideTapes stray; stray.p1[2] = {1}; assert(!stray.Matches(Tapes{})); // a Dummy slot with a player 1 tape

    // Clearing a slot, and a new Dummy recording, leave no player 1 tape
    sides.Clear(0); tapes.Clear(0); assert(sides.side[0] == SideTapes::Dummy && sides.p1[0].empty() && sides.Matches(tapes));
    sides.Record(1, SideTapes::Dummy); tapes.Record(1); assert(sides.p1[1].empty() && sides.Matches(tapes));
}
