#pragma once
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

namespace `anonymous-namespace' {

class AliasInstanceDataTranslator {
    AliasInstanceDataTranslator(const `anonymous-namespace'::AliasInstanceDataTranslator &);
public:
    AliasInstanceDataTranslator(TESObjectREFRDef::IAliasFunctor &);
    BSContainer::ForEachResult operator()(const BGSRefAliasInstanceData &) const;
private:
    `anonymous-namespace'::AliasInstanceDataTranslator & operator=(const `anonymous-namespace'::AliasInstanceDataTranslator &);
    TESObjectREFRDef::IAliasFunctor & rkFunctor;  // 0x0
};

struct OWNERSHIP_SAVE_DATA {
    OWNERSHIP_SAVE_DATA(OWNERSHIP_DATA &);
    OWNERSHIP_SAVE_DATA();
    void CopyTo(OWNERSHIP_DATA &);
    unsigned int uiOwner;  // 0x0
    unsigned int uiRefOwnerID;  // 0x4
    bool bNoCrime;  // 0x8
};

}  // namespace `anonymous-namespace'

class DataItemTraversalFunctor {
public:
    DataItemTraversalFunctor(NiAVObject * ap3DRoot);
    BSContainer::ForEachResult operator()(ExtraAttachedArrows3D::DataItem & arDataItem);
private:
    NiAVObject * p3DRoot;  // 0x0
};

namespace `anonymous-namespace' {

struct BaseNameParserFunc {
    BaseNameParserFunc(const char *);
    const char * operator()(const char *, const char *, const char *);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> ReturnText;  // 0x0
};

struct TextPairParserFunc {
protected:
    TextPairParserFunc(const `anonymous-namespace'::TextPairParserFunc &);
public:
    TextPairParserFunc(const BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator> &);
    const char * operator()(const char *, const char *, const char *);
protected:
    `anonymous-namespace'::TextPairParserFunc & operator=(const `anonymous-namespace'::TextPairParserFunc &);
    const BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator> & rPairArray;  // 0x0
};

}  // namespace `anonymous-namespace'

namespace BreakableFXManager {

struct ActiveFX {
    ActiveFX(BSMagicShaderParticles * apBreakableParticles, const BGSMaterialType * apMaterialType);
    ActiveFX();
    BSMagicShaderParticles * pBreakableParticles;  // 0x0
    const BGSMaterialType * pMaterialType;  // 0x8
    unsigned __int64 ullExpireTime;  // 0x10
    unsigned __int64 ullStopTime;  // 0x18
    bool bStopped;  // 0x20
};

}  // namespace BreakableFXManager
