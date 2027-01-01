#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSKeyword;
class BGSRefAlias;
class TESObjectREFR;

struct FILE_POS_ROT {
    NiPoint3 pos;  // 0x0
    NiPoint3 rot;  // 0xc
};

namespace TESObjectREFRDef {

class IAliasFunctor {
public:
    virtual ~IAliasFunctor();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &) = 0;
};

class ILinkedReferenceFunctor {
public:
    virtual ~ILinkedReferenceFunctor();
    virtual BSContainer::ForEachResult operator()(BGSKeyword *, TESObjectREFR *) const = 0;
};

}  // namespace TESObjectREFRDef

enum MODEL_STATE {
    MODEL_STATE_UNLOADED,
    MODEL_STATE_QUEUED,
    MODEL_STATE_LOADED,
    MODEL_STATE_CANCELING,
    MODEL_STATE_QUEUED_UNLOAD,
    MODEL_STATE_COUNT,
};

enum EXTRA_FLAGS_ENUM {
    EXTRA_FLAG_BLOCK_ACTIVATE = 1,
    EXTRA_FLAG_BLOCK_PLAYER_ACTIVATE,
    EXTRA_FLAG_BLOCK_LOAD_EVENTS = 4,
    EXTRA_FLAG_BLOCK_ACTIVATE_TEXT = 8,
    EXTRA_FLAG_PLAYER_HAS_TAKEN = 32,
    EXTRA_FLAG_POWER_CONNECTOR_FIXED = 64,
    EXTRA_FLAGS_SHOULD_CLEAR_MASK = 13,
    EXTRA_FLAGS_DO_NOT_CLEAR_MASK = 32,
};
