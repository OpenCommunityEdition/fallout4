#pragma once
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
    BONE_MODIFIER_MIN_MAX(float afMinY, float afMinZ, float afMaxY, float afMaxZ);
    float fMinY;  // 0x0
    float fMinZ;  // 0x4
    float fMaxY;  // 0x8
    float fMaxZ;  // 0xc
};

struct Preset {
    enum Flags {
        Flag_Playable = 1,
    };
    Preset(unsigned int auiID);
    Preset();
    unsigned int QID() const;
    bool QPlayable() const;
    void SetPlayable(bool);
    void operator=(const BGSCharacterMorph::Preset &);
    BGSLocalizedString Name;  // 0x0
    BSFixedString cMorph;  // 0x8
    BGSTextureSet * pTextureSet;  // 0x10
    unsigned char cFlags;  // 0x18
private:
    unsigned int uiID;  // 0x1c
};

struct Slider {
private:
    Slider(const BGSCharacterMorph::Slider & auiID);
public:
    Slider(unsigned int auiID);
    unsigned int QID() const;
    bool operator==(const BGSCharacterMorph::Slider &) const;
private:
    BGSCharacterMorph::Slider & operator=(const BGSCharacterMorph::Slider &);
public:
    BSFixedString pMorphNamesA[2];  // 0x0
private:
    const unsigned int uiUniqueID;  // 0x10
};

struct Group {
    Group(const BGSCharacterMorph::Group &);
    Group();
    BSFixedString Name;  // 0x0
    BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> PresetsA;  // 0x8
    BSTArray<unsigned int, BSTArrayHeapAllocator> SlidersA;  // 0x20
    unsigned short usPresetMaskID;  // 0x38
};

struct Transform {
    Transform();
    void operator=(const BGSCharacterMorph::Transform & arCopy);
    bool operator==(const BGSCharacterMorph::Transform & arComp) const;
    void operator+=(const BGSCharacterMorph::Transform & arAddend);
    void operator*=(float afScalar);
    bool GetIsIdentity() const;
    void SaveTo(BSStreamer::ScrapStreamer & arStream) const;
    void LoadFrom(const BSStreamer::ScrapStreamer & arStream);
    NiPoint3 kPosition;  // 0x0
    NiPoint3 kRotation;  // 0xc
    NiPoint3 kScale;  // 0x18
};

struct TransformMinMax {
    void CalcWeightedTransform(BGSCharacterMorph::Transform & arResult, const BGSCharacterMorph::Transform & arWeights, float aIntensity) const;
    void operator=(const BGSCharacterMorph::TransformMinMax &);
    BGSCharacterMorph::Transform Minima;  // 0x0
    BGSCharacterMorph::Transform Maxima;  // 0x24
};

class FacialBoneRegion {
public:
    FacialBoneRegion(unsigned int auiID);
    const char * QName() const;
    void SetName(const char * apName);
    BGSLocalizedString & QNameAsLocalizedString();
    const BSFixedString & QAssociatedMorphGroupName() const;
    void SetAssociatedMorphGroupName(const char * apName);
    const BGSCharacterTint::EntrySlot & QAssociatedTintSlot() const;
    void SetAssociatedTintSlot(BGSCharacterTint::EntrySlot aSlot);
    BGSHeadPart::HeadPartType QAssociatedHeadPartType() const;
    void SetAssociatedHeadPartType(BGSHeadPart::HeadPartType aeType);
    unsigned int QID() const;
    const BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable> & QBoneMinMaxMap() const;
    BGSCharacterMorph::Transform & QDefaultTransform();
    void AddBone(const BSFixedString & arcBone);
    void RemoveAllBones();
    void RemoveBone(const BSFixedString &);
    const BSTArray<unsigned int, BSTArrayHeapAllocator> & QAssociatedMorphSliders() const;
    void AddAssociatedMorphSlider(unsigned int auiID);
    unsigned int GetEffectiveAxes() const;
private:
    BGSCharacterMorph::Transform DefaultTransform;  // 0x0
    BGSLocalizedString Name;  // 0x28
    BSFixedString cAssociatedMorphGroupName;  // 0x30
    BGSCharacterTint::EntrySlot AssociatedTintSlot;  // 0x38
    BGSHeadPart::HeadPartType eAssociatedHeadPartType;  // 0x3c
    BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable> BoneMinMaxMap;  // 0x40
    BSTArray<unsigned int, BSTArrayHeapAllocator> AssociatedMorphSlidersA;  // 0x70
    const unsigned int uiID;  // 0x88
};

enum WeightComponent {
    WC_THIN,
    WC_MUSCULAR,
    WC_FAT,
    WC_COUNT,
};

struct BoneBaseScales {
    bool operator==(const BGSCharacterMorph::BoneBaseScales &) const;
    NiPoint3 ScalesA[3];  // 0x0
};

}  // namespace BGSCharacterMorph
