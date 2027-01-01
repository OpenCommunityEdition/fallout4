#pragma once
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
        Entry();
        BSFixedString cSwapMaterial;  // 0x0
        float fColorRemappingIndex;  // 0x8
    };
    BGSMaterialSwap();
    virtual ~BGSMaterialSwap();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    bool GetSwapMaterial(const BSFixedString & arcBase, BSFixedString & arcSwap) const;
    void SetSwapMaterial(const BSFixedString & arcBaseMaterial, const char * apSwapMaterial);
    bool QIsCustomSwap() const;
    void SetIsCustomSwap(bool);
    float GetColorRemappingIndex(const BSFixedString & arcBaseMaterial) const;
    void SetColorRemappingIndex(const BSFixedString & arcBaseMaterial, float afIndex);
    static void ModMaterialSwaps(TBO_InstanceData & arData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank);
    static const unsigned int uiTypeID;
protected:
    BSTHashMap<BSFixedString, BGSMaterialSwap::Entry, BSTDefaultScatterTable> SwapMap;  // 0x20
};
