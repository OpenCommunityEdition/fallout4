#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x14034b350
// TESObjectWEAP::ClearData   tesobjectweap.cpp:1541
namespace f4m_14034b360 {
extern __declspec(thread) unsigned etMemContextS;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};
struct WeaponEntry {
    unsigned formID;
    WeaponEntry* next;
};
extern WeaponEntry* DAT_1436e57b8;
extern WeaponEntry* DAT_1436e57a8;
extern unsigned DAT_1436e579c, DAT_1436e57a0;
extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void TESObjectWEAP_InstanceData_Clear(void *self);
class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
};
class TESObjectWEAP {
public:
    char formHeader[8];
    unsigned formFlags, formID;
    char components[0x180];
    struct InstanceData {
        void* virtuals;
        long refCount;
        char soundAndAmmo[124];
        void* pAimModel;
        void* pZoomData;
        char additionalData[160];
    } WeaponData;
    BGSModelMaterialSwap* p1stPersonModel;
    bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
    virtual void ClearData();
};

// src: PC_PDB_2019 0x14034b360
void TESObjectWEAP::ClearData()
{
    MemoryContextScope context(0x62);
    if (!IsInitialized()) {
        WeaponData.pAimModel = 0;
        WeaponData.pZoomData = 0;
    }
    TESObjectWEAP_InstanceData_Clear(&WeaponData);
    if (WeaponData.refCount)
        _InterlockedDecrement(&WeaponData.refCount);
    delete p1stPersonModel;
    p1stPersonModel = 0;
    unsigned key = formID;
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    if (DAT_1436e57b8) {
        WeaponEntry* entry = &DAT_1436e57b8[hash & (DAT_1436e579c - 1)];
        if (entry->next) {
            WeaponEntry* previous = 0;
            do {
                if (entry->formID == key) {
                    WeaponEntry* next = entry->next;
                    if (next == DAT_1436e57a8) {
                        if (previous)
                            previous->next = DAT_1436e57a8;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++DAT_1436e57a0;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != DAT_1436e57a8);
        }
    }
}
}   // namespace f4m_14034b360

// @f4 0x14034e140
// WeaponUtils::FillWeaponAnimationTimes   tesobjectweap.cpp:410
namespace f4m_14034e150 {
// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes (TESObjectWEAP.obj)
class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (the thread's memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t etMemContextS;
extern BGSKeyword* DAT_1458e3df0;

// Files this thread's allocations under one memory context for the scope.
struct MemoryContextScope {
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

// src: PC_PDB_2019 class IKeywordFormBase (slot 1 is HasKeyword)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// src: PC_PDB_2019 class BaseFormComponent (size 0x8)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 class BGSKeywordForm (BaseFormComponent@0, IKeywordFormBase@8, size 0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;      // 0x10
    unsigned int uiNumKeywords;   // 0x18
    unsigned int pad_001c;        // 0x1c
};

// src: PC_PDB_2019 class TESBoundObject (size 0x68)
class TESBoundObject {
public:
    virtual ~TESBoundObject();
    uint8_t pad_008[0x68 - 0x8];
};

// src: PC_PDB_2019 TESObjectWEAP bases before BGSKeywordForm (sizes from their PDB offsets)
class TESFullName {
public:
    virtual ~TESFullName();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    uint8_t pad_008[0x40 - 0x8];
};
class TESIcon {
public:
    virtual ~TESIcon();
    uint8_t pad_008[0x10 - 0x8];
};
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSDestructibleObjectForm {
public:
    virtual ~BGSDestructibleObjectForm();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSEquipType {
public:
    virtual ~BGSEquipType();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSPreloadable {
public:
    virtual ~BGSPreloadable();
};
class BGSMessageIcon {
public:
    virtual ~BGSMessageIcon();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSPickupPutdownSounds {
public:
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSBlockBashData {
public:
    virtual ~BGSBlockBashData();
    uint8_t pad_008[0x18 - 0x8];
};
class TESDescription {
public:
    virtual ~TESDescription();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSInstanceNamingRulesForm {
public:
    virtual ~BGSInstanceNamingRulesForm();
    uint8_t pad_008[0x10 - 0x8];
};

// src: PC_PDB_2019 class TESObjectWEAP (size 0x300)
class TESObjectWEAP : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSEquipType,
                      public BGSPreloadable,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm {
public:
    // src: PC_PDB_2019 struct TESObjectWEAP::InstanceData (size 0x138)
    struct InstanceData {
        uint8_t pad_000[0xc0];
        float fAttackSeconds;   // 0xc0
        uint8_t pad_0c4[0x138 - 0xc4];
    };
    // src: PC_PDB_2019 struct TESObjectWEAP::Data (InstanceData at 0)
    struct Data : InstanceData {
    };

    void SetFireSeconds(float afVal);
    // src: PC_PDB_2019 TESObjectWEAP statics (their folded values are 0.0f)
    static const float fDefaultReloadSeconds;
    static const float fDefaultBoltChargeSeconds;

    Data WeaponData;   // 0x198
    uint8_t pad_2d0[0x300 - 0x2d0];
};

const float TESObjectWEAP::fDefaultReloadSeconds = 0.0f;
const float TESObjectWEAP::fDefaultBoltChargeSeconds = 0.0f;

// src: PC_PDB_2019 SetRangedData insts. 0x140357990 (reload) and 0x140357150 (bolt charge),
// both called with a captureless lambda, the embedded InstanceData, the default value and the value.
struct lambda_e6c73420463155b926f030f436fcfccb {
};
struct lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b {
};
void SetRangedData_f(const lambda_e6c73420463155b926f030f436fcfccb& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);
void SetRangedData_2(const lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);

namespace WeaponUtils {
// src: PC_PDB_2019 WeaponUtils::GetAnimationTimes
bool GetAnimationTimes(const TESObjectWEAP& arWeapon, const TESObjectWEAP::InstanceData* apInstanceData, float& arfAttackSeconds, float& arfFireSeconds, float& arfReloadSeconds, float& arfBoltChargeSeconds);

// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes
bool FillWeaponAnimationTimes(TESObjectWEAP& arWeapon)
{
    bool bresult = false;
    {
        MemoryContextScope context(0x73);
        if (!arWeapon.HasKeyword(DAT_1458e3df0, 0)) {
            float freloadSeconds;
            float fboltChargeSeconds;
            {
                float fattackSeconds;
                float ffireSeconds;
                bresult = GetAnimationTimes(arWeapon, 0, fattackSeconds, ffireSeconds, freloadSeconds, fboltChargeSeconds);
                if (fattackSeconds > 0.0f)
                    arWeapon.WeaponData.fAttackSeconds = fattackSeconds;
                if (ffireSeconds >= 0.0f)
                    arWeapon.SetFireSeconds(ffireSeconds);
            }
            if (freloadSeconds > TESObjectWEAP::fDefaultReloadSeconds) {
                lambda_e6c73420463155b926f030f436fcfccb lam;
                SetRangedData_f(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultReloadSeconds, freloadSeconds);
            }
            if (fboltChargeSeconds > TESObjectWEAP::fDefaultBoltChargeSeconds) {
                lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b lam;
                SetRangedData_2(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultBoltChargeSeconds, fboltChargeSeconds);
            }
        }
    }
    return bresult;
}

}   // namespace WeaponUtils
}   // namespace f4m_14034e150

// @f4 0x14034e260
// WeaponUtils::FillInstanceAnimationTimes   tesobjectweap.cpp:442
namespace f4m_14034e270 {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Tuning values attached to an entry; the defaults are used when no template is available.
struct EntrySettings
{
    EntrySettings()
        : unk00(0), unk08(0.0f), unk0c(0.5f), unk10(1.0f), unk14(0.33f), unk18(0.0f), unk1c(0.0f), unk20(0.25f),
          unk24(0.0f), unk28(0), enabled(true)
    {
    }

    void* unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    uint32_t unk28;
    bool enabled;
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    EntrySettings* settings;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    float unkC0;
};

struct EntryLoader
{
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    EntrySettings* defaultSettings;

    bool WeaponUtils_GetAnimationTimes(Entry* entry, float* first, float* second, float* third, float* fourth);
    bool WeaponUtils_FillInstanceAnimationTimes(Entry* entry);
};

// Reads the entry, makes sure it has settings (copied from the loader's defaults when present) and applies the
// positive values that were read.
bool EntryLoader::WeaponUtils_FillInstanceAnimationTimes(Entry* entry)
{
    AllocationContextScope scope;
    scope.Enter(0x73);

    float first;
    float second;
    float third;
    float fourth;
    bool result = WeaponUtils_GetAnimationTimes(entry, &first, &second, &third, &fourth);

    if (!entry->settings)
    {
        entry->settings = defaultSettings ? new (Allocate(sizeof(EntrySettings))) EntrySettings(*defaultSettings)
                                          : new (Allocate(sizeof(EntrySettings))) EntrySettings();
    }

    if (first > 0.0f)
        entry->unkC0 = first;
    if (second >= 0.0f)
        entry->settings->unk08 = second;
    if (third > 0.0f)
        entry->settings->unk18 = third;
    if (fourth > 0.0f)
        entry->settings->unk1c = fourth;

    scope.Leave();
    return result;
}
}   // namespace f4m_14034e270

// @f4 0x140352770
// WeaponUtils::CalculateWeaponAnimationTime   tesobjectweap.cpp:268
namespace f4m_140352780 {
class TESObjectREFR;
class TESRace;

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
uint32_t BSFixedString_QLength(const BSFixedString* apString);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    __forceinline ~BSScrapArray()
    {
        T* pItems = (T*)data;
        if (pItems) {
             uint32_t uiCount = size; T* p = pItems; for (uint32_t i = 0; i < uiCount; ++i, ++p) p->~T(); 
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

class BSFixedString_FUN_141b41e60 : public BSFixedString
{
public:
    ~BSFixedString_FUN_141b41e60();
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();

        uint8_t pad00[0x20];
    };

    float GetAnimationEndTime(const BSScrapArray<UtilsClipData>& arClips);
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClips, const BSFixedString& arEvent, float& afTime, bool abWarn);
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
        void* pUnk20;
        BSFixedString_FUN_141b41e60 EventName;
        void* pUnk30;
    };
}

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();

    uint8_t pad00[0x8];
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint8_t pad10[0x8];
};

enum SEX { SEX_MALE, SEX_FEMALE };

namespace BGSAnimationSubGraphDataSingleton
{
    enum Role { ROLE_0, ROLE_1 };
}
class BGSAnimationSubGraphDataSingleton_Holder;

namespace InteractionUtils
{
    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole,
                                unsigned int auiAction, const TESObjectREFR* apActor, const IKeywordFormBase* apKeywords,
                                const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arData);
}

class TESObjectWEAP
{
public:
    uint8_t pad000[0x150];
    BGSKeywordForm Keywords;
    uint8_t pad168[0x2cf - 0x168];
    char cType;

    bool IsMelee() const
    {
        int itype = cType;
        return itype >= -1 && itype <= 6;
    }
};

class TESRace
{
public:
    float CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const;
};

class TESNPC
{
public:
    SEX GetSex();

    uint8_t pad000[0x1b8];
    TESRace* pRace;
};

enum DEFAULT_OBJECT { DEFAULT_OBJECT_0 };

extern const float DAT_142c4b1f0;

namespace WeaponUtils
{
    float CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                       DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName);
}

// src: PC_PDB_2019 0x140352780
float WeaponUtils::CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                                DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName)
{
    float factionAnimTime = DAT_142c4b1f0;
    TESRace* prace = arNPC.pRace;
    if (prace) {
        if (!arWeapon.IsMelee()) {
            EVENT_COLLECT_FILTER filter;
            BSScrapArray<InteractionUtils::InteractionData> exitData(9);
            if (!InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_1, aeAction, apActor,
                                                          apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData)
                && aeAction == 0x76) {
                InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_0, 0x76, apActor,
                                                         apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData);
            }
            if (exitData.QSize()) {
                if (BSFixedString_QLength(&arEventName) == 0)
                    factionAnimTime = AnimationSystemUtils::GetAnimationEndTime(exitData[exitData.QSize() - 1].ClipData);
                else
                    AnimationSystemUtils::GetEventTimeFromClipData(exitData[exitData.QSize() - 1].ClipData, arEventName, factionAnimTime, false);
            }
        } else if (aeAction == 0x25) {
            return prace->CalculateMeleeAttackTime(&arWeapon);
        }
    }
    return factionAnimTime;
}
}   // namespace f4m_140352780

