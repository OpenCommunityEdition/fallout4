#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSScrapArray.h"

// @f4 0x1405ae7f0
// TESNPC::TESNPC   tesnpc.cpp:566
namespace f4m_1405ae800 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// An actor form's base data.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESActorBaseData : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBaseData();
    virtual ~TESActorBaseData();
    uint8_t pad08[0x60];
};
// A form's inventory.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESContainer : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESContainer();
    virtual ~TESContainer();
    uint8_t pad08[0x10];
};
// A form's spells.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESSpellList : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESSpellList();
    virtual ~TESSpellList();
    uint8_t pad08[0x8];
};
// A form's skin.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSSkinForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSkinForm();
    virtual ~BGSSkinForm();
    uint8_t pad08[0x8];
};
// A form's attack data.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSAttackDataForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttackDataForm();
    virtual ~BGSAttackDataForm();
    uint8_t pad08[0x8];
};
// A form's perks.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPerkRankArray : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPerkRankArray();
    virtual ~BGSPerkRankArray();
    uint8_t pad08[0x10];
};
// A form's race.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESRaceForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESRaceForm();
    virtual ~TESRaceForm();
    uint8_t pad08[0x8];
};
// A form's override packages.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSOverridePackCollection : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSOverridePackCollection();
    virtual ~BGSOverridePackCollection();
    uint8_t pad08[0x30];
};

// A form's AI settings.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESAIForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound names)
    TESAIForm();
    virtual ~TESAIForm();
    void SetAggression(unsigned char aggression, bool modified);
    void SetConfidence(unsigned char confidence, bool modified);
    void SetEnergyLevel(unsigned char energyLevel, bool modified);
    uint8_t pad08[0x20];
};
// Something that has actor values.  src: PC_PDB_2019 (class name)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// The base of the actor forms.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
                     public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray,
                     public BGSPropertySheet {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBase();
    virtual ~TESActorBase();
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class MenuOpenCloseEvent;
// The mod attach points of a form.  src: PC_PDB_2019 (class name)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    uint8_t pad00[0x18];
};

class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESRace;
class TESObjectARMO;
class TESFurniture;
class BGSOutfit;
class TESFaction;
class BGSHeadPart;

// A non-player character.  src: PC_PDB_2019 (class name, bases and field names)
class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection, public BGSForcedLocRefType,
               public BGSNativeTerminalForm, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC();
    virtual ~TESNPC();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    struct HeadRelatedData;

    BGSAttachParentArray AttachParents;     // +220
    // The NPC's data record.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct NPC_DATA {
        NPC_DATA() : value(0), value2(0), flag(true) {}
        uint32_t value;
        uint16_t value2;
        bool flag;
    } data;                                 // +238
    TESClass* pCl;                          // +240
    HeadRelatedData* pHeadRelatedData;      // +248
    BGSListForm* pGiftFilter;               // +250
    TESCombatStyle* pCombatStyle;           // +258
    unsigned int iFileOffset;               // +260
    TESRace* pOriginalRace;                 // +268
    TESNPC* pFaceNPC;                       // +270
    float MorphWeight[3];                   // +278  NiPoint3
    float fHeight;                          // +284
    float fHeightMax;                       // +288
    TESNPC* pSoundCreature;                 // +290
    BGSLocalizedString ShortName;           // +298
    TESObjectARMO* pFarSkin;                // +2A0
    TESFurniture* pPowerArmorFurn;          // +2A8
    BGSOutfit* pDefOutfit;                  // +2B0
    BGSOutfit* pSleepOutfit;                // +2B8
    BGSListForm* pDefaultPackList;          // +2C0
    TESFaction* pCrimeFaction;              // +2C8
    BGSHeadPart** pHeadPartsA;              // +2D0
    void* pMorphRegionSliderValuesA;        // +2D8
    void* pFacialBoneRegionSliderValues;    // +2E0
    unsigned char uiNumHeadParts;           // +2E8
    unsigned char ucSoundLevel;             // +2E9
    unsigned char uiBodyTintColorR;         // +2EA
    unsigned char uiBodyTintColorG;         // +2EB
    unsigned char uiBodyTintColorB;         // +2EC
    unsigned char uiBodyTintColorA;         // +2ED
    void* pRelationshipA;                   // +2F0
    void* pMorphSliderValues;               // +2F8
    void* pTintingData;                     // +300
};

// Builds an empty non-player character with the default data and AI settings.
// src: PC_PDB_2019 0x1405ae800
TESNPC::TESNPC()
    : pHeadRelatedData(0), pFarSkin(0), pHeadPartsA(0), uiNumHeadParts(0), pMorphSliderValues(0)
{
    formType = 0x2d;
    InitializeData();
    SetAggression(0, false);
    SetConfidence(2, false);
    SetEnergyLevel(50, false);
    iFileOffset = 0;
    pRelationshipA = 0;
}
}   // namespace f4m_1405ae800

// @f4 0x1405aecd0
// TESNPC::InitializeData   tesnpc.cpp:599
namespace f4m_1405aece0 {
struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString(const char* apString);
    ~BGSLocalizedString();
};

class ActorValueInfo {
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    uint32_t unk168;
    uint32_t uiFlags;
    int32_t eType;
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);

    void* unk00;
    void* pProperties;
};

class ActorValue {
public:
    ActorValueInfo* unk000;
    ActorValueInfo* unk008;
    Unk40 unk010;
    Unk40 unk050;
    Unk40 unk090;
    ActorValueInfo* unk0D0;
    ActorValueInfo* unk0D8;
    Unk40 unk0E0;
    Unk40 unk120;
    Unk40 unk160;
    Unk40 unk1A0;
    Unk40 unk1E0;
    ActorValueInfo* unk220;
    ActorValueInfo* unk228;
    ActorValueInfo* unk230;
    ActorValueInfo* unk238;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    bool QEmpty() const { return size == 0; }
    iterator begin() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data) + size); }
};

class TESDataHandler {
public:
    Unk200 unk000;
    Unk200 unk200;
    Unk200 unk400;
    Unk200 unk600;
    Unk40 unk800;
    Unk40 unk840;
    Unk40 unk880;
    Unk40 unk8C0;
    Unk40 unk900;
    Unk40 unk940;
    void* unk980;
    void* unk988;
    void* unk990;
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* DAT_1458cf080;

// the default morph weight: one third each
extern const NiPoint3 kDefaultMorphWeight;

// Copies a point one float at a time through references, as the function's code does
inline void CopyPoint(NiPoint3& arDest, const NiPoint3& arSrc)
{
    arDest.x = arSrc.x;
    arDest.y = arSrc.y;
    arDest.z = arSrc.z;
}

// Q14: the constant 100.0f in the image (__real@42c80000), which the shared symbol map does not name yet
extern const float DAT_142c4b7a8;

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d0698;
extern BGSLocalizedString DAT_1458d0690;
void QEmptyString_2_destroy_empty();

class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESRace;
class TESObjectARMO;
class TESFurniture;
class BGSOutfit;
class TESFaction;
class BGSHeadPart;
class BGSRelationship;

// Q14: stand-in for the part of TESActorBase that lies before its BGSPropertySheet base
class TESActorBaseStart {
public:
    virtual void InitializeData();

