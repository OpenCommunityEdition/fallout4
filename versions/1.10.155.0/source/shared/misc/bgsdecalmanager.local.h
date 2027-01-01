#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/tempeffects/bstempeffect.h"

class BGSDecalNode;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class DECAL_CREATION_DATA;
class NiAVObject;
class NiPoint3A;
class NiRTTI;
template <class T> class NiPointer;
namespace BSDeferredDecal { class BSDFDecal; }

namespace `anonymous-namespace' {

class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
    virtual const NiRTTI * GetRTTI() const;
    BSTempEffectScreenSpaceDecal(BSDeferredDecal::BSDFDecal *, const DECAL_CREATION_DATA &);
    BSTempEffectScreenSpaceDecal();
    virtual ~BSTempEffectScreenSpaceDecal();
    virtual bool Update(float);
    virtual TEMP_EFFECT_TYPE GetType() const;
    bool IsValidDecal() const;
    const bool QDynamic() const;
    const NiPoint3A & GetOrigin() const;
    const float GetWidth() const;
    const float GetHeight() const;
    const unsigned short QStencilRef() const;
    void SetStencilRef(unsigned short);
    NiAVObject * QDynamicObject() const;
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void LoadGame(BGSLoadGameBuffer *);
    static const NiRTTI ms_RTTI;
    bool bPermanent;  // 0x30
    NiPointer<BSDeferredDecal::BSDFDecal> spDecal;  // 0x38
};

class DoAddDecal {
    DoAddDecal(const `anonymous-namespace'::DoAddDecal &);
public:
    DoAddDecal(DECAL_CREATION_DATA &, bool, unsigned int);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    `anonymous-namespace'::DoAddDecal & operator=(const `anonymous-namespace'::DoAddDecal &);
    DECAL_CREATION_DATA & rDecalData;  // 0x0
    unsigned int uiSkinnedDecalsThisFrame;  // 0x8
    unsigned int uiCurrTriIndex;  // 0xc
    bool bForceAdd;  // 0x10
    bool bUseTriIndex;  // 0x11
};

struct RemoveTempDecalNodeFunctor {
    RemoveTempDecalNodeFunctor();
    BSContainer::ForEachResult operator()(const NiPointer<BGSDecalNode> &, bool &) const;
};

}  // namespace `anonymous-namespace'