// @f4 0x140356610
// TESFile::GetChunkDataStructStream<TESObjectWEAP::RangedData>   tesfile.h:638
namespace f4m_140356620 {

// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer_140356620
{
    VersionedBuffer_140356620(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource_140356620
{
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData(SaveSource_140356620* a_source, void* a_data, uint32_t a_size);
void TESObjectWEAP_RangedData_LoadFrom(void* a_target, VersionedBuffer_140356620* a_buffer);

bool TESFile_GetChunkDataStructStream(SaveSource_140356620* a_source, void* a_target)
{
    VersionedBuffer_140356620 buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        TESObjectWEAP_RangedData_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace f4m_140356620

// @f4 0x140358670
// ConcreteBoundObjectFormFactory<TESObjectWEAP,43,12,1>::~ConcreteBoundObjectFormFactory<TESObjectWEAP,43,12,1>
namespace f4m_140358680 {
// The destructor of ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140358680 {
public:
    virtual ~FormFactoryBase_140358680() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140358680 {
public:
    void ConcreteBoundObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteBoundObjectFormFactory_dtor();
}   // namespace f4m_140358680

// @f4 0x142b67ac0
// `anonymous namespace'::`dynamic atexit destructor for 'sWeaponFactory''
namespace f4m_142b67ad0 {
// Destroys the global ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b67ad0 {
public:
    virtual ~FormFactoryBase_142b67ad0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b67ad0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectWEAP (form type 43).
extern ConcreteFormFactory<TESObjectWEAP, 43> sWeaponFactory_f;

// Destroys the global factory at shutdown.
void destroy_sWeaponFactory()
{
    sWeaponFactory_f.ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
}
}   // namespace f4m_142b67ad0
