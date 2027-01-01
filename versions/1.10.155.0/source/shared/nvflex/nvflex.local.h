#pragma once
#include "bscore/bssemaphore.h"
#include "bscore/bsthread.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class TESObjectCELL;

namespace NVFlex {

struct SpawnDebrisEvent {
    TESObjectCELL * cell;  // 0x0
    float force;  // 0x8
    float decalSize;  // 0xc
    const char * nifName;  // 0x10
    BSFixedString matName;  // 0x18
    const char * collideeName;  // 0x20
    NiPoint3 hitLoc;  // 0x28
    NiPoint3 n;  // 0x34
};

struct SpawnExplosionEvent {
    TESObjectCELL * cell;  // 0x0
    const char * weapName;  // 0x8
    NiPoint3 position;  // 0x10
    float radius;  // 0x1c
    float strength;  // 0x20
    float bias;  // 0x24
    float lifetime;  // 0x28
};

struct SpawnCreatureEvent {
    TESObjectCELL * cell;  // 0x0
    const char * creatureName;  // 0x8
    NiPoint3 origin;  // 0x10
    NiPoint3 velocity;  // 0x1c
};

class FlexThread : public BSThread {
public:
    FlexThread();
    virtual unsigned int ThreadProc();
    bool exit;  // 0x50
    bool workBegun;  // 0x51
    BSSemaphore workReady;  // 0x58
    BSSemaphore workFinished;  // 0x60
};

}  // namespace NVFlex