    Unk40 unk008;
    Unk40 unk048;
    Unk40 unk088;
    Unk40 unk0C8;
    Unk40 unk108;
    Unk40 unk148;
    void* unk188;
    void* unk190;
    void* unk198;
};

class TESNPC : public TESActorBaseStart, public BGSPropertySheet {
public:
    struct HeadRelatedData {
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        void* unk00;
    };

    virtual void InitializeData();

    void ClearHeadParts();
    void ResetMorphSliderValues();

    Unk40 unk1B0;
    Unk40 unk1F0;
    void* unk230;
    void* unk238;
    TESClass* pCl;
    HeadRelatedData* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    uint32_t iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    TESNPC* pSoundCreature;
    BGSLocalizedString ShortName;
    TESObjectARMO* pFarSkin;
    TESFurniture* pPowerArmorFurn;
    BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    BGSListForm* pDefaultPackList;
    TESFaction* pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    uint8_t uiNumHeadParts;
    uint8_t ucSoundLevel;
    uint8_t uiBodyTintColorR;
    uint8_t uiBodyTintColorG;
    uint8_t uiBodyTintColorB;
    uint8_t uiBodyTintColorA;
    void* pRelationshipA;
    void* pMorphSliderValues;
    void* pTintingData;
};

// src: PC_PDB_2019 0x1405aece0
void TESNPC::InitializeData()
{
    fHeight = 1.0f;
    fHeightMax = 1.0f;
    CopyPoint(MorphWeight, kDefaultMorphWeight);
    if (pHeadRelatedData) {
        delete pHeadRelatedData;
        pHeadRelatedData = 0;
    }
    pCl = 0;
    pGiftFilter = 0;
    pCombatStyle = 0;
    ClearHeadParts();
    pOriginalRace = 0;
    pFaceNPC = 0;
    ucSoundLevel = 1;
    pSoundCreature = 0;
    pPowerArmorFurn = 0;
    pDefOutfit = 0;
    pSleepOutfit = 0;
    pDefaultPackList = 0;
    pCrimeFaction = 0;
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no name for its
    // guard yet
    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        new (&DAT_1458d0690) BGSLocalizedString(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    ShortName = DAT_1458d0690;
    uiBodyTintColorR = 0;
    uiBodyTintColorG = 0;
    uiBodyTintColorB = 0;
    uiBodyTintColorA = 0;
    pMorphSliderValues = 0;
    ResetMorphSliderValues();
    pTintingData = 0;
    pMorphRegionSliderValuesA = 0;
    pFacialBoneRegionSliderValues = 0;
    BSTArray<ActorValueInfo*>& rInfos = DAT_1458cf080->kActorValueInfos;
    for (BSTArray<ActorValueInfo*>::iterator it = rInfos.begin(), itEnd = rInfos.end(); it != itEnd; ++it) {
        ActorValueInfo* pInfo = *it;
        if (pInfo && pInfo->eType == 1 && !pInfo->QFlag1())
            SetPropertyValue(*pInfo, 0.0f);
    }
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk0D8, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk008, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk238, DAT_142c4b7a8);
}
}   // namespace f4m_1405aece0

// @f4 0x1405b2240
// TESNPC::ScaleSkinBones   tesnpc.cpp:6453
namespace f4m_1405b2250 {
class BSFixedString;
class HandleManager;
class NiAVObject;
class TESObjectREFR;

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;
extern const uint32_t DAT_1436e408c;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    void DecRefCount() { handleRefObject.DecRefCount(); }

private:
    unsigned char formState[0x20];
    BSHandleRefObject handleRefObject;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}

    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct BSTDefaultScatterTable;
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits>
class BSTScatterTableBase {
protected:
    typedef typename Traits::Entry Entry;
    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeIndex(0), endOfChain(reinterpret_cast<const Entry*>(&DAT_1436e408c)), entries(0) {}
    ~BSTScatterTableBase();

private:
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const Entry* endOfChain;
    uint64_t tableState;
    Entry* entries;
};

struct BSTHashMapHeader {
    uint64_t hashMapState;
};

template <class Key, class Value, class Table>
class BSTHashMap : private BSTHashMapHeader,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                       BSTScatterTableDefaultHashPolicy<Key>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class TESNPC {
    typedef BSPointerHandle<TESObjectREFR> ReferenceHandle;
    typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

public:
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const NiPoint3* weight) const;
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const BoneScaleMap* scales, bool applyToChildren) const;
    void FillBoneScaleMap(NiAVObject* root, BoneScaleMap*& scales, const NiPoint3* weight) const;
    const NiPoint3& GetWeight(const TESObjectREFR& reference, NiPoint3& weight) const;
};

// src: PC_PDB_2019 0x1405b2250
void TESNPC::ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const NiPoint3* weight) const {
    BoneScaleMap scaleMap;
    NiPointer<TESObjectREFR> resolvedReference;
    BoneScaleMap* scales = &scaleMap;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(reference, resolvedReference);
    TESObjectREFR* const object = resolvedReference.pointer;

    if (!weight && object) {
        NiPoint3 referenceWeight;
        referenceWeight = NiPoint3_ZERO;
        GetWeight(*object, referenceWeight);
        FillBoneScaleMap(root, scales, &referenceWeight);
    } else {
        FillBoneScaleMap(root, scales, weight);
    }
    ScaleSkinBones(reference, root, scales, false);
    if (object)
        object->DecRefCount();
}
}   // namespace f4m_1405b2250

// @f4 0x1405b26c0
// TESNPC::ScaleSkinBone   tesnpc.cpp:6819
namespace f4m_1405b26d0 {
// src: PC_PDB_2019 0x1405b26d0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, virtual slots and layouts of
// the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (members, the constructor from a string, the destructor and its parameter); a private
// stand-in because the shared BSFixedString header declares no members
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, the assignment and its parameter)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    operator TObject*() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class, members, the assignment and its parameter)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        float fw = arRhs.w;
        float fz = arRhs.z;
        float fy = arRhs.y;
        float fx = arRhs.x;
        x = fx;
        y = fy;
        z = fz;
        w = fw;
        return *this;
    }

    // align(16): measured need; the function differs on both unit flag sets without it
    __declspec(align(16)) float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155 (class, the copy constructor and its parameter, static members and the entry array; the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&aRhs.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&aRhs.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&aRhs.m_pEntry[2].x));
    }

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (class, members m_Rotate, m_Translate and m_fScale; the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39)
// src: PDB 1.10.155 (base, the destructor, members; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (base, virtual slots 40 to 57, members m_pkParent, m_kLocal and m_kWorld; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char unknown0b0[0x70];
};

// src: PDB 1.10.155 (members, the destructor, GetSize and GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters, overload pairs in descending slot
// order, member m_kChildren; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

class BSFlattenedBoneRef;

// The identity rotation constant (src: PDB 1.10.155, the static member NiMatrix3::IDENTITY), which the shared
// map does not name
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PDB 1.10.155 (class, base over NiNode, the nested FlattenedBone struct and its members, GetBoneByName
// and SetBoneRotate and their parameters, members iBoneCount, iExpandedBoneCount and pBoneA; the size, 0x180)
class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        unsigned char unknown099[0x7];
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);
    void SetBoneRotate(int aiBone, const NiMatrix3& kRot);

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    unsigned char unknown150[0x30];
};

