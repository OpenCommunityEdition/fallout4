#pragma once
#include "bscore/bscoretypes.h"
#include "game/magic/activeeffect.h"

class NiAVObject;
class ReferenceEffect;

namespace {

class AttachLightHitEffectVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    AttachLightHitEffectVisitor(NiAVObject *);
    NiAVObject *QNode();
    bool QAllAttached() const;
    virtual BSContainer::ForEachResult operator()(ReferenceEffect &);
private:
    NiAVObject *pRoot;
    NiAVObject *pNode;
    bool bAllAttached;
};

}  // namespace
