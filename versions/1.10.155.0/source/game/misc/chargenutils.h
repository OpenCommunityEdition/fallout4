#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpcdef.h"

class Actor;
class BGSColorForm;
class BGSTextureSet;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiPoint2;
class NiPoint3;
class NiTexture;
class TESNPC;
class TESObjectREFR;
struct ChargenCharacterUpdateEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSCharacterMorph { struct Group; struct Preset; }
namespace BGSCharacterTint { namespace Template { class Entry; class Group; class Palette; }}
namespace BSFaceGenUtils { class FaceGenData; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class LooksMenuEvent {
public:
    enum EventType {
        Event_PlayerChangedMisc,
        Event_PlayerChangedEyes,
        Event_PlayerChangedNose,
        Event_PlayerChangedMouth,
        Event_PlayerChangedHair,
        Event_PlayerChangedBeard,
        Event_PlayerStartedEditingBody = 10,
        Event_PlayerFinishedEditingBody,
        Event_PlayerResumedHeadtracking,
    };
    LooksMenuEvent(LooksMenuEvent::EventType aeType);
    LooksMenuEvent::EventType QEventType() const;
private:
    LooksMenuEvent::EventType eType;  // 0x0
};

struct ChargenCharacterUpdateEvent {
    ChargenCharacterUpdateEvent();
protected:
    const ChargenCharacterUpdateEvent & operator=(const ChargenCharacterUpdateEvent &);
};

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent> {
public:
    enum EditMode {
        Mode_Chargen,
        Mode_Remake,
        Mode_Haircut,
        Mode_BodyMod,
    };
    enum UndoType {
        UNDO_WEIGHT,
        UNDO_SCULPT,
        UNDO_HAIRCOLOR,
        UNDO_HAIRSTYLE,
        UNDO_BEARD,
        UNDO_DETAILS,
        UNDO_COLOR,
        UNDO_MORPHS,
        UNDO_NONE,
    };
    struct AxisRemappingData {
        AxisRemappingData();
        int AxisMap[6];  // 0x0
    };
    struct UndoData {
        struct Vec3 {
            float x;  // 0x0
            float y;  // 0x4
            float z;  // 0x8
        };
        struct Transform {
            BGSChargenUtils::UndoData::Vec3 Pos;  // 0x0
            BGSChargenUtils::UndoData::Vec3 Rot;  // 0xc
            float Scale;  // 0x18
        };
        UndoData();
        void Clear();
        BGSChargenUtils::UndoType eType;  // 0x0
        unsigned int uiTargetID;  // 0x4
        float fFeatureModifier;  // 0x8
        union {
            BGSChargenUtils::UndoData::Vec3 kWeight;  // 0xc
            BGSChargenUtils::UndoData::Transform kTransform;  // 0xc
            unsigned int uiFeatureIndex;  // 0xc
        };
        BGSCharacterTint::Entries kTintEntries;  // 0x28
        BSTHashMap<unsigned int, float, BSTDefaultScatterTable> MorphSliderValues;  // 0x40
    };
    BGSChargenUtils(Actor & arTargetActor, bool abPlayableOnly);
    ~BGSChargenUtils();
    void Initialize(TESObjectREFR * apVendor, BGSChargenUtils::EditMode aMode);
    void PreLoadAllPresetTextures();
    void UnloadAllPresetTextures();
    void ClearMetadata();
    void ChangeSex(SEX aeSex);
    void RandomizeAll();
    void ResetAll();
    unsigned int QCharacterPresetCount() const;
    TESNPC * GetCharacterPreset(unsigned int auiIndex) const;
    void CopyFromCharacterPreset(unsigned int auiIndex);
    void CopyToActor(Actor & arCopyTo);
    void CopyToNPC(TESNPC & arCopyTo);
    unsigned int QLastCharacterPreset() const;
    const NiPoint3 & GetWeight() const;
    void SetWeight(const NiPoint3 & arkWeight);
    static bool ConvertTriangleCoordToWeight(NiPoint3 & arkOutWeight, const NiPoint2 & arkInCoords);
    static bool ConvertWeightToTriangleCoord(NiPoint2 & arkOutCoords, const NiPoint3 & arkInWeight);
    static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2 & aTriCoord);
    unsigned int QBodyMorphRegionCount() const;
    const char * QBodyMorphRegionName(unsigned int) const;
    float GetBodyMorphRegionValue(unsigned int auiIndex) const;
    void SetBodyMorphRegionValue(unsigned int auiIndex, float afValue);
    void ResetBodyMorphRegions();
    void RandomizeBodyMorphRegions();
    unsigned int QHairColorCount() const;
    BGSColorForm * GetHairColor(unsigned int auiIndex) const;
    unsigned int GetHairColorDefaultIndex() const;
    unsigned int GetHairColorIndex() const;
    void SetHairColor(unsigned int auiIndex);
    unsigned int QComplexionCount() const;
    BGSTextureSet * GetComplexion(unsigned int auiIndex) const;
    unsigned int GetComplexionDefaultIndex() const;
    unsigned int GetComplexionIndex() const;
    void SetComplexion(unsigned int auiIndex);
    unsigned int QHeadPartCount(BGSHeadPart::HeadPartType aeType) const;
    BGSHeadPart * GetHeadPart(BGSHeadPart::HeadPartType aeType, unsigned int auiIndex) const;
    unsigned int GetHeadPartDefaultIndex(BGSHeadPart::HeadPartType aeType) const;
    unsigned int GetHeadPartIndex(BGSHeadPart::HeadPartType aeType) const;
    void SetHeadPart(BGSHeadPart::HeadPartType aeType, unsigned int auiIndex);
    BGSHeadPart::HeadPartType GetHeadPartTypeFromFacialRegion(unsigned int auiRegionID) const;
    unsigned int GetFacialRegionFromHeadPartType(BGSHeadPart::HeadPartType aeType) const;
    LooksMenuEvent::EventType GetBanterEventFromFacialRegion(unsigned int auiRegionID) const;
    unsigned int GetFacialRegionFromTextureValue(unsigned int auiTextureVal) const;
    void ResetHead();
    void RandomizeHead();
    unsigned int GetFacialBoneRegionCount() const;
    unsigned int GetFacialBoneRegionID(unsigned int auiIndex) const;
    const char * GetFacialBoneRegionName(unsigned int auiID) const;
    float GetFacialBoneRegionValue(unsigned int auiID, BGSCharacterMorph::Axis aeAxis) const;
    void SetFacialBoneRegionValue(unsigned int auiID, BGSCharacterMorph::Axis aeAxis, float afValue);
    bool GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);
    bool GetBoneRegionSliderExists(unsigned int auiRegionID) const;
    bool GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);
    float GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis);
    void SetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis, float afValue);
    unsigned int GetFacialMorphPresetCount(unsigned int auiRegionID) const;
    const char * GetFacialMorphPresetName(unsigned int auiRegionID, unsigned int auiPresetIndex) const;
    float GetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int & aruiActivePresetIndex) const;
    void SetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int auiPresetIndex, float afValue);
    bool GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const;
    const BGSCharacterMorph::Group * GetMorphGroupFromBoneRegion(unsigned int auiRegionID) const;
    void ResetFacialBoneRegion(unsigned int auiID);
    void ResetFacialBoneRegions();
    void RandomizeFacialBoneRegions();
    void ResetFacialMorphSliders();
    void RandomizeFacialMorphSliders();
    unsigned int GetSkinToneColorCount() const;
    BGSColorForm * GetSkinToneColor(unsigned int auiIndex) const;
    unsigned int GetSkinToneColorIndex() const;
    void SetSkinToneColorIndex(unsigned int auiIndex);
    void SetSkinToneValue(float afValue);
    unsigned int GetFacePartCustomizationGroupCount() const;
    const char * GetFacePartCustomizationGroupName(unsigned int auiGroupIndex) const;
    unsigned int GetFacePartCustomizationEntryCount(unsigned int auiGroupIndex) const;
    const char * GetFacePartCustomizationEntryName(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    BGSCharacterTint::EntrySlot GetFacePartCustomizationEntrySlot(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    unsigned int GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const;
    float GetFacePartCustomizationEntryValue(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    void SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex, unsigned int auiEntryIndex, float afValue);
    unsigned int GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex);
    unsigned int GetFaceExtraGroupCount() const;
    const char * GetFaceExtraGroupName(unsigned int aGroupIndex) const;
    unsigned int GetFaceExtraCount(unsigned int aGroupIndex) const;
    float GetFaceExtraIntensity(unsigned int aGroupIndex, unsigned int aEntryIndex, bool abIncludeTempDetail) const;
    void SetFaceExtraIntensity(unsigned int aGroupIndex, unsigned int aEntryIndex, float afIntensity, bool abTemporary);
    unsigned int GetFaceExtraColorCount(unsigned int aGroupIndex, unsigned int aEntryIndex) const;
    const char * GetFaceExtraName(unsigned int aGroupIndex, unsigned int aEntryIndex) const;
    unsigned int GetFaceExtraColorIndex(unsigned int aGroupIndex, unsigned int aEntryIndex) const;
    void SetFaceExtraColorIndex(unsigned int aGroupIndex, unsigned int aEntryIndex, unsigned int aColorIndex);
    void ClearFaceExtras();
    void RemoveTemporaryFaceExtra(unsigned int aCurrentGroupIndex);
    bool GetHasFaceExtrasApplied() const;
    void DoUpdate();
    void ForceFullUpdate();
    void ForceCustomizationUpdate();
    void ClearUndoData();
    void CreateUndoPoint(BGSChargenUtils::UndoType aeType, unsigned int auiTargetRegion);
    void Undo();
    void ClearSaveData();
    void CreateSavePoint(BGSChargenUtils::UndoType aeType, unsigned int auiTargetRegion);
    void Load();
    void RevertCharacter();
    Actor & QActor() const;
    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> GetCharacterCustomizationData() const;
private:
    void GenerateCharacterCustomizationTextureArrays();
    const BGSCharacterTint::Template::Entry * GetFacePartCustomizationTemplateEntry(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    void ClearPoint(BGSChargenUtils::UndoData & arData);
    void CreatePoint(BGSChargenUtils::UndoData & arData, BGSChargenUtils::UndoType aeType, unsigned int auiTargetRegion);
    void RestorePoint(BGSChargenUtils::UndoData & arData);
    Actor & rTargetActor;  // 0x58
    TESNPC * pTargetNPC;  // 0x60
    TESNPC * pCacheNPC;  // 0x68
    const BSTArray<TESNPC *, BSTArrayHeapAllocator> * pCharacterPresetsA;  // 0x70
    BSTArray<BGSColorForm *, BSTArrayHeapAllocator> HairColorsA;  // 0x78
    const BSTArray<BGSTextureSet *, BSTArrayHeapAllocator> * pComplexionsA;  // 0x90
    BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> HeadPartsA[10];  // 0x98
    BSTHashMap<unsigned int, BGSChargenUtils::AxisRemappingData, BSTDefaultScatterTable> FacialBoneRegionAxisRemapping;  // 0x188
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TextureValueToFacialBoneRegionMap;  // 0x1b8
    BSTHashMap<unsigned int, int, BSTDefaultScatterTable> SliderAxisMapping;  // 0x1e8
    BSTHashMap<unsigned int, const BGSCharacterMorph::Group *, BSTDefaultScatterTable> RegionIDToMorphGroupMap;  // 0x218
    BSTHashMap<unsigned int, const BGSCharacterTint::Template::Group *, BSTDefaultScatterTable> RegionIDToTintGroupMap;  // 0x248
    BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable> HeadPartTypeToRegionIDMap;  // 0x278
    BSTHashMap<unsigned int, LooksMenuEvent::EventType, BSTDefaultScatterTable> RegionIDToEventTypeMap;  // 0x2a8
    BSTArray<const BGSCharacterMorph::Group *, BSTArrayHeapAllocator> MorphGroupsA;  // 0x2d8
    BSTHashMap<const BGSCharacterMorph::Group *, BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> MorphPresets;  // 0x2f0
    BSTArray<const BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;  // 0x320
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator> *, BSTArrayHeapAllocator> FacePartCustomizationGroupEntriesA;  // 0x338
    const BGSCharacterTint::Template::Palette * pSkinToneCustomizationPalette;  // 0x350
    BSTArray<const BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator> FaceExtraGroupsA;  // 0x358
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator> *, BSTArrayHeapAllocator> FaceExtraEntriesA;  // 0x370
    unsigned int uiTempFaceExtra;  // 0x388
    BGSChargenUtils::UndoData kUndoData;  // 0x390
    BGSChargenUtils::UndoData kSaveData;  // 0x400
    BGSChargenUtils::UndoData DetailUndoData;  // 0x470
    BSTHashMap<const BSFixedString &, float, BSTDefaultScatterTable> MorphSliderDeltas;  // 0x4e0
    unsigned int uiLastCharacterPreset;  // 0x510
    bool bNeedsCustomizationUpdate;  // 0x514
    bool bNeedsFaceUpdate;  // 0x515
    bool bNeedsBodyUpdate;  // 0x516
    bool bNeedsMorphUpdate;  // 0x517
    bool bNeedsFullUpdate;  // 0x518
    bool bPlayableOnly;  // 0x519
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > CharacterCustomizationTextureArraysHandles[4];  // 0x520
    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spCustomizationData;  // 0x540
};
