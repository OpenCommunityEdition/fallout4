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
    DEFAULT_OBJECT eCastAction;
    DEFAULT_OBJECT eReadyAction;
    DEFAULT_OBJECT eReleaseAction;
    DEFAULT_OBJECT eInterruptAction;
};

}  // namespace SourceActionMap

namespace {

class ClearControllerEnchantmentEffectsVisitor {
public:
    ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController *);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    ReferenceEffectController *pController;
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
    BSTSmallArray<MagicSystem::CastingSource, 1> DataA;
    unsigned __int64 uiNextUpdate;
};

}  // namespace