// src: PDB 1.10.155 (class, members spBaseObj and iBone, the default constructor, GetRotate and SetRotate
// and their parameters; the size, 0x10)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : spBaseObj(), iBone(-1) {}

    const NiMatrix3& GetRotate() const
    {
        const NiMatrix3* pRotate = &NiMatrix3_IDENTITY;
        if (spBaseObj)
        {
            if (iBone >= 0)
            {
                const BSFlattenedBoneTree::FlattenedBone& rBone = static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->pBoneA[iBone];
                if (rBone.spGBNode)
                    pRotate = &rBone.spGBNode->m_kLocal.m_Rotate;
                else
                    pRotate = &rBone.Local.m_Rotate;
            }
            else
                pRotate = &spBaseObj->m_kLocal.m_Rotate;
        }
        return *pRotate;
    }

    void SetRotate(const NiMatrix3& arRotate) const
    {
        if (spBaseObj)
        {
            if (iBone >= 0)
                static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->SetBoneRotate(iBone, arRotate);
            else
                spBaseObj->m_kLocal.m_Rotate = arRotate;
        }
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (class BSUtilities: GetFlattenedBoneTree and NonUniformScaleAVObject and their parameters)
class BSUtilities
{
public:
    static BSFlattenedBoneTree* GetFlattenedBoneTree(NiAVObject* apObj);
    static void NonUniformScaleAVObject(NiMatrix3& arRot, float afXMult, float afYMult, float afZMult);
};

// src: PDB 1.10.155 (class TESNPC: ScaleSkinBone and its parameters)
class TESNPC
{
public:
    static void ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale);
};

// Scale the named bone's rotation by the given scale's Y and Z (its X stays): on a flattened bone tree the bone
// is reached by name through the tree's bone reference, and without one through the object's own named child.
void TESNPC::ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale)
{
    BSFixedString cboneName(apBoneName);
    BSFlattenedBoneTree* pBoneTree = BSUtilities::GetFlattenedBoneTree(apRoot);
    if (pBoneTree && pBoneTree->iBoneCount != 0)
    {
        for (unsigned int uiBone = 0; uiBone < static_cast<unsigned int>(pBoneTree->iBoneCount); ++uiBone)
        {
            BSFlattenedBoneRef foundBone;
            if (BSFlattenedBoneTree::GetBoneByName(pBoneTree, cboneName, foundBone))
            {
                NiMatrix3 rot = foundBone.GetRotate();
                BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
                foundBone.SetRotate(rot);
            }
        }
    }
    else
    {
        NiAVObject* pBone = apRoot->GetObjectByName(cboneName);
        if (pBone)
        {
            NiMatrix3 rot = pBone->m_kLocal.m_Rotate;
            BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
            pBone->m_kLocal.m_Rotate = rot;
        }
    }
}
}   // namespace f4m_1405b26d0

// @f4 0x1405b2ff0
// TESNPC::GetRootBehaviorGraphName   tesnpc.cpp:772
namespace f4m_1405b3000 {
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
class BSFixedString {
public:
  void *data;
  BSFixedString();
  BSFixedString(const char *apString);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &aRhs);
  BSFixedString &operator=(BSFixedString &&aRhs);
  unsigned int QLength() const;
  const char *QString() const;
};
class TESModel {
public:
  virtual ~TESModel();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual const char *GetModel() const;
  char pad[0x28];
};
class TESRace {
public:
  char pad[0x2e8];
  TESModel behaviorGraph[2];
  BSFixedString rootBehaviorGraphName[2];
};
enum SEX { SEX_MALE, SEX_FEMALE };
namespace FilePathUtilities {
bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName,
               BSStaticStringT<260> &arsFileName);
}
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char *apRaceFormProject,
                                    BSFixedString &arFirstPersonProject);
bool GetRootBehaviorFilenameFromProject(const char *apRootDir,
                                        const char *apProjectFilename,
                                        BSStaticStringT<260> &arsFilePath);
}
class TESNPC {
public:
  static bool GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                       BSFixedString &arOutFileName,
                                       bool abFirst);
};
// src: PC_PDB_2019 0x1405b3000
bool TESNPC::GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                      BSFixedString &arOutFileName,
                                      bool abFirst) {
  bool result = false;
  if (!abFirst) {
    arOutFileName = arRace.rootBehaviorGraphName[aeSex];
    result = arOutFileName.QLength() != 0;
  }
  if (!result) {
    BSFixedString firstPersonProject;
    const char *project;
    if (abFirst && AnimationSystemUtils::GetPotentialFirstPersonProject(
                       arRace.behaviorGraph[aeSex].GetModel(),
                       firstPersonProject))
      project = firstPersonProject.QString();
    else
      project = arRace.behaviorGraph[aeSex].GetModel();
    BSStaticStringT<260> rootgraphname;
    BSStaticStringT<260> rootdir;
    BSStaticStringT<260> filename;
    FilePathUtilities::SplitPath(project, rootdir, filename);
    if (AnimationSystemUtils::GetRootBehaviorFilenameFromProject(
            rootdir.c_str(), filename.c_str(), rootgraphname)) {
      arOutFileName = BSFixedString(rootgraphname.c_str());
      result = true;
    }
  }
  return result;
}
}   // namespace f4m_1405b3000

// @f4 0x1405b3980
// TESNPC::AddRelationship   tesnpc.cpp:5536
namespace f4m_1405b3990 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct PendingList;
void BSTArrayHeapAllocator_ctor(PendingList* list);
void BSTArrayBase_ctor(void* base);

// A heap-allocated BSTArray of pending items.  src: modding community (BSTArray)
struct PendingList {
    PendingList() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

void AddUnique(PendingList* list, void* const* item);

struct PendingOwner {
    void TESNPC_AddRelationship(void* item);

    uint8_t unk00[0x2f0];
    PendingList* pending;
};

// Queues item, creating the pending list on first use.
void PendingOwner::TESNPC_AddRelationship(void* item) {
    if (!pending) {
        void* memory = GetMemoryManager().Allocate(sizeof(PendingList), 0, false);
        pending = memory ? new (memory) PendingList() : 0;
    }
    AddUnique(pending, &item);
}
}   // namespace f4m_1405b3990

// @f4 0x1405b3ef0
// TESNPC::ClearUniqueActor   tesnpc.cpp:322
namespace f4m_1405b3f00 {
// src: modding community, TESForm layout and record flags
class TESFile;
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    enum RecordFlag : uint32_t {
        kTemporary = 1u << 14
    };

    uint32_t formFlags;
    uint32_t formID;

    bool IsTemporary() const
    {
        return (formFlags & kTemporary) != 0;
    }
};

// src: RTTI, lock type
class BSReadWriteLock {
public:
    void UnlockWrite();
};

// src: reasoned name, chained bucket with a key and mapped form
struct FormEditorIDEntry {
    const char* editorID;
    TESForm* form;
    FormEditorIDEntry* next;
};

extern uint32_t DAT_1437154ac;
extern uint32_t DAT_1437154b0;
extern FormEditorIDEntry* DAT_1437154b8;
extern FormEditorIDEntry* DAT_1437154c8;
extern BSReadWriteLock DAT_1459dae90;

const char* TESObjectREFR_GetOriginalObjectReference(TESForm* form);
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* editorID, uint32_t seed);

