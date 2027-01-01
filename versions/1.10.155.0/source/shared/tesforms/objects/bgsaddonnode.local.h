#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSAddonNode;
class BGSAddonNodeSoundHandleExtra;
class BGSSoundDescriptorForm;
class NiAVObject;
class TESForm;

namespace `anonymous-namespace' {

struct MPSNodeFindFunc {
private:
    MPSNodeFindFunc();
public:
    MPSNodeFindFunc(unsigned int);
    BSContainer::ForEachResult operator()(TESForm *);
    BGSAddonNode * QFound() const;
private:
    BGSAddonNode * pFound;  // 0x0
    unsigned int uiSearchIndex;  // 0x8
};

class AddonLoopingSoundEntry : public BSIntrusiveRefCounted {
public:
    AddonLoopingSoundEntry(BGSAddonNodeSoundHandleExtra &, NiAVObject &, const BGSSoundDescriptorForm *, float, bool);
    NiPointer<NiAVObject> spRoot;  // 0x8
    BGSAddonNodeSoundHandleExtra * pOwningExtra;  // 0x10
    const BGSSoundDescriptorForm * pSound;  // 0x18
    float MaxDistSq;  // 0x20
    bool Active;  // 0x24
};

}  // namespace `anonymous-namespace'
