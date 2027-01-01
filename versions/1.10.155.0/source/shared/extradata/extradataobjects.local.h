#pragma once
#include "bscore/bsttuple.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "shared/extradata/extradataobjects.h"

class BGSMaterialType;
class BSFixedString;
class BSMagicShaderParticles;
class BSTArrayHeapAllocator;
class NiAVObject;
class TESForm;
struct BGSRefAliasInstanceData;
struct OWNERSHIP_DATA;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T, int U> class DynamicMemoryManagementPol;
namespace TESObjectREFRDef { class IAliasFunctor; }

namespace {

class AliasInstanceDataTranslator {
    AliasInstanceDataTranslator(const AliasInstanceDataTranslator &);
public:
    AliasInstanceDataTranslator(TESObjectREFRDef::IAliasFunctor &);
    BSContainer::ForEachResult operator()(const BGSRefAliasInstanceData &) const;
private:
    AliasInstanceDataTranslator &operator=(const AliasInstanceDataTranslator &);
    TESObjectREFRDef::IAliasFunctor &rkFunctor;
};

struct OWNERSHIP_SAVE_DATA {
    OWNERSHIP_SAVE_DATA(OWNERSHIP_DATA &);
    OWNERSHIP_SAVE_DATA();
    void CopyTo(OWNERSHIP_DATA &);
    unsigned int uiOwner;
    unsigned int uiRefOwnerID;
    bool bNoCrime;
};

}

class DataItemTraversalFunctor {
public:
    DataItemTraversalFunctor(NiAVObject *ap3DRoot);
    BSContainer::ForEachResult operator()(ExtraAttachedArrows3D::DataItem &arDataItem);
private:
    NiAVObject *p3DRoot;
};

namespace {

struct BaseNameParserFunc {
    BaseNameParserFunc(const char *);
    const char *operator()(const char *, const char *, const char *);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> ReturnText;
};

struct TextPairParserFunc {
protected:
    TextPairParserFunc(const TextPairParserFunc &);
public:
    TextPairParserFunc(const BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator> &);
    const char *operator()(const char *, const char *, const char *);
protected:
    TextPairParserFunc &operator=(const TextPairParserFunc &);
    const BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator> &rPairArray;
};

}

namespace BreakableFXManager {

struct ActiveFX {
    ActiveFX(BSMagicShaderParticles *apBreakableParticles, const BGSMaterialType *apMaterialType);
    ActiveFX();
    BSMagicShaderParticles *pBreakableParticles;
    const BGSMaterialType *pMaterialType;
    unsigned __int64 ullExpireTime;
    unsigned __int64 ullStopTime;
    bool bStopped;
};

}  // namespace BreakableFXManager
