#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/character/bgsheadpart.h"

class BGSTextureSet;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BGSCharacterMorph { struct BoneBaseScales; struct Group; struct Preset; struct Slider; struct Transform; struct TransformMinMax; }
namespace BSStreamer { class ScrapStreamer; }

namespace BGSCharacterMorph {

struct BONE_MODIFIER_MIN_MAX {
    BONE_MODIFIER_MIN_MAX(float afMinY, float afMinZ, float afMaxY, float afMaxZ)
        : fMinY(afMinY), fMinZ(afMinZ), fMaxY(afMaxY), fMaxZ(afMaxZ) {}
    float fMinY;
    float fMinZ;
    float fMaxY;
    float fMaxZ;
};

struct Preset {
    enum Flags {
        Flag_Playable = 1,
    };
    Preset(unsigned int auiID) : pTextureSet(0), cFlags(1), uiID(auiID) {}
    Preset();
    unsigned int QID() const { return uiID; }
    bool QPlayable() const { return cFlags & 1; }
    void SetPlayable(bool);
    void operator=(const BGSCharacterMorph::Preset &);
    BGSLocalizedString Name;
    BSFixedString cMorph;
    BGSTextureSet *pTextureSet;
    unsigned char cFlags;
private:
    unsigned int uiID;
};

struct Slider {
private:
    Slider(const BGSCharacterMorph::Slider &auiID);
public:
    Slider(unsigned int auiID) : uiUniqueID(auiID) {}
    unsigned int QID() const { return uiUniqueID; }
    bool operator==(const BGSCharacterMorph::Slider &) const;
private:
    BGSCharacterMorph::Slider &operator=(const BGSCharacterMorph::Slider &);
public:
    BSFixedString pMorphNamesA[2];
private:
    const unsigned int uiUniqueID;
};

struct Group {
    Group(const BGSCharacterMorph::Group &);
    Group() : usPresetMaskID(0xFFFF) {}
    BSFixedString Name;
    BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> PresetsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> SlidersA;
    unsigned short usPresetMaskID;
};

struct Transform {
    Transform() {
        kPosition.x = NiPoint3::ZERO.x;
        kPosition.y = NiPoint3::ZERO.y;
        kPosition.z = NiPoint3::ZERO.z;
        kRotation.x = NiPoint3::ZERO.x;
        kRotation.y = NiPoint3::ZERO.y;
        kRotation.z = NiPoint3::ZERO.z;
        kScale.x = NiPoint3::ZERO.x;
        kScale.y = NiPoint3::ZERO.y;
        kScale.z = NiPoint3::ZERO.z;
    }
    void operator=(const BGSCharacterMorph::Transform &arCopy);
    bool operator==(const BGSCharacterMorph::Transform &arComp) const;
    void operator+=(const BGSCharacterMorph::Transform &arAddend);
    void operator*=(float afScalar);
    bool GetIsIdentity() const { return kPosition == NiPoint3::ZERO && kRotation == NiPoint3::ZERO && kScale == NiPoint3::ZERO; }
    void SaveTo(BSStreamer::ScrapStreamer &arStream) const;
    void LoadFrom(const BSStreamer::ScrapStreamer &arStream);
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    NiPoint3 kScale;
};

struct TransformMinMax {
    void CalcWeightedTransform(BGSCharacterMorph::Transform &arResult, const BGSCharacterMorph::Transform &arWeights, float aIntensity) const;
    void operator=(const BGSCharacterMorph::TransformMinMax &);
    BGSCharacterMorph::Transform Minima;
    BGSCharacterMorph::Transform Maxima;
};

class FacialBoneRegion {
public:
    FacialBoneRegion(unsigned int auiID)
        : AssociatedTintSlot(static_cast<BGSCharacterTint::EntrySlot>(26)), eAssociatedHeadPartType(static_cast<BGSHeadPart::HeadPartType>(10)), uiID(auiID) {}
    const char *QName() const { return Name.QString(); }
    void SetName(const char *apName) { Name.SetString(apName); }
    BGSLocalizedString &QNameAsLocalizedString() { return Name; }
    const BSFixedString &QAssociatedMorphGroupName() const { return cAssociatedMorphGroupName; }
    void SetAssociatedMorphGroupName(const char *apName) { cAssociatedMorphGroupName << apName; }
    const BGSCharacterTint::EntrySlot &QAssociatedTintSlot() const { return AssociatedTintSlot; }
    void SetAssociatedTintSlot(BGSCharacterTint::EntrySlot aSlot) { AssociatedTintSlot = aSlot; }
    BGSHeadPart::HeadPartType QAssociatedHeadPartType() const { return eAssociatedHeadPartType; }
    void SetAssociatedHeadPartType(BGSHeadPart::HeadPartType aeType) { eAssociatedHeadPartType = aeType; }
    unsigned int QID() const { return uiID; }
    const BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable> &QBoneMinMaxMap() const {
        return BoneMinMaxMap;
    }
    BGSCharacterMorph::Transform &QDefaultTransform() { return DefaultTransform; }
    void AddBone(const BSFixedString &arcBone);
    void RemoveAllBones() { BoneMinMaxMap.Clear(false); }
    void RemoveBone(const BSFixedString &);
    const BSTArray<unsigned int, BSTArrayHeapAllocator> &QAssociatedMorphSliders() const { return AssociatedMorphSlidersA; }
    void AddAssociatedMorphSlider(unsigned int auiID) { AssociatedMorphSlidersA.Add(auiID); }
    unsigned int GetEffectiveAxes() const;
private:
    BGSCharacterMorph::Transform DefaultTransform;
    BGSLocalizedString Name;
    BSFixedString cAssociatedMorphGroupName;
    BGSCharacterTint::EntrySlot AssociatedTintSlot;
    BGSHeadPart::HeadPartType eAssociatedHeadPartType;
    BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable> BoneMinMaxMap;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AssociatedMorphSlidersA;
    const unsigned int uiID;
};

enum WeightComponent {
    WC_THIN,
    WC_MUSCULAR,
    WC_FAT,
    WC_COUNT,
};

struct BoneBaseScales {
    bool operator==(const BGSCharacterMorph::BoneBaseScales &) const;
    NiPoint3 ScalesA[3];
};

}  // namespace BGSCharacterMorph
