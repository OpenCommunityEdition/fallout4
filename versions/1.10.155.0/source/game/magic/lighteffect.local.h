#pragma once
#include "bscore/bscoretypes.h"
#include "game/magic/activeeffect.h"

class NiAVObject;
class ReferenceEffect;

namespace `anonymous-namespace' {

class AttachLightHitEffectVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    AttachLightHitEffectVisitor(NiAVObject *);
    NiAVObject * QNode();
    bool QAllAttached() const;
    virtual BSContainer::ForEachResult operator()(ReferenceEffect &);
private:
    NiAVObject * pRoot;  // 0x8
    NiAVObject * pNode;  // 0x10
    bool bAllAttached;  // 0x18
};

}  // namespace `anonymous-namespace'
