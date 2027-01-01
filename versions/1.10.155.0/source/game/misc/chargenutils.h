#pragma once
#include <limits.h>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bstexturedb.h"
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
    LooksMenuEvent(LooksMenuEvent::EventType aeType) : eType(aeType) {}
    LooksMenuEvent::EventType QEventType() const { return eType; }
private:
    LooksMenuEvent::EventType eType;
};

struct ChargenCharacterUpdateEvent {
    ChargenCharacterUpdateEvent();
protected:
    const ChargenCharacterUpdateEvent &operator=(const ChargenCharacterUpdateEvent &);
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
        AxisRemappingData() {
            AxisMap[0] = 1;
            AxisMap[1] = 2;
            AxisMap[2] = 3;
            AxisMap[3] = 4;
            AxisMap[4] = 5;
            AxisMap[5] = 6;
        }

        int AxisMap[6];
    };
    struct UndoData {
        struct Vec3 {
            float x;
            float y;
            float z;
        };
        struct Transform {
            BGSChargenUtils::UndoData::Vec3 Pos;
            BGSChargenUtils::UndoData::Vec3 Rot;
            float Scale;
        };

        UndoData()
            : eType(UNDO_NONE), uiTargetID(UINT_MAX), fFeatureModifier(0.0f), uiFeatureIndex(UINT_MAX), kTintEntries(0) {}

        void Clear();
        BGSChargenUtils::UndoType eType;
        unsigned int uiTargetID;
        float fFeatureModifier;
        union {
            BGSChargenUtils::UndoData::Vec3 kWeight;
            BGSChargenUtils::UndoData::Transform kTransform;
            unsigned int uiFeatureIndex;
        };
        BGSCharacterTint::Entries kTintEntries;
        BSTHashMap<unsigned int, float, BSTDefaultScatterTable> MorphSliderValues;
    };
    BGSChargenUtils(Actor &arTargetActor, bool abPlayableOnly);
    ~BGSChargenUtils();
    void Initialize(TESObjectREFR *apVendor, BGSChargenUtils::EditMode aMode);
    void PreLoadAllPresetTextures();
    void UnloadAllPresetTextures();
    void ClearMetadata();
    void ChangeSex(SEX aeSex);
    void RandomizeAll();
    void ResetAll();
    unsigned int QCharacterPresetCount() const { return pCharacterPresetsA ? pCharacterPresetsA->QSize() : 0; }

    TESNPC *GetCharacterPreset(unsigned int auiIndex) const {
        return pCharacterPresetsA && auiIndex < pCharacterPresetsA->QSize() ? (*pCharacterPresetsA)[auiIndex] : nullptr;
    }

    void CopyFromCharacterPreset(unsigned int auiIndex);
    void CopyToActor(Actor &arCopyTo);
    void CopyToNPC(TESNPC &arCopyTo);
    unsigned int QLastCharacterPreset() const { return uiLastCharacterPreset; }
    const NiPoint3 &GetWeight() const;
    void SetWeight(const NiPoint3 &arkWeight);
    static bool ConvertTriangleCoordToWeight(NiPoint3 &arkOutWeight, const NiPoint2 &arkInCoords);
    static bool ConvertWeightToTriangleCoord(NiPoint2 &arkOutCoords, const NiPoint3 &arkInWeight);
    static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2 &aTriCoord);
    unsigned int QBodyMorphRegionCount() const;
    const char *QBodyMorphRegionName(unsigned int) const;
    float GetBodyMorphRegionValue(unsigned int auiIndex) const;
    void SetBodyMorphRegionValue(unsigned int auiIndex, float afValue);
    void ResetBodyMorphRegions();
    void RandomizeBodyMorphRegions();
    unsigned int QHairColorCount() const { return HairColorsA.QSize(); }
    BGSColorForm *GetHairColor(unsigned int auiIndex) const { return auiIndex < HairColorsA.QSize() ? HairColorsA[auiIndex] : nullptr; }
    unsigned int GetHairColorDefaultIndex() const;
    unsigned int GetHairColorIndex() const;
    void SetHairColor(unsigned int auiIndex);
    unsigned int QComplexionCount() const { return pComplexionsA->QSize(); }

    BGSTextureSet *GetComplexion(unsigned int auiIndex) const {
        return auiIndex < pComplexionsA->QSize() ? (*pComplexionsA)[auiIndex] : nullptr;
    }

    unsigned int GetComplexionDefaultIndex() const;
    unsigned int GetComplexionIndex() const;
    void SetComplexion(unsigned int auiIndex);
    unsigned int QHeadPartCount(BGSHeadPart::HeadPartType aeType) const { return HeadPartsA[aeType].QSize(); }

    BGSHeadPart *GetHeadPart(BGSHeadPart::HeadPartType aeType, unsigned int auiIndex) const {
        return auiIndex < HeadPartsA[aeType].QSize() ? HeadPartsA[aeType][auiIndex] : nullptr;
    }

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
    const char *GetFacialBoneRegionName(unsigned int auiID) const;
    float GetFacialBoneRegionValue(unsigned int auiID, BGSCharacterMorph::Axis aeAxis) const;
    void SetFacialBoneRegionValue(unsigned int auiID, BGSCharacterMorph::Axis aeAxis, float afValue);
    bool GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);
    bool GetBoneRegionSliderExists(unsigned int auiRegionID) const;
    bool GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);
    float GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis);
    void SetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis, float afValue);
    unsigned int GetFacialMorphPresetCount(unsigned int auiRegionID) const;
    const char *GetFacialMorphPresetName(unsigned int auiRegionID, unsigned int auiPresetIndex) const;
    float GetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int &aruiActivePresetIndex) const;
    void SetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int auiPresetIndex, float afValue);
    bool GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const;
    const BGSCharacterMorph::Group *GetMorphGroupFromBoneRegion(unsigned int auiRegionID) const;
    void ResetFacialBoneRegion(unsigned int auiID);
    void ResetFacialBoneRegions();
    void RandomizeFacialBoneRegions();
    void ResetFacialMorphSliders();
    void RandomizeFacialMorphSliders();
    unsigned int GetSkinToneColorCount() const;
    BGSColorForm *GetSkinToneColor(unsigned int auiIndex) const;
    unsigned int GetSkinToneColorIndex() const;
    void SetSkinToneColorIndex(unsigned int auiIndex);
    void SetSkinToneValue(float afValue);
    unsigned int GetFacePartCustomizationGroupCount() const;
    const char *GetFacePartCustomizationGroupName(unsigned int auiGroupIndex) const;
    unsigned int GetFacePartCustomizationEntryCount(unsigned int auiGroupIndex) const;
    const char *GetFacePartCustomizationEntryName(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    BGSCharacterTint::EntrySlot GetFacePartCustomizationEntrySlot(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    unsigned int GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const;
    float GetFacePartCustomizationEntryValue(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    void SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex, unsigned int auiEntryIndex, float afValue);
    unsigned int GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex);
    unsigned int GetFaceExtraGroupCount() const;
    const char *GetFaceExtraGroupName(unsigned int aGroupIndex) const;
    unsigned int GetFaceExtraCount(unsigned int aGroupIndex) const;
    float GetFaceExtraIntensity(unsigned int aGroupIndex, unsigned int aEntryIndex, bool abIncludeTempDetail) const;
    void SetFaceExtraIntensity(unsigned int aGroupIndex, unsigned int aEntryIndex, float afIntensity, bool abTemporary);
    unsigned int GetFaceExtraColorCount(unsigned int aGroupIndex, unsigned int aEntryIndex) const;
    const char *GetFaceExtraName(unsigned int aGroupIndex, unsigned int aEntryIndex) const;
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
    Actor &QActor() const { return rTargetActor; }
    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> GetCharacterCustomizationData() const;
private:
    void GenerateCharacterCustomizationTextureArrays();
    const BGSCharacterTint::Template::Entry *GetFacePartCustomizationTemplateEntry(unsigned int auiGroupIndex, unsigned int auiEntryIndex) const;
    void ClearPoint(BGSChargenUtils::UndoData &arData);
    void CreatePoint(BGSChargenUtils::UndoData &arData, BGSChargenUtils::UndoType aeType, unsigned int auiTargetRegion);
    void RestorePoint(BGSChargenUtils::UndoData &arData);
    Actor &rTargetActor;
    TESNPC *pTargetNPC;
    TESNPC *pCacheNPC;
    const BSTArray<TESNPC *, BSTArrayHeapAllocator> *pCharacterPresetsA;
    BSTArray<BGSColorForm *, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet *, BSTArrayHeapAllocator> *pComplexionsA;
    BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> HeadPartsA[10];
    BSTHashMap<unsigned int, BGSChargenUtils::AxisRemappingData, BSTDefaultScatterTable> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned int, int, BSTDefaultScatterTable> SliderAxisMapping;
    BSTHashMap<unsigned int, const BGSCharacterMorph::Group *, BSTDefaultScatterTable> RegionIDToMorphGroupMap;
    BSTHashMap<unsigned int, const BGSCharacterTint::Template::Group *, BSTDefaultScatterTable> RegionIDToTintGroupMap;
    BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable> HeadPartTypeToRegionIDMap;
    BSTHashMap<unsigned int, LooksMenuEvent::EventType, BSTDefaultScatterTable> RegionIDToEventTypeMap;
    BSTArray<const BGSCharacterMorph::Group *, BSTArrayHeapAllocator> MorphGroupsA;
    BSTHashMap<const BGSCharacterMorph::Group *, BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> MorphPresets;
    BSTArray<const BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator> *, BSTArrayHeapAllocator> FacePartCustomizationGroupEntriesA;
    const BGSCharacterTint::Template::Palette *pSkinToneCustomizationPalette;
    BSTArray<const BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator> FaceExtraGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry *, BSTArrayHeapAllocator> *, BSTArrayHeapAllocator> FaceExtraEntriesA;
    unsigned int uiTempFaceExtra;
    BGSChargenUtils::UndoData kUndoData;
    BGSChargenUtils::UndoData kSaveData;
    BGSChargenUtils::UndoData DetailUndoData;
    BSTHashMap<const BSFixedString &, float, BSTDefaultScatterTable> MorphSliderDeltas;
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
    bool bNeedsBodyUpdate;
    bool bNeedsMorphUpdate;
    bool bNeedsFullUpdate;
    bool bPlayableOnly;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > CharacterCustomizationTextureArraysHandles[4];
    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spCustomizationData;
};
