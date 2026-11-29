// SPDX-License-Identifier: GPL-3.0-only
#include "../../../runtime/neogeo_game.h"
#include "../../../machine/neogeo.h"
#include "match_score.h"
#include "../../../runtime/kof_replay.h"
#include "training.h"
#include "omega_rugal.h"
namespace cps2recomp {
void RegisterGame() {
    TheNeoGeoGame().onlineMatchScore = kof98::ReadMatchScore<NeoGeo>;
    TheNeoGeoGame().replayVersus = kof::ReplayVersus<NeoGeo>;
    TheNeoGeoGame().replayClock = kof::ReplayClock<0x10a83a, NeoGeo>;
    kof98::training::Register();
    // Omega Rugal before whatever the training writes ahead of each frame (the RAM the frame before left)
    static void (*training)(NeoGeo&) = TheNeoGeoGame().beforeFrame;
    TheNeoGeoGame().beforeFrame = [](NeoGeo& board) { kof98::OpenOmegaRugal(board); if (training) training(board); };
}
} // namespace cps2recomp