// src: reasoned name, scopes a write lock around the lookup table update
class FormEditorIDWriteGuard {
public:
    explicit FormEditorIDWriteGuard(BSReadWriteLock& lock) : lock(lock)
    {
        BSReadWriteLock_LockForWrite(&lock);
    }

    ~FormEditorIDWriteGuard()
    {
        lock.UnlockWrite();
    }

private:
    BSReadWriteLock& lock;
};

// src: reasoned name, removes a form's editor ID from the lookup table
void RemoveFormEditorID(TESForm* form)
{
    if (!form || form->IsTemporary() || !form->formID) {
        return;
    }

    const char* editorID = TESObjectREFR_GetOriginalObjectReference(form);
    FormEditorIDWriteGuard guard(DAT_1459dae90);

    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, editorID, 0);

        if (DAT_1437154c8) {
            FormEditorIDEntry* entry = &DAT_1437154c8[(DAT_1437154ac - 1) & hash];
            if (entry->next) {
                FormEditorIDEntry* end = DAT_1437154b8;
                FormEditorIDEntry* previous = nullptr;
                do {
                    if (entry->editorID == editorID) {
                        FormEditorIDEntry* next = entry->next;
                        if (next == end) {
                            if (previous) {
                                previous->next = end;
                            }
                            entry->next = nullptr;
                        } else {
                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++DAT_1437154b0;
                        break;
                    }

                    previous = entry;
                    entry = entry->next;
                } while (entry != end);
            }
        }
    }
}
}   // namespace f4m_1405b3f00

// @f4 0x1405b3ff0
// TESNPC::GetUniqueActor   tesnpc.cpp:337
namespace f4m_1405b4000 {
// src: RTTI (class key)
class Actor;
// src: RTTI (class key)
class TESNPC;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { lock.BSReadWriteLock_UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_2(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the unique-actor hash table.  src: reasoned (key, value, next: 24 bytes)
struct UniqueActorEntry {
    const TESNPC* key;
    Actor* value;
    UniqueActorEntry* next;
};

// A hash table from actor base to its unique actor.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct UniqueActorMap {
    UniqueActorEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_2(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        UniqueActorEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    UniqueActorEntry* sentinel;
    uint64_t pad20;
    UniqueActorEntry* entries;
};

// The actor of each unique actor base.  src: reasoned (read by GetUniqueActor)
extern UniqueActorMap DAT_1437154a0;
// The lock of the unique actor table.  src: reasoned (held while they are read)
extern BSReadWriteLock DAT_1459dae90;

// An actor base.  src: RTTI
class TESNPC {
public:
    static Actor* GetUniqueActor(TESNPC* npc);
};

// The one actor made from a unique actor base, or none.  src: modding community (Buffout 4 PDB)
Actor* TESNPC::GetUniqueActor(TESNPC* npc)
{
    Actor* result = 0;
    if (npc) {
        BSAutoReadLock locker(DAT_1459dae90);
        UniqueActorEntry* entry = DAT_1437154a0.Find(npc);
        if (entry) {
            result = entry->value;
        }
    }
    return result;
}
}   // namespace f4m_1405b4000

// @f4 0x1405b81a0
// TESNPC::CopyFromTemplateForms   tesnpc.cpp:2876
namespace f4m_1405b81b0 {
class BaseFormComponent;
class TESForm;
class TESActorBase;
class TESNPC;
class TESRace;
class TESClass;
class TESCombatStyle;
class TESFaction;
class TESFurniture;
class TESLevItem;
class TESObjectARMO;
class BGSVoiceType;
class BGSAttackDataMap;
class BGSOutfit;
class BGSListForm;
struct NPCHeadData;

// Component and form layout from their constructors and secondary vtables.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* source);
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& source);

private:
    const char* text;
};

class CreatureSounds {
public:
    void Copy(CreatureSounds* source);
};

class BGSSoundTagComponent : public BaseFormComponent {};

namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    uint8_t itemArray[0x18];
};
}
}

class TESForm {
public:
    struct VTable {
        uintptr_t beforeAddChange[0x68 / 8];
        bool (*AddChange)(TESForm*, int32_t);
        uintptr_t beforeObjectTemplateItems[(0x220 - 0x70) / 8];
        BGSMod::Template::Items* (*GetObjectTemplateItems)(TESForm*);
        uintptr_t beforeSoundTag[1];
        BGSSoundTagComponent* (*GetSoundTag)(TESForm*);
        uintptr_t beforeAutoCalc[(0x260 - 0x238) / 8];
        bool (*GetAutoCalc)(TESForm*);
        void (*SetAutoCalc)(TESForm*, bool);
        uintptr_t beforeCombatStyle[(0x340 - 0x270) / 8];
        TESCombatStyle* (*GetCombatStyle)(TESForm*);
        void (*SetCombatStyle)(TESForm*, TESCombatStyle*);
    };

    const VTable* Virtuals() const { return *reinterpret_cast<const VTable* const*>(this); }
    virtual ~TESForm();

    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
    uint8_t field1B[5];
};

class TESBoundObject : public TESForm {
public:
    void CopyBoundData(TESBoundObject* source);

    int16_t bounds[2][3];
    BGSMod::Template::Items objectTemplate;
    uint8_t previewTransform[0x10];
    BGSSoundTagComponent soundTag;
};

class TESBoundAnimObject : public TESBoundObject {};

void SetFormComponentWord7(void* data, uint16_t value);
void SetFormComponentWord8(void* data, uint16_t value);
void SetFormComponentWord9(void* data, uint16_t value);
void SetFormComponentWord10(void* data, uint16_t value);

class TESActorBaseData : public BaseFormComponent {
public:
    enum TEMPLATE_USE_FLAG {
        kTraits,
        kStats,
        kFactions,
        kSpellList,
        kAIData,
        kAIPackages,
        kModelAnimation,
        kBaseData,
        kInventory,
        kScript,
        kDefaultPackageList,
        kAttackData,
        kKeywords,
        kTemplateUseFlagCount
    };

    virtual void CopyFromTemplateForms(TESActorBase** templates);
    bool GetUsesTemplate() const;
    bool QCopiedTemplate();
    void SetCopiedTemplate(bool copied);
    bool GetTemplateUseFlag(TEMPLATE_USE_FLAG flag) const;
    static TESForm* GetLeveledTemplateForFlagInHierarchy(TESActorBase* actor, TEMPLATE_USE_FLAG flag);
    void SetTemplateForm(TESForm* form, TEMPLATE_USE_FLAG flag);
    void SetVoiceType(BGSVoiceType* voice);
    void SetFlags(int32_t flags);
    void SetFlagBit(int32_t flag, bool value, bool notify);
    void SetXPValueOffset(int16_t offset);
    void SetLevel(uint16_t value) { SetFormComponentWord7(this, value); }
    void SetCalcLevelMin(uint16_t value) { SetFormComponentWord8(this, value); }
    void SetCalcLevelMax(uint16_t value) { SetFormComponentWord9(this, value); }
    TESActorBaseData& GetActorBaseData() { return *this; }

