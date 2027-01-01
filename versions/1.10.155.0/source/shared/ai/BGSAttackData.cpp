#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "TESForm.h"

// @f4 0x1406a3660
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a3670 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a3670

// @f4 0x1406a36b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a36c0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a36c0

// @f4 0x1406a3740
// AttackData::LoadFrom   bgsattackdata.cpp:37
namespace f4m_1406a3750 {
struct AttackData {
    float damageMultiplier;
    float attackChance;
    unsigned __int64 attackSpell;
    unsigned flags;
    float attackAngle;
    float strikeAngle;
    int staggerOffset;
    unsigned __int64 attackType;
    float knockdown;
    float recoveryTime;
    float actionPointsMultiplier;
};

struct AttackRecordReader {
    const unsigned char* begin;
    unsigned length;
    const unsigned char* cursor;
    unsigned short version;

    template<class T> void read(T& value) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (unsigned i = 0; i < sizeof(value); ++i) {
            bytes[i] = *cursor;
            ++cursor;
        }
    }
};

void AttackData_LoadFrom(AttackData& attack, AttackRecordReader& reader) {
    unsigned spell = 0;
    unsigned type = 0;
    reader.read(attack.damageMultiplier);
    reader.read(attack.attackChance);
    reader.read(spell);
    reader.read(attack.flags);
    reader.read(attack.attackAngle);
    reader.read(attack.strikeAngle);
    if (reader.version < 87)
        reader.cursor += 4;
    reader.read(type);
    reader.read(attack.knockdown);
    reader.read(attack.recoveryTime);
    reader.read(attack.actionPointsMultiplier);
    attack.attackSpell = spell;
    attack.attackType = type;
    attack.staggerOffset = 0;
    if (reader.version >= 87)
        reader.read(attack.staggerOffset);
}
}   // namespace f4m_1406a3750

// @f4 0x1406a3a10
// BGSAttackData::BGSAttackData   bgsattackdata.cpp:59
namespace f4m_1406a3a20 {
extern long NiRefObject_ms_uiObjects;
extern float DAT_143727320;

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw() {}
    unsigned refCount;
};

struct Member_FUN_141b41ca0
{
    Member_FUN_141b41ca0() throw();
    void* data;
};

struct Pair2 { Pair2() throw() : a(0), b(0) {} void* a; void* b; };

class BGSAttackData : public NiRefObject
{
public:
    BGSAttackData() throw();
    virtual ~BGSAttackData() throw() {}
    Member_FUN_141b41ca0 member;
    float f18;
    float f1c;
    void* p20;
    void* p28;
    float f30;
    uint32_t i34;
    void* p38;
    void* p40;
    float f48;
    Pair2 tail;
};

BGSAttackData::BGSAttackData() throw()
    : f18(1.0f), f1c(1.0f), p20(0), p28(0), f30(DAT_143727320), i34(0), p38(0), p40(0), f48(1.0f), tail()
{
}
}   // namespace f4m_1406a3a20

// @f4 0x1406a3aa0
// BGSAttackData::Copy   bgsattackdata.cpp:66
namespace f4m_1406a3ab0 {
struct FixedString
{
    const char* text;
};

void BSFixedString_op_assign(FixedString* destination, const FixedString* source);

struct Record
{
    const void* dispatch;
    uint64_t recordHeader;
    FixedString name;
    uint8_t properties[0x38];
    void* parent;
    void* metadata;

    void BGSAttackData_Copy(const Record& source);
};

void Record::BGSAttackData_Copy(const Record& source)
{
    BSFixedString_op_assign(&name, &source.name);
    memcpy_s(properties, sizeof(properties), source.properties, sizeof(source.properties));
    parent = source.parent;
    metadata = source.metadata;
}
}   // namespace f4m_1406a3ab0

// @f4 0x1406a3b00
// BGSAttackData::Compare   bgsattackdata.cpp:90
namespace f4m_1406a3b10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

int memcmp(const void* first, const void* second, uint64_t count);

class BGSEquipSlot
{
};

class AttackData
{
public:
    uint8_t unknown000[0x38];
};

class BGSAttackData
{
public:
    bool BGSAttackData_Compare(BGSAttackData* apCompare);

    uint8_t unknown000[0x10];
    BSFixedString Event;
    AttackData Data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

bool BGSAttackData::BGSAttackData_Compare(BGSAttackData* apCompare)
{
    bool result = false;
    if (*(uint64_t*)&Event != *(uint64_t*)&apCompare->Event)
        result = true;
    else if (memcmp(&Data, &apCompare->Data, 0x38) != 0)
        result = true;
    else if (pWeaponEquipSlot != apCompare->pWeaponEquipSlot)
        result = true;
    else if (pRequiredEquipSlot != apCompare->pRequiredEquipSlot)
        result = true;
    return result;
}
}   // namespace f4m_1406a3b10

