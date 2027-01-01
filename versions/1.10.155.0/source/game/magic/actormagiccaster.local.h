#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsmallarray.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTempEffect;
class ReferenceEffectController;

namespace SourceActionMap {

struct ActionCollection {
    DEFAULT_OBJECT eCastAction;  // 0x0
    DEFAULT_OBJECT eReadyAction;  // 0x4
    DEFAULT_OBJECT eReleaseAction;  // 0x8
    DEFAULT_OBJECT eInterruptAction;  // 0xc
};

}  // namespace SourceActionMap

namespace `anonymous-namespace' {

class ClearControllerEnchantmentEffectsVisitor {
public:
    ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController *);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    ReferenceEffectController * pController;  // 0x0
};

class ReticuleController {
public:
    ReticuleController();
    void Add(MagicSystem::CastingSource);
    void Remove(MagicSystem::CastingSource);
    bool CheckUpdate(MagicSystem::CastingSource);
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
private:
    BSTSmallArray<MagicSystem::CastingSource, 1> DataA;  // 0x0
    unsigned __int64 uiNextUpdate;  // 0x18
};

}  // namespace `anonymous-namespace'