    uint32_t actorFlags;
    int16_t xpValueOffset;
    uint16_t level;
    uint16_t calcLevelMin;
    uint16_t calcLevelMax;
    uint16_t dispositionBase;
    uint16_t templateUseFlags;
    uint16_t bleedoutOverride;
    uint8_t beforeDeathItem[6];
    TESLevItem* deathItem;
    BGSVoiceType* voiceType;
    uint8_t remainingActorData[0x38];

protected:
    bool HasCreatureSounds() const { return (actorFlags >> 8) & 1; }
    bool UsesPlayerLevel() const { return (actorFlags >> 7) & 1; }
    void CopyFactions(const TESActorBaseData& source);
};

class TESContainer : public BaseFormComponent { uint8_t items[0x10]; };
class TESSpellList : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t spellData;
};
class TESAIForm : public BaseFormComponent {
public:
    void CopyAIData(TESAIForm* source);
    void CopyAIPackageList(TESAIForm* source);
    uint8_t aiAndPackageData[0x20];
};
class TESFullName : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    BSFixedStringCS fullName;
};
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t destructionData;
};
class BGSSkinForm : public BaseFormComponent { public: TESObjectARMO* skin; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t keywords[0x10];
};
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    void SetAttackDataMap(BGSAttackDataMap* map);
    BGSAttackDataMap* attackDataMap;
};
class BGSPerkRankArray : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t perks[0x10];
};
class BGSPropertySheet : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
    uint64_t properties;
};

class TESActorBase : public TESBoundAnimObject,
                     public TESActorBaseData,
                     public TESContainer,
                     public TESSpellList,
                     public TESAIForm,
                     public TESFullName,
                     public ActorValueOwner,
                     public BGSDestructibleObjectForm,
                     public BGSSkinForm,
                     public BGSKeywordForm,
                     public BGSAttackDataForm,
                     public BGSPerkRankArray,
                     public BGSPropertySheet {};

class TESRace : public TESForm {
public:
    uint8_t beforeAttackData[0x78];
    BGSAttackDataForm attackData;
};

class TESRaceForm : public BaseFormComponent { public: TESRace* race; };
class BGSOverridePackCollection : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t overridePackages[0x30];
};
class BGSForcedLocRefType : public BaseFormComponent { uint64_t forcedLocRefType; };
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t terminal;
};
class MenuOpenCloseEvent;
template <class Event> class BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual uint32_t ProcessEvent(const Event&, BSTEventSource<Event>*);
};

class BGSAttachParentArray : public BaseFormComponent {
    uint8_t attachKeywords[0x10];
};

class TESNPC : public TESActorBase,
               public TESRaceForm,
               public BGSOverridePackCollection,
               public BGSForcedLocRefType,
               public BGSNativeTerminalForm,
               public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void CopyFromTemplateForms(TESActorBase** templates);
    void UpdateAttachPointsFromRace(TESRace* oldRace);
    void CopyHeadData(const TESNPC* source, bool copyMorphs);
    void AutoCalcSkillsAttributes();
    TESClass* GetClass() const { return npcClass; }
    void SetClass(TESClass* value)
    {
        npcClass = value;
        Virtuals()->AddChange(this, 0x400);
    }

    BGSAttachParentArray attachParents;
    uint32_t npcData;
    uint16_t npcValue;
    uint8_t inventoryFlags;
    TESClass* npcClass;
    NPCHeadData* headData;
    BGSListForm* aiPackageList;
    TESCombatStyle* combatStyle;
    uint8_t faceData[0x18];
    NiPoint3 weight;
    float heightMin;
    float heightMax;
    union {
        CreatureSounds* creatureSounds;
        TESNPC* soundCreature;
    };
    BSFixedStringCS shortName;
    TESObjectARMO* farSkin;
    TESFurniture* furniture;
    BGSOutfit* defaultOutfit;
    BGSOutfit* sleepingOutfit;
    BGSListForm* defaultPackList;
    TESFaction* crimeFaction;
    uint8_t headPartData[0x19];
    uint8_t traitFlags;

private:
    static void CopyTemplateSkin(TESActorBaseData& data, TESObjectARMO*& skin,
                                 TESObjectARMO*& farSkin, uint16_t& npcValue, const TESNPC& source)
    {
        TESObjectARMO* templateSkin = source.skin;
        const uint16_t disposition = data.dispositionBase;
        skin = templateSkin;
        farSkin = source.farSkin;
        npcValue = source.npcValue;
        SetFormComponentWord10(&data, disposition);
    }

    void RecalculateSkillsIfReady()
    {
        if (Virtuals()->GetAutoCalc(this) && race && GetClass()) {
            if (Virtuals()->GetAutoCalc(this)) {
                AutoCalcSkillsAttributes();
            }
            Virtuals()->AddChange(this, 0x208);
        }
    }

    void SetSoundCreature(TESNPC* source);
    CreatureSounds* GetOrCreateCreatureSounds();
};

struct NPCTemplateResolver {
    TESNPC* npc;
    TESNPC*& source;
    TESActorBase**& templates;

    // Selects the template for the requested flag and resolves its own template if needed.
    TESNPC* lambda_7de9b697_op_call(TESActorBaseData::TEMPLATE_USE_FLAG flag);
};

namespace TESObjectREFR_Events {
void SendResolveNPCTemplatesEvent(uint32_t formID);
}

extern "C" BaseFormComponent* TESForm_GetFormComponent(TESForm* form, uint32_t componentType);
extern void* GetInitializedRegistryObject25();
extern "C" __declspec(thread) uint32_t etMemContextS;  // Current heap context.

class ScopedNPCHeapContext {
public:
    ScopedNPCHeapContext() : previous(etMemContextS) { etMemContextS = 0x62; }
    ~ScopedNPCHeapContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x1405b81b0
void TESNPC::CopyFromTemplateForms(TESActorBase** templates)
{
    ScopedNPCHeapContext heapContext;
    if ((!GetUsesTemplate() && !templates) || QCopiedTemplate()) {
        return;
    }

    TESObjectREFR_Events::SendResolveNPCTemplatesEvent(formID);
    TESNPC* source = 0;
    NPCTemplateResolver resolve = {this, source, templates};

    if ((source = resolve.lambda_7de9b697_op_call(kInventory)) && GetTemplateUseFlag(kInventory)) {
        const uint32_t containerComponent = 'TNCC';
        BaseFormComponent* container = TESForm_GetFormComponent(this, containerComponent);
        BaseFormComponent* sourceContainer = TESForm_GetFormComponent(source, containerComponent);
        container->CopyComponent(sourceContainer);
        furniture = source->furniture;
        defaultOutfit = source->defaultOutfit;
        sleepingOutfit = source->sleepingOutfit;
        inventoryFlags = source->inventoryFlags;
    }

    if ((source = resolve.lambda_7de9b697_op_call(kBaseData)) && GetTemplateUseFlag(kBaseData)) {
        TESFullName::CopyComponent(static_cast<TESFullName*>(source));
        shortName = source->shortName;
        SetFlags(actorFlags ^ ((source->actorFlags ^ actorFlags) & 0x90284a));
        BGSNativeTerminalForm::CopyComponent(static_cast<BGSNativeTerminalForm*>(source));
    }

    if ((source = resolve.lambda_7de9b697_op_call(kTraits)) && GetTemplateUseFlag(kTraits)) {
        deathItem = source->deathItem;
        SetVoiceType(source->voiceType);
        SetFlagBit(1, (source->actorFlags >> 0) & 1, true);
        SetFlagBit(0x80000, (source->actorFlags >> 19) & 1, true);

        TESRace* oldRace = race;
        race = source->race;
        if (oldRace != race && oldRace && oldRace->attackData.attackDataMap == attackDataMap) {
            SetAttackDataMap(race->attackData.attackDataMap);
        }
        UpdateAttachPointsFromRace(oldRace);

        heightMin = source->heightMin;
        heightMax = source->heightMax;
        weight = source->weight;
        CopyTemplateSkin(GetActorBaseData(), skin, farSkin, npcValue, *source);
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(source));

        if (source->HasCreatureSounds() && source->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(source->HasCreatureSounds() ? source->creatureSounds : nullptr);
        } else {
            SetSoundCreature(source->HasCreatureSounds() ? 0 : source->soundCreature);
        }

        traitFlags = source->traitFlags;
        soundTag.CopyComponent(source->Virtuals()->GetSoundTag(source), this);
        CopyBoundData(source);
        CopyHeadData(source, true);
        attachParents.CopyComponent(&source->attachParents, this);
        objectTemplate.CopyComponent(source->Virtuals()->GetObjectTemplateItems(source), this);
    }