// @f4 0x1406a3b80
// BGSAttackData::GetAttackClipData   bgsattackdata.cpp:116
namespace f4m_1406a3b90 {
class AnimationClipDataSingleton;
class BSFixedString;
class BoundAnimationData;
class NiPoint3;
struct SubgraphIdentifier;
namespace BSSubBehaviorUtils { bool CreateID(char const *, SubgraphIdentifier &); }
bool BGSAttackData_GetAttackClipData(char *a1,uint8_t *a2,float *a3,uint8_t *a4, uint8_t *a5);
class AnimationClipDataSingleton {
public:
    class AnimationClipData;
    class AnimationClipData {
    public:
        bool GetEventTime(BSFixedString const &, float &) const;
    };
public:
    bool GetClipInformation(SubgraphIdentifier const &, BSFixedString const &, AnimationClipDataSingleton::AnimationClipData &) const;
};
class BoundAnimationData {
public:
    void GetTranslationAtTime(float, NiPoint3 &) const;
};

extern uint8_t * DAT_1458d0770;
extern uint8_t FixedStrings_strHitFrame;
uint8_t SubgraphIdentifier_ctor(uint8_t *);

uint64_t BSTInterpolatorData_GetZeroItem(uint8_t *);

bool BGSAttackData_GetAttackClipData(char *a1,uint8_t *a2,float *a3,uint8_t *a4, uint8_t *a5)
{
    bool v1;
    uint32_t *v2;
    float s28 [2];
    uint8_t s20[8];
    struct { int64_t f0; uint8_t *f1; } m_s18;

    m_s18.f0 = 0;
    m_s18.f1 = (uint8_t *)0x0;
    SubgraphIdentifier_ctor(s20);
    v1 = BSSubBehaviorUtils::CreateID((char const *)(a1), *(SubgraphIdentifier *)(s20));
    if ((v1) && (v1 = ((AnimationClipDataSingleton *)(DAT_1458d0770))->GetClipInformation(*(SubgraphIdentifier const *)(s20), *(BSFixedString const *)(a2), *(AnimationClipDataSingleton::AnimationClipData *)((uint8_t *)&m_s18.f0)), v1)) {
        s28[0] = 0.0f;
        v1 = ((AnimationClipDataSingleton::AnimationClipData *)((uint8_t *)&m_s18.f0))->GetEventTime(*(BSFixedString const *)((uint8_t *)&FixedStrings_strHitFrame), *(float *)(s28));
        if (v1) {
            *a3 = (s28[0] - *(float *)(m_s18.f0 + 0xc)) / *(float *)(m_s18.f0 + 8);
            if (*(uint32_t *)(m_s18.f1 + 0x10) > (uint32_t)(((uint8_t)~(uint8_t)m_s18.f1[8] & 1))) {
                v2 = (uint32_t *)((*(uint64_t *)(m_s18.f1 + 8) & 0xfffffffffffffffe) + (uint64_t)(*(uint32_t *)(m_s18.f1 + 0x10) - 1) * 0xc);
            }
            else {
                v2 = (uint32_t *)BSTInterpolatorData_GetZeroItem(m_s18.f1 + 8);
            }
            *(uint32_t *)a5 = *v2;
            *(uint32_t *)(a5 + 4) = v2[1];
            *(uint32_t *)(a5 + 8) = v2[2];
            ((BoundAnimationData *)(m_s18.f1))->GetTranslationAtTime(s28[0], *(NiPoint3 *)(a4));
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1406a3b90

// @f4 0x1406a3cc0
// BGSAttackData::GetAttackClipData   bgsattackdata.cpp:150
namespace f4m_1406a3cd0 {
template <class T>
class BSTInterpolatorData {
public:
    const T& BSTInterpolatorData_GetZeroItem() const;

    bool IsCompact() const { return (*reinterpret_cast<const uint8_t*>(&uiData) & 1) != 0; }
    const T* GetData() const { return reinterpret_cast<const T*>(uiData & ~static_cast<uint64_t>(1)); }
    const T& GetLastValue() const
    {
        if (uiCount > static_cast<uint32_t>(!IsCompact()))
            return GetData()[uiCount - 1];
        return BSTInterpolatorData_GetZeroItem();
    }

    uint64_t uiData;
    uint32_t uiCount;
};

class BoundAnimationData {
public:
    void GetTranslationAtTime(float afTime, NiPoint3& arTranslation) const;

    uint64_t unk00;
    BSTInterpolatorData<NiPoint3> Translations;
};

struct AnimationClipInfo {
    uint64_t unk00;
    float unk08;
    float unk0C;
    uint8_t unk10;
    bool unk11;
};

namespace AnimationClipDataSingleton {
class AnimationClipData {
public:
    bool GetEventTime(const BSFixedString& arEvent, float& arfTime) const;

    AnimationClipInfo* pInfo;
    BoundAnimationData* pBoundData;
};
}

struct SubgraphIdentifier {
    uint64_t unk00;
};

namespace InteractionUtils {
struct InteractionCombatData {
    AnimationClipDataSingleton::AnimationClipData ClipData;
    SubgraphIdentifier Identifier;
    BSFixedString EventName;
    bool bMotionDriven;
};
}

extern BSFixedString FixedStrings_strHitFrame;

class BGSAttackData {
public:
    static bool GetAttackClipData(const InteractionUtils::InteractionCombatData& arAttackAnimation, float& arfHitFrameTime, NiPoint3& arHitFrameTranslation, NiPoint3& arClipTranslation);
};

// src: PC_PDB_2019 0x1406a3cd0
bool BGSAttackData::GetAttackClipData(const InteractionUtils::InteractionCombatData& arAttackAnimation, float& arfHitFrameTime, NiPoint3& arHitFrameTranslation, NiPoint3& arClipTranslation)
{
    float fhitFrameEventTime = 0.0f;
    bool bResult = false;
    if (arAttackAnimation.ClipData.GetEventTime(FixedStrings_strHitFrame, fhitFrameEventTime)) {
        arfHitFrameTime = (fhitFrameEventTime - arAttackAnimation.ClipData.pInfo->unk0C) / arAttackAnimation.ClipData.pInfo->unk08;
        arClipTranslation = arAttackAnimation.ClipData.pBoundData->Translations.GetLastValue();
        arAttackAnimation.ClipData.pBoundData->GetTranslationAtTime(fhitFrameEventTime, arHitFrameTranslation);
        if (arAttackAnimation.ClipData.pInfo->unk11) {
            arHitFrameTranslation.x = -arHitFrameTranslation.x;
            arClipTranslation.x = -arClipTranslation.x;
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1406a3cd0

// @f4 0x1406a3dc0
// BGSAttackDataMap::BGSAttackDataMap   bgsattackdata.cpp:177
namespace f4m_1406a3dd0 {
extern void*         DAT_142c4cc38[]; // ??_7NiRefObject@@6B@
extern void*         DAT_142cedff8[]; // ??_7BGSAttackDataMap@@6B@
extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject's live object count
extern uint8_t       DAT_143734dc4[];

#pragma pack(push, 4)
// The attack-data hash map (same layout as the other maps in this family).
struct Map_1406a3dd0
{
    void Init()
    {
        unk0C = 0;
        unk18 = DAT_143734dc4;
        unk14 = 0;
        unk28 = 0;
    }

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x1c
    uint32_t unk14; // 0x24
    void*    unk18; // 0x28
    uint8_t  unk20[8];
    uint64_t unk28; // 0x38
};
#pragma pack(pop)

// src: RTTI (BGSAttackDataMap : NiRefObject)
struct BGSAttackDataMap_1406a3dd0
{
    BGSAttackDataMap_1406a3dd0* BGSAttackDataMap_ctor(); // constructor

    void**        vtable;   // 0x00
    volatile long refCount; // 0x08
    uint32_t      unk0C;
    Map_1406a3dd0 map;      // 0x10
    void*         unk40;    // 0x40
};

BGSAttackDataMap_1406a3dd0* BGSAttackDataMap_1406a3dd0::BGSAttackDataMap_ctor()
{
    vtable = DAT_142c4cc38;
    refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    vtable = DAT_142cedff8;
    map.Init();
    unk40 = NULL;
    return this;
}
}   // namespace f4m_1406a3dd0

// @f4 0x1406a3e10
// BGSAttackDataMap::~BGSAttackDataMap   bgsattackdata.cpp:182
namespace f4m_1406a3e20 {
extern "C" void* DAT_142cedff8;
extern "C" void* DAT_142c4cc38;
extern "C" void BGSAttackDataMap_Clear(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" volatile long NiRefObject_ms_uiObjects;

struct BGSAttackDataMap_1406a3e20 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void BGSAttackDataMap_dtor(BGSAttackDataMap_1406a3e20* self)
{
    self->vtable = &DAT_142cedff8;
    BGSAttackDataMap_Clear(self);
    BSTScatterTableBase_dtor(&self->unk18);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_1406a3e20

// @f4 0x1406a3e50
// BGSAttackDataMap::Clear   bgsattackdata.cpp:188
namespace f4m_1406a3e60 {
struct BGSAttackDataMap;
struct Object2;
struct Object3;

struct BGSAttackDataMap
{
    bool pad0[0x1c];
    unsigned int m1c;
    int m20;
    int m24;
    uint8_t pad28[0x10];
    void* m38;
    void BGSAttackDataMap_Clear();
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    void* m10;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1() throw();
    unsigned int m8;
};

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedString_dtor(void*);

void BGSAttackDataMap::BGSAttackDataMap_Clear()
{
    int cur2;
    Object2* __restrict cur;
    Object3* __restrict value6;
    if ((&this->m38)[0])
    {
        if (this->m1c == 0)
        {
            goto L_73;
        }
        cur = (Object2*)this->m38;
        cur2 = this->m1c;
        do
        {
            --cur2;
            if (cur->m10)
            {
                BSTScatterTableKernel_NoOpFunctor(cur, 8u + ((uint8_t*)cur));
                value6 = (&cur->m8)[0];
                cur->m10 = 0;
                if (value6)
                {
                    int count0;
                    count0 = _InterlockedDecrement((long*)&value6->m8);
                    if (0 == count0)
                    {
                        value6->vf1();
                    }
                }
                BSFixedString_dtor(cur);
            }
            cur = (Object2*)(((uint8_t*)cur) + 0x18);
        } while (0 != (cur2));
    }
    else
    {
        this->m1c = 0;
    }
    L_73: ;
    this->m20 = (&this->m1c)[0];
    this->m24 = this->m1c;
}
}   // namespace f4m_1406a3e60

// @f4 0x1406a3ee0
// BGSAttackDataMap::Load   bgsattackdata.cpp:290
namespace f4m_1406a3ef0 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (CHUNK_ID values)
enum CHUNK_ID {
    CHUNK_ATKD = 0x444b5441,
    CHUNK_ATKR = 0x524b5441,
    CHUNK_ATKS = 0x534b5441,
    CHUNK_ATKW = 0x574b5441,
};

// src: modding community
class BSFixedString {
public:
    BSFixedString* BSFixedString_ctor(const char* apString);              // constructor
    BSFixedString& BSFixedString_op_assign(const BSFixedString& arString);     // operator=
    void BSFixedString_dtor();                                            // destructor

    const char* pData;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (layout)
struct AttackData {
    uint8_t pad00[0x38];
};

class BGSEquipSlot;
class TESRace;

// src: PC_PDB_2019 (layout)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (layout)
class BGSAttackData : public NiRefObject {
public:
    BGSAttackData* BGSAttackData_ctor();                                  // constructor

    BSFixedString strEventName;     // 10
    AttackData Data;                // 18
    BGSEquipSlot* pWeaponEquipSlot;     // 50
    BGSEquipSlot* pRequiredEquipSlot;   // 58
};

// src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }

    T* m_pObject;
};

// src: PC_PDB_2019
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool TESFile_GetChunkData(void* apData, uint32_t auiSize);              // GetChunkData
    bool TESFile_GetChunkData_2(char* apData);                                // GetChunkData (string)
    bool TESFile_GetChunkDataStructStream(AttackData& arData);                          // GetChunkDataStructStream<AttackData>
};

// src: PC_PDB_2019 (layout)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

struct NoOpPreviousValueFunctor {
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable>)
struct AttackDataTable {
    bool BSTScatterTableKernel_SetAt(void* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                       const NiPointer<BGSAttackData>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt
    void BSTScatterTableBase_Rehash();                                                                                // Rehash

    static uint32_t CalcHash(const BSFixedString& arKey)
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, (uint64_t)arKey.pData, 0);
        return uiHash;
    }

    __forceinline void Insert(const BSFixedString& arKey, const NiPointer<BGSAttackData>& arValue)
    {
        const uint32_t uiHash = CalcHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt(pEntries, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash();
    }

    uint8_t pad00[0x20];
    void* pEntries;     // 20
};

extern BGSAttackData* plastAttackData_f;    // plastAttackData

// src: PC_PDB_2019 (layout)
class BGSAttackDataMap : public NiRefObject {
public:
    void Load(TESForm* apOwner, TESFile* apFile);

    uint8_t pad10[0x18 - 0x10];
    AttackDataTable AttackDataMap;  // 18
    TESRace* pDefaultDataRace;      // 40
};

// src: PC_PDB_2019 0x1406a3ef0
void BGSAttackDataMap::Load(TESForm* apOwner, TESFile* apFile)
{
    switch (apFile->GetTESChunk()) {
    case CHUNK_ATKD: {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSAttackData), 0, false);
        BGSAttackData* pData = pMemory ? ((BGSAttackData*)pMemory)->BGSAttackData_ctor() : 0;
        NiPointer<BGSAttackData> spattackData(pData);
        plastAttackData_f = pData;
        apFile->TESFile_GetChunkDataStructStream(pData->Data);
        apFile->NextChunk();
        apFile->GetTESChunk();
        char pstring[1000];
        apFile->TESFile_GetChunkData_2(pstring);
        BSFixedString tmp;
        pData->strEventName.BSFixedString_op_assign(*tmp.BSFixedString_ctor(pstring));
        tmp.BSFixedString_dtor();
        AttackDataMap.Insert(pData->strEventName, spattackData);
        if (_InterlockedDecrement(&pData->m_uiRefCount) == 0)
            pData->DeleteThis();
        break;
    }
    case CHUNK_ATKW: {
        uint32_t uiweaponEquipSlot = 0;
        apFile->TESFile_GetChunkData(&uiweaponEquipSlot, sizeof(uiweaponEquipSlot));
        if (plastAttackData_f)
            plastAttackData_f->pWeaponEquipSlot = (BGSEquipSlot*)(uintptr_t)uiweaponEquipSlot;
        break;
    }
    case CHUNK_ATKS: {
        uint32_t uirequiredEquipSlot = 0;
        apFile->TESFile_GetChunkData(&uirequiredEquipSlot, sizeof(uirequiredEquipSlot));
        if (plastAttackData_f)
            plastAttackData_f->pRequiredEquipSlot = (BGSEquipSlot*)(uintptr_t)uirequiredEquipSlot;
        break;
    }
    case CHUNK_ATKR: {
        uint32_t uidefaultDataRaceID = 0;
        apFile->TESFile_GetChunkData(&uidefaultDataRaceID, sizeof(uidefaultDataRaceID));
        if (apOwner && apOwner->cFormType != 0x11)
            pDefaultDataRace = (TESRace*)(uintptr_t)uidefaultDataRaceID;
        break;
    }
    }
}
}   // namespace f4m_1406a3ef0

// @f4 0x1406a4a20
// BGSAttackDataMap::FindAttackData   bgsattackdata.cpp:205
namespace f4m_1406a4a30 {
extern "C" void BSCRC32_GenerateCRC(void* out, void* data, uint32_t seed);
extern "C" void BSTScatterTableKernel_GetAt(void* self, void* a, uint32_t hash, void* b, void* c);

struct Cls_1406a4a30 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" void BGSAttackDataMap_FindAttackData(Cls_1406a4a30* self, void** key, void* value)
{
    uint32_t hash;
    void* p = reinterpret_cast<uint8_t*>(self) + 0x18;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_GetAt(p, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20), hash, key, value);
}
}   // namespace f4m_1406a4a30

// @f4 0x1406a4be0
// BGSAttackDataMap::CheckAttackEvent   bgsattackdata.cpp:251
namespace f4m_1406a4bf0 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);

extern "C" int BGSAttackDataMap_CheckAttackEvent(const char* name)
{
    if (_strnicmp(name, "melee", 5) == 0) {
        return 1;
    }
    return _strnicmp(name, "syncAttack", 10) == 0 ? 5 : 0;
}
}   // namespace f4m_1406a4bf0

// @f4 0x1406a4c50
// BGSAttackDataUtils::IsCombatEvent   bgsattackdata.cpp:520
namespace f4m_1406a4c60 {
// src: Fallout 4 engine helper that classifies an animation-event name by prefix.
bool BGSAttackDataUtils_IsCombatEvent(const char* name)
{
    int result;
    if (!_strnicmp(name, "melee", 5))
        result = 1;
    else if (!_strnicmp(name, "syncAttack", 10))
        result = 5;
    else
        result = 0;
    return result != 0;
}
}   // namespace f4m_1406a4c60

// @f4 0x1406a4d00
// <lambda_64ac9ec6564e3b961d781b797d6eedb5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a4d10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_64ac9ec6_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a4d10

// @f4 0x1406a4d80
// <lambda_4a1b6a1751985dafcd9e4fdd64ac509b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a4d90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4a1b6a17_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a4d90

// @f4 0x1406a4e00
// <lambda_a5ef8a5df37bae39d250a05dc69bd6b7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a4e10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a5ef8a5d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a4e10

// @f4 0x1406a4e90
// <lambda_c9ef81e30fdecbf215c22428fc111c9f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a4ea0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c9ef81e3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406a4ea0

// @f4 0x1406a4eb0
// <lambda_c9ef81e30fdecbf215c22428fc111c9f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a4ec0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c9ef81e3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a4ec0

// @f4 0x1406a4ee0
// <lambda_884d6b3a80b64ec27d105e657c3c28c9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a4ef0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_884d6b3a_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a4ef0

// @f4 0x1406a4f30
// <lambda_884d6b3a80b64ec27d105e657c3c28c9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a4f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_884d6b3a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406a4f40

// @f4 0x1406a4fb0
// <lambda_4b7d1679fa82aeca0823fca5ae341171>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a4fc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_4b7d1679_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a4fc0

// @f4 0x1406a5000
// <lambda_4b7d1679fa82aeca0823fca5ae341171>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a5010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b7d1679(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406a5010

// @f4 0x1406a5100
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_a5e123ce03dbc6b52ad99c3ca2a8c13a> >   bstarray.h:712
namespace f4m_1406a5110 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406a5110

// @f4 0x1406a5180
// BGSEquipSlot::ForEachBaseSlot<<lambda_631a9d5b5d71609ee74973226385bbd4>,<lambda_3f56885dfd3429438da93ad1e1869f7c> >   bgsequipslot.h:126
namespace f4m_1406a5190 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1406a5190

// @f4 0x1406a5250
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:342
namespace f4m_1406a5260 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_1406a5260
{
    NiRefObject* object;

    RefPtr_1406a5260& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_1406a5260& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_1406a5260& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_1406a5260

// @f4 0x1406a52f0
// TESFile::GetChunkDataStructStream<AttackData>   tesfile.h:638
namespace f4m_1406a5300 {
struct SaveReadBuffer;
void BSStreamer_ScrapAllocator_Allocate(SaveReadBuffer* buffer);
void BSStreamer_ScrapAllocator_Free(SaveReadBuffer* buffer);

struct SaveReadBuffer
{
    uint8_t* data;
    uint32_t size;
    uint8_t* cursor;
    uint16_t version;

    void Allocate(uint32_t length)
    {
        size = length;
        BSStreamer_ScrapAllocator_Allocate(this);
    }
};

struct SaveRecord
{
    bool TESFile_GetChunkDataStructStream(void* destination);

    uint16_t Version() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + versionOffset);
    }

    uint32_t DataSize() const
    {
        const size_t sizeOffset = 0x2b8;
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + sizeOffset);
    }
};

bool TESFile_GetChunkData(SaveRecord* record, uint8_t* data, uint32_t size);
void AttackData_LoadFrom(void* destination, SaveReadBuffer* buffer);

bool SaveRecord::TESFile_GetChunkDataStructStream(void* destination)
{
    SaveReadBuffer buffer;
    buffer.Allocate(DataSize());
    buffer.cursor = buffer.data;
    buffer.version = Version();
    const bool read = TESFile_GetChunkData(this, buffer.data, buffer.size);
    if (read)
    {
        AttackData_LoadFrom(destination, &buffer);
    }
    BSStreamer_ScrapAllocator_Free(&buffer);
    return read;
}
}   // namespace f4m_1406a5300

// @f4 0x1406a5380
// TESForm::InitItemTT<BGSEquipSlot,TESForm::DefaultFormIDResolver<BGSEquipSlot> >   tesform.h:1165
namespace f4m_1406a5390 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143713830[];
extern unsigned char DAT_1436cb140[];

bool TESForm_InitItemTT(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    bool result;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg2) = value101;
    if (!(value101 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t callResult351 = TESForm_GetFile(arg3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(arg2, callResult351);
            const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2);
            const uint64_t callResult531 = TESForm_GetFormByNumericID(value511);
            const uint64_t callResult851 = RTDynamicCast(callResult531, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_143713830), 0);
            *reinterpret_cast<uint64_t*>(arg1) = callResult851;
            result = callResult851 != 0;
        } else {
            result = static_cast<bool>(1);
        }
    } else {
        result = static_cast<bool>(1);
    }
    return result;
}
}   // namespace f4m_1406a5390

