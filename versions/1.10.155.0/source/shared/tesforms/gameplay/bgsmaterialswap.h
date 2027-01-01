#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class TBO_InstanceData;
class TESBoundObject;
class TESFile;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BGSMod { namespace Property { class Mod; }}

class BGSMaterialSwap : public TESForm {
public:
    struct Entry {
        Entry() : fColorRemappingIndex(FLT_MAX) {}
        BSFixedString cSwapMaterial;
        float fColorRemappingIndex;
    };
    BGSMaterialSwap();
    virtual ~BGSMaterialSwap();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    bool GetSwapMaterial(const BSFixedString &arcBase, BSFixedString &arcSwap) const;
    void SetSwapMaterial(const BSFixedString &arcBaseMaterial, const char *apSwapMaterial);
    bool QIsCustomSwap() const { return (GetFormFlags() & 0x10000) > 0; }
    void SetIsCustomSwap(bool);
    float GetColorRemappingIndex(const BSFixedString &arcBaseMaterial) const;
    void SetColorRemappingIndex(const BSFixedString &arcBaseMaterial, float afIndex);
    static void ModMaterialSwaps(TBO_InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank);

    template <class Functor>
    void ForEachSwap(const Functor &arFunctor) const { SwapMap.ForEach(arFunctor); }

    static const unsigned int uiTypeID = MSWP_ID;
protected:
    BSTHashMap<BSFixedString, BGSMaterialSwap::Entry, BSTDefaultScatterTable> SwapMap;
};