    if (!creatureSounds) {
        if (source->HasCreatureSounds() && source->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(source->HasCreatureSounds() ? source->creatureSounds : nullptr);
        } else {
            SetSoundCreature(source->HasCreatureSounds() ? 0 : source->soundCreature);
        }
    }

    if ((source = resolve.lambda_7de9b697_op_call(kKeywords)) && GetTemplateUseFlag(kKeywords)) {
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(source));
    }

    if ((source = resolve.lambda_7de9b697_op_call(kStats)) && GetTemplateUseFlag(kStats)) {
        SetClass(source->GetClass());
        SetLevel(source->level);
        SetFlagBit(0x80, (source->actorFlags >> 7) & 1, true);
        SetCalcLevelMin(source->calcLevelMin);
        SetCalcLevelMax(source->calcLevelMax);
        SetXPValueOffset(source->xpValueOffset);
        BGSPropertySheet::CopyComponent(static_cast<BGSPropertySheet*>(source), this);
        if (UsesPlayerLevel()) {
            Virtuals()->SetAutoCalc(this, true);
        } else {
            Virtuals()->SetAutoCalc(this, source->Virtuals()->GetAutoCalc(source));
        }
        SetFlagBit(0x40000, (source->actorFlags >> 18) & 1, true);
        bleedoutOverride = source->bleedoutOverride;
    }

    if ((source = resolve.lambda_7de9b697_op_call(kFactions)) && GetTemplateUseFlag(kFactions)) {
        CopyFactions(*source);
        crimeFaction = source->crimeFaction;
    }

    if ((source = resolve.lambda_7de9b697_op_call(kSpellList)) && GetTemplateUseFlag(kSpellList)) {
        TESSpellList::CopyComponent(static_cast<TESSpellList*>(source));
        BGSPerkRankArray::CopyComponent(static_cast<BGSPerkRankArray*>(source));
    }

    if ((source = resolve.lambda_7de9b697_op_call(kAIData)) && GetTemplateUseFlag(kAIData)) {
        CopyAIData(source);
        Virtuals()->SetCombatStyle(this, source->Virtuals()->GetCombatStyle(source));
        aiPackageList = source->aiPackageList;
    }

    if ((source = resolve.lambda_7de9b697_op_call(kAIPackages)) && GetTemplateUseFlag(kAIPackages)) {
        CopyAIPackageList(source);
    }

    if ((source = resolve.lambda_7de9b697_op_call(kDefaultPackageList)) && GetTemplateUseFlag(kDefaultPackageList)) {
        defaultPackList = source->defaultPackList;
        BGSOverridePackCollection::CopyComponent(&static_cast<BGSOverridePackCollection&>(*source));
    }

    if ((source = resolve.lambda_7de9b697_op_call(kAttackData)) && GetTemplateUseFlag(kAttackData)) {
        if (source->attackDataMap != source->race->attackData.attackDataMap) {
            BGSAttackDataForm::CopyComponent(&static_cast<BGSAttackDataForm&>(*source));
        } else {
            SetAttackDataMap(source->attackDataMap);
        }
    }
    if (!attackDataMap) {
        SetAttackDataMap(race->attackData.attackDataMap);
    }

    RecalculateSkillsIfReady();

    for (unsigned flagIndex = 0; flagIndex < kTemplateUseFlagCount; ++flagIndex) {
        const TEMPLATE_USE_FLAG flag = static_cast<TEMPLATE_USE_FLAG>(flagIndex);
        if (GetTemplateUseFlag(flag)) {
            if (TESForm* form = GetLeveledTemplateForFlagInHierarchy(this, flag)) {
                SetTemplateForm(form, flag);
            }
        }
    }

    if (!Virtuals()->GetCombatStyle(this)) {
        Virtuals()->SetCombatStyle(this, static_cast<TESCombatStyle*>(GetInitializedRegistryObject25()));
    }
    SetCopiedTemplate(true);
}
}   // namespace f4m_1405b81b0

// @f4 0x1405b9190
// TESNPC::InitWornObject   tesnpc.cpp:3405
namespace f4m_1405b91a0 {
extern const unsigned BGSEquipIndex_DEFAULT;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(BGSEquipIndex_DEFAULT) {}
  BGSEquipIndex(unsigned value) : index(value) {}
};
class BGSEquipSlot;
struct EquipSlotData {
  BGSEquipSlot *slot;
  void *slotData;
};
struct EquipSlots : BSTArrayHeapAllocator, BSTArrayBase {};
class TESForm;
class TBO_InstanceData;
extern BGSEquipSlot *BGSEquipType_GetEquipSlotForForm(TESForm *, const TBO_InstanceData *);
class TESRace {
public:
  char raceData[0x5d8];
  EquipSlots EquipSlotArray;
  BGSEquipIndex GetEquipIndexForForm(TESForm *object,
                                     const TBO_InstanceData *data) const {
    return GetEquipIndex(BGSEquipType_GetEquipSlotForForm(object, data));
  }
  BGSEquipIndex GetEquipIndex(BGSEquipSlot *slot) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < EquipSlotArray.size && found == ~0u; ++i) {
      if (static_cast<const EquipSlotData *>(EquipSlotArray.data)[i].slot ==
          slot)
        found = i;
    }
    return BGSEquipIndex(found);
  }
};
class TESForm {
public:
  enum { Armor = 29, Light = 34, Weapon = 43, Ammo = 44 };
  char header[0x1a];
  unsigned char cFormType;
};

class TESObjectLIGH : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TESAmmo : public TESForm {};
class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() {
    long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    return remaining;
  }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
class TESObjectARMO : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char properties[0x46];
    unsigned short usIndex;
  };
  char armorComponents[0x250 - sizeof(TESForm)];
  InstanceData data;
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &source)
      : BGSObjectInstance(source.pObject, source.spInstanceData) {}
};
class BipedAnim;
extern void BipedAnim_SetBipedAmmo(BipedAnim *, TESAmmo *);

extern void BipedAnim_SetBipedWeapon(BipedAnim *,
                          const BGSObjectInstanceT<TESObjectWEAP> &,
                          BGSEquipIndex);
extern void BipedAnim_SetBipedTorch(BipedAnim *, TESObjectLIGH *, BGSEquipIndex);
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
extern void TESObjectARMO_AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &, TESRace *,
                          const BipedPtr &, int, unsigned short);