// @f4 0x1406a54e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:438
namespace f4m_1406a54f0 {
struct FixedStr_1406a54f0;
extern "C" void BSFixedString_ctor_2(FixedStr_1406a54f0* dst, const FixedStr_1406a54f0* src);

struct FixedStr_1406a54f0 {
    void* pData;
    __forceinline FixedStr_1406a54f0(const FixedStr_1406a54f0& o) { BSFixedString_ctor_2(this, &o); }
};

struct NiObj_1406a54f0 {
    virtual ~NiObj_1406a54f0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1406a54f0 {
    NiObj_1406a54f0* ptr;

    __forceinline NiPtr_1406a54f0& operator=(const NiPtr_1406a54f0& other) {
        NiObj_1406a54f0* old = ptr;
        NiObj_1406a54f0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    __forceinline NiPtr_1406a54f0(const NiPtr_1406a54f0& other) : ptr(other.ptr) {
        NiObj_1406a54f0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1406a54f0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1406a54f0* dst, ScatterEntry_1406a54f0* next, const FixedStr_1406a54f0* key, const NiPtr_1406a54f0* value);

struct ScatterEntry_1406a54f0 {
    FixedStr_1406a54f0 key;
    NiPtr_1406a54f0 value;
    ScatterEntry_1406a54f0* next;

    __forceinline ScatterEntry_1406a54f0(ScatterEntry_1406a54f0* nextEntry, const FixedStr_1406a54f0& newKey, const NiPtr_1406a54f0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1406a54f0;
extern ScatterEntry_1406a54f0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1406a54f0* table, ScatterEntry_1406a54f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1406a54f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1406a54f0* sentinel;
    bool SetAt(ScatterEntry_1406a54f0* entries, uint32_t hash, const FixedStr_1406a54f0* key, const NiPtr_1406a54f0* value);
};

// src: PC_PDB_2019 0x1406a54f0
bool ScatterTable_1406a54f0::SetAt(ScatterEntry_1406a54f0* entries, uint32_t hash, const FixedStr_1406a54f0* key, const NiPtr_1406a54f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1406a54f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1406a54f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1406a54f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1406a54f0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1406a54f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1406a54f0), entry, sizeof(ScatterEntry_1406a54f0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1406a54f0

// @f4 0x1406a5690
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1058
namespace f4m_1406a56a0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1406a56a0

// @f4 0x1406a57c0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >::BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >   bstscattertable.h:1611
namespace f4m_1406a57d0 {
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls_1406a57d0 {
    void* unk00;
    void* unk08;
};

struct RefCounted_1406a57d0 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1406a57d0* BSTScatterTableDefaultKVStorage_ctor(Cls_1406a57d0* self, void* a2, RefCounted_1406a57d0** src)
{
    BSFixedString_ctor_2(self);
    RefCounted_1406a57d0* p = *src;
    self->unk08 = p;
    p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->unk08 = p;
    return self;
}
}   // namespace f4m_1406a57d0

// @f4 0x1406a5800
// BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1406a5810 {
// A pooled, case-insensitive game string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct SharedObject {
    uint64_t unk00;
    volatile long refCount;
};

struct SharedPtr {
    SharedPtr(const SharedPtr& other) : object(other.object) {
        SharedObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }

    SharedObject* object;
};

struct NamedLink {
    NamedLink(void* newOwner, const BSFixedString& newName, const SharedPtr& newTarget)
        : name(newName), target(newTarget), owner(newOwner) {}

    BSFixedString name;
    SharedPtr target;
    void* owner;
};

// Makes a link.
NamedLink BSTScatterTableEntry_ctor(void* owner, const BSFixedString& name, const SharedPtr& target) {
    return NamedLink(owner, name, target);
}
}   // namespace f4m_1406a5810

// @f4 0x1406a59b0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >::~BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >
namespace f4m_1406a59c0 {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    BSFixedString text;
    RefCounted* refCounted;
};

void BSTScatterTableDefaultKVStorage_dtor(Object* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    object->text.~BSFixedString();
}
}   // namespace f4m_1406a59c0

// @f4 0x1406a59e0
// BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>   bstscattertable.h:73
namespace f4m_1406a59f0 {
extern "C" void BSFixedString_dtor(void* self);

struct FUN_140681400_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor(FUN_140681400_Struct* self)
{
    self->unk10 = 0;
    void* p = self->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_1406a59f0

// @f4 0x1406a5a40
// BGSAttackData::~BGSAttackData
namespace f4m_1406a5a50 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;

extern "C" void BGSAttackData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x10);
    *reinterpret_cast<void**>(p) = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_1406a5a50

// @f4 0x1406a5a90
// BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1406a5aa0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_op_assign copies it from another.
struct CopiedBasea5aa0
{
	void* unk00;  // 00

	void BSFixedString_op_assign(const CopiedBasea5aa0& a_source);
};

// A record over that base: a reference-counted pointer at +8 and a pointer-sized value at +0x10. BSTScatterTableEntry_op_assign is its
// copy assignment: the base part, the pointer as a counted assignment written out, then the value; returns *this.
struct PointerRecorda5aa0 : CopiedBasea5aa0
{
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_value;   // 10

	PointerRecorda5aa0& BSTScatterTableEntry_op_assign(const PointerRecorda5aa0& a_source);
};

PointerRecorda5aa0& PointerRecorda5aa0::BSTScatterTableEntry_op_assign(const PointerRecorda5aa0& a_source)
{
	CopiedBasea5aa0::BSFixedString_op_assign(a_source);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace f4m_1406a5aa0

// @f4 0x1406a5af0
// NiPointer<BGSAttackData>::operator=   nismartpointer.h:143
namespace f4m_1406a5b00 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1406a5b00

// @f4 0x1406a5b30
// NiPointer<BGSAttackData>::operator=   nismartpointer.h:155
namespace f4m_1406a5b40 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1406a5b40

// @f4 0x1406a5c00
// TESForm::DefaultFormIDResolver<BGSEquipSlot>::operator()   tesform.h:1147
namespace f4m_1406a5c10 {
// src: RTTI
class BGSEquipSlot : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSEquipSlot.
BGSEquipSlot* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1406a5c10

// @f4 0x1406a5c30
// BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406a5c40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406a5c40

// @f4 0x1406a5cb0
// BGSAttackData::`scalar deleting destructor'
namespace f4m_1406a5cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* BGSAttackData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406a5cc0

// @f4 0x1406a5d20
// BGSAttackDataMap::`scalar deleting destructor'
namespace f4m_1406a5d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142cedff8[];
extern unsigned char DAT_1438cc980[];
void* BGSAttackDataMap_Clear(Object*, int);
void* BSTScatterTableBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSAttackDataMap_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cedff8;
    BGSAttackDataMap_Clear(apArg1, apArg2);
    BSTScatterTableBase_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406a5d30

// @f4 0x1406a5da0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1406a5db0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1406a5db0

// @f4 0x1406a5f60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:209
namespace f4m_1406a5f70 {
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Ref_1406817f0 {
    uint64_t unk00;
    volatile long refcount;
};

struct Obj_1406817f0 {
    uint64_t unk00;
    Ref_1406817f0* ref;
    void* unk10;
};

static __forceinline void SetRef_1406817f0(Ref_1406817f0** dst, Ref_1406817f0** src) {
    Ref_1406817f0* r = *src;
    *dst = r;
    r = *src;
    if (r) {
        _InterlockedIncrement(&r->refcount);
    }
    *dst = r;
}

void target_1406817f0(Obj_1406817f0* self, void* a1, void* a2, Ref_1406817f0** a3) {
    if (!self) {
        return;
    }
    BSFixedString_ctor_2(self, a2);
    SetRef_1406817f0(&self->ref, a3);
    self->unk10 = a1;
}
}   // namespace f4m_1406a5f70

// @f4 0x1406a5fc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1406a5fd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1406a5fd0

// @f4 0x1406a6000
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:211
namespace f4m_1406a6010 {
extern "C" void BSFixedString_dtor(void* self);

struct FUN_140681400_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_DestructEntry(FUN_140681400_Struct* self)
{
    self->unk10 = 0;
    void* p = self->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_1406a6010

// @f4 0x1406a6130
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPointer<BGSAttackData>,BSTDefaultScatterTable<BSFixedString,NiPointer<BGSAttackData> > > >::GetAt   bsthashmap.h:211
namespace f4m_1406a6140 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1406a6140

// @f4 0x1406a6190
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:301
namespace f4m_1406a61a0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1406a61a0

// @f4 0x1406a61f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1133
namespace f4m_1406a6200 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1406a6200
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_1406a6200::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_1406a6200* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1406a6200

// @f4 0x1406a62a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:236
namespace f4m_1406a62b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1406a62b0

// @f4 0x1406a6300
// BGSAttackDataMap::GetNextAttackData   bgsattackdata.h:163
namespace f4m_1406a6310 {
struct RefObject
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    long refCount;
};

struct RefSlot
{
    RefObject* value;
};

struct Entry
{
    uint8_t unknown000[8];
    RefObject* value;
    uint64_t unknown010;
};

struct Iterator
{
    Entry* current;
    Entry* end;
};

void BGSAttackDataMap_GetNextAttackData(void* object, Iterator* iterator, RefSlot* slot)
{
    Entry* entry = iterator->current;
    if (entry != NULL)
    {
        RefObject* oldValue = slot->value;
        RefObject* newValue = entry->value;
        if (oldValue != newValue)
        {
            if (newValue != NULL)
                _InterlockedIncrement(&newValue->refCount);
            slot->value = newValue;
            if (oldValue != NULL && _InterlockedDecrement(&oldValue->refCount) == 0)
                oldValue->unknown008();
        }
    }
    Entry* end = iterator->end;
    do
    {
        ++iterator->current;
    } while (iterator->current < end && iterator->current->unknown010 == 0);
}
}   // namespace f4m_1406a6310

// @f4 0x1406a6490
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:148
namespace f4m_1406a64a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1406a64a0

// @f4 0x1406a64a0
// BGSAttackDataMap::QAttackDataCount   bgsattackdata.h:155
namespace f4m_1406a64b0 {
struct Obj {
    char m_pad_0x0[0x1c];
    int m_a;
    int m_b;
};
int BGSAttackDataMap_QAttackDataCount(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1406a64b0

// @f4 0x1406a64b0
// BGSAttackData::QAttackSpell   bgsattackdata.h:67
namespace f4m_1406a64c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BGSAttackData_QAttackSpell(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1406a64c0

// @f4 0x1406a64c0
// AnimationClipDataSingleton::AnimationClipData::QClipData   animationclipdatasingleton.h:87
namespace f4m_1406a64d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1406a64d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t AnimationClipDataSingleton_AnimationClipData_QClipData(Owner_1406a64d0* p) { return p->value; }
}   // namespace f4m_1406a64d0

// @f4 0x1406a64d0
// ClipGeneratorData::QCropStartTime   animationclipdatasingleton.h:296
namespace f4m_1406a64e0 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_1406a64e0
{
    void* vtable;      // 00
    uint32_t unk08;    // 08
    float unk0C;       // 0C
};

float ClipGeneratorData_QCropStartTime(UnkFloatSource_1406a64e0* self)
{
    return self->unk0C;
}
}   // namespace f4m_1406a64e0

// @f4 0x1406a64e0
// BGSAttackData::QDamageMult   bgsattackdata.h:65
namespace f4m_1406a64f0 {
// Object whose float payload sits at offset 0x18.
struct FloatSource1406a64f0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float unk18;
};

// Returns the float stored at offset 0x18 of the object.
float BGSAttackData_QDamageMult(FloatSource1406a64f0* self)
{
    return self->unk18;
}
}   // namespace f4m_1406a64f0

// @f4 0x1406a64f0
// BGSAttackData::QEvent   bgsattackdata.h:64
namespace f4m_1406a6500 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BGSAttackData_QEvent(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1406a6500

// @f4 0x1406a6500
// FixedStrings::QHitFrame   globalfunc.h:601
namespace f4m_1406a6510 {
extern void* FixedStrings_strHitFrame;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458d50a8.
void* FixedStrings_QHitFrame()
{
    return &FixedStrings_strHitFrame;
}
}   // namespace f4m_1406a6510

// @f4 0x1406a6510
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >::QKey   bstscattertable.h:1615
namespace f4m_1406a6520 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1406a6520

// @f4 0x1406a6520
// BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1406a6530 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1406a6530

// @f4 0x1406a6530
// ClipGeneratorData::QMirrored   animationclipdatasingleton.h:298
namespace f4m_1406a6540 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
};

unsigned int ClipGeneratorData_QMirrored(UnkObject* self) {
    return self->unk11;
}
}   // namespace f4m_1406a6540

// @f4 0x1406a6540
// BSTInterpolatorData<NiPoint3>::QPtr   bslinearinterpolator.h:115
namespace f4m_1406a6550 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt0ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffe;
}
}   // namespace f4m_1406a6550

// @f4 0x1406a6550
// BGSAttackData::QRequiredEquipSlot   bgsattackdata.h:76
namespace f4m_1406a6560 {
struct UnkObject {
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
    void* unk58;
};

void* BGSAttackData_QRequiredEquipSlot(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1406a6560

// @f4 0x1406a6560
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPointer<BGSAttackData>,BSTDefaultScatterTable<BSFixedString,NiPointer<BGSAttackData> > > >::QSize   bsthashmap.h:309
namespace f4m_1406a6570 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1406a6570

// @f4 0x1406a6570
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1243
namespace f4m_1406a6580 {
struct Record_1406a6580
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1406a6580* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1406a6580

// @f4 0x1406a6580
// ClipGeneratorData::QSpeed   animationclipdatasingleton.h:295
namespace f4m_1406a6590 {
struct Self1406a6590 {
    void* f000;
    float value;
};

// src: reasoned - field accessor at offset 0x8
float ClipGeneratorData_QSpeed(Self1406a6590* self)
{
    return self->value;
}
}   // namespace f4m_1406a6590

// @f4 0x1406a6590
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:163
namespace f4m_1406a65a0 {
extern void* DAT_143734dc4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143734dc4.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_143734dc4;
}
}   // namespace f4m_1406a65a0

// @f4 0x1406a65a0
// BoundAnimationData::QTranslation   animationclipdatasingleton.h:351
namespace f4m_1406a65b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BoundAnimationData_QTranslation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a65b0

// @f4 0x1406a65b0
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >::QValue   bstscattertable.h:1616
namespace f4m_1406a65c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a65c0

// @f4 0x1406a65c0
// BSTScatterTableEntry<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1406a65d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a65d0

// @f4 0x1406a65d0
// BGSAttackData::QWeaponEquipSlot   bgsattackdata.h:75
namespace f4m_1406a65e0 {
struct UnkObject {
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
    void* unk50;
};

void* BGSAttackData_QWeaponEquipSlot(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1406a65e0

// @f4 0x1406a65e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:916
namespace f4m_1406a65f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1406a65f0

// @f4 0x1406a66f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPointer<BGSAttackData>,BSTDefaultScatterTable<BSFixedString,NiPointer<BGSAttackData> > > >::RemoveAt   bsthashmap.h:410
namespace f4m_1406a6700 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1406a6700

// @f4 0x1406a6710
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1442
namespace f4m_1406a6720 {
// Reference-counted object: vtable, then the count; slot 1 deletes it.
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    long refCount;
};

struct StringKey {
    const char* data;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    RefCountedObject* value;
    ScatterEntry* next;
};

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;
};

struct ScatterIterator {
    ScatterEntry* current;
    ScatterEntry* end;
};

void BSCRC32_GenerateCRC(unsigned int* hash, const char* data, unsigned int seed);
void BSTScatterTableEntry_op_assign(ScatterEntry* dest, ScatterEntry* source);
void BSFixedString_dtor(StringKey* key);

// Removes the entry an iterator points at and returns an iterator to the next used slot.
// src: PC_PDB_2019 0x1406a6720
// src: reasoned name (scatter-table erase by iterator: unlinks the entry, releases its value and key)
ScatterIterator* BSTScatterTableBase_RemoveAtImpl(ScatterTable* table, ScatterIterator* result, ScatterIterator* where)
{
    ScatterEntry* entry = where->current;
    if (entry) {
        ScatterEntry* next = entry->next;
        if (next) {
            if (next == table->sentinel) {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, entry->key.data, 0);
                ScatterEntry* bucket = &table->entries[hash & (table->capacity - 1)];
                if (bucket != entry) {
                    while (bucket->next != entry) {
                        bucket = bucket->next;
                    }
                    bucket->next = table->sentinel;
                }
                next = entry;
                ++entry;
            } else {
                BSTScatterTableEntry_op_assign(entry, next);
                if (next < entry) {
                    ++entry;
                }
            }
            RefCountedObject* value = next->value;
            next->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0) {
                value->DeleteThis();
            }
            BSFixedString_dtor(&next->key);
            ++table->freeCount;
        }
        // Skip over the slots released by the erase above, stopping at the first
        // slot still in use (or at the end of the table).
        bool scanning = true;
        while (scanning) {
            if (entry < where->end && !entry->next) {
                ++entry;
            } else {
                scanning = false;
            }
        }
    }
    result->end = where->end;
    result->current = entry;
    return result;
}
}   // namespace f4m_1406a6720

// @f4 0x1406a6810
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >::Set   bstscattertable.h:1621
namespace f4m_1406a6820 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_op_assign copies it from another.
struct CopiedBasea6820
{
	void* unk00;  // 00

	void BSFixedString_op_assign(const CopiedBasea6820& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set copies the base part, then the pointer
// as a counted assignment written out.
struct PointerRecorda6820 : CopiedBasea6820
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set(const PointerRecorda6820& a_source);
};

void PointerRecorda6820::BSTScatterTableDefaultKVStorage_Set(const PointerRecorda6820& a_source)
{
	CopiedBasea6820::BSFixedString_op_assign(a_source);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1406a6820

// @f4 0x1406a6860
// BSTScatterTableDefaultKVStorage<BSFixedString,NiPointer<BGSAttackData> >::Set   bstscattertable.h:1619
namespace f4m_1406a6870 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_op_assign copies it from another.
struct CopiedBasea6870
{
	void* unk00;  // 00

	void BSFixedString_op_assign(const CopiedBasea6870& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set_2 copies the base part from one source
// and takes the pointer from another (a counted assignment written out).
struct PointerRecorda6870 : CopiedBasea6870
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set_2(const CopiedBasea6870& a_base, const NiPointer<NiRefObject>& a_object);
};

void PointerRecorda6870::BSTScatterTableDefaultKVStorage_Set_2(const CopiedBasea6870& a_base, const NiPointer<NiRefObject>& a_object)
{
	CopiedBasea6870::BSFixedString_op_assign(a_base);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1406a6870

// @f4 0x1406a68c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:370
namespace f4m_1406a68d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1406a68d0

// @f4 0x1406a6a10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPointer<BGSAttackData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1077
namespace f4m_1406a6a20 {
struct HashMap_1406a6a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1406a6a20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1406a6a20* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1406a6a20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1406a6a20

// @f4 0x142a55fa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a55fb0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a55fb0

// @f4 0x142a55fb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a55fc0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a55fc0

// @f4 0x142a55fc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a55fd0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a55fd0

// @f4 0x142a55fd0
// `dynamic initializer for 'BGSAttackData::spNull''   bgsattackdata.cpp:27
namespace f4m_142a55fe0 {
extern uint8_t destroy_spNull;
void* atexit_f(void*);

void* init_spNull(void) {
    return atexit_f(&destroy_spNull);
}
}   // namespace f4m_142a55fe0

// @f4 0x142a55fe0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a55ff0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a55ff0

// @f4 0x142a56000
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a56010 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a56010

// @f4 0x142a56020
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a56030 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a56030

// @f4 0x142a56030
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a56040 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a56040

// @f4 0x142a56050
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a56060 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a56060

// @f4 0x142a56070
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a56080 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a56080

// @f4 0x142bb83c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb83d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bb83d0

// @f4 0x142bb83d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb83e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb83e0

// @f4 0x142bb83e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb83f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb83f0

// @f4 0x142bb83f0
// `dynamic atexit destructor for 'BGSAttackData::spNull''
namespace f4m_142bb8400 {
struct RefObject_142bb8400
{
    virtual ~RefObject_142bb8400();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bb8400* BGSAttackData_spNull;

void destroy_spNull_2()
{
    RefObject_142bb8400* object = BGSAttackData_spNull;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bb8400
