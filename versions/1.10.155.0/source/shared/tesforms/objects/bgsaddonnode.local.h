#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSAddonNode;
class BGSAddonNodeSoundHandleExtra;
class BGSSoundDescriptorForm;
class NiAVObject;
class TESForm;

namespace {

struct MPSNodeFindFunc {
private:
    MPSNodeFindFunc();
public:
    MPSNodeFindFunc(unsigned int);
    BSContainer::ForEachResult operator()(TESForm *);
    BGSAddonNode *QFound() const;
private:
    BGSAddonNode *pFound;
    unsigned int uiSearchIndex;
};

class AddonLoopingSoundEntry : public BSIntrusiveRefCounted {
public:
    AddonLoopingSoundEntry(BGSAddonNodeSoundHandleExtra &, NiAVObject &, const BGSSoundDescriptorForm *, float, bool);
    NiPointer<NiAVObject> spRoot;
    BGSAddonNodeSoundHandleExtra *pOwningExtra;
    const BGSSoundDescriptorForm *pSound;
    float MaxDistSq;
    bool Active;
};

}