class TESNPC {
public:
  char actorBaseState[0x70];
  unsigned actorFlags;
  char npcState[0x144];
  TESRace *race;
  bool InitWornObject(const BipedPtr &aspBipedAnim,
                      const BGSObjectInstance &arObject);
};

// src: PC_PDB_2019 0x1405b91a0
bool TESNPC::InitWornObject(const BipedPtr &aspBipedAnim,
                            const BGSObjectInstance &arObject) {
  bool initialized = false;
  if (arObject.pObject) {
    switch (arObject.pObject->cFormType) {
    case TESForm::Armor: {
      BGSObjectInstanceT<TESObjectARMO> armor(arObject);
      unsigned short index =
          armor.spInstanceData
              ? static_cast<TESObjectARMO::InstanceData *>(
                    armor.spInstanceData.pointer)
                    ->usIndex
              : static_cast<TESObjectARMO *>(armor.pObject)->data.usIndex;
      TESObjectARMO_AddToBiped(armor, race, aspBipedAnim, actorFlags & 1, index);
      initialized = true;
      break;
    }
    case TESForm::Light: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      BipedAnim_SetBipedTorch(aspBipedAnim.pointer,
                    static_cast<TESObjectLIGH *>(arObject.pObject), index);
      initialized = true;
      break;
    }
    case TESForm::Weapon: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      BipedAnim_SetBipedWeapon(aspBipedAnim.pointer,
                    BGSObjectInstanceT<TESObjectWEAP>(arObject), index);
      initialized = true;
      break;
    }
    case TESForm::Ammo:
      BipedAnim_SetBipedAmmo(aspBipedAnim.pointer,
                    static_cast<TESAmmo *>(arObject.pObject));
      initialized = true;
      break;
    }
  }
  return initialized;
}
}   // namespace f4m_1405b91a0

// @f4 0x1405b9b20
// TESNPC::AddUniqueHeadType   tesnpc.cpp:6041
namespace f4m_1405b9b30 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405b9b30Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown1405b9b30Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void GlobalFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void MemoryManager::GlobalFree(void* apMemory)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(apMemory, false);
}

class BGSHeadPart;

namespace BSContainer {
    // What a ForEach functor tells the loop.  src: PC_PDB_2019 BSContainer::ForEachResult
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown1405b9b30Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown1405b9b30Array()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    explicit Unknown1405b9b30Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown1405b9b30Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown1405b9b30Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown1405b9b30Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return last;
    }

    template <class F>
    void ForEach(const F& functor) const
    {
        for (BGSHeadPart** it = begin(), **last = end(); it != last; ++it) {
            if (functor(*it) != BSContainer::Continue) {
                break;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1405b9b30HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(data); }

    uint32_t GetItemIndex(BGSHeadPart* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint8_t cFlags;
    uint32_t eType;
    Unknown1405b9b30HeapArray ExtraParts;
};

namespace TESNPCHelper {
    // Flattens head parts into one array.  src: PC_PDB_2019 TESNPCHelper::MergeHeadPartsFunctor
    struct MergeHeadPartsFunctor {
        MergeHeadPartsFunctor(Unknown1405b9b30Array& arHeadPartA, uint32_t& aruiUsedFlags) : pHeadPartA(&arHeadPartA), puiUsedFlags(&aruiUsedFlags) {}

        BSContainer::ForEachResult operator()(BGSHeadPart* apHeadPart) const;

        Unknown1405b9b30Array* pHeadPartA;
        uint32_t* puiUsedFlags;
    };
}

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    void AddUniqueHeadType(BGSHeadPart* apHeadPart);
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    // Frees an array of head parts; returns the count left.
    static unsigned int FreeHeadParts(BGSHeadPart**& arpHeadParts, unsigned int auiCount)
    {
        if (arpHeadParts) {
            MemoryManager::GlobalFree(arpHeadParts);
            arpHeadParts = nullptr;
            auiCount = 0;
        }
        return auiCount;
    }

    // Frees the head parts.  src: f4decomp_symbols.json (TESNPC::ClearHeadParts)
    void ClearHeadParts()
    {
        uiNumHeadParts = static_cast<unsigned char>(FreeHeadParts(pHeadPartsA, uiNumHeadParts));
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Adds a head part, replacing the one of the same type and its extra parts, then rebuilds the merged head part list.
// src: PC_PDB_2019 0x1405b9b30
void TESNPC::AddUniqueHeadType(BGSHeadPart* apHeadPart)
{
    BGSHeadPart* existing = nullptr;
    for (uint32_t i = 0; existing == nullptr && i < uiNumHeadParts; ++i) {
        BGSHeadPart* headPart = pHeadPartsA[i];
        if (headPart && apHeadPart->eType == headPart->eType) {
            existing = headPart;
        }
    }

    Unknown1405b9b30Array temparray(uiNumHeadParts);
    for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
        if (existing) {
            if (existing == pHeadPartsA[i] || existing->ExtraParts.GetItemIndex(pHeadPartsA[i]) != 0xffffffff) {
                continue;
            }
        }
        temparray.Add(pHeadPartsA[i]);
    }
    temparray.Add(apHeadPart);

    uint32_t uiusedFlags = 0;
    Unknown1405b9b30Array flattenedHeadPartsA;
    temparray.ForEach(TESNPCHelper::MergeHeadPartsFunctor(flattenedHeadPartsA, uiusedFlags));

    ClearHeadParts();
    if (flattenedHeadPartsA.size) {
        unsigned int count = uiNumHeadParts;
        CopyHeadPartsFrom(flattenedHeadPartsA.Data(), flattenedHeadPartsA.size, pHeadPartsA, count);
        uiNumHeadParts = static_cast<unsigned char>(count);
    }
}
}   // namespace f4m_1405b9b30

// @f4 0x1405c0380
// TESNPC::SetAlternateHeadPartList   tesnpc.cpp:6258
namespace f4m_1405c0390 {
class BGSHeadPart;
class TESNPC {
public:
  static void SetAlternateHeadPartList(const TESNPC *apNPC,
                                       BGSHeadPart **apList, unsigned auiCount);
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Allocation : BSTArrayHeapAllocator {
  Allocation() { BSTArrayHeapAllocator_ctor(this); }
};
struct Count : BSTArrayBase {
  Count() { BSTArrayBase_ctor(this); }
};
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct HeadParts : Allocation, Count {
  static void *operator new(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, n, 0, false);
  }
};
struct Entry {
  const TESNPC *key;
  HeadParts *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned __int64, unsigned);
__declspec(noalias) extern bool BSTScatterTableKernel_SetAt(void *, Entry *, unsigned, const TESNPC *const &,
                          HeadParts *const &, void *);
extern void BSTScatterTableBase_Rehash(void *);
extern void *BSTArray_scalar_deleting_destructor(HeadParts *, unsigned);
struct HeadPartTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const TESNPC *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const TESNPC *key, HeadParts *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && e->key != key) {
          e = e->next;
          if (!e)
            break;
          if (e == sentinel) {
            e = 0;
            break;
          }
        }
        found = e;
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
extern HeadPartTable DAT_143715308;
// src: PC_PDB_2019 0x1405c0390
void TESNPC::SetAlternateHeadPartList(const TESNPC *apNPC, BGSHeadPart **apList,
                                      unsigned auiCount) {
  if (!apNPC)
    return;
  const TESNPC *const npc = apNPC;
  HeadPartTable &table = DAT_143715308;
  HeadParts *parray = 0;
  table.Get(npc, parray);
  if (auiCount) {
    if (!parray) {
      parray = new HeadParts;
      HeadParts *value = parray;
      const TESNPC *const &key = apNPC;
      unsigned crc;
      struct NoOpPreviousValueFunctor {
      } previous;
      BSCRC32_GenerateCRC_2(crc, reinterpret_cast<size_t>(npc), 0);
      unsigned hash = crc;
      while (!BSTScatterTableKernel_SetAt(&table, table.entries, hash, key, value, &previous))
        BSTScatterTableBase_Rehash(&table);
    } else if (parray->data) {
      parray->Deallocate();
      parray->size = 0;
    }
    for (unsigned i = 0; i < auiCount; ++i, ++apList) {
      struct Functor {
        const void *vtable;
        BSTArrayHeapAllocator *allocator;
      };
      extern char DAT_142c4a948[], DAT_142c496c8[];
      Functor f = {DAT_142c4a948, parray};
      unsigned slot = parray->AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
          parray->capacity, sizeof(*apList));
      f.vtable = DAT_142c496c8;
      if (slot != ~0u)
        new (static_cast<BGSHeadPart **>(parray->data) + slot)
            BGSHeadPart *(*apList);
    }
  } else if (parray) {
    unsigned hash = HeadPartTable::Hash(npc);
    if (table.entries) {
      Entry *cursor = table.entries + (hash & (table.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == npc) {
            parray = cursor->value;
            Entry *next = cursor->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++table.availability.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != table.sentinel);
      }
    }
    if (parray)
      BSTArray_scalar_deleting_destructor(parray, 1);
  }
}
}   // namespace f4m_1405c0390

