# Tasks

- [x] 1.1 Inspect instructions/current work and specify the three-game extension.
- [x] 1.2 Preserve four reference EXEs and immutable source/toolchain provenance.
- [x] 2.1 Verify native KOF2002 results, human modes and team outcomes.
- [x] 2.2 Independently verify Magic Plus II results and team outcomes.
- [x] 2.3 Independently verify KOF98 results and team outcomes.
- [x] 3.1 Register verified per-game callbacks and extend explicit flow/build gates.
- [x] 3.2 Generalise acceptance recipes without invalidating prior KOF97 receipts.
- [x] 4.1 KOF2002 complete local flow/offline/native acceptance.
- [x] 4.2 Magic Plus II complete local flow/offline/native acceptance.
- [x] 4.3 KOF98 complete local flow/offline/native acceptance.
- [x] 4.4 KOF97 shared-code regression.
- [x] 5.1 Publish local evidence/docs and update shared tasks/handoff, without commit/push/deploy.
## 6. ForkAde base, 27 November 2026 (Claude)
- [x] 6.1 Automatic two-human versus replays and round markers for KOF97, KOF98, KOF2002 and Magic Plus II (runtime/kof_replay.h); training sessions are not recorded.
- [x] 6.2 Rebuild the four with the paced GekkoNet spectator state (tools/patch_gekkonet_neogeo.cmake) and repeat the local acceptance.
- [x] 6.3 Spectators through the tunnel's relay for KOF98, KOF2002 and Magic Plus II (KOF97 checked with KOF95's change).
- [x] 6.4 Hidden characters: the board's own select-screen codes work natively in KOF97 (Orochi Iori, Orochi Leona, Orochi team), KOF98 (Start versions) and KOF2002 (Kusanagi, Orochi team); Magic Plus II already shows six extra characters; KOF98's Omega Rugal, not choosable on the MVS, is opened as the home versions do (hold Start and pick Rugal, games/kof98/src/omega_rugal.h); KOF2002's Omega Rugal stays MVS-only as a secret opponent.
- [x] 6.5 Tests are built with assert on in every build type (they were built with NDEBUG in Release); the KOF98 combo counter now ends a combo whose last hit lands as the dummy leaves hitstun.