// @f4 0x1405c0fb0
// TESNPC::GetOrCreateCreatureSounds   tesnpc.cpp:5185
namespace f4m_1405c0fc0 {
// src: PC_PDB_2019 0x1405c0fc0
// Returns the NPC's creature sounds, creating an empty set (and marking the NPC as having its own) when needed.

class MemoryManager
{
public:
    void* Allocate(size_t aSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class CreatureSounds;
};

extern MemoryManager DAT_1438cc980;   // the engine memory manager
extern unsigned int DAT_1438cce00;    // its initialisation state

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase's constructor

class CreatureSounds
{
public:
    static void* operator new(size_t aSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(aSize, 0, false);
    }

    CreatureSounds()
    {
        BSTArrayHeapAllocator_ctor(&kSoundsAlloc);
        BSTArrayBase_ctor(&kSoundsBase);
        bInheritedSounds = false;
    }

    BSTArrayHeapAllocator kSoundsAlloc;
    BSTArrayBase kSoundsBase;
    uint32_t pad14;
    bool bInheritedSounds;
};

class TESActorBaseData
{
public:
    void SetFlag(unsigned int auiFlag, bool abSet, bool abChanged);
    bool GetUsesOwnSounds() const { return (iActorBaseFlags >> 8) & 1; }

    void* vtable;
    uint32_t iActorBaseFlags;
};

class TESNPC
{
public:
    CreatureSounds* GetOrCreateCreatureSounds();
    bool HasOwnCreatureSounds() const { return actorData.GetUsesOwnSounds() && pCreatureSounds != 0; }

    uint8_t unk000[0x68];
    TESActorBaseData actorData;
    uint8_t unk078[0x290 - 0x78];
    CreatureSounds* pCreatureSounds;
};

CreatureSounds* TESNPC::GetOrCreateCreatureSounds()
{
    if (!actorData.GetUsesOwnSounds() || !pCreatureSounds)
    {
        actorData.SetFlag(0x100, true, true);
        pCreatureSounds = new CreatureSounds;
    }
    return pCreatureSounds;
}
}   // namespace f4m_1405c0fc0

// @f4 0x1405c6390
// BipedAnim::ForEachBipedObject<<lambda_b806f3b02f9f77e012e526fb88030acd> >   bipedanim.h:189
namespace f4m_1405c63a0 {
// addr: 0x1405c63a0
// src: public PC_PDB_2019 0x1405c63a0

class NiAVObject_1405c63a0
{
public:
    virtual ~NiAVObject_1405c63a0();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
        {
            DeleteThis();
        }
    }

    bool IsCulledFlagSet() const
    {
        return (uiFlags >> 6) & 1;
    }

    volatile long m_uiRefCount; // +0x08
    uint32_t m_uiPad0C;         // +0x0c
    uint32_t uiFlags;           // +0x10
};

template <class T>
class NiPointer_1405c63a0
{
public:
    NiPointer_1405c63a0(T* apObject) throw() : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer_1405c63a0() throw()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BIPOBJECT_1405c63a0
{
    char m_pad00[0x18];
    NiAVObject_1405c63a0* pPart;        // +0x18
    char m_pad20[0x10];
    NiAVObject_1405c63a0* pPartClone;   // +0x30
    char m_pad38[0x20];
};

// BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6>::Reserve
void* BSTObjectArena_Reserve(void* apArena);

struct CollectBipedObjectsFunctor_1405c63a0
{
    NiAVObject_1405c63a0** ppTarget;    // +0x00
    NiAVObject_1405c63a0** ppOutMatch;  // +0x08
    void* pArena;                       // +0x10

    void operator()(const BIPOBJECT_1405c63a0& arObject) const
    {
        if (!arObject.pPart)
        {
            return;
        }
        NiAVObject_1405c63a0* pTarget = *ppTarget;
        if (pTarget && arObject.pPart == pTarget)
        {
            if (*ppOutMatch == 0)
            {
                *ppOutMatch = arObject.pPartClone;
            }
            return;
        }
        if (arObject.pPart->IsCulledFlagSet())
        {
            return;
        }
        NiPointer_1405c63a0<NiAVObject_1405c63a0> spClone(arObject.pPartClone);
        void* pSlot = BSTObjectArena_Reserve(pArena);
        if (pSlot)
        {
            *static_cast<NiAVObject_1405c63a0**>(pSlot) = spClone;
        }
    }
};

class BipedAnim_1405c63a0
{
public:
    char m_pad00[0x10];
    BIPOBJECT_1405c63a0 object[44];     // +0x10

    void BipedAnim_ForEachBipedObject(const CollectBipedObjectsFunctor_1405c63a0& arVisitor) const;
};

void BipedAnim_1405c63a0::BipedAnim_ForEachBipedObject(const CollectBipedObjectsFunctor_1405c63a0& arVisitor) const
{
    for (size_t i = 0; i < 44; ++i)
    {
        arVisitor(object[i]);
    }
}
}   // namespace f4m_1405c63a0

// @f4 0x142b6ea80
// `anonymous namespace'::`dynamic atexit destructor for 'sActorFactory''
namespace f4m_142b6ea90 {
// Destroys the global ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6ea90 {
public:
    virtual ~FormFactoryBase_142b6ea90() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6ea90 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESNPC (form type 45).
extern ConcreteFormFactory<TESNPC, 45> sActorFactory_f;

// Destroys the global factory at shutdown.
void destroy_sActorFactory()
{
    sActorFactory_f.ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6ea90
