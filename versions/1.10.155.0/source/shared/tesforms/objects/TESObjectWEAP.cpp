#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <new>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "NiExtraData.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>

// @f4 0x140347f50
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140347f60 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140347f60

// @f4 0x140347f70
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140347f80 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140347f80

// @f4 0x140347fb0
// WeaponUtils::GetWeaponBoneName   tesobjectweap.cpp:231
namespace f4m_140347fc0 {
void WeaponUtils_InitializeArrays();
extern uint64_t DAT_1458e3e20[];
extern uint64_t DAT_1458e3e80;

uint64_t* WeaponUtils_GetWeaponBoneName(int index)
{
    WeaponUtils_InitializeArrays();
    if ((unsigned)index <= 0xc)
        return &DAT_1458e3e20[index];
    return &DAT_1458e3e80;
}
}   // namespace f4m_140347fc0

// @f4 0x140347ff0
// WeaponUtils::IsWeaponAttachBone   tesobjectweap.cpp:244
namespace f4m_140348000 {
extern uint64_t FixedStrings_strShieldBone;
extern uint64_t FixedStrings_strQuiverBone;
extern uint64_t DAT_1458e3e20[12];

bool WeaponUtils_IsWeaponAttachBone(uint64_t* p) {
    uint64_t v = *p;
    bool found = v == FixedStrings_strShieldBone || v == FixedStrings_strQuiverBone;
    for (uint32_t i = 0; i < 12 && !found; ++i)
        found = v == DAT_1458e3e20[i];
    return found;
}
}   // namespace f4m_140348000

// @f4 0x140348070
// TESObjectWEAP::RangedData::RangedData   tesobjectweap.cpp:2870
namespace f4m_140348080 {
struct StandInConstructedState {
    void* field_0x00;
    int32_t field_0x08;
    float field_0x0c;
    float field_0x10;
    float field_0x14;
    int32_t field_0x18;
    int32_t field_0x1c;
    float field_0x20;
    int32_t field_0x24;
    int32_t field_0x28;
    bool field_0x2c;
};

StandInConstructedState* TESObjectWEAP_RangedData_ctor(StandInConstructedState* object) {
    object->field_0x0c = 0.5f;
    object->field_0x10 = 1.0f;
    object->field_0x00 = nullptr;
    object->field_0x08 = 0;
    object->field_0x14 = 0.33f;
    object->field_0x18 = 0;
    object->field_0x1c = 0;
    object->field_0x20 = 0.25f;
    object->field_0x24 = 0;
    object->field_0x28 = 0;
    object->field_0x2c = true;
    return object;
}
}   // namespace f4m_140348080

// @f4 0x1403480b0
// TESObjectWEAP::RangedData::LoadFrom   tesobjectweap.cpp:2876
namespace f4m_1403480c0 {
struct RecordReader {
  const unsigned char *begin;
  unsigned length;
  const unsigned char *cursor;
  unsigned short version;

  template <class T>
  void read(T &value) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      bytes[i] = *cursor;
      ++cursor;
    }
  }
};

struct VersionedRecord {
  unsigned __int64 reference;
  unsigned values[9];
  unsigned char flags;
};

void TESObjectWEAP_RangedData_LoadFrom(VersionedRecord &record, RecordReader &reader) {
  unsigned reference = 0;
  reader.read(record.values[0]);
  reader.read(record.values[1]);
  reader.read(record.values[2]);
  reader.read(record.values[3]);
  reader.read(record.values[4]);
  if (reader.version >= 85)
    reader.read(record.values[5]);
  if (reader.version >= 102)
    reader.read(record.values[6]);
  reader.read(record.flags);
  if (reader.version >= 80)
    reader.read(reference);
  record.reference = reference;
  if (reader.version >= 126)
    reader.read(record.values[8]);
  if (reader.version >= 126)
    reader.read(record.values[7]);
}
}   // namespace f4m_1403480c0

// @f4 0x1403483e0
// TESObjectWEAP::InstanceData::InstanceData   tesobjectweap.cpp:766
namespace f4m_1403483f0 {
// src: PC_PDB_2019 0x1403483f0

class TBO_InstanceData
{
public:
    TBO_InstanceData() { m_uiUnk08 = 0; }

    unsigned int m_uiUnk08;      // 0x08
    unsigned int m_uiUnk0c;      // 0x0c
};

class TESObjectWEAP
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData();

        virtual void Unk() {}

        void* pAttackSound;             // 0x10
        void* pAttackSound2D;           // 0x18
        void* pAttackLoop;              // 0x20
        void* pAttackFailSound;         // 0x28
        void* pIdleSound;               // 0x30
        void* pEquipSound;              // 0x38
        void* pUnEquipSound;            // 0x40
        void* pFastEquipSound;          // 0x48
        void* pBlockBashData;           // 0x50
        void* pImpactDataSet;           // 0x58
        void* pNPCAddAmmoList;          // 0x60
        void* pAmmo;                    // 0x68
        void* pEquipSlot;               // 0x70
        void* pEffect;                  // 0x78
        void* pKeywords;                // 0x80
        void* pAimModel;                // 0x88
        void* pZoomData;                // 0x90
        void* pRangedData;              // 0x98
        void* pEnchantments;            // 0xa0
        void* pMaterialSwapA;           // 0xa8
        void* pDamageTypesA;            // 0xb0
        void* pActorValuesA;            // 0xb8
        float fAttackSeconds;           // 0xc0
        float fReloadSpeed;             // 0xc4
        float fSpeed;                   // 0xc8
        float fReach;                   // 0xcc
        float fMinRange;                // 0xd0
        float fMaxRange;                // 0xd4
        float fAttackDelaySec;          // 0xd8
        float fDamageToWeaponMult;      // 0xdc
        float fOutOfRangeDamageMult;    // 0xe0
        float fSecondaryDamage;         // 0xe4
        float fCriticalChargeBonus;     // 0xe8
        float fWeight;                  // 0xec
        float fSoundLevelMult;          // 0xf0
        float fAttackActionPointCost;   // 0xf4
        float fFullPowerSeconds;        // 0xf8
        float fMinPowerPerShot;         // 0xfc
        float fColorRemappingIndex;     // 0x100
        float fCriticalDamageMult;      // 0x104
        unsigned int eStaggerValue;     // 0x108
        unsigned int uiValue;           // 0x10c
        unsigned int uiFlags;           // 0x110
        unsigned int eSoundLevel;       // 0x114
        unsigned int eHitBehavior;      // 0x118
        void* pSkill;                   // 0x120
        void* pResistance;              // 0x128
        unsigned short usAmmoCapacity;  // 0x130
        unsigned short usAttackDamage;  // 0x132
        unsigned short usRank;          // 0x134
        unsigned char  cAccuracyBonus;  // 0x136
        char           eType;           // 0x137
    };
};

TESObjectWEAP::InstanceData::InstanceData()
{
    pAttackSound = 0;
    pAttackSound2D = 0;
    pAttackLoop = 0;
    pAttackFailSound = 0;
    pIdleSound = 0;
    pEquipSound = 0;
    pUnEquipSound = 0;
    pFastEquipSound = 0;
    pBlockBashData = 0;
    pImpactDataSet = 0;
    pNPCAddAmmoList = 0;
    pAmmo = 0;
    pEquipSlot = 0;
    pEffect = 0;
    pKeywords = 0;
    pAimModel = 0;
    pZoomData = 0;
    pRangedData = 0;
    pEnchantments = 0;
    pMaterialSwapA = 0;
    pDamageTypesA = 0;
    pActorValuesA = 0;
    fAttackSeconds = 0.3f;
    fReloadSpeed = 0.0f;
    fSpeed = 0.0f;
    fReach = 0.0f;
    fMinRange = 500.0f;
    fMaxRange = 2000.0f;
    fAttackDelaySec = 0.0f;
    fDamageToWeaponMult = 1.0f;
    fOutOfRangeDamageMult = 0.5f;
    fSecondaryDamage = 0.0f;
    fCriticalChargeBonus = 0.0f;
    fWeight = 0.0f;
    fSoundLevelMult = 1.0f;
    fAttackActionPointCost = 20.0f;
    fFullPowerSeconds = 0.0f;
    fMinPowerPerShot = 0.0f;
    fColorRemappingIndex = 3.402823466e+38f;
    fCriticalDamageMult = 2.0f;
    eStaggerValue = 2;
    uiValue = 0;
    uiFlags = 0x100;
    eSoundLevel = 1;
    eHitBehavior = 0;
    pSkill = 0;
    pResistance = 0;
    usAmmoCapacity = 0;
    usAttackDamage = 0;
    usRank = 0;
    cAccuracyBonus = 0;
    eType = 0;
}
}   // namespace f4m_1403483f0

// @f4 0x140348510
// TESObjectWEAP::InstanceData::~InstanceData   tesobjectweap.cpp:771
namespace f4m_140348520 {
extern void* DAT_142c7f318[];
void TESObjectWEAP_InstanceData_Clear(void* apThis);
void TBO_InstanceData_dtor(void* apThis);

void TESObjectWEAP_InstanceData_dtor(void** apThis)
{
	*apThis = DAT_142c7f318;
	TESObjectWEAP_InstanceData_Clear(apThis);
	TBO_InstanceData_dtor(apThis);
}
}   // namespace f4m_140348520

// @f4 0x140348540
// TESObjectWEAP::InstanceData::operator=   tesobjectweap.cpp:781
namespace f4m_140348550 {
// Assignment of a form's instance data: copies the plain fields, then makes
// the owned sub-objects match the source (copy into, create, or free).

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void CopyFromTemplate(TESForm* source);

    void SetTemporary();
    bool IsTemporary() const { return (bool)((flags >> 14) & 1); }

    void*    sourceFiles;        // +0x08
    uint32_t flags;              // +0x10
};

class OwnedData50
{
public:
    virtual ~OwnedData50();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyFrom(OwnedData50* source);
};

class OwnedData80
{
public:
    virtual ~OwnedData80();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyFrom(OwnedData80* source);

    uint64_t unk08;
    uint64_t unk10;
    int      count;              // +0x18
};

struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ItemArray;
struct Array98;

OwnedData50* BGSBlockBashData_ctor(void* memory);
OwnedData80* BGSKeywordForm_ctor(void* memory);
TESForm*     BGSAimModel_ctor(void* memory);
TESForm*     BGSZoomData_ctor(void* memory);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArray_CopyTo(HeapArray* source, HeapArray* target);
void BSTArray_CopyTo_2(HeapArray* source, HeapArray* target);
void CopyItemArray(ItemArray** target, ItemArray* source);
void BGSTypedFormValuePair_Clear(ItemArray** target);

struct InstanceData
{
    uint64_t     unk00;
    uint64_t     unk08;
    void*        unk10;
    void*        unk18;
    void*        unk20;
    void*        unk28;
    void*        unk30;
    void*        unk38;
    void*        unk40;
    void*        unk48;
    OwnedData50* unk50;
    void*        unk58;
    void*        unk60;
    void*        unk68;
    void*        unk70;
    void*        unk78;
    OwnedData80* unk80;
    TESForm*     unk88;
    TESForm*     unk90;
    Array98*     unk98;
    HeapArray*   unka0;
    HeapArray*   unka8;
    ItemArray*   unkb0;
    ItemArray*   unkb8;
    uint32_t     unkc0;
    uint32_t     unkc4;
    uint32_t     unkc8;
    uint32_t     unkcc;
    uint32_t     unkd0;
    uint32_t     unkd4;
    uint32_t     unkd8;
    uint32_t     unkdc;
    uint32_t     unke0;
    uint32_t     unke4;
    uint32_t     unke8;
    uint32_t     unkec;
    uint32_t     unkf0;
    uint32_t     unkf4;
    uint32_t     unkf8;
    uint32_t     unkfc;
    uint32_t     unk100;
    uint32_t     unk104;
    uint32_t     unk108;
    uint32_t     unk10c;
    uint32_t     unk110;
    uint32_t     unk114;
    uint32_t     unk118;
    uint64_t     unk120;
    uint64_t     unk128;
    uint16_t     unk130;
    uint16_t     unk132;
    uint16_t     unk134;
    uint8_t      unk136;
    uint8_t      unk137;

    void TESObjectWEAP_InstanceData_SetupBowData(Array98* source);
    InstanceData& TESObjectWEAP_InstanceData_op_assign(const InstanceData& src);
};

InstanceData& InstanceData::TESObjectWEAP_InstanceData_op_assign(const InstanceData& src)
{
    unkc8 = src.unkc8;
    unkc4 = src.unkc4;
    unkcc = src.unkcc;
    unkd0 = src.unkd0;
    unkd4 = src.unkd4;
    unkc0 = src.unkc0;
    unkd8 = src.unkd8;
    unkdc = src.unkdc;
    unke0 = src.unke0;
    unk110 = src.unk110;
    unk118 = src.unk118;
    unk120 = src.unk120;
    unk128 = src.unk128;
    unk130 = src.unk130;
    unke4 = src.unke4;
    unke8 = src.unke8;
    unk104 = src.unk104;
    unk137 = src.unk137;
    unkec = src.unkec;
    unk10c = src.unk10c;
    unk132 = src.unk132;
    unk134 = src.unk134;
    unk58 = src.unk58;
    unk68 = src.unk68;
    unk60 = src.unk60;
    unk70 = src.unk70;
    unk78 = src.unk78;
    unk10 = src.unk10;
    unk18 = src.unk18;
    unk20 = src.unk20;
    unk28 = src.unk28;
    unk30 = src.unk30;
    unk38 = src.unk38;
    unk40 = src.unk40;
    unk48 = src.unk48;
    unk114 = src.unk114;
    unkf0 = src.unkf0;
    unk136 = src.unk136;
    unkf4 = src.unkf4;
    unkf8 = src.unkf8;
    unkfc = src.unkfc;
    unk100 = src.unk100;
    unk108 = src.unk108;

    if (src.unk98) {
        TESObjectWEAP_InstanceData_SetupBowData(src.unk98);
    } else {
        HeapFree(unk98);
        unk98 = 0;
    }

    if (src.unk80 && src.unk80->count != 0) {
        if (!unk80) {
            void* memory = HeapAllocate(0x20);
            unk80 = memory ? BGSKeywordForm_ctor(memory) : 0;
        }
        unk80->CopyFrom(src.unk80);
    } else {
        delete unk80;
        unk80 = 0;
    }

    if (src.unka0 && src.unka0->size > 0) {
        if (!unka0) {
            HeapArray* a = (HeapArray*)HeapAllocate(0x18);
            if (a) {
                BSTArrayHeapAllocator_ctor(a);
                BSTArrayBase_ctor(a);
            } else {
                a = 0;
            }
            unka0 = a;
        }
        BSTArray_CopyTo(src.unka0, unka0);
    } else {
        HeapArray* a = unka0;
        if (a) {
            if (a->data) {
                a->Deallocate();
                a->size = 0;
            }
            BSTArrayBase_dtor(a);
            BSTArrayHeapAllocator_dtor(a);
            HeapFree(a);
        }
        unka0 = 0;
    }

    if (src.unka8 && src.unka8->size > 0) {
        if (!unka8) {
            HeapArray* a = (HeapArray*)HeapAllocate(0x18);
            if (a) {
                BSTArrayHeapAllocator_ctor(a);
                BSTArrayBase_ctor(a);
            } else {
                a = 0;
            }
            unka8 = a;
        }
        BSTArray_CopyTo_2(src.unka8, unka8);
    } else {
        HeapArray* a = unka8;
        if (a) {
            if (a->data) {
                a->Deallocate();
                a->size = 0;
            }
            BSTArrayBase_dtor(a);
            BSTArrayHeapAllocator_dtor(a);
            HeapFree(a);
        }
        unka8 = 0;
    }

    if (src.unk50) {
        if (!unk50) {
            void* memory = HeapAllocate(0x18);
            unk50 = memory ? BGSBlockBashData_ctor(memory) : 0;
        }
        unk50->CopyFrom(src.unk50);
    } else {
        delete unk50;
        unk50 = 0;
    }

    if (src.unk88) {
        if (src.unk88->IsTemporary()) {
            if (!unk88 || !unk88->IsTemporary()) {
                void* memory = HeapAllocate(0x60);
                unk88 = memory ? BGSAimModel_ctor(memory) : 0;
                unk88->SetTemporary();
            }
            unk88->CopyFromTemplate(src.unk88);
        } else {
            if (unk88 && unk88->IsTemporary())
                delete unk88;
            unk88 = src.unk88;
        }
    } else {
        if (unk88 && unk88->IsTemporary())
            delete unk88;
        unk88 = 0;
    }

    if (src.unk90) {
        if (src.unk90->IsTemporary()) {
            if (!unk90 || !unk90->IsTemporary()) {
                void* memory = HeapAllocate(0x40);
                unk90 = memory ? BGSZoomData_ctor(memory) : 0;
                unk90->SetTemporary();
            }
            unk90->CopyFromTemplate(src.unk90);
        } else {
            if (unk90 && unk90->IsTemporary())
                delete unk90;
            unk90 = src.unk90;
        }
    } else {
        if (unk90 && unk90->IsTemporary())
            delete unk90;
        unk90 = 0;
    }

    if (src.unkb0)
        CopyItemArray(&unkb0, src.unkb0);
    else
        BGSTypedFormValuePair_Clear(&unkb0);

    if (src.unkb8)
        CopyItemArray(&unkb8, src.unkb8);
    else
        BGSTypedFormValuePair_Clear(&unkb8);

    return *this;
}
}   // namespace f4m_140348550

// @f4 0x140349060
// TESObjectWEAP::InstanceData::Clear   tesobjectweap.cpp:1470
namespace f4m_140349070 {
class Object;
class Type1_88;
class Type2_90;

struct Memberb0_Object
{
	char data[0x8];
};

struct Memberb8_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	char pad08[0x80];
	Type1_88* p88;
	Type2_90* p90;
	unsigned __int64 u98;
	char pada0[0x10];
	Memberb0_Object kb0;
	Memberb8_Object kb8;
};

class Type1_88
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

class Type2_90
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void BGSTypedFormValuePair_Clear(void*);

void TESObjectWEAP_InstanceData_Clear(Object* apThis)
{
	unsigned __int64 v0 = apThis->u98;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u98 = 0;
	apThis->V2();
	apThis->V8();
	apThis->V5();
	Type1_88* v1 = apThis->p88;
	if (v1)
	{
	if (((unsigned char)(v1->u10 >> 0xe) & 1))
	{
	v1->V0(1);
	apThis->p88 = 0;
	}
	}
	Type2_90* v2 = apThis->p90;
	if (v2)
	{
	if (((unsigned char)(v2->u10 >> 0xe) & 1))
	{
	v2->V0(1);
	apThis->p90 = 0;
	}
	}
	BGSTypedFormValuePair_Clear(&apThis->kb0);
	BGSTypedFormValuePair_Clear(&apThis->kb8);
}
}   // namespace f4m_140349070

// @f4 0x1403492d0
// TESObjectWEAP::InstanceData::GetKeywordData   tesobjectweap.cpp:2740
namespace f4m_1403492e0 {
class BGSKeywordForm;

class TESObjectWEAP
{
public:
    class InstanceData
    {
    public:
        virtual ~InstanceData();
        virtual BGSKeywordForm* GetKeywordData() const;

        char pad08[0x78];
        BGSKeywordForm* keywords;  // 0x80
    };
};

// src: modding community (TBO_InstanceData::GetKeywordData, vtable slot 1)
BGSKeywordForm* TESObjectWEAP::InstanceData::GetKeywordData() const
{
    return keywords;
}
}   // namespace f4m_1403492e0

// @f4 0x1403492e0
// TESObjectWEAP::InstanceData::CreateKeywordData   tesobjectweap.cpp:2746
namespace f4m_1403492f0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	char pad08[0x78];
	unsigned __int64 u80;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BGSKeywordForm_ctor(unsigned __int64);

void TESObjectWEAP_InstanceData_CreateKeywordData(Object* apThis)
{
	apThis->V2();
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = BGSKeywordForm_ctor(r2);
	apThis->u80 = r3;
	return;
	}
	apThis->u80 = 0;
}
}   // namespace f4m_1403492f0

// @f4 0x140349360
// TESObjectWEAP::InstanceData::DeleteKeywordData   tesobjectweap.cpp:2753
namespace f4m_140349370 {
// src: reasoned (an owned object with a deleting destructor in slot 0)
class Owned_140349370
{
public:
    virtual void DeleteThis(uint32_t free); // slot 0
};

// src: RTTI (TESObjectWEAP::InstanceData)
struct WeaponInstanceData_140349370
{
    void TESObjectWEAP_InstanceData_DeleteKeywordData();

    uint8_t          unk00[0x80];
    Owned_140349370* extra; // 0x80
};

// Virtual slot 2: deletes the extra data.
void WeaponInstanceData_140349370::TESObjectWEAP_InstanceData_DeleteKeywordData()
{
    if (extra)
        extra->DeleteThis(1);
    extra = NULL;
}
}   // namespace f4m_140349370

// @f4 0x1403493a0
// TESObjectWEAP::InstanceData::GetBlockBashData   tesobjectweap.cpp:2761
namespace f4m_1403493b0 {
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

void* TESObjectWEAP_InstanceData_GetBlockBashData(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1403493b0

// @f4 0x1403493b0
// TESObjectWEAP::InstanceData::CreateBlockBashData   tesobjectweap.cpp:2767
namespace f4m_1403493c0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0x48];
	unsigned __int64 u50;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BGSBlockBashData_ctor(unsigned __int64);

void TESObjectWEAP_InstanceData_CreateBlockBashData(Object* apThis)
{
	apThis->V5();
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x18, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = BGSBlockBashData_ctor(r2);
	apThis->u50 = r3;
	return;
	}
	apThis->u50 = 0;
}
}   // namespace f4m_1403493c0

// @f4 0x140349420
// TESObjectWEAP::InstanceData::DeleteBlockBashData   tesobjectweap.cpp:2774
namespace f4m_140349430 {
struct RefObject_140349430 {
    virtual void unk00(int flags) = 0;
};

struct Owner_140349430 {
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
    RefObject_140349430* ref;
};

void TESObjectWEAP_InstanceData_DeleteBlockBashData(Owner_140349430* owner) {
    if (owner->ref != 0)
        owner->ref->unk00(1);
    owner->ref = 0;
}
}   // namespace f4m_140349430

// @f4 0x140349450
// TESObjectWEAP::InstanceData::GetEnchantmentArray   tesobjectweap.cpp:2782
namespace f4m_140349460 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void* TESObjectWEAP_InstanceData_GetEnchantmentArray(Obj* self) { return self->m_value; }
}   // namespace f4m_140349460

// @f4 0x140349460
// TESObjectWEAP::InstanceData::CreateEnchantmentArray   tesobjectweap.cpp:2788
namespace f4m_140349470 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_140349470 {
    uint8_t unk00[0xa0];
    void* unk_a0;
};

extern "C" void TESObjectWEAP_InstanceData_CreateEnchantmentArray(Cls_140349470* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*)>(vtbl[8])(self);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, false, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk_a0 = mem;
    } else {
        self->unk_a0 = nullptr;
    }
}
}   // namespace f4m_140349470

// @f4 0x1403494f0
// TESObjectWEAP::InstanceData::DeleteEnchantmentArray   tesobjectweap.cpp:2795
namespace f4m_140349500 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void TESObjectWEAP_InstanceData_DeleteEnchantmentArray(int64_t argument1)

{
  int64_t *value1;
  
  value1 = *(int64_t **)(argument1 + 0xa0);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 0xa0) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 0xa0) = 0;
  return;
}
}   // namespace f4m_140349500

// @f4 0x140349590
// TESObjectWEAP::InstanceData::GetMaterialSwapArray   tesobjectweap.cpp:2803
namespace f4m_1403495a0 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* TESObjectWEAP_InstanceData_GetMaterialSwapArray(Obj* self) { return self->m_value; }
}   // namespace f4m_1403495a0

// @f4 0x1403495a0
// TESObjectWEAP::InstanceData::CreateMaterialSwapArray   tesobjectweap.cpp:2809
namespace f4m_1403495b0 {
// src: PDB 1.10.155
struct BGSMaterialSwap;
struct BGSBlockBashData;
struct BGSKeywordForm;
struct BGSSoundDescriptorForm;
struct BGSImpactDataSet;
struct TESLevItem;
struct TESAmmo;
struct BGSEquipSlot;
struct SpellItem;
struct BGSAimModel;
struct BGSZoomData;

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* buffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate  // src: PDB 1.10.155
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);                 // BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);                          // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    volatile uint32_t refCount;
};

// src: PDB 1.10.155
struct TBO_InstanceData : BSIntrusiveRefCounted {
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void* GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void* GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
};

// src: PDB 1.10.155
namespace TESObjectWEAP {
    struct InstanceData : TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnEquipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        TESLevItem* pNPCAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* pEquipSlot;
        SpellItem* pEffect;
        BGSKeywordForm* pKeywords;
        BGSAimModel* pAimModel;
        BGSZoomData* pZoomData;
        void* pRangedData;
        void* pEnchantments;
        BSTArray<BGSMaterialSwap*>* pMaterialSwapA;

        // TESObjectWEAP::InstanceData::CreateMaterialSwapArray  // src: PDB 1.10.155
        virtual void CreateMaterialSwapArray();
    };
}

// TESObjectWEAP::InstanceData::CreateMaterialSwapArray  // src: PDB 1.10.155
void TESObjectWEAP::InstanceData::CreateMaterialSwapArray()
{
    DeleteMaterialSwapArray();
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    BSTArray<BGSMaterialSwap*>* array = (BSTArray<BGSMaterialSwap*>*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
    if (array)
    {
        BSTArrayHeapAllocator_ctor(array);
        BSTArrayBase_ctor(array);
        pMaterialSwapA = array;
    }
    else
    {
        pMaterialSwapA = nullptr;
    }
}
}   // namespace f4m_1403495b0

// @f4 0x140349630
// TESObjectWEAP::InstanceData::DeleteMaterialSwapArray   tesobjectweap.cpp:2816
namespace f4m_140349640 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void TESObjectWEAP_InstanceData_DeleteMaterialSwapArray(int64_t argument1)

{
  int64_t *value1;
  
  value1 = *(int64_t **)(argument1 + 0xa8);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 0xa8) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 0xa8) = 0;
  return;
}
}   // namespace f4m_140349640

// @f4 0x1403496d0
// TESObjectWEAP::InstanceData::GetWeight   tesobjectweap.cpp:2824
namespace f4m_1403496e0 {
struct Obj {
    char m_pad_0x0[0xec];
    float m_value;
};

float TESObjectWEAP_InstanceData_GetWeight(Obj* self) { return self->m_value; }
}   // namespace f4m_1403496e0

// @f4 0x1403496e0
// TESObjectWEAP::InstanceData::GetValue   tesobjectweap.cpp:2831
namespace f4m_1403496f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    unsigned char pad108;
    unsigned char pad109;
    unsigned char pad10a;
    unsigned char pad10b;
    unsigned int unk10c;
};

unsigned int TESObjectWEAP_InstanceData_GetValue(C* self)
{
    return self->unk10c;
}
}   // namespace f4m_1403496f0

// @f4 0x1403496f0
// TESObjectWEAP::InstanceData::GetColorRemappingIndex   tesobjectweap.cpp:2838
namespace f4m_140349700 {
float TESObjectWEAP_InstanceData_GetColorRemappingIndex(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x100);
}
}   // namespace f4m_140349700

// @f4 0x140349700
// TESObjectWEAP::InstanceData::PostApplyMods   tesobjectweap.cpp:2845
namespace f4m_140349710 {
// src: PC_PDB_2019 0x140349710
void WeaponUtils_FillInstanceAnimationTimes(void* obj, void* data);
struct Globals { uint8_t pad[0x10]; volatile uint32_t flags; };
extern Globals* pPlayer;
struct InstanceData { void PostApplyMods(const void* apObj); };
void InstanceData::PostApplyMods(const void* apObj)
{
    auto f = pPlayer->flags;
    if ((((unsigned char)(f >> 3)) & 1) && apObj)
        WeaponUtils_FillInstanceAnimationTimes((void*)apObj, this);
}
}   // namespace f4m_140349710

// @f4 0x140349730
// TESObjectWEAP::InstanceData::PostAttach3D   tesobjectweap.cpp:1055
namespace f4m_140349740 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

extern char TESObjectWEAP_AutomaticWeaponCombinationS;

struct Node_140349740
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual Node_140349740* Get();      // slot 4, +0x20
	char pad08[0x108 - 8];
	uint64_t flags;                     // 0x108
};

struct Target_140349740
{
	virtual void v0();
	virtual void Destroy();             // +8
	volatile long refCount;             // 0x08 (shared with vptr slot; see below)
};

struct Obj_140349740
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual Node_140349740* Get();      // +0x20
};

struct Ref_140349740
{
	virtual void v0();
	virtual void Destroy();
	volatile long refCount;             // 0x08
	char pad0c[0x108 - 0xc];
	uint64_t flags;                     // 0x108
};

struct Visitor_140349740
{
	Ref_140349740** slot;
};

void TBO_InstanceData_PostAttach3D(void* self);
void BSVisit_TraverseScenegraphNodes(void* node, Visitor_140349740* v);
void BSGraphics_Utility_CombineIntoCombinedTriShapes(Ref_140349740* ref, bool a, int b, int c);

void TESObjectWEAP_InstanceData_PostAttach3D(void* self, Obj_140349740* obj, void* unused)
{
	TBO_InstanceData_PostAttach3D(self);
	if (obj)
	{
		Node_140349740* node = (Node_140349740*)obj->Get();
		if (node && TESObjectWEAP_AutomaticWeaponCombinationS)
		{
			if (node->Get())
			{
				Ref_140349740* ref = 0;
				Visitor_140349740 v;
				v.slot = &ref;
				BSVisit_TraverseScenegraphNodes(node, &v);
				BSGraphics_Utility_CombineIntoCombinedTriShapes(ref, true, 0, 0);
				ref->flags &= 0xffffffffbfffffffULL;
				Ref_140349740* p = ref;
				if (p && AtomicDecrement(&p->refCount) == 0)
					p->Destroy();
			}
		}
	}
}
}   // namespace f4m_140349740

// @f4 0x1403497e0
// TESObjectWEAP::Data::Load   tesobjectweap.cpp:1193
namespace f4m_1403497f0 {
// The file a record is loaded from; only its format version is used here.
struct SourceFile_1403497f0
{
    char pad000[0x2B0];
    unsigned short formatVersion;   // 0x2B0
};

// A form looked up by its identifier.
struct LinkedForm_1403497f0
{
    char pad00[0x14];
    unsigned int formID;            // 0x14
};

// The settings block filled from the record, field by field.
struct Settings_1403497f0
{
    char pad000[0x10];
    unsigned __int64 value10;       // 0x10
    unsigned __int64 value18;       // 0x18
    unsigned __int64 value20;       // 0x20
    unsigned __int64 value28;       // 0x28
    unsigned __int64 value30;       // 0x30
    unsigned __int64 value38;       // 0x38
    unsigned __int64 value40;       // 0x40
    unsigned __int64 value48;       // 0x48
    char pad050[0x68 - 0x50];
    unsigned __int64 value68;       // 0x68
    char pad070[0xC0 - 0x70];
    unsigned int unkC0;             // 0xC0
    unsigned int unkC4;             // 0xC4
    unsigned int unkC8;             // 0xC8
    unsigned int unkCC;             // 0xCC
    unsigned int unkD0;             // 0xD0
    unsigned int unkD4;             // 0xD4
    unsigned int unkD8;             // 0xD8
    unsigned int unkDC;             // 0xDC
    unsigned int unkE0;             // 0xE0
    unsigned int unkE4;             // 0xE4
    char padE8[0xEC - 0xE8];
    unsigned int unkEC;             // 0xEC
    char padF0[0xF4 - 0xF0];
    unsigned int unkF4;             // 0xF4
    unsigned int unkF8;             // 0xF8
    unsigned int unkFC;             // 0xFC
    char pad100[0x108 - 0x100];
    unsigned int unk108;            // 0x108
    unsigned int unk10C;            // 0x10C
    unsigned int flags110;          // 0x110
    unsigned int unk114;            // 0x114
    unsigned int unk118;            // 0x118
    char pad11C[0x120 - 0x11C];
    unsigned __int64 linkA;         // 0x120
    unsigned __int64 linkB;         // 0x128
    unsigned short unk130;          // 0x130
    unsigned short unk132;          // 0x132
    unsigned short unk134;          // 0x134
    unsigned char unk136;           // 0x136
    unsigned char unk137;           // 0x137
};

// A record's data and the read position in it.
struct RecordCursor_1403497f0
{
    char data[0x138];
    const char* position;       // 0x138
    unsigned short unk140;      // 0x140
};

bool TESFile_GetChunkData(SourceFile_1403497f0* file, void* buffer, unsigned int size);
LinkedForm_1403497f0* ActorValue_RemapActorValueIndex(unsigned int formID);

// Copies sizeof(T) bytes from the cursor into the value, one byte at a time.
template <class T>
inline void ReadValue(RecordCursor_1403497f0& cursor, T& value)
{
    char* out = (char*)&value;
    for (unsigned int i = 0; i < sizeof(T); ++i)
    {
        out[i] = *cursor.position++;
    }
}

void TESObjectWEAP_Data_Load(Settings_1403497f0* settings, SourceFile_1403497f0* file)
{
    RecordCursor_1403497f0 cursor;
    cursor.position = cursor.data;
    cursor.unk140 = 0;
    TESFile_GetChunkData(file, cursor.data, 0x138);

    bool oldFormat = file->formatVersion < 0x2E;

    unsigned int value;
    ReadValue(cursor, value);
    unsigned int linkIDA = 0;
    unsigned int linkIDB = 0;
    ReadValue(cursor, settings->unkC8);
    if (file->formatVersion >= 0x3D)
    {
        ReadValue(cursor, settings->unkC4);
    }
    ReadValue(cursor, settings->unkCC);
    ReadValue(cursor, settings->unkD0);
    ReadValue(cursor, settings->unkD4);
    ReadValue(cursor, settings->unkD8);
    ReadValue(cursor, settings->unkDC);
    if (file->formatVersion < 0x57)
    {
        cursor.position += 4;
    }
    ReadValue(cursor, settings->unkE0);
    ReadValue(cursor, settings->unk118);
    ReadValue(cursor, linkIDA);
    ReadValue(cursor, linkIDB);
    if (file->formatVersion < 0x4E)
    {
        LinkedForm_1403497f0* formA = ActorValue_RemapActorValueIndex(linkIDA);
        settings->linkA = formA ? (unsigned __int64)formA->formID : 0;
        LinkedForm_1403497f0* formB = ActorValue_RemapActorValueIndex(linkIDB);
        settings->linkB = formB ? (unsigned __int64)formB->formID : 0;
    }
    else
    {
        settings->linkA = linkIDA;
        settings->linkB = linkIDB;
    }
    if (file->formatVersion < 0x48)
    {
        settings->unkD8 = 0;
    }
    settings->value68 = value;

    if (oldFormat)
    {
        unsigned short oldFlags;
        ReadValue(cursor, oldFlags);
        settings->flags110 = oldFlags & 0x34FF;
    }
    else
    {
        ReadValue(cursor, settings->flags110);
    }
    ReadValue(cursor, settings->unk130);
    if (file->formatVersion < 0x43)
    {
        ReadValue(cursor, settings->unk136);
        cursor.position += 1;
    }
    if (file->formatVersion < 0x4C)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->unk137);
    if (oldFormat)
    {
        unsigned char extraFlags;
        ReadValue(cursor, extraFlags);
        settings->flags110 |= (extraFlags & 0xBB) << 14;
    }
    if (file->formatVersion < 0x4D)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->unkE4);
    if (file->formatVersion >= 0x36)
    {
        ReadValue(cursor, settings->unkEC);
        ReadValue(cursor, settings->unk10C);
        ReadValue(cursor, settings->unk132);
    }
    if (file->formatVersion >= 0x37)
    {
        ReadValue(cursor, settings->unk114);
        ReadValue(cursor, value);
        settings->value10 = value;
        ReadValue(cursor, value);
        settings->value18 = value;
        ReadValue(cursor, value);
        settings->value20 = value;
        ReadValue(cursor, value);
        settings->value28 = value;
        ReadValue(cursor, value);
        settings->value30 = value;
        ReadValue(cursor, value);
        settings->value38 = value;
        ReadValue(cursor, value);
        settings->value40 = value;
        if (file->formatVersion >= 0x7B)
        {
            ReadValue(cursor, value);
            settings->value48 = value;
        }
    }
    unsigned short version = file->formatVersion;
    if (version >= 0x43)
    {
        if (version < 0x6C)
        {
            float oldValue = 0.0f;
            ReadValue(cursor, oldValue);
            settings->unk136 = (unsigned char)(unsigned int)oldValue;
        }
        else
        {
            ReadValue(cursor, settings->unk136);
        }
    }
    if (file->formatVersion >= 0x4A)
    {
        ReadValue(cursor, settings->unkC0);
    }
    if (file->formatVersion >= 0x4B)
    {
        ReadValue(cursor, settings->unk134);
    }
    if (file->formatVersion >= 0x4D)
    {
        ReadValue(cursor, settings->unkF4);
    }
    if (file->formatVersion >= 0x67)
    {
        ReadValue(cursor, settings->unkF8);
    }
    if (file->formatVersion >= 0x69)
    {
        ReadValue(cursor, settings->unkFC);
    }
    if (file->formatVersion >= 0x57)
    {
        ReadValue(cursor, settings->unk108);
    }
}
}   // namespace f4m_1403497f0

// @f4 0x14034a2b0
// TESObjectWEAP::Data::LoadCriticalData   tesobjectweap.cpp:1348
namespace f4m_14034a2c0 {
// src: PC_PDB_2019 0x14034a2c0

class TESFile {
public:
    uint8_t unk00[0x2b0];
    uint16_t formVersion;

    bool GetChunkData(void* data, uint32_t maxSize);
};

namespace TESObjectWEAP {

struct Data {
    uint8_t unk00[0x78];
    uint64_t val78;
    uint8_t unk80[0x68];
    uint32_t valE8;
    uint8_t unkEC[0x18];
    float val104;
    uint8_t unk108[8];
    uint32_t flags110;

    void LoadCriticalData(TESFile* file);
};

struct ChunkReader {
    uint8_t buf[0x20];
    uint8_t* ptr;
    uint16_t unk28;

    uint8_t ReadByte() {
        return *ptr++;
    }
    void Skip(int n) {
        ptr += n;
    }
    void Read4(uint8_t* dst) {
        dst[0] = ReadByte();
        dst[1] = ReadByte();
        dst[2] = ReadByte();
        dst[3] = ReadByte();
    }
};

void Data::LoadCriticalData(TESFile* file) {
    ChunkReader r;
    r.unk28 = 0;
    r.ptr = r.buf;
    file->GetChunkData(r.buf, 0x20);
    uint16_t ver = file->formVersion;
    bool oldVer = ver < 0x2e;
    if (ver < 0x75) {
        r.Skip(2);
    } else {
        r.Read4(reinterpret_cast<uint8_t*>(&val104));
    }
    if (oldVer) {
        r.Skip(2);
    }
    r.Read4(reinterpret_cast<uint8_t*>(&valE8));
    if (oldVer) {
        bool b = r.ReadByte() != 0;
        if (b) {
            flags110 |= 0x100;
        }
        r.Skip(3);
    }
    uint32_t v78;
    r.Read4(reinterpret_cast<uint8_t*>(&v78));
    val78 = v78;
}

}
}   // namespace f4m_14034a2c0

// @f4 0x14034a400
// TESObjectWEAP::Data::Init   tesobjectweap.cpp:1396
namespace f4m_14034a410 {
struct PluginFile;
struct SoundDescriptor;

class SpellItem : public TESForm {};
class TESAmmo : public TESForm {};
class TESLevItem : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSAimModel : public TESForm {};
class BGSZoomData : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSProjectile : public TESForm {};

PluginFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* id, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);
SoundDescriptor* BGSAudio_GetSoundDescriptor(uint32_t id);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId && owner)
        {
            TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

template<>
inline void FormLink<SoundDescriptor>::Resolve(TESForm* owner, uint32_t& formId)
{
    formId = id;
    if (formId && owner) {
        TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
        form = BGSAudio_GetSoundDescriptor(formId);
    }
}

struct RangedWeaponData {
    FormLink<BGSProjectile> projectile;
};

struct WeaponInstance {
    void* methods;
    uint32_t references;
    FormLink<SoundDescriptor> attackSound;
    FormLink<SoundDescriptor> firstPersonAttackSound;
    FormLink<SoundDescriptor> attackLoopSound;
    FormLink<SoundDescriptor> failedAttackSound;
    FormLink<SoundDescriptor> idleSound;
    FormLink<SoundDescriptor> equipSound;
    FormLink<SoundDescriptor> unequipSound;
    FormLink<SoundDescriptor> fastEquipSound;
    void* bashData;
    FormLink<BGSImpactDataSet> impactData;
    FormLink<TESLevItem> npcAmmoList;
    FormLink<TESAmmo> ammo;
    void* equipSlot;
    FormLink<SpellItem> spellEffect;
    void* keywords;
    FormLink<BGSAimModel> aimModel;
    FormLink<BGSZoomData> zoomData;
    RangedWeaponData* rangedData;
    void* enchantments;
    void* materialSwaps;
    void* damageTypes;
    void* actorValues;
    float attackTime, reloadSpeed, speed, reach, minimumRange, maximumRange, attackDelay;
    unsigned char otherWeaponStats[0x44];
    FormLink<ActorValueInfo> skill;
    FormLink<ActorValueInfo> resistance;
};

// Normalize weapon data and resolve the file-local references in the instance.
void TESObjectWEAP_Data_Init(WeaponInstance* weapon, TESForm* owner)
{
    if (weapon->speed <= 0) weapon->speed = 1;
    if (weapon->reloadSpeed <= 0) weapon->reloadSpeed = 1;
    if (weapon->attackDelay < 0) weapon->attackDelay = 0;
    if (weapon->reach <= 0) weapon->reach = 1;
    uint32_t formId;
    weapon->ammo.Resolve(owner, formId);
    weapon->npcAmmoList.Resolve(owner, formId);
    weapon->attackSound.Resolve(owner, formId);
    weapon->firstPersonAttackSound.Resolve(owner, formId);
    weapon->attackLoopSound.Resolve(owner, formId);
    weapon->failedAttackSound.Resolve(owner, formId);
    weapon->idleSound.Resolve(owner, formId);
    weapon->equipSound.Resolve(owner, formId);
    weapon->unequipSound.Resolve(owner, formId);
    weapon->fastEquipSound.Resolve(owner, formId);
    weapon->spellEffect.Resolve(owner, formId);
    weapon->impactData.Resolve(owner, formId);
    weapon->aimModel.Resolve(owner, formId);
    weapon->zoomData.Resolve(owner, formId);
    if (weapon->skill.form) weapon->skill.Resolve(owner, formId);
    if (weapon->resistance.form) weapon->resistance.Resolve(owner, formId);
    if (weapon->rangedData && weapon->rangedData->projectile.form)
        weapon->rangedData->projectile.Resolve(owner, formId);
}
}   // namespace f4m_14034a410

// @f4 0x14034a910
// GetComponentsWEAP   tesobjectweap.cpp:151
namespace f4m_14034a920 {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18;
};
}}

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28;
    BGSMod::Template::Items objectTemplate;   // 0x30
    uint64_t unk50, unk58, unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectWEAP :
    public TESBoundObject,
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
    public BGSInstanceNamingRulesForm
{
public:
    uint64_t unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0;
    uint64_t unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250;
    uint64_t unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290;
    uint64_t unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8, unk2D0;
    uint64_t unk2D8, unk2E0;
    AttachParentArray attachParents;   // 0x2e8
};

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041,   // the attach parent points
    COMPONENT_ID_OBJT = 0x544a424f,   // the object template
    COMPONENT_ID_CINR = 0x524e4943,   // the instance naming rules
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a weapon, or null.
BaseFormComponent* GetComponentsWEAP(TESForm* form, unsigned int componentID)
{
    TESObjectWEAP* const item = static_cast<TESObjectWEAP*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (componentID == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (componentID == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (componentID == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace f4m_14034a920

// @f4 0x14034a960
// TESObjectWEAP::RegisterWeaponFiredEvent   tesobjectweap.cpp:695
namespace f4m_14034a970 {
void BSTEventSource_RegisterSink(void* owner, void* object);

extern unsigned char WeaponUtils_WeaponFiredEventSource[];

void TESObjectWEAP_RegisterWeaponFiredEvent(void* object)
{
    BSTEventSource_RegisterSink(WeaponUtils_WeaponFiredEventSource, object);
}
}   // namespace f4m_14034a970

// @f4 0x14034a980
// TESObjectWEAP::UnregisterWeaponFiredEvent   tesobjectweap.cpp:701
namespace f4m_14034a990 {
extern unsigned char WeaponUtils_WeaponFiredEventSource[];
void BSTEventSource_UnregisterSink(void*, void*);

void TESObjectWEAP_UnregisterWeaponFiredEvent(void* first)
{
    BSTEventSource_UnregisterSink(WeaponUtils_WeaponFiredEventSource, first);
}
}   // namespace f4m_14034a990

// @f4 0x14034a9a0
// TESObjectWEAP::SendWeaponFiredEvent   tesobjectweap.cpp:707
namespace f4m_14034a9b0 {
// src: reasoned name

extern unsigned char WeaponUtils_WeaponFiredEventSource[];
void* BSTEventSource_Notify(void*, void*);

void* TESObjectWEAP_SendWeaponFiredEvent(char* rcx)
{
    return BSTEventSource_Notify(WeaponUtils_WeaponFiredEventSource, rcx);
}
}   // namespace f4m_14034a9b0

// @f4 0x14034aeb0
// TESObjectWEAP::TESObjectWEAP   tesobjectweap.cpp:1496
namespace f4m_14034aec0 {
extern void* DAT_142c4c1b8[];
extern void* DAT_142c6fd58[];
extern void* DAT_142c7f458[];
extern void* DAT_142c7f798[];
extern void* DAT_142c7f7e8[];
extern void* DAT_142c7f848[];
extern void* DAT_142c7f8a8[];
extern void* DAT_142c7f8f8[];
extern void* DAT_142c7f938[];
extern void* DAT_142c7f988[];
extern void* DAT_142c7f9d8[];
extern void* DAT_142c7fa18[];
extern void* DAT_142c7fa58[];
extern void* DAT_142c7fa98[];
extern void* DAT_142c7fae0[];
extern void* DAT_142c7fb08[];
extern void* DAT_142c7fb48[];
extern void* DAT_142c7f3b8[];
struct Part70{void* field00;void BGSLocalizedString_ctor();};
struct Part78{void* field00; void* field08; void* field10; void* field18; void* field20; void* field28; void* field30; void* field38;void BGSModelMaterialSwap_ctor();};
struct Partb8{void* field00; void* field08;void TESIcon_ctor();};
struct Partc8{void* field00; void* field08; void* field10;void TESEnchantableForm_ctor();};
struct Parte0{void* field00; void* field08;void BGSDestructibleObjectForm_ctor();};
struct Partf0{void* field00; void* field08;void BGSEquipType_ctor();};
struct Part108{void* field00; void* field08; void* field10;void BGSMessageIcon_ctor();};
struct Part120{void* field00; void* field08; void* field10;void BGSPickupPutdownSounds_ctor();};
struct Part138{void* field00; void* field08; void* field10;void BGSBlockBashData_ctor();};
struct Part150{void* field00; void* field08; void* field10; void* field18;void BGSKeywordForm_ctor();};
struct Part170{void* field00; void* field08; void* field10;void TESDescription_ctor();};
struct Part188{void* field00; void* field08;void BGSInstanceNamingRulesForm_ctor();};
struct Part198{void* field00; void* field08; void* field10; void* field18; void* field20; void* field28; void* field30; void* field38; void* field40; void* field48; void* field50; void* field58; void* field60; void* field68; void* field70; void* field78; void* field80; void* field88; void* field90; void* field98; void* fielda0; void* fielda8; void* fieldb0; void* fieldb8; void* fieldc0; void* fieldc8; void* fieldd0; void* fieldd8; void* fielde0; void* fielde8; void* fieldf0; void* fieldf8; void* field100; void* field108; void* field110; void* field118; void* field120; void* field128; void* field130;void TESObjectWEAP_InstanceData_ctor();};
struct Part2e8{void* field00;void BGSAttachParentArray_ctor();};
struct Form{void* vtable;unsigned long long unk08,unk10;unsigned short unk18;unsigned char type,unk1b;unsigned unk1c;unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060;void* vt068;Part70 part70;Part78 part78;Partb8 partb8;Partc8 partc8;Parte0 parte0;Partf0 partf0;void* vt100;Part108 part108;Part120 part120;Part138 part138;Part150 part150;Part170 part170;Part188 part188;Part198 part198;void* value2d0;unsigned long long unk2d8,unk2e0;Part2e8 part2e8;void TESBoundObject_ctor();void TESObjectWEAP_InitializeData();Form* TESObjectWEAP_ctor();};
Form* Form::TESObjectWEAP_ctor(){TESBoundObject_ctor();vt068=DAT_142c4c1b8;part70.BGSLocalizedString_ctor();part78.BGSModelMaterialSwap_ctor();partb8.TESIcon_ctor();partc8.TESEnchantableForm_ctor();parte0.BGSDestructibleObjectForm_ctor();partf0.BGSEquipType_ctor();vt100=DAT_142c6fd58;part108.BGSMessageIcon_ctor();part120.BGSPickupPutdownSounds_ctor();part138.BGSBlockBashData_ctor();part150.BGSKeywordForm_ctor();part170.TESDescription_ctor();part188.BGSInstanceNamingRulesForm_ctor();vtable=DAT_142c7f458;vt068=DAT_142c7f798;part78.field00=DAT_142c7f7e8;partb8.field00=DAT_142c7f848;partc8.field00=DAT_142c7f8a8;parte0.field00=DAT_142c7f8f8;partf0.field00=DAT_142c7f938;vt100=DAT_142c7f988;part108.field00=DAT_142c7f9d8;part120.field00=DAT_142c7fa18;part138.field00=DAT_142c7fa58;part150.field00=DAT_142c7fa98;part150.field08=DAT_142c7fae0;part170.field00=DAT_142c7fb08;part188.field00=DAT_142c7fb48;part198.TESObjectWEAP_InstanceData_ctor();part198.field00=DAT_142c7f3b8;value2d0=0;part2e8.BGSAttachParentArray_ctor();type=0x2b;TESObjectWEAP_InitializeData();return this;}
}   // namespace f4m_14034aec0

// @f4 0x14034b0b0
// TESObjectWEAP::~TESObjectWEAP   tesobjectweap.cpp:1504
namespace f4m_14034b0c0 {
extern uint8_t DAT_142c4bf38[];
extern uint8_t DAT_142c7f318[];
extern uint8_t DAT_142c7f458[];
extern uint8_t DAT_142c7f798[];
extern uint8_t DAT_142c7f7e8[];
extern uint8_t DAT_142c7f848[];
extern uint8_t DAT_142c7f8a8[];
extern uint8_t DAT_142c7f8f8[];
extern uint8_t DAT_142c7f938[];
extern uint8_t DAT_142c7f988[];
extern uint8_t DAT_142c7f9d8[];
extern uint8_t DAT_142c7fa18[];
extern uint8_t DAT_142c7fa58[];
extern uint8_t DAT_142c7fa98[];
extern uint8_t DAT_142c7fae0[];
extern uint8_t DAT_142c7fb08[];
extern uint8_t DAT_142c7fb48[];
extern void BGSAttachParentArray_dtor(uint64_t);
extern void BGSModelMaterialSwap_dtor(uint64_t);
extern void BGSDestructibleObjectForm_dtor(uint64_t);
extern void BGSKeywordForm_dtor(uint64_t);
extern void BGSMessageIcon_dtor(uint64_t);
extern void BGSPickupPutdownSounds_dtor(uint64_t);
extern void TESTexture_dtor(uint64_t);
extern void TBO_InstanceData_dtor(uint64_t);
extern void TESBoundObject_dtor(uint64_t);
extern void TESObjectWEAP_InstanceData_Clear(uint64_t);
extern void TESObjectWEAP_ClearData(void);
extern void BSFixedStringCS_dtor(uint64_t);

void TESObjectWEAP_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c7f458);
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c7f798);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142c7f7e8);
  argument1[0x17] = reinterpret_cast<uint64_t>(DAT_142c7f848);
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c7f8a8);
  argument1[0x1c] = reinterpret_cast<uint64_t>(DAT_142c7f8f8);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c7f938);
  argument1[0x20] = reinterpret_cast<uint64_t>(DAT_142c7f988);
  argument1[0x21] = reinterpret_cast<uint64_t>(DAT_142c7f9d8);
  argument1[0x24] = reinterpret_cast<uint64_t>(DAT_142c7fa18);
  argument1[0x27] = reinterpret_cast<uint64_t>(DAT_142c7fa58);
  argument1[0x2a] = reinterpret_cast<uint64_t>(DAT_142c7fa98);
  argument1[0x2b] = reinterpret_cast<uint64_t>(DAT_142c7fae0);
  argument1[0x2e] = reinterpret_cast<uint64_t>(DAT_142c7fb08);
  argument1[0x31] = reinterpret_cast<uint64_t>(DAT_142c7fb48);
  TESObjectWEAP_ClearData();
  BGSAttachParentArray_dtor((uint64_t)(argument1 + 0x5d));
  argument1[0x33] = reinterpret_cast<uint64_t>(DAT_142c7f318);
  TESObjectWEAP_InstanceData_Clear((uint64_t)(argument1 + 0x33));
  TBO_InstanceData_dtor((uint64_t)(argument1 + 0x33));
  argument1[0x31] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  argument1[0x2e] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  BGSKeywordForm_dtor((uint64_t)(argument1 + 0x2a));
  argument1[0x27] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  BGSPickupPutdownSounds_dtor((uint64_t)(argument1 + 0x24));
  BGSMessageIcon_dtor((uint64_t)(argument1 + 0x21));
  argument1[0x20] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  BGSDestructibleObjectForm_dtor((uint64_t)(argument1 + 0x1c));
  argument1[0x19] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  TESTexture_dtor((uint64_t)(argument1 + 0x17));
  BGSModelMaterialSwap_dtor((uint64_t)(argument1 + 0xf));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c4bf38);
  TESBoundObject_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14034b0c0

// @f4 0x14034b280
// TESObjectWEAP::InitializeData   tesobjectweap.cpp:1510
namespace f4m_14034b290 {
struct WeaponTemplate;
struct WeaponAttachment;

extern __declspec(thread) int32_t etMemContextS;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;
extern WeaponTemplate* DAT_1458e3db8;

void* TESObjectWEAP_InstanceData_ctor(void* instance);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class TESObjectWEAP
{
public:
    class Data
    {
    public:
        struct Dispatch
        {
            void* (*destroy)(Data*, uint32_t);
        };

        const Dispatch* dispatch;
        long referenceCount;

        Data() throw()
        {
            TESObjectWEAP_InstanceData_ctor(this);
            extern const Dispatch DAT_142c7f3b8;
            dispatch = &DAT_142c7f3b8;
        }
    };

    void TESObjectWEAP_InitializeData();

private:
    template <class T>
    T& Field(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(this) + offset);
    }

    const Data::Dispatch* DataDispatch() { return Field<const Data::Dispatch*>(0x198); }
    Data* EmbeddedData() { return reinterpret_cast<Data*>(reinterpret_cast<uintptr_t>(this) + 0x198); }
    WeaponAttachment*& FirstAttachment() { return Field<WeaponAttachment*>(0x2d8); }
    WeaponAttachment*& SecondAttachment() { return Field<WeaponAttachment*>(0x2e0); }
    WeaponTemplate*& Template() { return Field<WeaponTemplate*>(0xf8); }
};

void TESObjectWEAP::TESObjectWEAP_InitializeData()
{
    AllocationContextScope allocation;
    allocation.Enter(0x62);

    if (EmbeddedData()->referenceCount)
        _InterlockedDecrement(&EmbeddedData()->referenceCount);

    Data* data = EmbeddedData();
    DataDispatch()->destroy(data, 0);
    if (data)
        new (data) Data;
    _InterlockedIncrement(&EmbeddedData()->referenceCount);

    FirstAttachment() = 0;
    SecondAttachment() = 0;
    WeaponTemplate* weaponTemplate = 0;
    if (!TESDataHandler_bSaveLoad)
        weaponTemplate = DAT_1458e3db8;
    Template() = weaponTemplate;
    allocation.Leave();
}
}   // namespace f4m_14034b290

// @f4 0x14034c0a0
// TESObjectWEAP::InitItemImpl   tesobjectweap.cpp:1567
namespace f4m_14034c0b0 {
// src: target RTTI descriptors identify TESForm, TESObjectWEAP and BGSMod::Attachment::Mod.
class TESForm {public:virtual ~TESForm();unsigned f8,fc,flags,f14;void* TESForm_GetFile(int);void TESForm_InitItem();void TESForm_SetInitialized(bool);bool IsDeleted()const{return (flags>>3)&1;}};
namespace BGSMod{namespace Attachment{class Mod:public TESForm{};}}
void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);extern bool DAT_1436e5750;
struct Part {void* p;void BGSTypedFormValuePair_InitItem(TESForm*);void TESObjectWEAP_Data_Init(TESForm*);void BGSModelMaterialSwap_ClearDataComponent();void BGSModelMaterialSwap_InitializeDataComponent();};
struct Extra {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void Resolve(TESForm*);};
class TESObjectWEAP:public TESForm {public:
void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;Part p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;Part p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;void* p1c8;void* p1d0;void* p1d8;void* p1e0;void* p1e8;void* p1f0;void* p1f8;void* p200;void* p208;void* p210;void* p218;void* p220;void* p228;void* p230;void* p238;void* p240;Part p248;Part p250;void* p258;void* p260;void* p268;void* p270;void* p278;void* p280;void* p288;void* p290;void* p298;void* p2a0;unsigned flags2a8,f2ac;void* p2b0;void* p2b8;void* p2c0;void* p2c8;Extra* extra;TESObjectWEAP* parent;BGSMod::Attachment::Mod* mod;bool HasFlag19()const{return (flags2a8>>19)&1;}void TESObjectWEAP_CopyFromTemplate();void TESObjectWEAP_InitItemImpl();};
void TESObjectWEAP::TESObjectWEAP_InitItemImpl(){if(IsDeleted())return;
 p248.BGSTypedFormValuePair_InitItem(this);p250.BGSTypedFormValuePair_InitItem(this);
 unsigned id=0;
 if(mod){id=(unsigned)(size_t)mod;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));mod=dynamic_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(id));}}
 if(parent){id=(unsigned)(size_t)parent;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));parent=dynamic_cast<TESObjectWEAP*>(TESForm_GetFormByNumericID(id));}}
 if(parent){if(!parent->IsDeleted())parent->TESForm_InitItem();TESObjectWEAP_CopyFromTemplate();}
 else{if(extra)extra->Resolve(this);p198.TESObjectWEAP_Data_Init(this);if(DAT_1436e5750)flags2a8|=2;}
 p208=pf8;
 if(HasFlag19()){p78.BGSModelMaterialSwap_ClearDataComponent();p78.BGSModelMaterialSwap_InitializeDataComponent();}
 TESForm_SetInitialized(true);
}
}   // namespace f4m_14034c0b0

// @f4 0x14034c240
// TESObjectWEAP::CopyHelper   tesobjectweap.cpp:1887
namespace f4m_14034c250 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// The member at 0x08 of the extra data; the class is not identified yet.
class Unknown141b42170 {
public:
    int BSFixedString_QLength();

    void* unk00;
};

// Extra data the object owns at 0x2d0 (0x40 bytes); the class is not identified yet.
class Unknown14034c250Extra {
public:
    virtual ~Unknown14034c250Extra();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(Unknown14034c250Extra* source);

    Unknown141b42170 unk08;
};

Unknown14034c250Extra* BGSModelMaterialSwap_ctor(void* memory);

// The member at 0x198; the class is not identified yet.
class Unknown140348550 {
public:
    void TESObjectWEAP_InstanceData_op_assign(Unknown140348550* source);

    void* unk00;
};

// The object being copied; the class is not identified yet.
class Unknown14034c250 {
public:
    bool IsFlag3Set() const { return (unk10 >> 3) & 1; }
    bool IsFlag14Set() const { return (unk10 >> 14) & 1; }

    int TESObjectWEAP_GetMeleeAttackSpeed();
    void TESObjectWEAP_SetMeleeAttackSpeed(int value);
    void TESObjectWEAP_CopyHelper(Unknown14034c250* source);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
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
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    Unknown140348550 unk198;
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
    void* unk220;
    void* unk228;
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
    Unknown14034c250Extra* unk2d0;
    void* unk2d8;
    void* unk2e0;
};

// Copies the value at 0x2e0, keeps the extra data at 0x2d0 in step with the source's (creating it when bit 14 is
// set or the source has entries, deleting it otherwise), clears 0x220/0x228 unless bit 3 is set, then copies the
// member at 0x198.
void Unknown14034c250::TESObjectWEAP_CopyHelper(Unknown14034c250* source)
{
    unk2e0 = source->unk2e0;
    if (IsFlag14Set() || (source->unk2d0 && source->unk2d0->unk08.BSFixedString_QLength() != 0)) {
        if (!unk2d0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* memory = DAT_1438cc980.Allocate(0x40, 0, false);
            unk2d0 = memory ? BGSModelMaterialSwap_ctor(memory) : nullptr;
        }
    } else if (!IsFlag14Set() && unk2d0 && !(source->unk2d0 && source->unk2d0->unk08.BSFixedString_QLength() != 0)) {
        delete unk2d0;
        unk2d0 = nullptr;
    }
    if (unk2d0 && (source->unk2d0 && source->unk2d0->unk08.BSFixedString_QLength() != 0)) {
        unk2d0->Unk30(source->unk2d0);
    }
    if (!IsFlag3Set()) {
        unk220 = nullptr;
        unk228 = nullptr;
    }
    unk198.TESObjectWEAP_InstanceData_op_assign(&source->unk198);
    TESObjectWEAP_SetMeleeAttackSpeed(source->TESObjectWEAP_GetMeleeAttackSpeed());
}
}   // namespace f4m_14034c250

// @f4 0x14034c3c0
// TESObjectWEAP::CopyFromTemplate   tesobjectweap.cpp:1995
#pragma push_macro("OFS")
#pragma push_macro("SUB")
namespace f4m_14034c3d0 {
// src: PC_PDB_2019 0x14034c3d0
class BaseFormComponent;
class BGSModelMaterialSwap { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESTexture { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSDestructibleObjectForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSMessageIcon { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSPickupPutdownSounds { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSBlockBashData { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSKeywordForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESDescription { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSInstanceNamingRulesForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESObjectWEAP {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void* vGetDesc();
    void CopyFromTemplate();
    void CopyHelper(TESObjectWEAP* apTemplate);
    char pad[0x2d8 - 8];
    TESObjectWEAP* pTemplate;
};

typedef void (*SlotFn)(void*, void*, void*);

#define OFS(p, o) ((BaseFormComponent*)((p) ? (char*)(p) + (o) : 0))
#define SUB(T, o) ((T*)((char*)this + (o)))

void TESObjectWEAP::CopyFromTemplate()
{
    if (!pTemplate)
        return;
    SUB(BGSModelMaterialSwap, 0x78)->BGSModelMaterialSwap::CopyComponent(OFS(pTemplate, 0x78));
    SUB(TESTexture, 0xb8)->TESTexture::CopyComponent(OFS(pTemplate, 0xb8));
    SUB(BGSDestructibleObjectForm, 0xe0)->BGSDestructibleObjectForm::CopyComponent(OFS(pTemplate, 0xe0));
    SUB(BGSMessageIcon, 0x108)->BGSMessageIcon::CopyComponent(OFS(pTemplate, 0x108));
    SUB(BGSPickupPutdownSounds, 0x120)->BGSPickupPutdownSounds::CopyComponent(OFS(pTemplate, 0x120));
    SUB(BGSBlockBashData, 0x138)->BGSBlockBashData::CopyComponent(OFS(pTemplate, 0x138));
    SUB(BGSKeywordForm, 0x150)->BGSKeywordForm::CopyComponent(OFS(pTemplate, 0x150));
    SUB(TESDescription, 0x170)->TESDescription::CopyComponent(OFS(pTemplate, 0x170));
    SUB(BGSInstanceNamingRulesForm, 0x188)->BGSInstanceNamingRulesForm::CopyComponent(OFS(pTemplate, 0x188));
    void* sub = (char*)this + 0x30;
    (*(SlotFn**)sub)[5](sub, pTemplate->vGetDesc(), this);
    CopyHelper(pTemplate);
}
}   // namespace f4m_14034c3d0
#pragma pop_macro("OFS")
#pragma pop_macro("SUB")

// @f4 0x14034c560
// TESObjectWEAP::CreateInstanceData   tesobjectweapbridge.cxx:735
namespace f4m_14034c570 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    uint8_t unk08[8];
};

class TESObjectWEAP {
public:
    virtual TBO_InstanceData* CreateInstanceData(TBO_InstanceData const* apCopyFrom) const;
    uint8_t unk08[0x190];
    uint8_t weaponData[0x138];
};

struct TESObjectWEAP_InstanceData {
    uint8_t base[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" {
    void MemoryManager_UpdateInitState(void* manager, int* state);
    void* MemoryManager_Allocate(void* manager, uint64_t size, unsigned int alignment, bool inPlace);
    TESObjectWEAP_InstanceData* TESObjectWEAP_InstanceData_ctor(TESObjectWEAP_InstanceData* instance);
    TESObjectWEAP_InstanceData& TESObjectWEAP_InstanceData_op_assign(TESObjectWEAP_InstanceData* instance, const TESObjectWEAP_InstanceData* source);
}

// src: PC_PDB_2019 0x14034c570
TBO_InstanceData* TESObjectWEAP::CreateInstanceData(TBO_InstanceData const* apCopyFrom) const
{
    TESObjectWEAP_InstanceData* instance;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x138, 0, false);
    if (memory)
        instance = TESObjectWEAP_InstanceData_ctor((TESObjectWEAP_InstanceData*)memory);
    else
        instance = 0;

    if (apCopyFrom)
        TESObjectWEAP_InstanceData_op_assign(instance, (const TESObjectWEAP_InstanceData*)apCopyFrom);
    else
        TESObjectWEAP_InstanceData_op_assign(instance, (const TESObjectWEAP_InstanceData*)((uint8_t*)this + 0x198));
    return (TBO_InstanceData*)instance;
}
}   // namespace f4m_14034c570

// @f4 0x14034c5f0
// TESObjectWEAP::GetDefaultKeyword   tesobjectweap.cpp:2733
namespace f4m_14034c600 {
// TESObjectWEAP_GetDefaultKeyword: the pointer at +0x788 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14034c600 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    void*    value;  // 788
};

Inner_14034c600* BSTSingletonImplicit_QInstance();

void* TESObjectWEAP_GetDefaultKeyword()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14034c600

// @f4 0x14034c610
// TESObjectWEAP::FindEmbeddedWeaponForModAndEquipSlot   tesobjectweap.cpp:2295
namespace f4m_14034c620 {
namespace BGSMod { namespace Attachment { class Mod; } }
class BGSEquipSlot;
template <class T> class BSScrapArray;

class TESObjectWEAP {
public:
    static TESObjectWEAP* FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* apMod, BGSEquipSlot* apSlot, BSScrapArray<TESObjectWEAP*>* apAllMatchingA);
};

enum ForEachResult { FOREACH_STOP = 0, FOREACH_CONTINUE = 1 };

struct WeaponArray {
    TESObjectWEAP** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    struct iterator { TESObjectWEAP** p; iterator(TESObjectWEAP** a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } TESObjectWEAP*& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : data; }
    iterator end() { return !size ? 0 : data + size; }
};

struct TESDataHandler {
    uint8_t pad000[0x470];
    WeaponArray Weapons;

    template <class F>
    void ForEachWeapon(F& func) {
        for (TESObjectWEAP* w : Weapons) {
            if (w && func.lambda_17f8f1b3_op_call(w) == FOREACH_STOP)
                break;
        }
    }
};

extern TESDataHandler* DAT_1458cf080;

struct FindEmbeddedWeaponLambda {
    BGSMod::Attachment::Mod** apMod;
    BGSEquipSlot** apSlot;
    TESObjectWEAP** pretweap;
    BSScrapArray<TESObjectWEAP*>** apAllMatchingA;
    TESObjectWEAP** pbackup;
    ForEachResult lambda_17f8f1b3_op_call(TESObjectWEAP* apWeap) const;
};

// src: PC_PDB_2019 0x14034c620
TESObjectWEAP* TESObjectWEAP::FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* apMod, BGSEquipSlot* apSlot, BSScrapArray<TESObjectWEAP*>* apAllMatchingA)
{
    TESObjectWEAP* pretweap = 0;
    TESObjectWEAP* pbackup = 0;
    FindEmbeddedWeaponLambda func = { &apMod, &apSlot, &pretweap, &apAllMatchingA, &pbackup };
    DAT_1458cf080->ForEachWeapon(func);
    return pretweap ? pretweap : pbackup;
}
}   // namespace f4m_14034c620

// @f4 0x14034c6d0
// TESObjectWEAP::SetFireSeconds   tesobjectweap.cpp:2058
namespace f4m_14034c6e0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BGSProjectile;

// src: modding community (TESObjectWEAP::RangedData), defaults from its constructor
class TESObjectWEAP
{
public:
    struct RangedData
    {
        RangedData()
            : pOverrideProjectile(0),
              fFireSeconds(0.0f),
              fRumbleLeftMotorStrength(0.5f),
              fRumbleRightMotorStrength(1.0f),
              fRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              uiRumblePeriod(0),
              uiRumblePattern(0),
              ucNumProjectiles(1)
        {
        }

        static void* operator new(size_t size)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
        }
        static void operator delete(void* block);

        BGSProjectile* pOverrideProjectile;   // +0x00
        float fFireSeconds;                   // +0x08
        float fRumbleLeftMotorStrength;       // +0x0c
        float fRumbleRightMotorStrength;      // +0x10
        float fRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t uiRumblePeriod;              // +0x24
        uint32_t uiRumblePattern;             // +0x28
        uint8_t ucNumProjectiles;             // +0x2c
    };

    void SetFireSeconds(float afVal);

    char m_pad[0x230];
    RangedData* pRangedData;  // +0x230 (WeaponData +0x98)
};

// src: PC_PDB_2019 0x14034c6e0
void TESObjectWEAP::SetFireSeconds(float afVal)
{
    if (!pRangedData)
    {
        MemoryContextScope scope(0x62);
        pRangedData = new RangedData;
    }
    if (pRangedData)
        pRangedData->fFireSeconds = afVal;
}
}   // namespace f4m_14034c6e0

// @f4 0x14034c860
// TESObjectWEAP::GetProjectile   tesobjectweap.cpp:2099
namespace f4m_14034c870 {
inline void *ResolvePreferredOverrideValue(const void *primary,
                                           const void *overrideSource) {
  void *value = 0;
  const void *const *overrideValue =
      overrideSource ? *reinterpret_cast<const void *const *const *>(
                           static_cast<const uint8_t *>(overrideSource) + 0x98)
                     : 0;
  if (overrideValue)
    value = const_cast<void *>(*overrideValue);
  else {
    const void *const *primaryValue =
        *reinterpret_cast<const void *const *const *>(
            static_cast<const uint8_t *>(primary) + 0x230);
    if (primaryValue)
      value = const_cast<void *>(*primaryValue);
  }
  return value;
}
// src: reasoned selection of an override value and two fallback sources.
void *ResolveOverrideWithFallbacks(const void *primary, const void *secondary,
                                   const void *overrideSource) {
  void *value = ResolvePreferredOverrideValue(primary, overrideSource);
  if (!value && secondary)
    value = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(secondary) + 0x160);
  return value;
}
}   // namespace f4m_14034c870

// @f4 0x14034c8a0
// TESObjectWEAP::SetOverrideProjectile   tesobjectweap.cpp:2168
namespace f4m_14034c8b0 {
void SetRangedData_f(__int64, __int64, int, __int64);

void TESObjectWEAP_SetOverrideProjectile(__int64 a0, __int64 a1)
{
    __int64 v1001;
    {
      __int64 v1002;
      __int64 v1003;
      {
        int v1004;
        {
          __int64 v_lh0;
          v1001 = (__int64)((__int64)(a1));
          v1002 = (__int64)((__int64)(a0) + (__int64)408);
          v1003 = (__int64)((__int64)&v_lh0);
        }
        v1004 = (unsigned int)((unsigned int)0);
        SetRangedData_f((__int64)(v1003), (__int64)(v1002), (int)((int)(v1004)), (__int64)(v1001));
      }
    }
    return;
}
}   // namespace f4m_14034c8b0

// @f4 0x14034c8c0
// TESObjectWEAP::GetIronSightFOV   tesobjectweap.cpp:2070
namespace f4m_14034c8d0 {
extern const float BGSZoomData_fDefaultFOVMult;
// src: reasoned — resolves a scalar from instance data, base data or the shared
// default.
float GetInstanceOrBaseScalar(const void *owner, const void *instance) {
  if (instance) {
    const void *data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x90);
    if (data)
      return *reinterpret_cast<const float *>(
          static_cast<const uint8_t *>(data) + 0x20);
  }
  const void *data = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(owner) + 0x228);
  if (data)
    return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(data) +
                                            0x20);
  return BGSZoomData_fDefaultFOVMult;
}
}   // namespace f4m_14034c8d0

// @f4 0x14034ca90
// TESObjectWEAP::QDefaultFOVMult   tesobjectweap.cpp:2960
namespace f4m_14034caa0 {
extern float BGSZoomData_fDefaultFOVMult;

float TESObjectWEAP_QDefaultFOVMult()
{
    return BGSZoomData_fDefaultFOVMult;
}
}   // namespace f4m_14034caa0

// @f4 0x14034caa0
// TESObjectWEAP::CollectSoundKeywords   tesobjectweap.cpp:3682
namespace f4m_14034cab0 {
struct FoundPointerArgument {
  void *value;
};
extern void *BGSKeywordForm_GetInstanceKeywordData(void *collection, const void *key);
extern void BGSKeywordForm_ForEachKeyword(void *object, const FoundPointerArgument *argument);
// src: reasoned — finds a collection entry and forwards a captured pointer.
void UpdateFoundCollectionEntry(void *owner, void *value, const void *key) {
  void *entry = BGSKeywordForm_GetInstanceKeywordData(static_cast<uint8_t *>(owner) + 0x150, key);
  if (entry) {
    FoundPointerArgument argument = {value};
    BGSKeywordForm_ForEachKeyword(entry, &argument);
  }
}
}   // namespace f4m_14034cab0

// @f4 0x14034cbb0
// TESObjectWEAP::Set1stPersonModel   tesobjectweap.cpp:2194
namespace f4m_14034cbc0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
int BSFixedString_QLength(void* arg);
void* BGSModelMaterialSwap_ctor(void* memory);

struct Handler_14034cbc0
{
    virtual void unk00(int flags);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* arg);
};

struct Owner_14034cbc0
{
    uint8_t unk00[0x2d0];
    Handler_14034cbc0* handler;   
};

void TESObjectWEAP_Set1stPersonModel(Owner_14034cbc0* owner, void* arg)
{
    if (arg != 0 && BSFixedString_QLength((uint8_t*)arg + 8) != 0)
    {
        if (owner->handler == 0)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
            owner->handler = memory ? (Handler_14034cbc0*)BGSModelMaterialSwap_ctor(memory) : 0;
        }
        owner->handler->unk30(arg);
    }
    else
    {
        Handler_14034cbc0* handler = owner->handler;
        if (handler != 0)
        {
            handler->unk00(1);
            owner->handler = 0;
        }
    }
}
}   // namespace f4m_14034cbc0

// @f4 0x14034cc70
// TESObjectWEAP::GetDecalTextureSet   tesobjectweap.cpp:2027
namespace f4m_14034cc80 {
extern "C" void* BGSImpactDataSet_GetImpactData(void* self);

extern "C" void* TESObjectWEAP_GetDecalTextureSet(void* self, void* unused_rdx, void* r8)
{
    void* obj;
    if (r8 != nullptr) {
        obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x58);
    } else {
        obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x1F0);
    }
    if (obj != nullptr) {
        void* result = BGSImpactDataSet_GetImpactData(obj);
        if (result != nullptr) {
            return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x68);
        }
    }
    return nullptr;
}
}   // namespace f4m_14034cc80

// @f4 0x14034ccb0
// TESObjectWEAP::GetImpactData   tesobjectweap.cpp:2046
namespace f4m_14034ccc0 {
extern void *BGSImpactDataSet_GetImpactData(void *state);
// src: reasoned — resolves state from an override object or the owner's
// default.
void *ResolveOverrideOrOwnerState(void *owner, void *context,
                                  const void *overrideObject) {
  (void)context;
  void *state =
      overrideObject
          ? *reinterpret_cast<void *const *>(
                static_cast<const uint8_t *>(overrideObject) + 0x58)
          : *reinterpret_cast<void **>(static_cast<uint8_t *>(owner) + 0x1F0);
  return state ? BGSImpactDataSet_GetImpactData(state) : 0;
}
}   // namespace f4m_14034ccc0

// @f4 0x14034cce0
// TESObjectWEAP::GetDamagePerSecond   tesobjectweap.cpp:2284
namespace f4m_14034ccf0 {
// A reference-counted engine object: vtable at +0, intrusive count at +8.
// src: RTTI and the shared lock-inc/lock-dec idiom in the executable.
struct RefCounted {
    virtual ~RefCounted() {}
    volatile long refCount;
};

// Stand-in for the argument object; the referenced object lives at +0x68.
struct StandInArg {
    uint64_t f000;
    uint64_t f008;
    uint64_t f010;
    uint64_t f018;
    uint64_t f020;
    uint64_t f028;
    uint64_t f030;
    uint64_t f038;
    uint64_t f040;
    uint64_t f048;
    uint64_t f050;
    uint64_t f058;
    uint64_t f060;
    RefCounted* obj;
};

// Stand-in for the owner; the fallback object lives at +0x200.
struct StandInOwner {
    uint64_t f000;
    uint64_t f008;
    uint64_t f010;
    uint64_t f018;
    uint64_t f020;
    uint64_t f028;
    uint64_t f030;
    uint64_t f038;
    uint64_t f040;
    uint64_t f048;
    uint64_t f050;
    uint64_t f058;
    uint64_t f060;
    uint64_t f068;
    uint64_t f070;
    uint64_t f078;
    uint64_t f080;
    uint64_t f088;
    uint64_t f090;
    uint64_t f098;
    uint64_t f0a0;
    uint64_t f0a8;
    uint64_t f0b0;
    uint64_t f0b8;
    uint64_t f0c0;
    uint64_t f0c8;
    uint64_t f0d0;
    uint64_t f0d8;
    uint64_t f0e0;
    uint64_t f0e8;
    uint64_t f0f0;
    uint64_t f0f8;
    uint64_t f100;
    uint64_t f108;
    uint64_t f110;
    uint64_t f118;
    uint64_t f120;
    uint64_t f128;
    uint64_t f130;
    uint64_t f138;
    uint64_t f140;
    uint64_t f148;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint64_t f168;
    uint64_t f170;
    uint64_t f178;
    uint64_t f180;
    uint64_t f188;
    uint64_t f190;
    uint64_t f198;
    uint64_t f1a0;
    uint64_t f1a8;
    uint64_t f1b0;
    uint64_t f1b8;
    uint64_t f1c0;
    uint64_t f1c8;
    uint64_t f1d0;
    uint64_t f1d8;
    uint64_t f1e0;
    uint64_t f1e8;
    uint64_t f1f0;
    uint64_t f1f8;
    RefCounted* fallback;
};

// Context filled in by the resolver; the counted pointer lives at +8.
struct ResolveContext {
    void* first;
    RefCounted* second;
};

void BGSObjectInstance_ctor(ResolveContext* out, void* owner, void* arg);
float CombatFormulas_CalcWeaponDamagePerSecond(int a, int b, ResolveContext* ctx, void* object);

int TESObjectWEAP_GetDamagePerSecond(StandInOwner* owner, StandInArg* arg) {
    RefCounted* object = arg ? arg->obj : owner->fallback;
    ResolveContext ctx;
    BGSObjectInstance_ctor(&ctx, owner, arg);
    int result = (int)CombatFormulas_CalcWeaponDamagePerSecond(0, 0, &ctx, object);
    RefCounted* held = ctx.second;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    return result;
}
}   // namespace f4m_14034ccf0

// @f4 0x14034cdc0
// TESObjectWEAP::GetSoundLevelValue   tesobjectweap.cpp:2634
namespace f4m_14034cdd0 {
extern float AiFormulas_GetSoundLevelValue(uint32_t mode, float value);
// src: reasoned — evaluates mode and scalar parameters from instance or base
// data.
float EvaluateInstanceOrBaseScalar(const void *owner, const void *instance) {
  if (instance) {
    const uint8_t *data = static_cast<const uint8_t *>(instance);
    return AiFormulas_GetSoundLevelValue(*reinterpret_cast<const uint32_t *>(data + 0x114),
                         *reinterpret_cast<const float *>(data + 0xF0));
  }
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  return AiFormulas_GetSoundLevelValue(*reinterpret_cast<const uint32_t *>(data + 0x2AC),
                       *reinterpret_cast<const float *>(data + 0x288));
}
}   // namespace f4m_14034cdd0

// @f4 0x14034ce00
// TESObjectWEAP::GetCombatWeaponType   tesobjectweap.cpp:2249
namespace f4m_14034ce10 {
// src: PDB 1.10.155 (enumeration COMBAT_WEAPON_TYPE)
enum COMBAT_WEAPON_TYPE
{
    COMBAT_WEAPON_MELEE = 0,
    COMBAT_WEAPON_BOW = 1,
    COMBAT_WEAPON_GUN = 2,
    COMBAT_WEAPON_GRENADE = 3,
    COMBAT_WEAPON_THROWN = 4,
    COMBAT_WEAPON_STAFF = 5,
    COMBAT_WEAPON_MINE = 6,
    COMBAT_WEAPON_TYPE_COUNT = 7,
    COMBAT_WEAPON_NONE = 7,
    COMBAT_WEAPON_TYPE_FULL_COUNT = 8
};

// src: PDB 1.10.155 (enumeration WEAPON_TYPE)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

class BGSAimModel;
class BGSBlockBashData;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSKeywordForm;
class BGSModelMaterialSwap;
class BGSMaterialSwap;
class BGSZoomData;
class BGSSoundDescriptorForm;
class EnchantmentItem;
class SpellItem;
class TESLevItem;
class TESAmmo;
template <class T0, class T1> class BSTArray;
template <class T0, class T1> struct BSTTuple;

namespace BGSMod { namespace Attachment
{
    class Mod;
}}

// The typed value of a damage type or actor value entry of an instance data.
class BGSTypedFormValuePair
{
public:
    union SharedVal;
};

// src: PDB 1.10.155 (BGSProjectileData: iFlags at 0, fExplosionTimer at 0x24, the size 0x90; members not named yet
// are unkNNN at their offsets)
struct BGSProjectileData
{
    unsigned int iFlags;              // 0x00
    float unk004;                     // 0x04  1.0 by InitializeData
    float unk008;                     // 0x08  1000.0 by InitializeData
    float unk00C;                     // 0x0C  1000.0 by InitializeData
    unsigned int unk010;              // 0x10
    unsigned int unk014;              // 0x14
    unsigned int unk018;              // 0x18
    unsigned int unk01C;              // 0x1C
    unsigned int unk020;              // 0x20
    float fExplosionTimer;            // 0x24
    unsigned long long unk028;        // 0x28
    unsigned long long unk030;        // 0x30
    unsigned long long unk038;        // 0x38
    unsigned long long unk040;        // 0x40
    unsigned long long unk048;        // 0x48
    unsigned long long unk050;        // 0x50
    unsigned long long unk058;        // 0x58
    unsigned long long unk060;        // 0x60
    unsigned long long unk068;        // 0x68
    unsigned long long unk070;        // 0x70
    unsigned long long unk078;        // 0x78
    unsigned long long unk080;        // 0x80
    unsigned long long unk088;        // 0x88
};

// src: PDB 1.10.155 (class BGSProjectile: TESForm at 0, its other bases up to 0xC0 are not in the shared headers
// yet and stay unnamed, Data at 0xC0)
class BGSProjectile : public TESForm
{
public:
    unsigned long long unk020;        // 0x020
    unsigned long long unk028;        // 0x028
    unsigned long long unk030;        // 0x030
    unsigned long long unk038;        // 0x038
    unsigned long long unk040;        // 0x040
    unsigned long long unk048;        // 0x048
    unsigned long long unk050;        // 0x050
    unsigned long long unk058;        // 0x058
    unsigned long long unk060;        // 0x060
    unsigned long long unk068;        // 0x068
    unsigned long long unk070;        // 0x070
    unsigned long long unk078;        // 0x078
    unsigned long long unk080;        // 0x080
    unsigned long long unk088;        // 0x088
    unsigned long long unk090;        // 0x090
    unsigned long long unk098;        // 0x098
    unsigned long long unk0A0;        // 0x0A0
    unsigned long long unk0A8;        // 0x0A8
    unsigned long long unk0B0;        // 0x0B0
    unsigned long long unk0B8;        // 0x0B8
    BGSProjectileData Data;           // 0x0C0

    // bit 2 of the flags: the projectile explodes
    bool GetHasExplosion() const { return ((Data.iFlags >> 2) & 1) != 0; }
};

// src: PC_PDB_2019 (class layout): the base of every instance data: its vtable and the reference count (0x10 bytes)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

private:
    unsigned int uiRefCount;          // 0x08
};

// src: PC_PDB_2019 0x14034ce10 (class layout of TESObjectWEAP, the size 0x300): TESForm at 0, then TESBoundObject and the
// thirteen form components up to 0x198 (not in the shared headers yet: each keeps its size under its own name), then
// the weapon's own data
class TESObjectWEAP : public TESForm
{
public:
    struct RangedData;

    // src: PC_PDB_2019 0x14034ce10 (class layout of TESObjectWEAP::InstanceData, the size 0x138)
    struct InstanceData : public TBO_InstanceData
    {
        BGSSoundDescriptorForm* pAttackSound;                                 // 0x010
        BGSSoundDescriptorForm* pAttackSound2D;                               // 0x018
        BGSSoundDescriptorForm* pAttackLoop;                                  // 0x020
        BGSSoundDescriptorForm* pAttackFailSound;                             // 0x028
        BGSSoundDescriptorForm* pIdleSound;                                   // 0x030
        BGSSoundDescriptorForm* pEquipSound;                                  // 0x038
        BGSSoundDescriptorForm* pUnEquipSound;                                // 0x040
        BGSSoundDescriptorForm* pFastEquipSound;                              // 0x048
        BGSBlockBashData* pBlockBashData;                                     // 0x050
        BGSImpactDataSet* pImpactDataSet;                                     // 0x058
        TESLevItem* pNPCAddAmmoList;                                          // 0x060
        TESAmmo* pAmmo;                                                       // 0x068
        BGSEquipSlot* pEquipSlot;                                             // 0x070
        SpellItem* pEffect;                                                   // 0x078
        BGSKeywordForm* pKeywords;                                            // 0x080
        BGSAimModel* pAimModel;                                               // 0x088
        BGSZoomData* pZoomData;                                               // 0x090
        RangedData* pRangedData;                                              // 0x098
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;     // 0x0A0
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;    // 0x0A8
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;   // 0x0B0
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pActorValuesA;  // 0x0B8
        float fAttackSeconds;                                                 // 0x0C0
        float fReloadSpeed;                                                   // 0x0C4
        float fSpeed;                                                         // 0x0C8
        float fReach;                                                         // 0x0CC
        float fMinRange;                                                      // 0x0D0
        float fMaxRange;                                                      // 0x0D4
        float fAttackDelaySec;                                                // 0x0D8
        float fDamageToWeaponMult;                                            // 0x0DC
        float fOutOfRangeDamageMult;                                          // 0x0E0
        float fSecondaryDamage;                                               // 0x0E4
        float fCriticalChargeBonus;                                           // 0x0E8
        float fWeight;                                                        // 0x0EC
        float fSoundLevelMult;                                                // 0x0F0
        float fAttackActionPointCost;                                         // 0x0F4
        float fFullPowerSeconds;                                              // 0x0F8
        float fMinPowerPerShot;                                               // 0x0FC
        float fColorRemappingIndex;                                           // 0x100
        float fCriticalDamageMult;                                            // 0x104
        unsigned int eStaggerValue;                                           // 0x108  STAGGER_MAGNITUDE
        unsigned int uiValue;                                                 // 0x10C
        unsigned int uiFlags;                                                 // 0x110
        unsigned int eSoundLevel;                                             // 0x114  SOUND_LEVEL
        unsigned int eHitBehavior;                                            // 0x118  WEAPONHITBEHAVIOR
        class ActorValueInfo* pSkill;                                         // 0x120
        class ActorValueInfo* pResistance;                                    // 0x128
        unsigned short usAmmoCapacity;                                        // 0x130
        unsigned short usAttackDamage;                                        // 0x132
        unsigned short usRank;                                                // 0x134
        unsigned char cAccuracyBonus;                                         // 0x136
        char eType;                                                           // 0x137
    };

    // the weapon form's own instance data
    struct Data : public InstanceData
    {
    };

    // src: PC_PDB_2019 0x14034c870
    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apData) const;
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData* apData) const;

private:
    unsigned char tesBoundObject[0x48];                                   // 0x020  TESBoundObject (base)
    unsigned char tesFullName[0x10];                                      // 0x068  TESFullName (base)
    unsigned char bgsModelMaterialSwap[0x40];                             // 0x078  BGSModelMaterialSwap (base)
    unsigned char tesIcon[0x10];                                          // 0x0B8  TESIcon (base)
    unsigned char tesEnchantableForm[0x18];                               // 0x0C8  TESEnchantableForm (base)
    unsigned char bgsDestructibleObjectForm[0x10];                        // 0x0E0  BGSDestructibleObjectForm (base)
    unsigned char bgsEquipType[0x10];                                     // 0x0F0  BGSEquipType (base)
    unsigned char bgsPreloadable[0x08];                                   // 0x100  BGSPreloadable (base)
    unsigned char bgsMessageIcon[0x18];                                   // 0x108  BGSMessageIcon (base)
    unsigned char bgsPickupPutdownSounds[0x18];                           // 0x120  BGSPickupPutdownSounds (base)
    unsigned char bgsBlockBashData[0x18];                                 // 0x138  BGSBlockBashData (base)
    unsigned char bgsKeywordForm[0x20];                                   // 0x150  BGSKeywordForm (base)
    unsigned char tesDescription[0x18];                                   // 0x170  TESDescription (base)
    unsigned char bgsInstanceNamingRulesForm[0x10];                       // 0x188  BGSInstanceNamingRulesForm (base)
    Data WeaponData;                                                      // 0x198
    BGSModelMaterialSwap* p1stPersonModel;                                // 0x2D0
    TESObjectWEAP* pTemplate;                                             // 0x2D8
    BGSMod::Attachment::Mod* pEmbeddedWeaponMod;                          // 0x2E0
    unsigned char AttachParents[0x18];                                    // 0x2E8  BGSAttachParentArray
};

// src: PC_PDB_2019 0x14034ce10
COMBAT_WEAPON_TYPE TESObjectWEAP::GetCombatWeaponType(const InstanceData* apData) const
{
    COMBAT_WEAPON_TYPE result = COMBAT_WEAPON_NONE;
    const int eWeaponType = WeaponData.eType;
    if (eWeaponType >= WEAPON_NONE && eWeaponType <= WEAPON_TWO_HAND_AXE)
    {
        result = COMBAT_WEAPON_MELEE;
    }
    else
    {
        switch (eWeaponType)
        {
        case WEAPON_BOW:
            result = COMBAT_WEAPON_BOW;
            break;
        case WEAPON_STAFF:
            result = COMBAT_WEAPON_STAFF;
            break;
        case WEAPON_GUN:
            result = COMBAT_WEAPON_GUN;
            break;
        case WEAPON_GRENADE:
        {
            TESAmmo* pAmmo = apData ? apData->pAmmo : WeaponData.pAmmo;
            BGSProjectile* pProjectile = GetProjectile(pAmmo, apData);
            // Q14: the timer test is spelled with <= (thrown unless the timer is positive): the compiler then compares
            // a zeroed register with the member, as the original does; `> 0.0f` loads the member into a register first
            if (!pProjectile || !pProjectile->GetHasExplosion() || pProjectile->Data.fExplosionTimer <= 0.0f)
                result = COMBAT_WEAPON_THROWN;
            else
                result = COMBAT_WEAPON_GRENADE;
            break;
        }
        case WEAPON_MINE:
            result = COMBAT_WEAPON_MINE;
            break;
        }
    }
    return result;
}
}   // namespace f4m_14034ce10

// @f4 0x14034ced0
// TESObjectWEAP::GetWeaponAttackType   tesobjectweap.cpp:2276
namespace f4m_14034cee0 {
// addr: 0x14034cee0
// src: reasoned name

struct Source_14034cee0 {
    char pad0[0x2a8];
    volatile unsigned int flags;
    char pad1[0x2cf - 0x2ac];
    uint8_t state;
};

struct Other_14034cee0 {
    char pad0[0x110];
    volatile unsigned int flags;
};

int TESObjectWEAP_GetWeaponAttackType(Source_14034cee0* self, Other_14034cee0* other)
{
    uint8_t state = self->state;
    if (state < 10 || state > 11)
    {
        bool b;
        if (other)
            b = (other->flags >> 15) & 1;
        else
            b = (self->flags >> 15) & 1;
        return b != 0;
    }
    return 2;
}
}   // namespace f4m_14034cee0

// @f4 0x14034cf20
// TESObjectWEAP::GetFireNodeName   tesobjectweap.cpp:2640
namespace f4m_14034cf30 {
// src: reasoned name

extern unsigned char WEAPON_PROJECTILE_NODE_f[];

void* TESObjectWEAP_GetFireNodeName()
{
    return WEAPON_PROJECTILE_NODE_f;
}
}   // namespace f4m_14034cf30

// @f4 0x14034cf30
// TESObjectWEAP::GetFireNode   tesobjectweap.cpp:2672
namespace f4m_14034cf40 {
// A scene-graph object.  src: reasoned name
struct Object;

// The "ProjectileNode" name.  src: traced string
extern "C" char WEAPON_PROJECTILE_NODE_f[];
// The "##ProjectileNode" name.  src: traced string
extern "C" char WEAPON_PROJECTILE_NODE_BACKUP_f[];

// The object that owns the projectile type byte at +0x2cf.  src: reasoned name
struct ProjectileOwner {
    uint8_t m_pad000[0x2cf];  // +0x000
    uint8_t m_uc2cf;          // +0x2cf
};

// The name of an object, hashed by the node lookups.  src: reasoned name
struct ObjectName {
    const void* m_pData;  // +0x00
};

// The found node.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    ObjectName m_kName;  // +0x10
};

// The recursive node search context.  src: reasoned name
struct NodeSearch {
    int32_t* m_pIndex;       // +0x00
    Object* m_pNode;         // +0x08
    const void* m_pName;     // +0x10
};

// Finds or creates the named child.  src: reasoned name
extern "C" Object* BSUtilities_GetObjectByName(Object* pOwner, const void* pName, bool bLookup, bool bCreate);

// Walks up the parent chain.  src: reasoned name
extern "C" Object* BSFlattenedBoneTree_Find(Object* pObject, int32_t iDepth);

// Looks the name up in the node's table and returns its index.  src: reasoned name
extern "C" int32_t BSFlattenedBoneTree_GetBoneIndex(Object* pNode, const void* pName);

// Searches the child at the index.  src: reasoned name
extern "C" bool BSFlattenedBoneTree_ForEachChild(Object* pNode, int32_t iIndex, NodeSearch* pSearch);

// Builds the child at the index.  src: reasoned name
extern "C" Object* BSFlattenedBoneTree_GetOrCreateBoneNode(Object* pNode, int32_t iIndex, bool* pbFlag);

// Returns the projectile node for the object.
// src: reasoned name
Object* TESObjectWEAP_GetFireNode(ProjectileOwner* self, Object* pObject, Object* pNode, bool bFlag)
{
    Object* pChosen = pNode != NULL ? pNode : pObject;
    if ((self->m_uc2cf == 0x0a || self->m_uc2cf == 0x0b) && bFlag)
        return pChosen;

    bool bCreate = true;
    Object* pFound = BSUtilities_GetObjectByName(pChosen, WEAPON_PROJECTILE_NODE_f, bCreate, bCreate);
    if (pFound == NULL)
    {
        if (pObject != pChosen)
        {
            Object* pParent = BSFlattenedBoneTree_Find(pObject, 1);
            if (pParent != NULL)
            {
                int32_t iIndex = BSFlattenedBoneTree_GetBoneIndex(pParent, &pChosen->m_kName);
                int32_t iFound = -1;
                if (iIndex >= 0)
                {
                    int32_t iChild = -1;
                    NodeSearch kSearch = { &iChild, pParent, WEAPON_PROJECTILE_NODE_f };
                    BSFlattenedBoneTree_ForEachChild(pParent, iIndex, &kSearch);
                    iFound = iChild;
                }

                bool bSearch = true;
                if (iFound >= 0)
                {
                    pFound = BSFlattenedBoneTree_GetOrCreateBoneNode(pParent, iFound, &bSearch);
                    if (pFound != NULL)
                        return pFound;
                }
            }
        }

        pFound = BSUtilities_GetObjectByName(pChosen, WEAPON_PROJECTILE_NODE_BACKUP_f, bCreate, bCreate);
    }

    return pFound;
}
}   // namespace f4m_14034cf40

// @f4 0x14034d030
// TESObjectWEAP::GetSneakAttackMultiplier   tesobjectweap.cpp:2718
namespace f4m_14034d040 {
struct ScalarSetting {
  const char *name;
  float value;
};
extern const ScalarSetting *CombatSneakAttackMultipliersA[];
extern const float DAT_142c48d60;
// src: reasoned — resolves one of twelve category settings with a unit default.
float GetObjectCategoryFactor(const void *object) {
  int8_t category = *(static_cast<const int8_t *>(object) + 0x2CF);
  if (static_cast<uint8_t>(category) <= 11)
    return CombatSneakAttackMultipliersA[category]->value;
  return DAT_142c48d60;
}
}   // namespace f4m_14034d040

// @f4 0x14034d060
// TESObjectWEAP::CalculateAttackDamage   tesobjectweap.cpp:2966
namespace f4m_14034d070 {
// src: reasoned — combines a stored base magnitude with an instance
// contribution.
float GetObjectBaseAndInstanceMagnitude(const void *owner,
                                        const void *instance) {
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  float value =
      static_cast<float>(*reinterpret_cast<const uint16_t *>(data + 0x132));
  if (instance)
    return value + *reinterpret_cast<const float *>(
                       static_cast<const uint8_t *>(instance) + 0x170);
  if (data[0x137] == 9)
    value = *reinterpret_cast<const float *>(data + 0xE4);
  return value;
}
}   // namespace f4m_14034d070

// @f4 0x14034d0a0
// TESObjectWEAP::GetShotsPerSecond   tesobjectweap.cpp:3703
namespace f4m_14034d0b0 {
struct AttackTiming
{
    void* timingTable;
    float windup;
    float release;
    float recovery;
    float transition;
    float extraDelay;
    float firstPersonRate;
};

struct WeaponAttackData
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
    AttackTiming* timing;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    float chargeTime;
    float attackSpeed;
    float repeatSpeed;
    float chargeMultiplier;
    float recoverySpeed;
    float reloadSpeed;
    float attackInterval;
    float firingDelay;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    struct
    {
        uint32_t firingMode : 3;
        uint32_t useAnimationTiming : 1;
        uint32_t fireControl : 11;
        uint32_t useBurstTiming : 1;
        uint32_t effectFlags : 6;
        uint32_t useChargeTiming : 1;
        uint32_t attackFlags : 9;
    } flags;
    uint32_t targetingFlags;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint16_t attackMode;
    uint8_t attackSubmode;
    uint8_t deliveryMode;
    uint16_t animationGroup;
    uint8_t animationVariant;
    int8_t animationType;
};

struct Weapon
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
    WeaponAttackData attackData;
};

float TESObjectWEAP_GetShotsPerSecond(const Weapon* weapon, const WeaponAttackData* instance)
{
    float result = 0.0f;
    float rate;
    const bool useChargeTiming = instance ? instance->flags.useChargeTiming : weapon->attackData.flags.useChargeTiming;
    if (useChargeTiming)
    {
        const float chargeTime = instance ? instance->chargeTime : weapon->attackData.chargeTime;
        float timing;
        if (instance && instance->timing)
        {
            timing = instance->timing->firstPersonRate;
        }
        else
        {
            const AttackTiming* attackTiming = weapon->attackData.timing;
            timing = attackTiming ? attackTiming->firstPersonRate : 0.0f;
        }
        const float speed = instance ? instance->repeatSpeed : weapon->attackData.repeatSpeed;
        rate = timing / speed + chargeTime;
    }
    else
    {
        bool useAnimationTiming = true;
        if ((instance ? instance->attackMode : weapon->attackData.attackMode) != 1)
        {
            useAnimationTiming = instance ? instance->flags.useAnimationTiming : weapon->attackData.flags.useAnimationTiming;
        }
        if (useAnimationTiming)
        {
            float timing = 0.0f;
            const AttackTiming* attackTiming = instance ? instance->timing : 0;
            if (!attackTiming)
            {
                attackTiming = weapon->attackData.timing;
            }
            if (attackTiming)
            {
                timing = attackTiming->extraDelay;
            }
            const float speed = instance ? instance->attackSpeed : weapon->attackData.attackSpeed;
            rate = timing / speed;
        }
        else
        {
            const bool useBurstTiming = instance ? instance->flags.useBurstTiming : weapon->attackData.flags.useBurstTiming;
            if (useBurstTiming)
            {
                const float chargeTime = instance ? instance->chargeTime : weapon->attackData.chargeTime;
                const float speed = instance ? instance->repeatSpeed : weapon->attackData.repeatSpeed;
                rate = chargeTime / speed;
                if (rate > 0.0f)
                {
                    const int animationType = weapon->attackData.animationType;
                    result = static_cast<uint32_t>(animationType + 1) <= 7 ? 5.0f / rate : 20.0f / rate;
                }
                return result;
            }
            const float interval = instance ? instance->attackInterval : weapon->attackData.attackInterval;
            const float speed = instance ? instance->repeatSpeed : weapon->attackData.repeatSpeed;
            rate = interval / speed;
        }
    }

    if (rate > 0.0f)
    {
        result = 1.0f / rate;
    }
    return result;
}
}   // namespace f4m_14034d0b0

// @f4 0x14034d270
// TESObjectWEAP::GetMeleeAttackSpeed   tesobjectweap.cpp:3742
namespace f4m_14034d280 {
// src: PC_PDB_2019 0x14034d280
// Shared/TESForms/Objects/TESObjectWEAP.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

enum MELEE_ATTACK_SPEED
{
    MELEE_ATTACK_SPEED_MEDIUM = 2
};

// TESForm, only the form ID.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
};

class TESObjectWEAP : public TESForm
{
public:
    MELEE_ATTACK_SPEED GetMeleeAttackSpeed() const;
};

// the melee attack speed of each weapon form, by form ID
extern BSTHashMap<unsigned int, MELEE_ATTACK_SPEED, BSTDefaultScatterTable> MeleeAttackSpeedMap_f;

MELEE_ATTACK_SPEED TESObjectWEAP::GetMeleeAttackSpeed() const
{
    MELEE_ATTACK_SPEED eSpeed = MELEE_ATTACK_SPEED_MEDIUM;
    MeleeAttackSpeedMap_f.GetValue(GetFormID(), eSpeed);
    return eSpeed;
}
}   // namespace f4m_14034d280

// @f4 0x14034d300
// TESObjectWEAP::SetMeleeAttackSpeed   tesobjectweap.cpp:3754
namespace f4m_14034d310 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
enum MELEE_ATTACK_SPEED
{
};

typedef BSTScatterTableTraits<uint32_t, MELEE_ATTACK_SPEED, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, MELEE_ATTACK_SPEED,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MeleeSpeedTraits;

extern BSTScatterTable<MeleeSpeedTraits> DAT_1436e5798;     // weapon form ID -> melee attack speed

// src: PC_PDB_2019
class TESForm
{
public:
    uint32_t GetFormID() const { return iFormID; }

    uint8_t pad00[0x14];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: PC_PDB_2019
class TESObjectWEAP : public TESForm
{
public:
    void SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed);
};

// src: PC_PDB_2019 0x14034d310
void TESObjectWEAP::SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed)
{
    if (aSpeed == 2)
        DAT_1436e5798.Remove(GetFormID());
    else
        DAT_1436e5798.SetAt(GetFormID(), aSpeed);
}
}   // namespace f4m_14034d310

// @f4 0x14034d460
// TESObjectWEAP::GetMeleeAttackSpeedLabel   tesobjectweap.cpp:3771
namespace f4m_14034d470 {
extern void* pMeleeAttackSpeedLabels[];

void* TESObjectWEAP_GetMeleeAttackSpeedLabel(int32_t index)
{
    return pMeleeAttackSpeedLabels[index];
}
}   // namespace f4m_14034d470

// @f4 0x14034ddc0
// TESObjectWEAP::GetFilledSlotsImpl   tesobjectweap.cpp:3646
namespace f4m_14034ddd0 {
struct TargetStruct
{
    uint8_t unk00[0x2cf];
    int8_t type_id;
};

extern "C" {
    extern uint32_t weaponToBipedObject[];
}

extern "C" uint32_t TESObjectWEAP_GetFilledSlotsImpl(TargetStruct* self)
{
    int32_t type = (int32_t)self->type_id;

    if (type != -1 && type < 0xc)
    {
        return weaponToBipedObject[type];
    }

    return 0xffffffff;
}
}   // namespace f4m_14034ddd0

// @f4 0x14034ddf0
// TESObjectWEAP::GetDesirability   tesobjectweap.cpp:3656
namespace f4m_14034de00 {
// TESObjectWEAP_GetDesirability: TESObjectWEAP, virtual function slot 73. Builds the weapon instance for
// a_extra and evaluates the value for a_actor from the instance data, falling back to the
// base weapon data when the instance has none.

class InstanceData
{
public:
    virtual ~InstanceData() throw();

    volatile long refCount;
    unsigned char pad0c[0x5c];
    void* weaponData;
};

class TESObjectWEAP;

struct WeaponInstance
{
    WeaponInstance() throw() : object(0), data(0) {}

    ~WeaponInstance() throw()
    {
        InstanceData* counted = data;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            delete counted;
        }
    }

    TESObjectWEAP* object;
    InstanceData* data;
};

WeaponInstance BGSObjectInstance_ctor(TESObjectWEAP* a_weapon, void* a_extra) throw();

class Actor;

float CombatFormulas_CalcCombatWeaponDPS(Actor* a_actor, int a_unk1, WeaponInstance* a_instance, void* a_data, void* a_unk2) throw();

class TESObjectWEAP
{
public:
    virtual void Unk_00();

    float TESObjectWEAP_GetDesirability(void* a_extra, Actor* a_actor);

    unsigned char pad008[0x1f8];
    void* weaponData;
};

float TESObjectWEAP::TESObjectWEAP_GetDesirability(void* a_extra, Actor* a_actor)
{
    WeaponInstance instance = BGSObjectInstance_ctor(this, a_extra);
    void* data = instance.data ? instance.data->weaponData : weaponData;
    return CombatFormulas_CalcCombatWeaponDPS(a_actor, 0, &instance, data, 0);
}
}   // namespace f4m_14034de00

// @f4 0x14034de80
// TESObjectWEAP::QueueModelsImpl   tesobjectweap.cpp:2611
namespace f4m_14034de90 {
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

class QueuedFile;
class TBO_InstanceData;
class TESAmmo;
class BGSProjectile;
class BGSImpactDataSet;
class BGSModelMaterialSwap;
class TESModel;

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

template <class T>
struct BSTSmartPointerGamebryoRefCount;

template <class T, template <class> class U>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType(
                ENUM_LOD_MULT aeLODFadeMult = LOD_MULT_NONE,
                bool abPrepareAfterLoad = true,
                bool abFaceGenModel = false,
                unsigned int auiTextureLoadLevel = 0,
                bool abUseErrorMarker = true,
                bool abPerformProcess = true,
                bool abCreateFadeNode = true,
                bool abLoadTextures = true)
                : eLODFadeMult(aeLODFadeMult)
                , uiLoadLevel(auiTextureLoadLevel)
                , bPrepareAfterLoad(abPrepareAfterLoad)
                , bFaceGenModel(abFaceGenModel)
                , bUseErrorMarker(abUseErrorMarker)
                , bPerformProcess(abPerformProcess)
                , bCreateFadeNode(abCreateFadeNode)
                , bLoadTextures(abLoadTextures)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
    };
}

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    virtual ~BSAutoQueuedResourceCollection();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

class TESObject : public TESForm
{
};

class TES
{
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObject);
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESModel : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    uint64_t unk30;
    uint64_t unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPreloadable : public BaseFormComponent
{
public:
    void QueueModels(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent,
        const TBO_InstanceData* apData = 0)
    {
        QueueModelsImpl(arQueued, aePriority, apParent, apData);
    }

private:
    virtual void QueueModelsImpl(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent,
        const TBO_InstanceData* apData) = 0;
};

class BGSImpactDataSet : public TESForm, public BGSPreloadable
{
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable
{
public:
    uint64_t unkB0;
};

struct AMMO_DATA
{
    BGSProjectile* pProjectile;
    unsigned int uiHealth;
    unsigned char cFlags;
    float fDamage;
};

class TESAmmo : public TESBoundObject
{
public:
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    AMMO_DATA data;
    uint64_t ShortDesc;
    TESModel ShellCasing;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class TESObjectWEAP
    : public TESBoundObject
    , public TESFullName
    , public BGSModelMaterialSwap
    , public TESIcon
    , public TESEnchantableForm
    , public BGSDestructibleObjectForm
    , public BGSEquipType
    , public BGSPreloadable
{
public:
    struct RangedData
    {
        BGSProjectile* pOverrideProjectile;
    };

    struct InstanceData : public TBO_InstanceData
    {
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        BGSImpactDataSet* pImpactDataSet;
        uint64_t unk60;
        TESAmmo* pAmmo;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        RangedData* pRangedData;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
        uint64_t unkF0;
        uint64_t unkF8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint32_t unk130;
        uint16_t unk134;
        uint8_t unk136;
        char eType;
    };

    struct Data : public InstanceData
    {
    };

    BGSImpactDataSet* GetImpactDataSet(const InstanceData* apData) const
    {
        return apData ? apData->pImpactDataSet : WeaponData.pImpactDataSet;
    }

    TESAmmo* GetAmmo(const InstanceData* apData) const
    {
        return apData ? apData->pAmmo : WeaponData.pAmmo;
    }

    // Q14: separate inline helper preserves the unthreaded null check after ranged-data fallback
    BGSProjectile* GetOverrideProjectile(const InstanceData* apData) const
    {
        BGSProjectile* pProjectile = 0;
        if (apData && apData->pRangedData)
        {
            pProjectile = apData->pRangedData->pOverrideProjectile;
        }
        else if (WeaponData.pRangedData)
        {
            pProjectile = WeaponData.pRangedData->pOverrideProjectile;
        }
        return pProjectile;
    }

    // Q14: inline copy of TESObjectWEAP::GetProjectile (renamed to avoid a duplicate symbol)
    BGSProjectile* ResolveProjectile(const TESAmmo* apAmmo, const InstanceData* apData) const
    {
        BGSProjectile* pProjectile = GetOverrideProjectile(apData);
        if (!pProjectile && apAmmo)
        {
            pProjectile = apAmmo->data.pProjectile;
        }
        return pProjectile;
    }

    // Q14: inline member accesses WeaponData.eType via TESObjectWEAP* rather than BGSPreloadable*
    bool IsThrown() const
    {
        return WeaponData.eType == WEAPON_GRENADE || WeaponData.eType == WEAPON_MINE;
    }

private:
    virtual void QueueModelsImpl(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent,
        const TBO_InstanceData* apData);

public:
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
    Data WeaponData;
    BGSModelMaterialSwap* p1stPersonModel;
    TESObjectWEAP* pTemplate;
    BGSMod::Attachment::Mod* pEmbeddedWeaponMod;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
};

// src: PC_PDB_2019 0x14034de90
void TESObjectWEAP::QueueModelsImpl(
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
    IO_TASK_PRIORITY aePriority,
    QueuedFile* apParent,
    const TBO_InstanceData* apData)
{
    const InstanceData* pInstanceData = static_cast<const InstanceData*>(apData);

    BGSImpactDataSet* pImpactDataSet = GetImpactDataSet(pInstanceData);
    if (pImpactDataSet)
    {
        pImpactDataSet->QueueModels(arQueued, aePriority, apParent);
    }

    TESAmmo* pAmmo = GetAmmo(pInstanceData);
    if (pAmmo)
    {
        arQueued->AddRequest(&pAmmo->ShellCasing, BSModelDB::DBTraits::ArgsType(LOD_MULT_ITEMS));
    }

    BGSProjectile* pProjectile = ResolveProjectile(pAmmo, pInstanceData);
    if (pProjectile)
    {
        pProjectile->QueueModels(arQueued, aePriority, apParent, apData);
    }

    if (IsThrown())
    {
        arQueued->AddRequest(this, BSModelDB::DBTraits::ArgsType(TES::GetLODMult(this)));
    }
}
}   // namespace f4m_14034de90

// @f4 0x14034e000
// WeaponFiredEvent::WeaponFiredEvent   tesobjectweap.cpp:3671
namespace f4m_14034e010 {
struct FUN_14034e010_Object
{
    uint8_t       unk00[0x28];
    volatile long refCount; // 0x28
};

struct FUN_14034e010_Ptr
{
    FUN_14034e010_Ptr(const FUN_14034e010_Ptr& other) : object(other.object)
    {
        FUN_14034e010_Object* o = other.object;
        if (o)
            _InterlockedIncrement(&o->refCount);
        object = o;
    }
    FUN_14034e010_Object* object;
};

// Reasoned: constructor (owner, object reference, extra).
struct FUN_14034e010_Entry
{
    FUN_14034e010_Entry(void* owner, const FUN_14034e010_Ptr& object, void* extra);

    void*             owner;  // 0x00
    FUN_14034e010_Ptr object; // 0x08
    void*             extra;  // 0x10
};

FUN_14034e010_Entry::FUN_14034e010_Entry(void* o, const FUN_14034e010_Ptr& p, void* e) : owner(o), object(p), extra(e)
{
}
}   // namespace f4m_14034e010

// @f4 0x14034e030
// WeaponFiredEvent::~WeaponFiredEvent   tesobjectweap.cpp:3675
namespace f4m_14034e040 {
// BSHandleRefObject: the low 10 bits of refCount are the count; slot 1 deletes it.
struct HandleRefObject14034e040 {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// An object whose handle-refcounted base sits at +0x20.
struct Object14034e040 {
    char pad00[0x20];
    HandleRefObject14034e040 handleRef;  // 20
};

struct Holder14034e040 {
    void* vftable;            // 00
    Object14034e040* object;  // 08

    void WeaponFiredEvent_dtor();
};

// Drop the reference to the held object.
void Holder14034e040::WeaponFiredEvent_dtor()
{
    if (object != NULL)
    {
        HandleRefObject14034e040* handleRef = &object->handleRef;
        if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
        {
            handleRef->DeleteThis();
        }
    }
}
}   // namespace f4m_14034e040

// @f4 0x14034e060
// WeaponUtils::HasObject   tesobjectweap.cpp:307
namespace f4m_14034e070 {
class TESLeveledList
{
public:
    bool HasObject(unsigned int aiFormID);
};

struct Entry_14034e070
{
    char pad00[0x14];
    uint32_t id;                    // 0x14
    char pad18[2];
    uint8_t type;                   // 0x1a
    char pad1b[0x68 - 0x1b];
    TESLeveledList leveledList;     // 0x68
};

struct Link_14034e070
{
    char pad[8];
    Entry_14034e070* entry;         // 0x08
};

struct Slot_14034e070
{
    char pad[0x14];
    uint32_t id;                    // 0x14
};

struct Inner_14034e070
{
    char pad[0x5f8];
    Slot_14034e070* slot;           // 0x5f8
};

struct Functor_14034e070;

struct List_14034e070
{
    void BSTArray_ForEach(Functor_14034e070* functor);
    void* head;
};

struct Registry_14034e070
{
    char pad[8];
    List_14034e070 list;            // 0x08
};

struct Functor_14034e070
{
    bool* result;
    uint32_t* id;
};


class Owner_14034e070
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual Registry_14034e070* GetRegistry();      // 0x220

    bool WeaponUtils_HasObject(uint32_t id);

    char pad08[0xd0];
    Link_14034e070** items;         // 0xd8
    uint32_t count;                 // 0xe0
    char pad0e4[0x1b8 - 0xe4];
    Inner_14034e070* inner;         // 0x1b8
};

bool Owner_14034e070::WeaponUtils_HasObject(uint32_t id)
{
    Slot_14034e070* slot = inner->slot;
    if (!slot || slot->id != id)
    {
        int missing = 1;
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry_14034e070* entry = items[i]->entry;
            if (entry->id == id || (entry->type == 0x38 && entry->leveledList.HasObject(id)))
            {
                missing = 0;
                i = count;
            }
            else
                missing = 1;
        }
        if (missing)
        {
            bool result = false;
            Functor_14034e070 functor = { &result, &id };
            Registry_14034e070* registry = GetRegistry();
            registry->list.BSTArray_ForEach(&functor);
            return result;
        }
    }
    return true;
}
}   // namespace f4m_14034e070

// @f4 0x14034e450
// WeaponUtils::FindImportantWeaponSubgraphs   tesobjectweap.cpp:513
namespace f4m_14034e460 {
class TESForm {
public:
  char pad00[0x14];
  unsigned int formID;
  char pad18[2];
  unsigned char formType;
};
class TESRace : public TESForm {};
class IRaceSubGraphDataFunctor;
struct SubgraphIdentifier;
template <class T> class BSTScrapSet;

class BGSAnimationSubGraphDataSingleton {
public:
  void ForEachDataOfRace(unsigned int auiRaceFormID,
                         IRaceSubGraphDataFunctor &arFunctor) const throw();
};
extern BGSAnimationSubGraphDataSingleton *DAT_1458ced70;


class BSScrapArrayAllocator {
public:
  void Deallocate() throw();
  void *heap;
  void *data;
  unsigned int capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned int, unsigned int) throw();
extern const void *DAT_142c49db8[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>
extern const void *DAT_142c818c0[]; // WeaponUtils::`anonymous'::CollectCalculationIdentifiers

struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};

template <class T> struct FormArrayT : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const {
    if (!size)
      return 0;
    return static_cast<T *>(data);
  }
  T *end() const {
    if (!size)
      return 0;
    return static_cast<T *>(data) + size;
  }
};

class TESDataHandler {
public:
  char pad000[0x200];
  FormArrayT<TESForm *> raceArray;
  char pad218[0x470 - 0x218];
  FormArrayT<TESForm *> formArray;
};
extern TESDataHandler *DAT_1458cf080;

struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ScrapArray(unsigned int n) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    ScrapFunctor f = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, &f, n, 8);
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~ScrapArray() {
    clear();
    BSTArrayBase_dtor(this);
  }
};
extern unsigned int BSTArray_Add(ScrapArray *, TESRace *) throw();

struct CollectCalculationIdentifiers {
  const void *const *vtable;
  BSTScrapSet<SubgraphIdentifier> *set;
  ScrapArray *raceKeywordBaseArray;
};

struct FindLambda {
  ScrapArray *identifierA;
  bool *bfoundData;
  BSTScrapSet<SubgraphIdentifier> *set;
};
extern int lambda_8cecbd2a_op_call(FindLambda *, TESForm *) throw();

namespace WeaponUtils {
bool FindImportantWeaponSubgraphs(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA);
}

// src: PC_PDB_2019 0x14034e460
bool WeaponUtils::FindImportantWeaponSubgraphs(
    BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA) {
  bool bfoundData = false;
  ScrapArray raceKeywordBaseArray(1);
  CollectCalculationIdentifiers collector;
  collector.vtable = DAT_142c818c0;
  collector.set = &arImportantIdentifiersA;
  collector.raceKeywordBaseArray = &raceKeywordBaseArray;
  {
    FormArrayT<TESForm *> &races = DAT_1458cf080->raceArray;
    auto it = races.begin();
    TESForm **end = races.end();
    for (; it != end; ++it) {
      TESForm *form = *it;
      if (form && form->formType == 0x11) {
        TESRace *race = static_cast<TESRace *>(form);
        BSTArray_Add(&raceKeywordBaseArray, race);
        DAT_1458ced70->ForEachDataOfRace(
            race->formID,
            reinterpret_cast<IRaceSubGraphDataFunctor &>(collector));
        raceKeywordBaseArray.clear();
      }
    }
  }
  ScrapArray identifierA(8);
  {
    FindLambda lambda = {&identifierA, &bfoundData, &arImportantIdentifiersA};
    FormArrayT<TESForm *> &forms = DAT_1458cf080->formArray;
    auto it = forms.begin();
    TESForm **end = forms.end();
    for (; it != end; ++it) {
      TESForm *form = *it;
      if (form && !lambda_8cecbd2a_op_call(&lambda, form))
        break;
    }
  }
  return bfoundData;
}
}   // namespace f4m_14034e460

// @f4 0x14034e660
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14034e670 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14034e670

// @f4 0x14034e6b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14034e6c0 {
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
}   // namespace f4m_14034e6c0

// @f4 0x14034e720
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14034e730 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14034e730

// @f4 0x14034e780
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14034e790 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14034e790

// @f4 0x14034e7d0
// <lambda_0674995657f3e1b64ea72a605c668c14>::operator()   aiprocess.h:1380
namespace f4m_14034e7e0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_06749956_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14034e7e0

// @f4 0x14034e800
// <lambda_2b784756e9a8a7f43ad24a6797f8b665>::operator()   aiprocess.h:1395
namespace f4m_14034e810 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2b784756_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_14034e810

// @f4 0x14034e880
// WeaponProperties::`anonymous namespace'::ModKeywords   tesobjectweapbridge.cxx:41
namespace f4m_14034e890 {
void BGSKeywordForm_ModKeywords();

void WeaponProperties_ModKeywords(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace f4m_14034e890

// @f4 0x14034e890
// WeaponProperties::`anonymous namespace'::ModDamageTypes   tesobjectweapbridge.cxx:51
namespace f4m_14034e8a0 {
class BGSModPropertyMod;
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* damageTypes;  // +0xb0
};

class TESObjectWEAP
{
public:
    char m_pad[0x248];
    DamageTypeArray* damageTypes;  // +0x248 (the weapon's own instance data starts at +0x198)
};

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void BGSTypedFormValuePair_ModValues(DamageTypeArray** list, const BGSModPropertyMod* mod, TESObjectWEAP* baseObject, DamageTypeArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vdDamageTypeValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponDamageTypeValuesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSTypedFormValuePair_ModValues(&data->damageTypes, mod, baseWeapon, baseWeapon->damageTypes, rank);
}
}   // namespace f4m_14034e8a0

// @f4 0x14034e8c0
// WeaponProperties::`anonymous namespace'::GetDamageTypes   tesobjectweapbridge.cxx:57
namespace f4m_14034e8d0 {
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* damageTypes;  // +0xb0
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vdDamageTypeValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDamageTypeValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->damageTypes);
    return true;
}
}   // namespace f4m_14034e8d0

// @f4 0x14034e8e0
// WeaponProperties::`anonymous namespace'::ModActorValues   tesobjectweapbridge.cxx:68
namespace f4m_14034e8f0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* actorValues;  // +0xb8
};

class BGSModPropertyMod;

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void BGSTypedFormValuePair_ModValues(ActorValueArray** list, const BGSModPropertyMod* mod, TESBoundObject* baseObject, ActorValueArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vaActorValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponActorValuesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    BGSTypedFormValuePair_ModValues(&data->actorValues, mod, baseObject, baseObject->GetBaseInstanceData()->actorValues, rank);
}
}   // namespace f4m_14034e8f0

// @f4 0x14034e950
// WeaponProperties::`anonymous namespace'::GetActorValues   tesobjectweapbridge.cxx:77
namespace f4m_14034e960 {
struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* actorValues;  // +0xb8
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vaActorValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponActorValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->actorValues);
    return true;
}
}   // namespace f4m_14034e960

// @f4 0x14034e970
// WeaponProperties::`anonymous namespace'::ModEnchantments   tesobjectweapbridge.cxx:88
namespace f4m_14034e980 {
void EnchantmentItem_ModEnchantments();

void WeaponProperties_ModEnchantments(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace f4m_14034e980

// @f4 0x14034e980
// WeaponProperties::`anonymous namespace'::ModMaterialSwaps   tesobjectweapbridge.cxx:98
namespace f4m_14034e990 {
void BGSMaterialSwap_ModMaterialSwaps();

void WeaponProperties_ModMaterialSwaps(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace f4m_14034e990

// @f4 0x14034e990
// WeaponProperties::`anonymous namespace'::ModAimModel   tesobjectweapbridge.cxx:108
namespace f4m_14034e9a0 {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (flags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int flags;       // +0x10
    unsigned int formID;      // +0x14
    char m_pad18[0x2];
    unsigned char formType;   // +0x1a
};

class BGSAimModel : public TESForm
{
public:
    enum { kTypeID = 0x8d };  // AMDL
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

class TESObjectWEAP;

// One property mod: its value, then the operation bits.
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "paAimModel" weapon instance property (the string sits next to it in the
// property table): only an aim model form is taken; a temporary aim model the instance owned is deleted first.
void SetWeaponAimModelProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    TESForm* form = mod->value.form;
    if (form && form->formType == BGSAimModel::kTypeID)
    {
        BGSAimModel* oldAimModel = data->aimModel;
        if (oldAimModel && oldAimModel->IsTemporary())
            delete oldAimModel;
        data->aimModel = static_cast<BGSAimModel*>(form);
    }
}
}   // namespace f4m_14034e9a0

// @f4 0x14034e9f0
// WeaponProperties::`anonymous namespace'::ModZoomData   tesobjectweapbridge.cxx:127
namespace f4m_14034ea00 {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (flags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int flags;       // +0x10
    unsigned int formID;      // +0x14
    char m_pad18[0x2];
    unsigned char formType;   // +0x1a
};

class BGSZoomData : public TESForm
{
public:
    enum { kTypeID = 0x92 };  // ZOOM
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

class TESObjectWEAP;

// One property mod: its value, then the operation bits.
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pzZoomData" weapon instance property (the string sits next to it in the
// property table): only a zoom data form is taken; a temporary zoom data the instance owned is deleted first.
void SetWeaponZoomDataProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    TESForm* form = mod->value.form;
    if (form && form->formType == BGSZoomData::kTypeID)
    {
        BGSZoomData* oldZoomData = data->zoomData;
        if (oldZoomData && oldZoomData->IsTemporary())
            delete oldZoomData;
        data->zoomData = static_cast<BGSZoomData*>(form);
    }
}
}   // namespace f4m_14034ea00

// @f4 0x14034ea80
// WeaponProperties::`anonymous namespace'::GetOriginalRangedData   tesobjectweapbridge.cxx:155
namespace f4m_14034ea90 {
struct Cls_14034ea90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Vtbl_14034ea90 {
    uint8_t unk00[0x2b8];
    void* (__fastcall* fn2b8)(void*);
};

struct Obj_14034ea90 {
    Vtbl_14034ea90* vtable;
};

struct Res_14034ea90 {
    uint8_t unk00[0x98];
    Cls_14034ea90* ptr98;
};

extern "C" void WeaponProperties_GetOriginalRangedData(Cls_14034ea90* out, Obj_14034ea90* obj)
{
    if (obj == nullptr) {
        return;
    }
    Res_14034ea90* res = static_cast<Res_14034ea90*>(obj->vtable->fn2b8(obj));
    Cls_14034ea90* src = res->ptr98;
    if (src != nullptr) {
        out->unk00 = src->unk00;
        out->unk08 = src->unk08;
        out->unk10 = src->unk10;
        out->unk18 = src->unk18;
        out->unk20 = src->unk20;
        out->unk28 = src->unk28;
    }
}
}   // namespace f4m_14034ea90

// @f4 0x14034eb10
// WeaponProperties::`anonymous namespace'::GetOrCreateZoomData   tesobjectweapbridge.cxx:177
namespace f4m_14034eb20 {
// src: PC_PDB_2019 0x14034eb20
// WeaponProperties::`anonymous namespace'::GetOrCreateZoomData

extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

class BGSZoomData;
class MemoryManager
{
    friend class BGSZoomData;
protected:
    static void UpdateInitState(char* buffer, unsigned* state) throw();
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESForm
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual void vslot55();
    virtual void vslot56();
    virtual void vslot57();
    virtual void vslot58();
    virtual void vslot59();
    virtual void vslot60();
    virtual void vslot61();
    virtual void vslot62();
    virtual void vslot63();
    virtual void vslot64();
    virtual void SetSomething(uint32_t a, bool b);
    void SetTemporary() throw();

    uint8_t pad08[8];
    uint32_t flags;             // 0x10

    bool IsTemporaryFlag() const { return (flags >> 14) & 1; }
};

class BGSZoomData : public TESForm
{
public:
    BGSZoomData() throw();
    BGSZoomData(const BGSZoomData& other) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(&DAT_1438cc980, (unsigned*)&DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    uint8_t pad[0x40 - 0x18];
};

struct InstanceData_14034eb20
{
    uint8_t pad00[0x90];
    BGSZoomData* pZoomData;     // 0x90
};

BGSZoomData* WeaponProperties_GetOrCreateZoomData(InstanceData_14034eb20* data)
{
    if (!data->pZoomData)
    {
        data->pZoomData = new BGSZoomData();
    }
    else if (!data->pZoomData->IsTemporaryFlag())
    {
        data->pZoomData = new BGSZoomData(*data->pZoomData);
    }
    data->pZoomData->SetTemporary();
    data->pZoomData->SetSomething(0, true);
    return data->pZoomData;
}
}   // namespace f4m_14034eb20

// @f4 0x14034ec00
// WeaponProperties::`anonymous namespace'::ModZDCameraOffsetX   tesobjectweapbridge.cxx:195
namespace f4m_14034ec10 {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock140309e40* BGSZoomData_Data_op_assign(ScaleBlock140309e40* zoomData, const ScaleBlock140309e40* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetXProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock140309e40 baseData;
    if (baseWeapon && baseWeapon->zoomData)
        BGSZoomData_Data_op_assign(&baseData, &baseWeapon->zoomData->data);
    float baseValue = baseData.cameraOffsetX;
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    zoomData->data.cameraOffsetX = Property_Mod_StepValue(mod, zoomData->data.cameraOffsetX, baseValue, rank);
}
}   // namespace f4m_14034ec10

// @f4 0x14034ecb0
// WeaponProperties::`anonymous namespace'::GetZDCameraOffsetX   tesobjectweapbridge.cxx:210
namespace f4m_14034ecc0 {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetXProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetX);
    }
    else
    {
        ScaleBlock140309e40 defaults;
        value->SetFloat(defaults.cameraOffsetX);
    }
    return true;
}
}   // namespace f4m_14034ecc0

// @f4 0x14034ed10
// WeaponProperties::`anonymous namespace'::ModZDCameraOffsetY   tesobjectweapbridge.cxx:227
namespace f4m_14034ed20 {
struct ScaleBlock140309e40;
void BGSZoomData_Data_op_assign(ScaleBlock140309e40* dst, const ScaleBlock140309e40* src) throw();
void BGSZoomData_Data_dtor(ScaleBlock140309e40* block) throw();

// 0x18-byte value block: ctor sets the leading float to 1.0, the rest to zero.
struct ScaleBlock140309e40
{
    ScaleBlock140309e40();
    ~ScaleBlock140309e40() { BGSZoomData_Data_dtor(this); }
    ScaleBlock140309e40& operator=(const ScaleBlock140309e40& rhs)
    {
        BGSZoomData_Data_op_assign(this, &rhs);
        return *this;
    }

    float    fScale;   // 00
    float    fOffset;  // 04
    uint64_t uiFlags;  // 08
    float    fValue;   // 10
    uint32_t uiExtra;  // 14
};

struct ScaleSource
{
    char                pad00[0x20];
    ScaleBlock140309e40 block;  // 20
};

struct ScaleOwner
{
    char         pad00[0x228];
    ScaleSource* pSource;  // 228
};

struct ScaledEntry
{
    char  pad00[0x30];
    float fValue;  // 30
};

struct ScaleModifier;
float Property_Mod_StepValue(ScaleModifier* modifier, float current, float scale, uint8_t level) throw();

struct ScaleTarget;
ScaledEntry* WeaponProperties_GetOrCreateZoomData(ScaleTarget* target) throw();

void WeaponProperties_ModZDCameraOffsetY(ScaleTarget* target, ScaleModifier* modifier, ScaleOwner* owner, uint8_t level)
{
    ScaleBlock140309e40 block;
    if (owner && owner->pSource)
        block = owner->pSource->block;
    float scale = block.fValue;
    ScaledEntry* entry = WeaponProperties_GetOrCreateZoomData(target);
    entry->fValue = Property_Mod_StepValue(modifier, entry->fValue, scale, level);
}
}   // namespace f4m_14034ed20

// @f4 0x14034edc0
// WeaponProperties::`anonymous namespace'::GetZDCameraOffsetY   tesobjectweapbridge.cxx:237
namespace f4m_14034edd0 {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetY" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetYProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetY);
    }
    else
    {
        ScaleBlock140309e40 defaults;
        value->SetFloat(defaults.cameraOffsetY);
    }
    return true;
}
}   // namespace f4m_14034edd0

// @f4 0x14034ee20
// WeaponProperties::`anonymous namespace'::ModZDCameraOffsetZ   tesobjectweapbridge.cxx:254
namespace f4m_14034ee30 {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock140309e40* BGSZoomData_Data_op_assign(ScaleBlock140309e40* zoomData, const ScaleBlock140309e40* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetZProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock140309e40 baseData;
    if (baseWeapon && baseWeapon->zoomData)
        BGSZoomData_Data_op_assign(&baseData, &baseWeapon->zoomData->data);
    float baseValue = baseData.cameraOffsetZ;
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    zoomData->data.cameraOffsetZ = Property_Mod_StepValue(mod, zoomData->data.cameraOffsetZ, baseValue, rank);
}
}   // namespace f4m_14034ee30

// @f4 0x14034eed0
// WeaponProperties::`anonymous namespace'::GetZDCameraOffsetZ   tesobjectweapbridge.cxx:264
namespace f4m_14034eee0 {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetZProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetZ);
    }
    else
    {
        ScaleBlock140309e40 defaults;
        value->SetFloat(defaults.cameraOffsetZ);
    }
    return true;
}
}   // namespace f4m_14034eee0

// @f4 0x14034ef30
// WeaponProperties::`anonymous namespace'::ModZoomOverlay   tesobjectweapbridge.cxx:281
namespace f4m_14034ef40 {
// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
struct ScaleBlock140309e40
{
    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "eoZoomDataOverlay" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponZoomDataOverlayProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    if (zoomData && !(mod->operationFlags & 0x1800))
        zoomData->data.overlay = mod->value.i;
}
}   // namespace f4m_14034ef40

// @f4 0x14034ef60
// WeaponProperties::`anonymous namespace'::GetZoomOverlay   tesobjectweapbridge.cxx:288
namespace f4m_14034ef70 {
struct ZoomParameters
{
    float fieldOfViewMultiplier;
    uint32_t overlay;
    float cameraOffsetX;
    float cameraOffsetY;
    float cameraOffsetZ;
    float fieldOfViewOffset;
};

struct ZoomForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    uint32_t editorData;
    ZoomParameters parameters;
};

struct WeaponInstance
{
    const ZoomForm* GetZoomForm() const
    {
        const size_t zoomFormOffset = 0x90;
        return *reinterpret_cast<const ZoomForm* const*>(
            reinterpret_cast<const char*>(this) + zoomFormOffset);
    }
};

struct PropertyValue
{
    enum Type
    {
        Float,
        Integer
    };

    Type type;
    union
    {
        uint32_t integer;
        float decimal;
        void* object;
    };

    void SetInteger(uint32_t value)
    {
        type = Integer;
        integer = value;
    }
};

void BGSZoomData_Data_ctor(ZoomParameters* parameters);
void BGSZoomData_Data_dtor(ZoomParameters* parameters);

bool WeaponProperties_GetZoomOverlay(const WeaponInstance* weapon, PropertyValue* result)
{
    const ZoomForm* zoom = weapon->GetZoomForm();
    if (zoom)
    {
        result->SetInteger(zoom->parameters.overlay);
    }
    else
    {
        ZoomParameters defaults;
        BGSZoomData_Data_ctor(&defaults);
        result->SetInteger(defaults.overlay);
        BGSZoomData_Data_dtor(&defaults);
    }
    return true;
}
}   // namespace f4m_14034ef70

// @f4 0x14034efc0
// WeaponProperties::`anonymous namespace'::ModZoomIS   tesobjectweapbridge.cxx:306
namespace f4m_14034efd0 {
class TESForm
{
public:
    char m_pad[0x1a];
    unsigned char formType;  // +0x1a
};

class TESImageSpaceModifier : public TESForm
{
public:
    enum { kTypeID = 0x5d };  // IMAD
};

class BGSZoomData
{
public:
    char m_pad[0x38];
    TESImageSpaceModifier* imageSpaceModifier;  // +0x38
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but an image space modifier clears it.
void SetWeaponZoomDataImageSpaceProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    if (zoomData && !(mod->operationFlags & 0x1800))
    {
        TESForm* form = mod->value.form;
        zoomData->imageSpaceModifier = (form && form->formType == TESImageSpaceModifier::kTypeID) ? static_cast<TESImageSpaceModifier*>(form) : 0;
    }
}
}   // namespace f4m_14034efd0

// @f4 0x14034f000
// WeaponProperties::`anonymous namespace'::GetZoomIS   tesobjectweapbridge.cxx:318
namespace f4m_14034f010 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class BGSZoomData
{
public:
    char m_pad[0x38];
    TESForm* imageSpaceModifier;  // +0x38
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataImageSpaceProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    TESForm* imageSpace = data->zoomData ? data->zoomData->imageSpaceModifier : 0;
    value->SetInt(imageSpace ? imageSpace->formID : 0);
    return true;
}
}   // namespace f4m_14034f010

// @f4 0x14034f040
// WeaponProperties::`anonymous namespace'::ModBlockBashImpactData   tesobjectweapbridge.cxx:333
namespace f4m_14034f050 {
void BGSBlockBashData_ModBlockBashImpactData();

void WeaponProperties_ModBlockBashImpactData(void)
{
    BGSBlockBashData_ModBlockBashImpactData();
    return;
}
}   // namespace f4m_14034f050

// @f4 0x14034f050
// WeaponProperties::`anonymous namespace'::ModBlockBashMaterial   tesobjectweapbridge.cxx:343
namespace f4m_14034f060 {
void BGSBlockBashData_ModBlockBashMaterial();

void WeaponProperties_ModBlockBashMaterial(void)
{
    BGSBlockBashData_ModBlockBashMaterial();
    return;
}
}   // namespace f4m_14034f060

// @f4 0x14034f060
// WeaponProperties::`anonymous namespace'::GetOrCreateAimModel   tesobjectweapbridge.cxx:351
namespace f4m_14034f070 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AimModel
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;

    bool IsRegistered() const
    {
        return (static_cast<uint8_t>(formFlags >> 14) & 1) != 0;
    }

    void SetFormIdentifier(uint32_t identifier, bool update)
    {
        typedef void (*SetIdentifier)(AimModel*, uint32_t, bool);
        const size_t setIdentifierSlot = 65;
        reinterpret_cast<SetIdentifier>(vtable[setIdentifierSlot])(this, identifier, update);
    }
};

AimModel* BGSAimModel_ctor(void* storage);
AimModel* BGSAimModel_ctor_2(void* storage, const AimModel* source);
void TESForm_SetTemporary(AimModel* model);

inline void* AllocateAimModel()
{
    const size_t aimModelSize = 0x60;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, aimModelSize, 0, false);
}

struct WeaponAimData
{
    AimModel* WeaponProperties_GetOrCreateAimModel();

    AimModel*& Model()
    {
        const size_t modelOffset = 0x88;
        uint8_t* fields = reinterpret_cast<uint8_t*>(this);
        return *reinterpret_cast<AimModel**>(fields + modelOffset);
    }
};

AimModel* WeaponAimData::WeaponProperties_GetOrCreateAimModel()
{
    if (!Model())
    {
        void* storage = AllocateAimModel();
        Model() = storage ? BGSAimModel_ctor(storage) : 0;
    }
    else if (!Model()->IsRegistered())
    {
        void* storage = AllocateAimModel();
        Model() = storage ? BGSAimModel_ctor_2(storage, Model()) : 0;
    }
    TESForm_SetTemporary(Model());
    Model()->SetFormIdentifier(0, true);
    return Model();
}
}   // namespace f4m_14034f070

// @f4 0x14034f150
// WeaponProperties::`anonymous namespace'::GetOrCreateRangedData   tesobjectweapbridge.cxx:367
namespace f4m_14034f160 {
struct MemoryManager14034f160;
extern MemoryManager14034f160 DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager14034f160* pool, int* initFlag);
void* MemoryManager_Allocate(MemoryManager14034f160* pool, size_t size, uint32_t alignment, bool aligned);

namespace TESObjectWEAP {
struct RangedData {
    void* ptr00;
    uint32_t dword08;
    uint32_t dword0C;
    uint32_t dword10;
    uint32_t dword14;
    uint32_t dword18;
    uint32_t dword1C;
    uint64_t qword20;
    uint32_t dword28;
    uint8_t byte2C;
    uint8_t pad2D[3];
};

struct InstanceData {
    uint8_t pad00[0x98];
    RangedData* pRangedData;
};
}

namespace WeaponProperties {
namespace {

// src: PC_PDB_2019 0x14034f160
TESObjectWEAP::RangedData* GetOrCreateRangedData(TESObjectWEAP::InstanceData& arData)
{
    TESObjectWEAP::RangedData* result = arData.pRangedData;
    if (!result) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        result = static_cast<TESObjectWEAP::RangedData*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
        if (result) {
            result->ptr00 = nullptr;
            result->dword08 = 0;
            result->dword0C = 0x3f000000;
            result->dword10 = 0x3f800000;
            result->dword14 = 0x3ea8f5c3;
            result->dword18 = 0;
            result->dword1C = 0;
            result->qword20 = 0x3e800000;
            result->dword28 = 0;
            result->byte2C = 1;
        } else {
            result = nullptr;
        }
        arData.pRangedData = result;
    }
    return result;
}

}
}
}   // namespace f4m_14034f160

// @f4 0x14034f1f0
// WeaponProperties::`anonymous namespace'::ModRangedOverrideProj   tesobjectweapbridge.cxx:385
namespace f4m_14034f200 {
class TESForm
{
public:
    char m_pad[0x1a];
    unsigned char formType;  // +0x1a
};

class BGSProjectile : public TESForm
{
public:
    enum { kTypeID = 0x33 };  // PROJ
};

struct WeaponFiringData
{
    BGSProjectile* overrideProjectile;  // +0x00
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own firing data, cloning the shared one first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "ppOverrideProjectile" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but a projectile clears it.
void SetWeaponOverrideProjectileProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    WeaponFiringData* firingData = WeaponProperties_GetOrCreateRangedData(data);
    if (firingData && !(mod->operationFlags & 0x1800))
    {
        TESForm* form = mod->value.form;
        firingData->overrideProjectile = (form && form->formType == BGSProjectile::kTypeID) ? static_cast<BGSProjectile*>(form) : 0;
    }
}
}   // namespace f4m_14034f200

// @f4 0x14034f230
// WeaponProperties::ModfSpeed   tesobjectweapbridge.cxx:534
namespace f4m_14034f240 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xc8];
    float speed;  // +0xc8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fspeed" weapon instance property (the string sits next to it in
// the property table): mods the speed, using the base object's own speed for multiplied mods.
void WeaponProperties_ModfSpeed(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseSpeed;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseSpeed = baseObject->GetBaseInstanceData()->speed;
    else
        baseSpeed = 0.0f;
    data->speed = Property_Mod_StepValue(mod, data->speed, baseSpeed, rank);
}
}   // namespace f4m_14034f240

// @f4 0x14034f2c0
// WeaponProperties::GetfSpeed   tesobjectweapbridge.cxx:534
namespace f4m_14034f2d0 {
class TBO_InstanceData
{
public:
    char m_pad[0xc8];
    float speed;  // +0xc8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "fspeed" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfSpeed(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->speed);
    return true;
}
}   // namespace f4m_14034f2d0

// @f4 0x14034f2e0
// WeaponProperties::ModfReloadSpeed   tesobjectweapbridge.cxx:535
namespace f4m_14034f2f0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xc4];
    float reloadSpeed;  // +0xc4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fReloadSpeed" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponReloadSpeedProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->reloadSpeed;
    else
        baseObjectValue = 0.0f;
    data->reloadSpeed = Property_Mod_StepValue(mod, data->reloadSpeed, baseObjectValue, rank);
}
}   // namespace f4m_14034f2f0

// @f4 0x14034f370
// WeaponProperties::GetfReloadSpeed   tesobjectweapbridge.cxx:535
namespace f4m_14034f380 {
class TBO_InstanceData
{
public:
    char m_pad[0xc4];
    float reloadSpeed;  // +0xc4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fReloadSpeed" weapon instance property (the string sits next to it in the property table).
bool GetWeaponReloadSpeedProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->reloadSpeed);
    return true;
}
}   // namespace f4m_14034f380

// @f4 0x14034f390
// WeaponProperties::ModfReach   tesobjectweapbridge.cxx:536
namespace f4m_14034f3a0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xcc];
    float reach;  // +0xcc
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "freach" weapon instance property (the string sits next to it in
// the property table): mods the reach, using the base object's own reach for multiplied mods.
void WeaponProperties_ModfReach(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseReach;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseReach = baseObject->GetBaseInstanceData()->reach;
    else
        baseReach = 0.0f;
    data->reach = Property_Mod_StepValue(mod, data->reach, baseReach, rank);
}
}   // namespace f4m_14034f3a0

// @f4 0x14034f420
// WeaponProperties::GetfReach   tesobjectweapbridge.cxx:536
namespace f4m_14034f430 {
class TBO_InstanceData
{
public:
    char m_pad[0xcc];
    float reach;  // +0xcc
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "freach" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfReach(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->reach);
    return true;
}
}   // namespace f4m_14034f430

// @f4 0x14034f440
// WeaponProperties::ModfMinRange   tesobjectweapbridge.cxx:537
namespace f4m_14034f450 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd0];
    float minRange;  // +0xd0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fminrange" weapon instance property (the string sits next to it in
// the property table): mods the minimum range, using the base object's own minimum range for multiplied mods.
void WeaponProperties_ModfMinRange(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseMinRange;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseMinRange = baseObject->GetBaseInstanceData()->minRange;
    else
        baseMinRange = 0.0f;
    data->minRange = Property_Mod_StepValue(mod, data->minRange, baseMinRange, rank);
}
}   // namespace f4m_14034f450

// @f4 0x14034f4d0
// WeaponProperties::GetfMinRange   tesobjectweapbridge.cxx:537
namespace f4m_14034f4e0 {
class TBO_InstanceData
{
public:
    char m_pad[0xd0];
    float minRange;  // +0xd0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "fminrange" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfMinRange(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->minRange);
    return true;
}
}   // namespace f4m_14034f4e0

// @f4 0x14034f4f0
// WeaponProperties::ModfMaxRange   tesobjectweapbridge.cxx:538
namespace f4m_14034f500 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd4];
    float maxRange;  // +0xd4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fmaxrange" weapon instance property (the string sits next to it in
// the property table): mods the maximum range, using the base object's own maximum range for multiplied mods.
void WeaponProperties_ModfMaxRange(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseMaxRange;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseMaxRange = baseObject->GetBaseInstanceData()->maxRange;
    else
        baseMaxRange = 0.0f;
    data->maxRange = Property_Mod_StepValue(mod, data->maxRange, baseMaxRange, rank);
}
}   // namespace f4m_14034f500

// @f4 0x14034f580
// WeaponProperties::GetfMaxRange   tesobjectweapbridge.cxx:538
namespace f4m_14034f590 {
class TBO_InstanceData
{
public:
    char m_pad[0xd4];
    float maxRange;  // +0xd4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fmaxrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMaxRangeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->maxRange);
    return true;
}
}   // namespace f4m_14034f590

// @f4 0x14034f5a0
// WeaponProperties::ModfAttackDelaySec   tesobjectweapbridge.cxx:539
namespace f4m_14034f5b0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd8];
    float attackDelaySec;  // +0xd8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fattackDelaySec" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackDelaySecProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->attackDelaySec;
    else
        baseObjectValue = 0.0f;
    data->attackDelaySec = Property_Mod_StepValue(mod, data->attackDelaySec, baseObjectValue, rank);
}
}   // namespace f4m_14034f5b0

// @f4 0x14034f630
// WeaponProperties::GetfAttackDelaySec   tesobjectweapbridge.cxx:539
namespace f4m_14034f640 {
class TBO_InstanceData
{
public:
    char m_pad[0xd8];
    float attackDelaySec;  // +0xd8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fattackDelaySec" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDelaySecProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->attackDelaySec);
    return true;
}
}   // namespace f4m_14034f640

// @f4 0x14034f650
// WeaponProperties::ModfDamageToWeaponMult   tesobjectweapbridge.cxx:540
namespace f4m_14034f660 {
extern "C" float Property_Mod_StepValue(void* a, float b, float c, uint8_t d);

struct FUN_14034f660_Struct {
    uint8_t unk00[0xdc];
    float unkdc;
};

struct FUN_14034f660_Sub {
    uint8_t unk00[0xdc];
    float unkdc;
};

struct FUN_14034f660_Vtbl {
    uint8_t unk00[0x2b8];
    FUN_14034f660_Sub* (__fastcall* func2b8)(void*);
};

struct FUN_14034f660_Obj {
    FUN_14034f660_Vtbl* vtable;
};

extern "C" void WeaponProperties_ModfDamageToWeaponMult(FUN_14034f660_Struct* self, void* param_rdx, FUN_14034f660_Obj* param_r8, uint8_t param_r9b)
{
    float xmm2;
    if (param_r8 != nullptr) {
        FUN_14034f660_Sub* result = param_r8->vtable->func2b8(param_r8);
        if (result != nullptr) {
            FUN_14034f660_Sub* result2 = param_r8->vtable->func2b8(param_r8);
            xmm2 = result2->unkdc;
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = self->unkdc;
    float xmm0 = Property_Mod_StepValue(param_rdx, xmm1, xmm2, param_r9b);
    self->unkdc = xmm0;
}
}   // namespace f4m_14034f660

// @f4 0x14034f700
// WeaponProperties::ModfOutOfRangeDamageMult   tesobjectweapbridge.cxx:541
namespace f4m_14034f710 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xe0];
    float outOfRangeDamageMult;  // +0xe0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "foutofrangedamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponOutOfRangeDamageMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->outOfRangeDamageMult;
    else
        baseObjectValue = 0.0f;
    data->outOfRangeDamageMult = Property_Mod_StepValue(mod, data->outOfRangeDamageMult, baseObjectValue, rank);
}
}   // namespace f4m_14034f710

// @f4 0x14034f790
// WeaponProperties::GetfOutOfRangeDamageMult   tesobjectweapbridge.cxx:541
namespace f4m_14034f7a0 {
class TBO_InstanceData
{
public:
    char m_pad[0xe0];
    float outOfRangeDamageMult;  // +0xe0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "foutofrangedamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponOutOfRangeDamageMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->outOfRangeDamageMult);
    return true;
}
}   // namespace f4m_14034f7a0

// @f4 0x14034f7b0
// WeaponProperties::ModfSecondaryDamage   tesobjectweapbridge.cxx:542
namespace f4m_14034f7c0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xe4];
    float secondaryDamage;  // +0xe4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fsecondarydamage" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSecondaryDamageProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->secondaryDamage;
    else
        baseObjectValue = 0.0f;
    data->secondaryDamage = Property_Mod_StepValue(mod, data->secondaryDamage, baseObjectValue, rank);
}
}   // namespace f4m_14034f7c0

// @f4 0x14034f840
// WeaponProperties::GetfSecondaryDamage   tesobjectweapbridge.cxx:542
namespace f4m_14034f850 {
class TBO_InstanceData
{
public:
    char m_pad[0xe4];
    float secondaryDamage;  // +0xe4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fsecondarydamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSecondaryDamageProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->secondaryDamage);
    return true;
}
}   // namespace f4m_14034f850

// @f4 0x14034f860
// WeaponProperties::ModfCriticalChargeBonus   tesobjectweapbridge.cxx:543
namespace f4m_14034f870 {
struct PropertyModifier;

struct WeaponInstance
{
    const void* methods;
    uint32_t referenceCount;
    const void* attackSound;
    const void* firstPersonAttackSound;
    const void* attackLoopSound;
    const void* failedAttackSound;
    const void* idleSound;
    const void* equipSound;
    const void* unequipSound;
    const void* fastEquipSound;
    const void* bashData;
    const void* impactData;
    const void* npcAmmoList;
    const void* ammo;
    const void* equipSlot;
    const void* spellEffect;
    const void* keywords;
    const void* aimModel;
    const void* zoomData;
    const void* rangedData;
    const void* enchantments;
    const void* materialSwaps;
    const void* damageTypes;
    const void* actorValues;
    float attackTime;
    float reloadSpeed;
    float speed;
    float reach;
    float minimumRange;
    float maximumRange;
    float attackDelay;
    float weaponDamageMultiplier;
    float distantDamageMultiplier;
    float secondaryDamage;
    float criticalChargeBonus;
};

struct WeaponTemplate
{
    typedef const WeaponInstance* (*GetInstanceMethod)(const WeaponTemplate* weapon);

    const WeaponInstance* GetBaseInstance() const
    {
        return reinterpret_cast<GetInstanceMethod>(methods[0x57])(this);
    }

    const void* const* methods;
};

float Property_Mod_StepValue(const PropertyModifier* modifier, float current, float base,
                    uint8_t rank);

void WeaponProperties_ModfCriticalChargeBonus(WeaponInstance* weapon, const PropertyModifier* modifier,
                   const WeaponTemplate* baseWeapon, uint8_t rank)
{
    const float baseBonus = baseWeapon && baseWeapon->GetBaseInstance()
        ? baseWeapon->GetBaseInstance()->criticalChargeBonus : 0.0f;
    weapon->criticalChargeBonus =
        Property_Mod_StepValue(modifier, weapon->criticalChargeBonus, baseBonus, rank);
}
}   // namespace f4m_14034f870

// @f4 0x14034f8f0
// WeaponProperties::GetfCriticalChargeBonus   tesobjectweapbridge.cxx:543
namespace f4m_14034f900 {
class TBO_InstanceData
{
public:
    char m_pad[0xe8];
    float criticalChargeBonus;  // +0xe8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticalchargebonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalChargeBonusProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->criticalChargeBonus);
    return true;
}
}   // namespace f4m_14034f900

// @f4 0x14034f910
// WeaponProperties::ModeHitBehavior   tesobjectweapbridge.cxx:544
namespace f4m_14034f920 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int hitBehavior;  // +0x118
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
    } value;
    float value2;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ehhitbehavior" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponHitBehaviorProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->hitBehavior = mod->value.i;
}
}   // namespace f4m_14034f920

// @f4 0x14034f930
// WeaponProperties::GeteHitBehavior   tesobjectweapbridge.cxx:544
namespace f4m_14034f940 {
class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int hitBehavior;  // +0x118
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ehhitbehavior" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHitBehaviorProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->hitBehavior);
    return true;
}
}   // namespace f4m_14034f940

// @f4 0x14034f950
// WeaponProperties::ModusRank   tesobjectweapbridge.cxx:545
namespace f4m_14034f960 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short rank;  // +0x134
};

class BGSModPropertyMod;

// Applies one property mod to an unsigned short value (set, multiply-add or add, scaled by rank).
unsigned short Property_Mod_StepValue_2(const BGSModPropertyMod* mod, unsigned short value, unsigned short baseValue, unsigned char modRank);

// src: reasoned name. Setter of the "irank" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponRankProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char modRank)
{
    unsigned short baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->rank;
    else
        baseObjectValue = 0;
    data->rank = Property_Mod_StepValue_2(mod, data->rank, baseObjectValue, modRank);
}
}   // namespace f4m_14034f960

// @f4 0x14034f9e0
// WeaponProperties::GetusRank   tesobjectweapbridge.cxx:545
namespace f4m_14034f9f0 {
class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short rank;  // +0x134
};

// A typed property value: type 0 holds a float, type 1 an int.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        float f;
        int i;
        void* p;
    };
};

// src: reasoned name. Getter of the "irank" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRankProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->rank);
    return true;
}
}   // namespace f4m_14034f9f0

// @f4 0x14034fa00
// WeaponProperties::ModusAmmoCapacity   tesobjectweapbridge.cxx:546
namespace f4m_14034fa10 {
struct FormWithInstanceData;
struct InstanceDataContext;

struct FormInstanceDispatch
{
    void (*formOperations[87])();
    FormWithInstanceData* (*getInstanceData)(FormWithInstanceData* form);
};

struct FormWithInstanceData
{
    const FormInstanceDispatch* dispatch;
    uint8_t formState[0x128];
    uint16_t instanceFlags;

    FormWithInstanceData* GetInstanceData()
    {
        return dispatch->getInstanceData(this);
    }
};

uint16_t Property_Mod_StepValue_2(InstanceDataContext* context, uint16_t currentFlags,
                      uint16_t sourceFlags, bool useOverride);

void WeaponProperties_ModusAmmoCapacity(FormWithInstanceData* target, InstanceDataContext* context,
                   FormWithInstanceData* source, bool useOverride)
{
    uint16_t sourceFlags;
    if (source && source->GetInstanceData())
    {
        sourceFlags = source->GetInstanceData()->instanceFlags;
    }
    else
    {
        sourceFlags = 0;
    }
    target->instanceFlags = Property_Mod_StepValue_2(context, target->instanceFlags, sourceFlags, useOverride);
}
}   // namespace f4m_14034fa10

// @f4 0x14034fa90
// WeaponProperties::GetusAmmoCapacity   tesobjectweapbridge.cxx:546
namespace f4m_14034faa0 {
class TBO_InstanceData
{
public:
    char m_pad[0x130];
    unsigned short ammoCapacity;  // +0x130
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iammocapacity" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoCapacityProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->ammoCapacity);
    return true;
}
}   // namespace f4m_14034faa0

// @f4 0x14034fab0
// WeaponProperties::ModfCriticalDamageMult   tesobjectweapbridge.cxx:547
namespace f4m_14034fac0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x104];
    float criticalDamageMult;  // +0x104
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcriticaldamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponCriticalDamageMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->criticalDamageMult;
    else
        baseObjectValue = 0.0f;
    data->criticalDamageMult = Property_Mod_StepValue(mod, data->criticalDamageMult, baseObjectValue, rank);
}
}   // namespace f4m_14034fac0

// @f4 0x14034fb40
// WeaponProperties::GetfCriticalDamageMult   tesobjectweapbridge.cxx:547
namespace f4m_14034fb50 {
class TBO_InstanceData
{
public:
    char m_pad[0x104];
    float criticalDamageMult;  // +0x104
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticaldamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalDamageMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->criticalDamageMult);
    return true;
}
}   // namespace f4m_14034fb50

// @f4 0x14034fb60
// WeaponProperties::ModeType   tesobjectweapbridge.cxx:548
namespace f4m_14034fb70 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char weaponType;  // +0x137
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
    } value;
    float value2;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ewtype" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponTypeProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->weaponType = (signed char)mod->value.i;
}
}   // namespace f4m_14034fb70

// @f4 0x14034fb80
// WeaponProperties::GeteType   tesobjectweapbridge.cxx:548
namespace f4m_14034fb90 {
class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char weaponType;  // +0x137
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ewtype" weapon instance property (the string sits next to it in the property table).
bool GetWeaponTypeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->weaponType);
    return true;
}
}   // namespace f4m_14034fb90

// @f4 0x14034fba0
// WeaponProperties::ModPlayerOnly   tesobjectweapbridge.cxx:549
namespace f4m_14034fbb0 {
class TESBoundObject;
class BGSModPropertyMod;

class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 0 = player only
};

// Applies one property mod to a bool value.
bool Property_Mod_StepValue_3(const BGSModPropertyMod* mod, bool value, bool baseValue);

// src: reasoned name. Setter of the "bplayeronly" weapon instance property (the string sits next to it
// in the property table): applies the mod to the player-only flag.
void SetWeaponPlayerOnlyProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (Property_Mod_StepValue_3(mod, (data->flags & 1) != 0, false))
        data->flags |= 1;
    else
        data->flags &= ~1u;
}
}   // namespace f4m_14034fbb0

// @f4 0x14034fbf0
// WeaponProperties::GetPlayerOnly   tesobjectweapbridge.cxx:549
namespace f4m_14034fc00 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 0 = player only
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bplayeronly" weapon instance property (the string sits next to it in the property table).
bool GetWeaponPlayerOnlyProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((bool)(data->flags & 1));
    return true;
}
}   // namespace f4m_14034fc00

// @f4 0x14034fc10
// WeaponProperties::ModNPCUseAmmo   tesobjectweapbridge.cxx:550
namespace f4m_14034fc20 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNPCUseAmmo(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 1;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fc20

// @f4 0x14034fc60
// WeaponProperties::GetNPCUseAmmo   tesobjectweapbridge.cxx:550
namespace f4m_14034fc70 {
struct FUN_14034fc70_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports bit 1 of the flags at 0x110 as a kind-1 result.
struct FUN_14034fc70_Object
{
    bool WeaponProperties_GetNPCUseAmmo(FUN_14034fc70_Result* result) const;

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

bool FUN_14034fc70_Object::WeaponProperties_GetNPCUseAmmo(FUN_14034fc70_Result* result) const
{
    uint32_t f = flags;
    result->kind = 1;
    result->value = (f >> 1) & 1;
    return true;
}
}   // namespace f4m_14034fc70

// @f4 0x14034fc80
// WeaponProperties::ModJam   tesobjectweapbridge.cxx:551
namespace f4m_14034fc90 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModJam(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 2;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fc90

// @f4 0x14034fcf0
// WeaponProperties::ModCharge   tesobjectweapbridge.cxx:552
namespace f4m_14034fd00 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCharge(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 3;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fd00

// @f4 0x14034fd40
// WeaponProperties::GetCharge   tesobjectweapbridge.cxx:552
namespace f4m_14034fd50 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 3 = charging reload
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bchargingreload" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingReloadProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 8) != 0);
    return true;
}
}   // namespace f4m_14034fd50

// @f4 0x14034fd60
// WeaponProperties::ModChargeAttack   tesobjectweapbridge.cxx:553
namespace f4m_14034fd70 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModChargeAttack(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 9;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fd70

// @f4 0x14034fdb0
// WeaponProperties::GetChargeAttack   tesobjectweapbridge.cxx:553
namespace f4m_14034fdc0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 9 = charging-attack
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bChargingAttack" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingAttackProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200) != 0);
    return true;
}
}   // namespace f4m_14034fdc0

// @f4 0x14034fdd0
// WeaponProperties::ModCrime   tesobjectweapbridge.cxx:554
namespace f4m_14034fde0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCrime(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 4;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fde0

// @f4 0x14034fe20
// WeaponProperties::GetCrime   tesobjectweapbridge.cxx:554
namespace f4m_14034fe30 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 4 = minor crime
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bminorcrime" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinorCrimeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x10) != 0);
    return true;
}
}   // namespace f4m_14034fe30

// @f4 0x14034fe40
// WeaponProperties::ModFixedRange   tesobjectweapbridge.cxx:555
namespace f4m_14034fe50 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModFixedRange(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 5;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fe50

// @f4 0x14034fe90
// WeaponProperties::GetFixedRange   tesobjectweapbridge.cxx:555
namespace f4m_14034fea0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 5 = fixed range
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bfixedrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFixedRangeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20) != 0);
    return true;
}
}   // namespace f4m_14034fea0

// @f4 0x14034feb0
// WeaponProperties::ModPreventUse   tesobjectweapbridge.cxx:556
namespace f4m_14034fec0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModPreventUse(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 6;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fec0

// @f4 0x14034ff20
// WeaponProperties::ModOverrideDamage   tesobjectweapbridge.cxx:557
namespace f4m_14034ff30 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModOverrideDamage(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 7;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034ff30

// @f4 0x14034ff90
// WeaponProperties::ModEffectOnDeath   tesobjectweapbridge.cxx:558
namespace f4m_14034ffa0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModEffectOnDeath(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 8;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034ffa0

// @f4 0x14034ffe0
// WeaponProperties::GetEffectOnDeath   tesobjectweapbridge.cxx:558
namespace f4m_14034fff0 {
struct Target_14034fff0 {
    uint8_t unk00[0x110];
    uint32_t val110;
};

extern "C" uint8_t WeaponProperties_GetEffectOnDeath(Target_14034fff0* rcx, uint32_t* rdx)
{
    uint32_t val = rcx->val110;
    rdx[0] = 1;
    rdx[2] = (val >> 8) & 1;
    return 1;
}
}   // namespace f4m_14034fff0

// @f4 0x140350000
// WeaponProperties::ModAlternateRumble   tesobjectweapbridge.cxx:559
namespace f4m_140350010 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAlternateRumble(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 10;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350010

// @f4 0x140350050
// WeaponProperties::GetAlternateRumble   tesobjectweapbridge.cxx:559
namespace f4m_140350060 {
// A game object whose state word at offset 0x110 encodes a boolean flag in bit 10.
struct FlagSource {
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00c;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08c;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t unk0a0;
    uint32_t unk0a4;
    uint32_t unk0a8;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t unk0c0;
    uint32_t unk0c4;
    uint32_t unk0c8;
    uint32_t unk0cc;
    uint32_t unk0d0;
    uint32_t unk0d4;
    uint32_t unk0d8;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110; // bit 10 is the flag extracted below
};

// Output block written by the target.
struct FlagResult {
    int unk00;
    int unk04;
    int unk08;
};

bool WeaponProperties_GetAlternateRumble(FlagSource* self, FlagResult* out) {
    uint32_t state = self->unk110;
    out->unk00 = 1;
    out->unk08 = (int)((state >> 10) & 1u);
    return true;
}
}   // namespace f4m_140350060

// @f4 0x140350070
// WeaponProperties::ModHoldInputToPower   tesobjectweapbridge.cxx:560
namespace f4m_140350080 {
struct ConditionState;
struct ConditionalRecord;

bool Property_Mod_StepValue_3(const ConditionState* condition, bool currentValue, bool defaultValue, const void* context);

struct ConditionalRecord
{
    uint32_t& StateFlags()
    {
        const size_t stateFlagsOffset = 0x110;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + stateFlagsOffset);
    }

    void WeaponProperties_ModHoldInputToPower(const ConditionState* condition, bool defaultValue, const void* context);
};

void ConditionalRecord::WeaponProperties_ModHoldInputToPower(const ConditionState* condition, bool defaultValue, const void* context)
{
    const uint32_t conditionPassed = 1u << 11;
    if (Property_Mod_StepValue_3(condition, (StateFlags() >> 11) & 1, false, context))
        StateFlags() |= conditionPassed;
    else
        StateFlags() &= ~conditionPassed;
}
}   // namespace f4m_140350080

// @f4 0x1403500c0
// WeaponProperties::GetHoldInputToPower   tesobjectweapbridge.cxx:560
namespace f4m_1403500d0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 11 = hold-input-to-power
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHoldInputToPower" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHoldInputToPowerProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x800) != 0);
    return true;
}
}   // namespace f4m_1403500d0

// @f4 0x1403500e0
// WeaponProperties::ModRepeatableSingleFire   tesobjectweapbridge.cxx:561
namespace f4m_1403500f0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModRepeatableSingleFire(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 16;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403500f0

// @f4 0x140350130
// WeaponProperties::GetRepeatableSingleFire   tesobjectweapbridge.cxx:561
namespace f4m_140350140 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 16 = repeatable-single-fire
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bRepeatableSingleFire" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRepeatableSingleFireProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((bool)((data->flags >> 16) & 1));
    return true;
}
}   // namespace f4m_140350140

// @f4 0x140350150
// WeaponProperties::ModNonHostile   tesobjectweapbridge.cxx:562
namespace f4m_140350160 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonHostile(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 12;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350160

// @f4 0x1403501a0
// WeaponProperties::GetNonHostile   tesobjectweapbridge.cxx:562
namespace f4m_1403501b0 {
// src: reasoned — exports object flag 12 into a tagged output value.
bool ExportObjectFlag12(const void *object, uint32_t *output) {
  uint32_t flags = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(object) + 0x110);
  output[0] = 1;
  output[2] = (flags >> 12) & 1;
  return true;
}
}   // namespace f4m_1403501b0

// @f4 0x1403501c0
// WeaponProperties::ModBound   tesobjectweapbridge.cxx:563
namespace f4m_1403501d0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBound(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 13;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403501d0

// @f4 0x140350230
// WeaponProperties::ModIgnoreResist   tesobjectweapbridge.cxx:564
namespace f4m_140350240 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModIgnoreResist(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 14;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350240

// @f4 0x140350280
// WeaponProperties::GetIgnoreResist   tesobjectweapbridge.cxx:564
namespace f4m_140350290 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 14 = ignore resistance
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bignoreresist" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIgnoreResistProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x4000) != 0);
    return true;
}
}   // namespace f4m_140350290

// @f4 0x1403502a0
// WeaponProperties::ModAutomatic   tesobjectweapbridge.cxx:565
namespace f4m_1403502b0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAutomatic(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 15;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403502b0

// @f4 0x1403502f0
// WeaponProperties::GetAutomatic   tesobjectweapbridge.cxx:565
namespace f4m_140350300 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 15 = automatic
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bautomatic" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAutomaticProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x8000) != 0);
    return true;
}
}   // namespace f4m_140350300

// @f4 0x140350310
// WeaponProperties::ModCantDrop   tesobjectweapbridge.cxx:566
namespace f4m_140350320 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCantDrop(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 17;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350320

// @f4 0x140350360
// WeaponProperties::GetCantDrop   tesobjectweapbridge.cxx:566
namespace f4m_140350370 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 17 = can't drop
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bcantdrop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCantDropProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20000) != 0);
    return true;
}
}   // namespace f4m_140350370

// @f4 0x140350380
// WeaponProperties::ModHidePackpack   tesobjectweapbridge.cxx:567
namespace f4m_140350390 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHidePackpack(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 18;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350390

// @f4 0x1403503f0
// WeaponProperties::ModNonPlayable   tesobjectweapbridge.cxx:568
namespace f4m_140350400 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonPlayable(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 20;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140350400

// @f4 0x140350440
// WeaponProperties::GetNonPlayable   tesobjectweapbridge.cxx:568
namespace f4m_140350450 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 20 = non-playable
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bnonplayable" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNonPlayableProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x100000) != 0);
    return true;
}
}   // namespace f4m_140350450

// @f4 0x140350460
// WeaponProperties::ModusAttackDamage   tesobjectweapbridge.cxx:569
namespace f4m_140350470 {
struct FieldHolder_140350470 {
    uint8_t unk000[0x132]; 
    uint16_t value;        
};

struct VirtualSource_140350470 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void unk50();  
    virtual void unk58();  
    virtual void unk60();  
    virtual void unk68();  
    virtual void unk70();  
    virtual void unk78();  
    virtual void unk80();  
    virtual void unk88();  
    virtual void unk90();  
    virtual void unk98();  
    virtual void unka0();  
    virtual void unka8();  
    virtual void unkb0();  
    virtual void unkb8();  
    virtual void unkc0();  
    virtual void unkc8();  
    virtual void unkd0();  
    virtual void unkd8();  
    virtual void unke0();  
    virtual void unke8();  
    virtual void unkf0();  
    virtual void unkf8();  
    virtual void unk100(); 
    virtual void unk108(); 
    virtual void unk110(); 
    virtual void unk118(); 
    virtual void unk120(); 
    virtual void unk128(); 
    virtual void unk130(); 
    virtual void unk138(); 
    virtual void unk140(); 
    virtual void unk148(); 
    virtual void unk150(); 
    virtual void unk158(); 
    virtual void unk160(); 
    virtual void unk168(); 
    virtual void unk170(); 
    virtual void unk178(); 
    virtual void unk180(); 
    virtual void unk188(); 
    virtual void unk190(); 
    virtual void unk198(); 
    virtual void unk1a0(); 
    virtual void unk1a8(); 
    virtual void unk1b0(); 
    virtual void unk1b8(); 
    virtual void unk1c0(); 
    virtual void unk1c8(); 
    virtual void unk1d0(); 
    virtual void unk1d8(); 
    virtual void unk1e0(); 
    virtual void unk1e8(); 
    virtual void unk1f0(); 
    virtual void unk1f8(); 
    virtual void unk200(); 
    virtual void unk208(); 
    virtual void unk210(); 
    virtual void unk218(); 
    virtual void unk220(); 
    virtual void unk228(); 
    virtual void unk230(); 
    virtual void unk238(); 
    virtual void unk240(); 
    virtual void unk248(); 
    virtual void unk250(); 
    virtual void unk258(); 
    virtual void unk260(); 
    virtual void unk268(); 
    virtual void unk270(); 
    virtual void unk278(); 
    virtual void unk280(); 
    virtual void unk288(); 
    virtual void unk290(); 
    virtual void unk298(); 
    virtual void unk2a0(); 
    virtual void unk2a8(); 
    virtual void unk2b0(); 
    virtual FieldHolder_140350470* unk2b8(); 
};

uint16_t Property_Mod_StepValue_2(void* target, uint16_t first, uint32_t second, uint8_t flag);

void WeaponProperties_ModusAttackDamage(FieldHolder_140350470* holder, void* target, VirtualSource_140350470* source, uint8_t flag)
{
    uint32_t sourceValue;
    if (source && source->unk2b8())
        sourceValue = source->unk2b8()->value;
    else
        sourceValue = 0;

    holder->value = Property_Mod_StepValue_2(target, holder->value, sourceValue, flag);
}
}   // namespace f4m_140350470

// @f4 0x1403504f0
// WeaponProperties::GetusAttackDamage   tesobjectweapbridge.cxx:569
namespace f4m_140350500 {
class TBO_InstanceData
{
public:
    char m_pad[0x132];
    unsigned short attackDamage;  // +0x132
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iattackdamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDamageProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackDamage);
    return true;
}
}   // namespace f4m_140350500

// @f4 0x140350510
// WeaponProperties::ModuiValue   tesobjectweapbridge.cxx:570
namespace f4m_140350520 {
extern "C" uint32_t Property_Mod_StepValue_2(void* a, uint32_t b, uint32_t c, uint8_t d);

struct Cls_140350520 {
    uint8_t unk00[0x10c];
    uint32_t unk10c;
};

extern "C" void WeaponProperties_ModuiValue(Cls_140350520* self, void* a2, void* a3, uint8_t a4)
{
    uint32_t r8d;
    if (a3 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(a3);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x2b8 / 8])(a3);
        if (rax != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(a3);
            void* rax2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x2b8 / 8])(a3);
            r8d = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x10c);
        } else {
            r8d = 0;
        }
    } else {
        r8d = 0;
    }
    uint32_t edx = self->unk10c;
    uint32_t eax = Property_Mod_StepValue_2(a2, edx, r8d, a4);
    self->unk10c = eax;
}
}   // namespace f4m_140350520

// @f4 0x1403505a0
// WeaponProperties::GetuiValue   tesobjectweapbridge.cxx:570
namespace f4m_1403505b0 {
class TBO_InstanceData
{
public:
    char m_pad[0x10c];
    int value;  // +0x10c
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ivalue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->value);
    return true;
}
}   // namespace f4m_1403505b0

// @f4 0x1403505c0
// WeaponProperties::ModfWeight   tesobjectweapbridge.cxx:571
namespace f4m_1403505d0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xec];
    float weight;  // +0xec
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fweight" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponWeightProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->weight;
    else
        baseObjectValue = 0.0f;
    data->weight = Property_Mod_StepValue(mod, data->weight, baseObjectValue, rank);
}
}   // namespace f4m_1403505d0

// @f4 0x140350650
// WeaponProperties::GetfWeight   tesobjectweapbridge.cxx:571
namespace f4m_140350660 {
class TBO_InstanceData
{
public:
    char m_pad[0xec];
    float weight;  // +0xec
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fweight" weapon instance property (the string sits next to it in the property table).
bool GetWeaponWeightProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->weight);
    return true;
}
}   // namespace f4m_140350660

// @f4 0x140350670
// WeaponProperties::GetpAimModel   tesobjectweapbridge.cxx:572
namespace f4m_140350680 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    TESForm* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "paAimModel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAimModelProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->aimModel ? data->aimModel->formID : 0);
    return true;
}
}   // namespace f4m_140350680

// @f4 0x1403506a0
// WeaponProperties::ModAMfAimModelMinConeDegrees   tesobjectweapbridge.cxx:573
namespace f4m_1403506b0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMinConeDegreesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.minConeDegrees = Property_Mod_StepValue(mod, aimData.minConeDegrees, baseData.minConeDegrees, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_1403506b0

// @f4 0x140350760
// WeaponProperties::GetAMfAimModelMinConeDegrees   tesobjectweapbridge.cxx:573
namespace f4m_140350770 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMinConeDegreesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.minConeDegrees);
    return true;
}
}   // namespace f4m_140350770

// @f4 0x1403507c0
// WeaponProperties::ModAMfAimModelMaxConeDegrees   tesobjectweapbridge.cxx:574
namespace f4m_1403507d0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMaxConeDegreesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.maxConeDegrees = Property_Mod_StepValue(mod, aimData.maxConeDegrees, baseData.maxConeDegrees, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_1403507d0

// @f4 0x140350880
// WeaponProperties::GetAMfAimModelMaxConeDegrees   tesobjectweapbridge.cxx:574
namespace f4m_140350890 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMaxConeDegreesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.maxConeDegrees);
    return true;
}
}   // namespace f4m_140350890

// @f4 0x1403508e0
// WeaponProperties::ModAMfAimModelConeIncreasePerShot   tesobjectweapbridge.cxx:575
namespace f4m_1403508f0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIncreasePerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.coneIncreasePerShot = Property_Mod_StepValue(mod, aimData.coneIncreasePerShot, baseData.coneIncreasePerShot, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_1403508f0

// @f4 0x1403509a0
// WeaponProperties::GetAMfAimModelConeIncreasePerShot   tesobjectweapbridge.cxx:575
namespace f4m_1403509b0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeIncreasePerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneIncreasePerShot);
    return true;
}
}   // namespace f4m_1403509b0

// @f4 0x140350a00
// WeaponProperties::ModAMfAimModelConeDecreasePerSec   tesobjectweapbridge.cxx:576
namespace f4m_140350a10 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreasePerSecProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.coneDecreasePerSec = Property_Mod_StepValue(mod, aimData.coneDecreasePerSec, baseData.coneDecreasePerSec, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140350a10

// @f4 0x140350ac0
// WeaponProperties::GetAMfAimModelConeDecreasePerSec   tesobjectweapbridge.cxx:576
namespace f4m_140350ad0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreasePerSecProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneDecreasePerSec);
    return true;
}
}   // namespace f4m_140350ad0

// @f4 0x140350b20
// WeaponProperties::ModAMuAimModelConeDecreaseDelayMs   tesobjectweapbridge.cxx:577
namespace f4m_140350b30 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int Property_Mod_StepValue_2(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreaseDelayMsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.coneDecreaseDelayMs = Property_Mod_StepValue_2(mod, aimData.coneDecreaseDelayMs, baseData.coneDecreaseDelayMs, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140350b30

// @f4 0x140350be0
// WeaponProperties::GetAMuAimModelConeDecreaseDelayMs   tesobjectweapbridge.cxx:577
namespace f4m_140350bf0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreaseDelayMsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetInt(aimData.coneDecreaseDelayMs);
    return true;
}
}   // namespace f4m_140350bf0

// @f4 0x140350c40
// WeaponProperties::ModAMfAimModelConeSneakMultiplier   tesobjectweapbridge.cxx:578
namespace f4m_140350c50 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeSneakMultiplierProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.coneSneakMultiplier = Property_Mod_StepValue(mod, aimData.coneSneakMultiplier, baseData.coneSneakMultiplier, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140350c50

// @f4 0x140350d00
// WeaponProperties::GetAMfAimModelConeSneakMultiplier   tesobjectweapbridge.cxx:578
namespace f4m_140350d10 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeSneakMultiplierProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneSneakMultiplier);
    return true;
}
}   // namespace f4m_140350d10

// @f4 0x140350d60
// WeaponProperties::ModAMfAimModelRecoilDiminishSpringForce   tesobjectweapbridge.cxx:579
namespace f4m_140350d70 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSpringForce" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSpringForceProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.recoilDiminishSpringForce = Property_Mod_StepValue(mod, aimData.recoilDiminishSpringForce, baseData.recoilDiminishSpringForce, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140350d70

// @f4 0x140350e20
// WeaponProperties::GetAMfAimModelRecoilDiminishSpringForce   tesobjectweapbridge.cxx:579
namespace f4m_140350e30 {
// Accumulated values; only the one read back here is named.
struct ValueSet
{
    uint8_t leadingValues[0x18];
    float result;  // 0x18
    uint8_t trailingValues[0x24];
};

// The part of the attached record that is merged into the set.
struct AttachedRecord
{
    uint8_t headerData[0x20];
    ValueSet values;  // 0x20
};

struct ValueOwner
{
    uint8_t headerData[0x88];
    AttachedRecord* record;  // 0x88
};

// Answer written back to the caller.
struct ValueAnswer
{
    uint32_t kind;
    uint32_t reserved;
    float value;  // 0x08
};

void BGSAimModel_Data_ctor(ValueSet* values);
void BGSAimModel_Data_op_assign(ValueSet* values, const ValueSet* source);

// Builds the value set from the owner's record (if any) and reports its result.
bool WeaponProperties_GetAMfAimModelRecoilDiminishSpringForce(ValueOwner* owner, ValueAnswer* answer)
{
    ValueSet values;
    BGSAimModel_Data_ctor(&values);
    if (owner->record)
        BGSAimModel_Data_op_assign(&values, &owner->record->values);
    answer->kind = 0;
    answer->value = values.result;
    return true;
}
}   // namespace f4m_140350e30

// @f4 0x140350e80
// WeaponProperties::ModAMfAimModelRecoilDiminishSightsMult   tesobjectweapbridge.cxx:580
namespace f4m_140350e90 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSightsMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSightsMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.recoilDiminishSightsMult = Property_Mod_StepValue(mod, aimData.recoilDiminishSightsMult, baseData.recoilDiminishSightsMult, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140350e90

// @f4 0x140350f40
// WeaponProperties::GetAMfAimModelRecoilDiminishSightsMult   tesobjectweapbridge.cxx:580
namespace f4m_140350f50 {
struct Transform
{
    uint8_t unk00[0x1c];
    float height;
    uint8_t unk20[0x20];
};

struct Node
{
    uint8_t unk00[0x20];
    uint8_t bounds[1];
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Actor
{
    uint8_t unk00[0x88];
    Node* node;

    bool WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult(Vector3* result);
};

Transform* BGSAimModel_Data_ctor(Transform* transform);
void BGSAimModel_Data_op_assign(Transform* transform, void* bounds);

// Writes the node transform's height into the result's third component (x is cleared) and reports success.
bool Actor::WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult(Vector3* result)
{
    Transform transform;
    BGSAimModel_Data_ctor(&transform);
    if (node)
    {
        BGSAimModel_Data_op_assign(&transform, node->bounds);
    }
    result->x = 0.0f;
    result->z = transform.height;
    return true;
}
}   // namespace f4m_140350f50

// @f4 0x140350fa0
// WeaponProperties::ModAMfAimModelRecoilMaxDegPerShot   tesobjectweapbridge.cxx:581
namespace f4m_140350fb0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilMaxDegPerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.recoilMaxDegPerShot = Property_Mod_StepValue(mod, aimData.recoilMaxDegPerShot, baseData.recoilMaxDegPerShot, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140350fb0

// @f4 0x140351060
// WeaponProperties::GetAMfAimModelRecoilMaxDegPerShot   tesobjectweapbridge.cxx:581
namespace f4m_140351070 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMaxDegPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilMaxDegPerShot);
    return true;
}
}   // namespace f4m_140351070

// @f4 0x1403510c0
// WeaponProperties::ModAMfAimModelRecoilMinDegPerShot   tesobjectweapbridge.cxx:582
namespace f4m_1403510d0 {
struct AimModelData
{
    float minConeDegrees;
    float maxConeDegrees;
    float coneIncreasePerShot;
    float coneDecreasePerSecond;
    uint32_t coneDecreaseDelayMs;
    float coneSneakMultiplier;
    float recoilDiminishSpringForce;
    float recoilDiminishSightsMultiplier;
    float recoilMaxDegreesPerShot;
    float recoilMinDegreesPerShot;
    float recoilHipMultiplier;
    uint32_t recoilShotsForRunaway;
    float recoilArcDegrees;
    float recoilArcRotateDegrees;
    float coneIronSightsMultiplier;
    float baseStability;
};

struct AimModel
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t formTail;
    AimModelData data;
};

struct Weapon;
struct WeaponAimData;
struct PropertyModifier;

AimModelData* BGSAimModel_Data_ctor(AimModelData* settings);
AimModelData* BGSAimModel_Data_op_assign(AimModelData* settings, const AimModelData* source);
AimModel* WeaponProperties_GetOrCreateAimModel(WeaponAimData* weapon);
float Property_Mod_StepValue(const PropertyModifier* modifier, float current, float base, uint8_t rank);

void WeaponProperties_ModAMfAimModelRecoilMinDegPerShot(WeaponAimData* weapon, const PropertyModifier* modifier,
                   const Weapon* baseWeapon, uint8_t rank)
{
    AimModelData baseSettings;
    BGSAimModel_Data_ctor(&baseSettings);
    if (baseWeapon)
    {
        const size_t aimModelOffset = 0x220;
        const unsigned char* storage = reinterpret_cast<const unsigned char*>(baseWeapon);
        AimModel* baseModel = *reinterpret_cast<AimModel* const*>(storage + aimModelOffset);
        if (baseModel)
            BGSAimModel_Data_op_assign(&baseSettings, &baseModel->data);
    }

    AimModel* model = WeaponProperties_GetOrCreateAimModel(weapon);
    AimModelData settings;
    BGSAimModel_Data_ctor(&settings);
    BGSAimModel_Data_op_assign(&settings, &model->data);
    settings.recoilMinDegreesPerShot = Property_Mod_StepValue(modifier, settings.recoilMinDegreesPerShot,
                                                    baseSettings.recoilMinDegreesPerShot, rank);
    BGSAimModel_Data_op_assign(&model->data, &settings);
}
}   // namespace f4m_1403510d0

// @f4 0x140351180
// WeaponProperties::GetAMfAimModelRecoilMinDegPerShot   tesobjectweapbridge.cxx:582
namespace f4m_140351190 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMinDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMinDegPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilMinDegPerShot);
    return true;
}
}   // namespace f4m_140351190

// @f4 0x1403511e0
// WeaponProperties::ModAMfAimModelRecoilHipMult   tesobjectweapbridge.cxx:583
namespace f4m_1403511f0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilHipMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.recoilHipMult = Property_Mod_StepValue(mod, aimData.recoilHipMult, baseData.recoilHipMult, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_1403511f0

// @f4 0x1403512a0
// WeaponProperties::GetAMfAimModelRecoilHipMult   tesobjectweapbridge.cxx:583
namespace f4m_1403512b0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilHipMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilHipMult);
    return true;
}
}   // namespace f4m_1403512b0

// @f4 0x140351300
// WeaponProperties::ModAMuAimModelRecoilShotsForRunaway   tesobjectweapbridge.cxx:584
namespace f4m_140351310 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int Property_Mod_StepValue_2(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilShotsForRunawayProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.recoilShotsForRunaway = Property_Mod_StepValue_2(mod, aimData.recoilShotsForRunaway, baseData.recoilShotsForRunaway, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140351310

// @f4 0x1403513c0
// WeaponProperties::GetAMuAimModelRecoilShotsForRunaway   tesobjectweapbridge.cxx:584
namespace f4m_1403513d0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilShotsForRunawayProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetInt(aimData.recoilShotsForRunaway);
    return true;
}
}   // namespace f4m_1403513d0

// @f4 0x140351420
// WeaponProperties::ModAMfAimModelRecoilArcDeg   tesobjectweapbridge.cxx:585
namespace f4m_140351430 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcDegProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.recoilArcDeg = Property_Mod_StepValue(mod, aimData.recoilArcDeg, baseData.recoilArcDeg, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140351430

// @f4 0x1403514e0
// WeaponProperties::GetAMfAimModelRecoilArcDeg   tesobjectweapbridge.cxx:585
namespace f4m_1403514f0 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcDegProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilArcDeg);
    return true;
}
}   // namespace f4m_1403514f0

// @f4 0x140351540
// WeaponProperties::ModAMfAimModelRecoilArcRotateDeg   tesobjectweapbridge.cxx:586
namespace f4m_140351550 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcRotateDegProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.recoilArcRotateDeg = Property_Mod_StepValue(mod, aimData.recoilArcRotateDeg, baseData.recoilArcRotateDeg, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140351550

// @f4 0x140351600
// WeaponProperties::GetAMfAimModelRecoilArcRotateDeg   tesobjectweapbridge.cxx:586
namespace f4m_140351610 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcRotateDegProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilArcRotateDeg);
    return true;
}
}   // namespace f4m_140351610

// @f4 0x140351660
// WeaponProperties::ModAMfAimModelConeIronSightsMultiplier   tesobjectweapbridge.cxx:587
namespace f4m_140351670 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIronSightsMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIronSightsMultiplierProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_op_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_op_assign(&aimData, &aimModel->data);
    aimData.coneIronSightsMultiplier = Property_Mod_StepValue(mod, aimData.coneIronSightsMultiplier, baseData.coneIronSightsMultiplier, rank);
    BGSAimModel_Data_op_assign(&aimModel->data, &aimData);
}
}   // namespace f4m_140351670

// @f4 0x140351720
// WeaponProperties::GetAMfAimModelConeIronSightsMultiplier   tesobjectweapbridge.cxx:587
namespace f4m_140351730 {
struct AimModelData
{
    float minConeDegrees;
    float maxConeDegrees;
    float coneIncreasePerShot;
    float coneDecreasePerSecond;
    uint32_t coneDecreaseDelayMs;
    float coneSneakMultiplier;
    float recoilDiminishSpringForce;
    float recoilDiminishSightsMultiplier;
    float recoilMaxDegreesPerShot;
    float recoilMinDegreesPerShot;
    float recoilHipMultiplier;
    uint32_t recoilShotsForRunaway;
    float recoilArcDegrees;
    float recoilArcRotateDegrees;
    float coneIronSightsMultiplier;
    float baseStability;
};

// Field names and offsets follow CommonLibF4's BGSAimModel and TESObjectWEAP::InstanceData.
struct AimModel
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t formTail;
    AimModelData data;
};

struct SoundDescriptor;
struct BlockBashData;
struct ImpactDataSet;
struct LeveledItem;
struct Ammo;
struct EquipSlot;
struct Spell;
struct KeywordForm;

struct WeaponInstanceData
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t instanceFlags;
    SoundDescriptor* attackSound;
    SoundDescriptor* attackSound2D;
    SoundDescriptor* attackLoop;
    SoundDescriptor* attackFailSound;
    SoundDescriptor* idleSound;
    SoundDescriptor* equipSound;
    SoundDescriptor* unequipSound;
    SoundDescriptor* fastEquipSound;
    BlockBashData* blockBashData;
    ImpactDataSet* impactDataSet;
    LeveledItem* npcAddAmmoList;
    Ammo* ammo;
    EquipSlot* equipSlot;
    Spell* effect;
    KeywordForm* keywords;
    AimModel* aimModel;
};

struct AimModelQueryResult
{
    uint32_t status;
    uint32_t flags;
    float coneIronSightsMultiplier;
};

AimModelData* BGSAimModel_Data_ctor(AimModelData* settings);
AimModelData* BGSAimModel_Data_op_assign(AimModelData* settings, const AimModelData* overrides);

bool WeaponProperties_GetAMfAimModelConeIronSightsMultiplier(const WeaponInstanceData* weapon, AimModelQueryResult* result)
{
    AimModelData settings;
    BGSAimModel_Data_ctor(&settings);
    if (weapon->aimModel)
        BGSAimModel_Data_op_assign(&settings, &weapon->aimModel->data);

    result->status = 0;
    result->coneIronSightsMultiplier = settings.coneIronSightsMultiplier;
    return true;
}
}   // namespace f4m_140351730

// @f4 0x140351780
// WeaponProperties::ModAMfAimModelBaseStability   tesobjectweapbridge.cxx:588
namespace f4m_140351790 {
extern "C" void BGSAimModel_Data_ctor(void* self);
extern "C" void BGSAimModel_Data_op_assign(void* dst, void* src);
extern "C" void* WeaponProperties_GetOrCreateAimModel(void* self);
extern "C" float Property_Mod_StepValue(void* self, float a, float b, uint8_t c);

struct Cls_140351790 {
    uint8_t unk00[0x220];
    void* unk220;
};

extern "C" void WeaponProperties_ModAMfAimModelBaseStability(Cls_140351790* self, void* a2, Cls_140351790* a3, uint8_t a4)
{
    uint8_t buf60[0x40];
    uint8_t buf20[0x40];
    BGSAimModel_Data_ctor(buf60);
    if (a3 != nullptr) {
        void* p = a3->unk220;
        if (p != nullptr) {
            BGSAimModel_Data_op_assign(buf60, reinterpret_cast<uint8_t*>(p) + 0x20);
        }
    }
    void* rbx = WeaponProperties_GetOrCreateAimModel(self);
    BGSAimModel_Data_ctor(buf20);
    BGSAimModel_Data_op_assign(buf20, reinterpret_cast<uint8_t*>(rbx) + 0x20);
    float f1 = *reinterpret_cast<float*>(buf60 + 0x3c);
    float f2 = *reinterpret_cast<float*>(buf20 + 0x3c);
    float r = Property_Mod_StepValue(a2, f2, f1, a4);
    *reinterpret_cast<float*>(buf20 + 0x3c) = r;
    BGSAimModel_Data_op_assign(reinterpret_cast<uint8_t*>(rbx) + 0x20, buf20);
}
}   // namespace f4m_140351790

// @f4 0x140351840
// WeaponProperties::GetAMfAimModelBaseStability   tesobjectweapbridge.cxx:588
namespace f4m_140351850 {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_op_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelBaseStability" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelBaseStabilityProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_op_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.baseStability);
    return true;
}
}   // namespace f4m_140351850

// @f4 0x1403518a0
// WeaponProperties::GetpZoomData   tesobjectweapbridge.cxx:589
namespace f4m_1403518b0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    TESForm* zoomData;  // +0x90
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pzZoomData" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->zoomData ? data->zoomData->formID : 0);
    return true;
}
}   // namespace f4m_1403518b0

// @f4 0x1403518d0
// WeaponProperties::ModZDfFOVMult   tesobjectweapbridge.cxx:590
namespace f4m_1403518e0 {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock140309e40
{
public:
    ScaleBlock140309e40() throw();
    ~ScaleBlock140309e40() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock140309e40* BGSZoomData_Data_op_assign(ScaleBlock140309e40* zoomData, const ScaleBlock140309e40* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock140309e40 data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataFOVMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom FOV multiplier, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataFOVMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock140309e40 baseData;
    if (baseWeapon && baseWeapon->zoomData)
        BGSZoomData_Data_op_assign(&baseData, &baseWeapon->zoomData->data);
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    zoomData->data.fovMult = Property_Mod_StepValue(mod, zoomData->data.fovMult, baseData.fovMult, rank);
}
}   // namespace f4m_1403518e0

// @f4 0x140351970
// WeaponProperties::GetZDfFOVMult   tesobjectweapbridge.cxx:590
namespace f4m_140351980 {
// A temporary scale block (name bound in the shared symbol map).
struct ScaleBlock140309e40 {
    ScaleBlock140309e40();
    float scale;       // 00
    char pad04[0x1c];
};
// Its destructor.
void BGSZoomData_Data_dtor(ScaleBlock140309e40* block);

struct ScaleSource140351980 {
    char pad00[0x20];
    float scale;  // 20
};

struct ScaleResult140351980 {
    void SetFloat(float value)
    {
        type = 0;
        scale = value;
    }

    uint32_t type;  // 00
    char pad04[4];
    float scale;    // 08
};

struct Object140351980 {
    char pad00[0x90];
    ScaleSource140351980* scaleSource;  // 90

    bool WeaponProperties_GetZDfFOVMult(ScaleResult140351980* result);
};

// The object's scale: from its scale source, or from a default scale block.
bool Object140351980::WeaponProperties_GetZDfFOVMult(ScaleResult140351980* result)
{
    ScaleSource140351980* source = scaleSource;
    if (source != NULL)
    {
        result->SetFloat(source->scale);
        return true;
    }
    ScaleBlock140309e40 block;
    result->SetFloat(block.scale);
    BGSZoomData_Data_dtor(&block);
    return true;
}
}   // namespace f4m_140351980

// @f4 0x1403519d0
// WeaponProperties::ModHasScope   tesobjectweapbridge.cxx:591
namespace f4m_1403519e0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHasScope(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 21;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403519e0

// @f4 0x140351a20
// WeaponProperties::GetHasScope   tesobjectweapbridge.cxx:591
namespace f4m_140351a30 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 21 = has scope
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHasScope" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHasScopeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200000) != 0);
    return true;
}
}   // namespace f4m_140351a30

// @f4 0x140351a40
// WeaponProperties::ModRDfFireSeconds   tesobjectweapbridge.cxx:592
namespace f4m_140351a50 {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// src: reasoned name. Setter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's fire time, using the base object's for multiplied mods.
void SetWeaponFireSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseValue = 0.0f;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.fireSeconds;
        }
    }
    WeaponFiringData* firing = WeaponProperties_GetOrCreateRangedData(data);
    firing->fireSeconds = Property_Mod_StepValue(mod, firing->fireSeconds, baseValue, rank);
}
}   // namespace f4m_140351a50

// @f4 0x140351b00
// WeaponProperties::GetRDfFireSeconds   tesobjectweapbridge.cxx:592
namespace f4m_140351b10 {
// Firing settings an instance gets when a mod sets its fire time.
struct WeaponFiringData
{
    char m_pad[0x8];
    float fireSeconds;  // +0x08
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponFireSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->firingData ? data->firingData->fireSeconds : 0.0f);
    return true;
}
}   // namespace f4m_140351b10

// @f4 0x140351b40
// WeaponProperties::ModRDfSightedTransitionSeconds   tesobjectweapbridge.cxx:593
namespace f4m_140351b50 {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// Default sighted transition time (0.25 s), used when the base object has no firing data.
extern const float DAT_142c5fdb0;

// src: reasoned name. Setter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's sighted transition time, using the base object's for multiplied mods.
void SetWeaponSightedTransitionSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseValue = DAT_142c5fdb0;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.sightedTransitionSeconds;
        }
    }
    WeaponFiringData* firing = WeaponProperties_GetOrCreateRangedData(data);
    firing->sightedTransitionSeconds = Property_Mod_StepValue(mod, firing->sightedTransitionSeconds, baseValue, rank);
}
}   // namespace f4m_140351b50

// @f4 0x140351c00
// WeaponProperties::GetRDfSightedTransitionSeconds   tesobjectweapbridge.cxx:593
namespace f4m_140351c10 {
// Firing settings of a weapon instance (fire time, sighted transition time).
struct WeaponFiringData
{
    char m_pad[0x20];
    float sightedTransitionSeconds;  // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponSightedTransitionSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->firingData ? data->firingData->sightedTransitionSeconds : 0.0f);
    return true;
}
}   // namespace f4m_140351c10

// @f4 0x140351c40
// WeaponProperties::ModRDcNumProjectiles   tesobjectweapbridge.cxx:594
namespace f4m_140351c50 {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int Property_Mod_StepValue_2(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// src: reasoned name. Setter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): mods the instance's projectile count, using the base object's for multiplied mods.
void SetWeaponNumProjectilesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    unsigned char baseValue = 1;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.numProjectiles;
        }
    }
    WeaponFiringData* firing = WeaponProperties_GetOrCreateRangedData(data);
    firing->numProjectiles = (unsigned char)Property_Mod_StepValue_2(mod, firing->numProjectiles, baseValue, rank);
}
}   // namespace f4m_140351c50

// @f4 0x140351d00
// WeaponProperties::GetRDcNumProjectiles   tesobjectweapbridge.cxx:594
namespace f4m_140351d10 {
// Firing settings of a weapon instance (fire time, projectile count).
struct WeaponFiringData
{
    char m_pad[0x2c];
    unsigned char numProjectiles;  // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponNumProjectilesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->firingData ? data->firingData->numProjectiles : 0);
    return true;
}
}   // namespace f4m_140351d10

// @f4 0x140351d30
// WeaponProperties::ModpAttackSound   tesobjectweapbridge.cxx:595
namespace f4m_140351d40 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    BGSSoundDescriptorForm* attackSound;  // +0x10
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackSound = mod->value.form;
}
}   // namespace f4m_140351d40

// @f4 0x140351d50
// WeaponProperties::GetpAttackSound   tesobjectweapbridge.cxx:595
namespace f4m_140351d60 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    TESForm* attackSound;  // +0x10
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackSound ? data->attackSound->formID : 0);
    return true;
}
}   // namespace f4m_140351d60

// @f4 0x140351d80
// WeaponProperties::ModpAttackSound2D   tesobjectweapbridge.cxx:596
namespace f4m_140351d90 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    BGSSoundDescriptorForm* attackSound2D;  // +0x18
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound2D" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSound2DProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackSound2D = mod->value.form;
}
}   // namespace f4m_140351d90

// @f4 0x140351da0
// WeaponProperties::GetpAttackSound2D   tesobjectweapbridge.cxx:596
namespace f4m_140351db0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    TESForm* attackSound2D;  // +0x18
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackSound2D" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSound2DProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackSound2D ? data->attackSound2D->formID : 0);
    return true;
}
}   // namespace f4m_140351db0

// @f4 0x140351dd0
// WeaponProperties::ModpAttackLoop   tesobjectweapbridge.cxx:597
namespace f4m_140351de0 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    BGSSoundDescriptorForm* attackLoop;  // +0x20
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackLoop" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackLoopProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackLoop = mod->value.form;
}
}   // namespace f4m_140351de0

// @f4 0x140351df0
// WeaponProperties::GetpAttackLoop   tesobjectweapbridge.cxx:597
namespace f4m_140351e00 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    TESForm* attackLoop;  // +0x20
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackLoop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackLoopProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackLoop ? data->attackLoop->formID : 0);
    return true;
}
}   // namespace f4m_140351e00

// @f4 0x140351e20
// WeaponProperties::ModpAttackFailSound   tesobjectweapbridge.cxx:598
namespace f4m_140351e30 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    BGSSoundDescriptorForm* attackFailSound;  // +0x28
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackFailSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackFailSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackFailSound = mod->value.form;
}
}   // namespace f4m_140351e30

// @f4 0x140351e40
// WeaponProperties::GetpAttackFailSound   tesobjectweapbridge.cxx:598
namespace f4m_140351e50 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    TESForm* attackFailSound;  // +0x28
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackFailSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackFailSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackFailSound ? data->attackFailSound->formID : 0);
    return true;
}
}   // namespace f4m_140351e50

// @f4 0x140351e70
// WeaponProperties::ModpIdleSound   tesobjectweapbridge.cxx:599
namespace f4m_140351e80 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    BGSSoundDescriptorForm* idleSound;  // +0x30
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psIdleSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponIdleSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->idleSound = mod->value.form;
}
}   // namespace f4m_140351e80

// @f4 0x140351e90
// WeaponProperties::GetpIdleSound   tesobjectweapbridge.cxx:599
namespace f4m_140351ea0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    TESForm* idleSound;  // +0x30
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psIdleSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIdleSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->idleSound ? data->idleSound->formID : 0);
    return true;
}
}   // namespace f4m_140351ea0

// @f4 0x140351ec0
// WeaponProperties::ModpEquipSound   tesobjectweapbridge.cxx:600
namespace f4m_140351ed0 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    BGSSoundDescriptorForm* equipSound;  // +0x38
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->equipSound = mod->value.form;
}
}   // namespace f4m_140351ed0

// @f4 0x140351ee0
// WeaponProperties::GetpEquipSound   tesobjectweapbridge.cxx:600
namespace f4m_140351ef0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    TESForm* equipSound;  // +0x38
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->equipSound ? data->equipSound->formID : 0);
    return true;
}
}   // namespace f4m_140351ef0

// @f4 0x140351f10
// WeaponProperties::ModpUnEquipSound   tesobjectweapbridge.cxx:601
namespace f4m_140351f20 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    BGSSoundDescriptorForm* unEquipSound;  // +0x40
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psUnEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponUnEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->unEquipSound = mod->value.form;
}
}   // namespace f4m_140351f20

// @f4 0x140351f30
// WeaponProperties::GetpUnEquipSound   tesobjectweapbridge.cxx:601
namespace f4m_140351f40 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    TESForm* unEquipSound;  // +0x40
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psUnEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponUnEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->unEquipSound ? data->unEquipSound->formID : 0);
    return true;
}
}   // namespace f4m_140351f40

// @f4 0x140351f60
// WeaponProperties::ModpFastEquipSound   tesobjectweapbridge.cxx:602
namespace f4m_140351f70 {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    BGSSoundDescriptorForm* fastEquipSound;  // +0x48
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psFastEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponFastEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->fastEquipSound = mod->value.form;
}
}   // namespace f4m_140351f70

// @f4 0x140351f80
// WeaponProperties::GetpFastEquipSound   tesobjectweapbridge.cxx:602
namespace f4m_140351f90 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    TESForm* fastEquipSound;  // +0x48
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psFastEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFastEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->fastEquipSound ? data->fastEquipSound->formID : 0);
    return true;
}
}   // namespace f4m_140351f90

// @f4 0x140351fb0
// WeaponProperties::ModpImpactDataSet   tesobjectweapbridge.cxx:603
namespace f4m_140351fc0 {
class TESBoundObject;
class BGSImpactDataSet;

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    BGSImpactDataSet* impactDataSet;  // +0x58
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSImpactDataSet* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "piImpactDataSet" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponImpactDataSetProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->impactDataSet = mod->value.form;
}
}   // namespace f4m_140351fc0

// @f4 0x140351fd0
// WeaponProperties::GetpImpactDataSet   tesobjectweapbridge.cxx:603
namespace f4m_140351fe0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    TESForm* impactDataSet;  // +0x58
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "piImpactDataSet" weapon instance property (the string sits next to it in the property table).
bool GetWeaponImpactDataSetProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->impactDataSet ? data->impactDataSet->formID : 0);
    return true;
}
}   // namespace f4m_140351fe0

// @f4 0x140352000
// WeaponProperties::ModpAmmo   tesobjectweapbridge.cxx:604
namespace f4m_140352010 {
class TESBoundObject;
class TESAmmo;

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESAmmo* ammo;  // +0x68
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESAmmo* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "poAmmo" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAmmoProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->ammo = mod->value.form;
}
}   // namespace f4m_140352010

// @f4 0x140352020
// WeaponProperties::GetpAmmo   tesobjectweapbridge.cxx:604
namespace f4m_140352030 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESForm* ammo;  // +0x68
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "poAmmo" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->ammo ? data->ammo->formID : 0);
    return true;
}
}   // namespace f4m_140352030

// @f4 0x140352050
// WeaponProperties::ModpNPCAddAmmoList   tesobjectweapbridge.cxx:605
namespace f4m_140352060 {
class TESBoundObject;
class TESLevItem;

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESLevItem* npcAmmoList;  // +0x60
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESLevItem* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pnNPCammoList" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponNPCAmmoListProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->npcAmmoList = mod->value.form;
}
}   // namespace f4m_140352060

// @f4 0x140352070
// WeaponProperties::GetpNPCAddAmmoList   tesobjectweapbridge.cxx:605
namespace f4m_140352080 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESForm* nPCAmmoList;  // +0x60
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pnNPCammoList" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNPCAmmoListProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->nPCAmmoList ? data->nPCAmmoList->formID : 0);
    return true;
}
}   // namespace f4m_140352080

// @f4 0x1403520a0
// WeaponProperties::ModpEquipSlot   tesobjectweapbridge.cxx:606
namespace f4m_1403520b0 {
class TESBoundObject;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    BGSEquipSlot* equipSlot;  // +0x70
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSEquipSlot* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ptEquipSlot" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSlotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->equipSlot = mod->value.form;
}
}   // namespace f4m_1403520b0

// @f4 0x1403520c0
// WeaponProperties::GetpEquipSlot   tesobjectweapbridge.cxx:606
namespace f4m_1403520d0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    TESForm* equipSlot;  // +0x70
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ptEquipSlot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSlotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->equipSlot ? data->equipSlot->formID : 0);
    return true;
}
}   // namespace f4m_1403520d0

// @f4 0x1403520f0
// WeaponProperties::ModpEffect   tesobjectweapbridge.cxx:607
namespace f4m_140352100 {
class TESBoundObject;
class SpellItem;

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    SpellItem* critEffect;  // +0x78
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        SpellItem* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "plCritEffect" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponCritEffectProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->critEffect = mod->value.form;
}
}   // namespace f4m_140352100

// @f4 0x140352110
// WeaponProperties::GetpEffect   tesobjectweapbridge.cxx:607
namespace f4m_140352120 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    TESForm* critEffect;  // +0x78
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "plCritEffect" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCritEffectProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->critEffect ? data->critEffect->formID : 0);
    return true;
}
}   // namespace f4m_140352120

// @f4 0x140352140
// WeaponProperties::ModeSoundLevel   tesobjectweapbridge.cxx:608
namespace f4m_140352150 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int soundLevel;  // +0x114
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "elSoundLevel" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponSoundLevelProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->soundLevel = mod->value.i;
}
}   // namespace f4m_140352150

// @f4 0x140352160
// WeaponProperties::GeteSoundLevel   tesobjectweapbridge.cxx:608
namespace f4m_140352170 {
class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int soundLevel;  // +0x114
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "elSoundLevel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->soundLevel);
    return true;
}
}   // namespace f4m_140352170

// @f4 0x140352180
// WeaponProperties::ModfSoundLevelMult   tesobjectweapbridge.cxx:610
namespace f4m_140352190 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf0];
    float soundLevelMult;  // +0xf0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fSoundLevelMult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSoundLevelMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->soundLevelMult;
    else
        baseObjectValue = 0.0f;
    data->soundLevelMult = Property_Mod_StepValue(mod, data->soundLevelMult, baseObjectValue, rank);
}
}   // namespace f4m_140352190

// @f4 0x140352210
// WeaponProperties::GetfSoundLevelMult   tesobjectweapbridge.cxx:610
namespace f4m_140352220 {
class TBO_InstanceData
{
public:
    char m_pad[0xf0];
    float soundLevelMult;  // +0xf0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSoundLevelMult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->soundLevelMult);
    return true;
}
}   // namespace f4m_140352220

// @f4 0x140352230
// WeaponProperties::ModcAccuracyBonus   tesobjectweapbridge.cxx:611
namespace f4m_140352240 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t Property_Mod_StepValue_2(uint64_t, uint64_t, uint64_t, uint64_t);

void WeaponProperties_ModcAccuracyBonus(int64_t argument1,uint64_t argument2,int64_t *argument3,uint8_t argument4)

{
  uint8_t value1;
  int64_t value2;
  
  if (argument3 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
    if (value2 != 0) {
      value2 = (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
      value1 = *(uint8_t *)(value2 + 0x136);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint8_t)(Property_Mod_StepValue_2((uint64_t)(argument2),(uint64_t)(*(uint8_t *)(argument1 + 0x136)),(uint64_t)(value1),(uint64_t)(argument4)));
  *(uint8_t *)(argument1 + 0x136) = value1;
  return;
}
}   // namespace f4m_140352240

// @f4 0x1403522c0
// WeaponProperties::GetcAccuracyBonus   tesobjectweapbridge.cxx:611
namespace f4m_1403522d0 {
class TBO_InstanceData
{
public:
    char m_pad[0x136];
    unsigned char accuracyBonus;  // +0x136
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "cAccuracyBonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAccuracyBonusProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->accuracyBonus);
    return true;
}
}   // namespace f4m_1403522d0

// @f4 0x1403522e0
// WeaponProperties::ModfAttackSeconds   tesobjectweapbridge.cxx:612
namespace f4m_1403522f0 {
extern "C" float Property_Mod_StepValue(void* a, float b, float c, uint8_t d);

struct Cls_1403522f0 {
    uint8_t unk00[0xc0];
    float unk_c0;
};

extern "C" float WeaponProperties_ModfAttackSeconds(Cls_1403522f0* self, void* a, void* b, uint8_t c)
{
    float xmm2;
    if (b != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(b);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x57])(b);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(b);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x57])(b);
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0xc0);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float result = Property_Mod_StepValue(a, self->unk_c0, xmm2, c);
    self->unk_c0 = result;
    return result;
}
}   // namespace f4m_1403522f0

// @f4 0x140352390
// WeaponProperties::ModfAttackActionPointCost   tesobjectweapbridge.cxx:613
namespace f4m_1403523a0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf4];
    float attackActionPointCost;  // +0xf4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAttackActionPointCost" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackActionPointCostProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->attackActionPointCost;
    else
        baseObjectValue = 0.0f;
    data->attackActionPointCost = Property_Mod_StepValue(mod, data->attackActionPointCost, baseObjectValue, rank);
}
}   // namespace f4m_1403523a0

// @f4 0x140352420
// WeaponProperties::GetfAttackActionPointCost   tesobjectweapbridge.cxx:613
namespace f4m_140352430 {
class TBO_InstanceData
{
public:
    char m_pad[0xf4];
    float attackActionPointCost;  // +0xf4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAttackActionPointCost" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackActionPointCostProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->attackActionPointCost);
    return true;
}
}   // namespace f4m_140352430

// @f4 0x140352440
// WeaponProperties::ModfFullPowerSeconds   tesobjectweapbridge.cxx:614
namespace f4m_140352450 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf8];
    float fullPowerSeconds;  // +0xf8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fFullPowerSeconds" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponFullPowerSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->fullPowerSeconds;
    else
        baseObjectValue = 0.0f;
    data->fullPowerSeconds = Property_Mod_StepValue(mod, data->fullPowerSeconds, baseObjectValue, rank);
}
}   // namespace f4m_140352450

// @f4 0x1403524d0
// WeaponProperties::GetfFullPowerSeconds   tesobjectweapbridge.cxx:614
namespace f4m_1403524e0 {
class TBO_InstanceData
{
public:
    char m_pad[0xf8];
    float fullPowerSeconds;  // +0xf8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFullPowerSeconds" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFullPowerSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->fullPowerSeconds);
    return true;
}
}   // namespace f4m_1403524e0

// @f4 0x1403524f0
// WeaponProperties::ModfMinPowerPerShot   tesobjectweapbridge.cxx:615
namespace f4m_140352500 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xfc];
    float minPowerPerShot;  // +0xfc
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fMinPowerPerShot" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponMinPowerPerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->minPowerPerShot;
    else
        baseObjectValue = 0.0f;
    data->minPowerPerShot = Property_Mod_StepValue(mod, data->minPowerPerShot, baseObjectValue, rank);
}
}   // namespace f4m_140352500

// @f4 0x140352580
// WeaponProperties::GetfMinPowerPerShot   tesobjectweapbridge.cxx:615
namespace f4m_140352590 {
class TBO_InstanceData
{
public:
    char m_pad[0xfc];
    float minPowerPerShot;  // +0xfc
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fMinPowerPerShot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinPowerPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->minPowerPerShot);
    return true;
}
}   // namespace f4m_140352590

// @f4 0x1403525a0
// WeaponProperties::ModBoltAction   tesobjectweapbridge.cxx:616
namespace f4m_1403525b0 {
extern bool Property_Mod_StepValue_3(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBoltAction(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 22;
    if (Property_Mod_StepValue_3(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403525b0

// @f4 0x1403525f0
// WeaponProperties::GetBoltAction   tesobjectweapbridge.cxx:616
namespace f4m_140352600 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 22 = bolt-action
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bBoltAction" weapon instance property (the string sits next to it in the property table).
bool GetWeaponBoltActionProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x400000) != 0);
    return true;
}
}   // namespace f4m_140352600

// @f4 0x140352610
// WeaponProperties::ModDisableShells   tesobjectweapbridge.cxx:617
namespace f4m_140352620 {
struct FlagSource;

// Holds a flag word; only the bit this function updates is named.
class FlaggedObject
{
public:
    enum
    {
        kFlagBit = 0x1000000
    };

    void WeaponProperties_ModDisableShells(FlagSource* source);

    uint8_t baseData[0x110];
    uint32_t flags;  // 0x110
};

bool Property_Mod_StepValue_3(FlagSource* source, bool current, bool force);

// Asks the source whether the flag should be set, given its current value, and stores the answer.
void FlaggedObject::WeaponProperties_ModDisableShells(FlagSource* source)
{
    if (Property_Mod_StepValue_3(source, (flags >> 24) & 1, false))
        flags |= kFlagBit;
    else
        flags &= ~kFlagBit;
}
}   // namespace f4m_140352620

// @f4 0x140352660
// WeaponProperties::GetDisableShells   tesobjectweapbridge.cxx:617
namespace f4m_140352670 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 24 = disable-shells
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bDisableShells" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDisableShellsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x1000000) != 0);
    return true;
}
}   // namespace f4m_140352670

// @f4 0x140352680
// WeaponProperties::ModeStaggerValue   tesobjectweapbridge.cxx:618
namespace f4m_140352690 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int staggerValue;  // +0x108
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "esStaggerValue" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponStaggerValueProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->staggerValue = mod->value.i;
}
}   // namespace f4m_140352690

// @f4 0x1403526a0
// WeaponProperties::GeteStaggerValue   tesobjectweapbridge.cxx:618
namespace f4m_1403526b0 {
class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int staggerValue;  // +0x108
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "esStaggerValue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponStaggerValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->staggerValue);
    return true;
}
}   // namespace f4m_1403526b0

// @f4 0x1403526c0
// WeaponProperties::ModfColorRemappingIndex   tesobjectweapbridge.cxx:619
namespace f4m_1403526d0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x100];
    float colorRemappingIndex;  // +0x100
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float Property_Mod_StepValue(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcolorremappingindex" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponColorRemappingIndexProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->colorRemappingIndex;
    else
        baseObjectValue = 0.0f;
    data->colorRemappingIndex = Property_Mod_StepValue(mod, data->colorRemappingIndex, baseObjectValue, rank);
}
}   // namespace f4m_1403526d0

// @f4 0x140352750
// WeaponProperties::GetfColorRemappingIndex   tesobjectweapbridge.cxx:619
namespace f4m_140352760 {
class TBO_InstanceData
{
public:
    char m_pad[0x100];
    float colorRemappingIndex;  // +0x100
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcolorremappingindex" weapon instance property (the string sits next to it in the property table).
bool GetWeaponColorRemappingIndexProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->colorRemappingIndex);
    return true;
}
}   // namespace f4m_140352760

// @f4 0x1403529e0
// <lambda_9cf8ae9f78a4c0d1319514ed0def7dcf>::operator()   tesobjectweap.cpp:309
namespace f4m_1403529f0 {
// src: reasoned name unknown; kept as the placeholder.

class TESLeveledList {
public:
    bool HasObject(unsigned int auiFormID);
};

// A form: its id, its type and (for leveled lists) the list at +0x68.
struct Form1403529f0 {
    uint8_t unk00[0x14];
    uint32_t uiFormID;
    uint8_t unk18[2];
    uint8_t ucFormType;
    uint8_t unk1b[0x68 - 0x1b];
    TESLeveledList LeveledList;
};

struct FormEntry1403529f0 {
    void* pKey;
    Form1403529f0* pForm;
};

// Skips one form id: stops at that form, or at a leveled list that contains it.
struct ExcludeFilter1403529f0 {
    const uint32_t* puiExcludedID;

    uint32_t lambda_9cf8ae9f_op_call(FormEntry1403529f0* apEntry);
};

uint32_t ExcludeFilter1403529f0::lambda_9cf8ae9f_op_call(FormEntry1403529f0* apEntry)
{
    Form1403529f0* pForm = apEntry->pForm;
    uint32_t uiExcluded = *puiExcludedID;
    if (pForm->uiFormID != uiExcluded && (pForm->ucFormType != 0x38 || !pForm->LeveledList.HasObject(uiExcluded)))
        return 1;
    return 0;
}
}   // namespace f4m_1403529f0

// @f4 0x140352a40
// <lambda_6f21784653a1b39cf7874370a81a1852>::operator()   tesobjectweap.cpp:314
namespace f4m_140352a50 {
uint64_t BGSMod_Container_ForEachPropertyMod(uint64_t, uint64_t);
uint64_t BGSMod_Container_ForEachAttachmentMod(uint64_t, uint64_t);

bool lambda_6f217846_op_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = value101;
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = value251;
    const uint64_t callResult421 = BGSMod_Container_ForEachPropertyMod(arg2 + 0x10, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint32_t>(callResult421) != 1)) {
        localState2 = reinterpret_cast<uintptr_t>(&localState1);
        BGSMod_Container_ForEachAttachmentMod(arg2 + 0x10, reinterpret_cast<uintptr_t>(&localState2));
    }
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value851 = *reinterpret_cast<const uint8_t*>(value751);
    return value851 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140352a50

// @f4 0x140352ad0
// <lambda_fb832080b2847d2d5842650945f27d49>::operator()   tesobjectweap.cpp:316
namespace f4m_140352ae0 {
// src: PDB 1.10.155 (function name, parameters and captures; class, struct, member, method, parameter, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration ENUM_FORM_ID: the enumerator the code uses)
enum ENUM_FORM_ID
{
    LVLI_ID = 0x38
};

class TESForm;

// src: PDB 1.10.155 (class TESForm: iFormID at 0x14, cFormType at 0x1a, the size, 0x20)
class TESForm
{
public:
    unsigned char unknown000[0x14];
    unsigned int iFormID;             // 0x14
    unsigned char unknown018[0x2];
    unsigned char cFormType;          // 0x1a
    unsigned char unknown01B[0x5];
};

// src: PDB 1.10.155 (class TESBoundObject: the base and the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class TESLeveledList: the base gap, the size, 0x30; HasObject is at the shared-map address)
// src: PC_PDB_2019 0x140359dc0 (HasObject)
class TESLeveledList
{
public:
    unsigned char unknown000[0x30];

    bool HasObject(unsigned int aiFormID);
};

// src: PDB 1.10.155 (class TESLevItem: bases TESBoundObject and TESLeveledList, the leveled-list base at 0x68, the size, 0x98)
class TESLevItem : public TESBoundObject, public TESLeveledList
{
};

namespace BGSMod
{
    namespace Property
    {
        // src: PDB 1.10.155 (enumeration TYPE)
        enum TYPE
        {
            T_INT = 0,
            T_FLOAT = 1,
            T_BOOL = 2,
            T_STRING = 3,
            T_FORM = 4,
            T_ENUM = 5,
            T_PAIR = 6,
            T_COUNT = 7
        };

        // src: PDB 1.10.155 (class Mod: the constructor, members at their offsets, the size, 0x10)
        class Mod
        {
        public:
            // src: PDB 1.10.155 (union DATATYPE: the member the code uses, pform, and a gap at the union's size, 0x8)
            union DATATYPE
            {
                TESForm* pform;
                unsigned char unknown000[0x8];
            };

            Mod(unsigned int auiTarget);

            TYPE QType() const { return TYPE(eType); }
            TESForm* QForm() const { return Data.pform; }

            DATATYPE Data;            // 0x00
            unsigned int uiTarget : 11;
            unsigned int eOp : 2;
            unsigned int eType : 3;
            short sStep;              // 0x0c
        };
    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside the outer lambda of WeaponUtils::HasObject: its captures in their order and its call operator)
class lambda_fb832080b2847d2d5842650945f27d49
{
public:
    BSContainer::ForEachResult operator()(const BGSMod::Property::Mod& arMod) const;

    bool& bresult;
    unsigned int& aiFormID;
};

// src: PDB 1.10.155 0x140352ae0 (the lambda's call operator)
BSContainer::ForEachResult lambda_fb832080b2847d2d5842650945f27d49::operator()(const BGSMod::Property::Mod& arMod) const
{
    TESForm* pForm = arMod.QType() == BGSMod::Property::T_FORM ? arMod.QForm() : 0;
    bresult = pForm && (pForm->iFormID == aiFormID || (pForm->cFormType == LVLI_ID && static_cast<TESLevItem*>(pForm)->HasObject(aiFormID)));
    return bresult ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_140352ae0

// @f4 0x140352f50
// <lambda_f4cfbecd6b50c89926aaa3e725d0cecb>::operator()   tesobjectweap.cpp:359
namespace f4m_140352f60 {
// Search functor: stores a_item in the result slot when it matches the key's ID (null otherwise) and returns 1 to
// keep searching while nothing has been found.

struct Item
{
	bool WeaponUtils_HasObject(uint32_t a_id);
};

struct Key
{
	uint64_t unk00;  // 00
	uint32_t unk08;  // 08
	uint32_t unk0C;  // 0C
	uint32_t unk10;  // 10
	uint32_t id;     // 14
};

struct FindItemFunctor
{
	uint32_t lambda_f4cfbecd_op_call(Item* a_item);  // 1 = continue

	Item** result;  // 00
	Key* key;       // 08
};

uint32_t FindItemFunctor::lambda_f4cfbecd_op_call(Item* a_item)
{
	*result = a_item->WeaponUtils_HasObject(key->id) ? a_item : 0;
	return *result == 0;
}
}   // namespace f4m_140352f60

// @f4 0x140352fa0
// WeaponUtils::`anonymous namespace'::GetAnyKeywordInjured   tesobjectweap.cpp:471
namespace f4m_140352fb0 {
void BSTArray_ForEach_2(void* apThis, bool** appResult);

bool WeaponUtils_GetAnyKeywordInjured(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSTArray_ForEach_2(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_140352fb0

// @f4 0x140352fe0
// <lambda_ebd8bfbee89b6f905973a5dfb216854f>::operator()   tesobjectweap.cpp:474
namespace f4m_140352ff0 {
// src: PC_PDB_2019 0x140352ff0
class BGSKeyword {
public:
    enum KeywordType { WeaponType = 17 };
    bool IsType(KeywordType) const;
};
struct Visitor { unsigned char& found; };
enum VisitResult { Stop,Continue };
VisitResult lambda_ebd8bfbe_op_call(Visitor* visit,const BGSKeyword* keyword) {
    unsigned hasType = (keyword && keyword->IsType(BGSKeyword::WeaponType)) ? 1u : 0u;
    visit->found = static_cast<unsigned char>(hasType);
    return static_cast<VisitResult>(visit->found == 0);
}
}   // namespace f4m_140352ff0

// @f4 0x140353050
// <lambda_be64ae6f12ee87e8991bbd251f786bb4>::operator()   tesobjectweap.cpp:520
namespace f4m_140353060 {
class TESForm {
public:
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct FormScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class FormTable;

void BSTArray_Add(FormScrapArray* list, TESForm* form);
void BGSAnimationSubGraphDataSingleton_ForEachDataOfRace(FormTable* table, uint32_t formID, void* value);

extern FormTable* DAT_1458ced70;

struct FormVisitor {
    FormScrapArray* list;
    void* value;

    int lambda_be64ae6f_op_call(TESForm* form);
};

// Collects forms of type 0x11 into the scratch list, files them in the table and clears the list again.
int FormVisitor::lambda_be64ae6f_op_call(TESForm* form)
{
    if (form && form->formType == 0x11) {
        BSTArray_Add(list, form);
        BGSAnimationSubGraphDataSingleton_ForEachDataOfRace(DAT_1458ced70, form->formID, value);
        list->Clear();
    }
    return 1;
}
}   // namespace f4m_140353060

// @f4 0x1403533a0
// <lambda_8c043d9193f81a921979c7ae59cfeb7c>::operator()   tesobjectweap.cpp:546
namespace f4m_1403533b0 {
// Looks up/inserts a key using the seed stored in the holder object.
bool WeaponUtils_HasObject(void* key, unsigned int seed);

// +0x14 dword is the only field this function reads.
struct Inner_1403533b0
{
    void* unk00;          // +0x00
    void* unk08;          // +0x08
    unsigned int unk10;   // +0x10
    unsigned int seed14;  // +0x14
};

// Holds a pointer to the inner object.
struct Holder_1403533b0
{
    Inner_1403533b0* inner; // +0x00
};

// Container view: a result slot and the holder.
struct Self_1403533b0
{
    void** dst;                  // +0x00
    Holder_1403533b0* holder;    // +0x08
};

int lambda_8c043d91_op_call(Self_1403533b0* self, void* key)
{
    unsigned int seed = self->holder->inner->seed14;
    bool ok = WeaponUtils_HasObject(key, seed);

    self->dst[0] = ok ? key : 0;
    return self->dst[0] == 0;
}
}   // namespace f4m_1403533b0

// @f4 0x140353420
// <lambda_ea9bc667c51182e4de43315833dfad0c>::operator()   tesobjectweap.cpp:561
namespace f4m_140353430 {
struct SubgraphIdentifier;  // src: PC_PDB_2019 0x14035af70

// src: PC_PDB_2019 0x14035af70
template <class Key, class Value, class Entry, class Allocator, int Capacity, int Policy>
struct BSTBTreePolicy
{
    bool SetAtIfNotPresentImpl(const Key& key, const Value& value);
};

template <class Value>
struct BSTScrapSet
{
    struct Entry;
};

struct BSTObjectArenaScrapAlloc;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                       BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>
    SubgraphIdentifierTree;  // src: reasoned name for the insertion target

struct SubgraphInsertionCapture  // src: reasoned name for the lambda captures
{
    bool* insertedAny;
    SubgraphIdentifierTree* identifiers;
};

// src: PC_PDB_2019 0x140353430
int lambda_ea9bc667_op_call(const SubgraphInsertionCapture& captures, const SubgraphIdentifier& arIdentifier)
{
    *captures.insertedAny =
        captures.identifiers->SetAtIfNotPresentImpl(arIdentifier, arIdentifier) || *captures.insertedAny;
    return 1;
}
}   // namespace f4m_140353430

// @f4 0x140353480
// <lambda_addf6805ae2fdb8479e250642c179e3e>::operator()   tesobjectweap.cpp:1065
namespace f4m_140353490 {
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis(); // +0x08
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* IsFadeNode(); // +0x30

    long refCount; // +0x08
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk10[0x128 - 0x10];
    NiAVObject** children; // 0x128
    uint16_t capacity;     // 0x130
    uint16_t count;        // 0x132

    template <class Func>
    inline int ForEachChild(const Func& func)
    {
        int status = 1;
        for (uint32_t i = 0; status == 1 && i < count; ++i)
        {
            NiAVObject* child = children[i];
            if (child)
            {
                status = func(child);
            }
        }
        return status;
    }
};

struct NiPointerNode
{
    NiNode* ptr;

    void Assign(NiNode* next)
    {
        NiNode* old = ptr;
        if (old != next)
        {
            if (next)
            {
                _InterlockedIncrement(&next->refCount);
            }
            ptr = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }
};

struct FindFadeNodeFunctor
{
    NiPointerNode* outNode;

    int lambda_addf6805_op_call(NiNode* apNode) const;
};

int FindFadeNodeFunctor::lambda_addf6805_op_call(NiNode* apNode) const
{
    if (apNode)
    {
        bool hasFadeNodeChild = false;
        apNode->ForEachChild([&hasFadeNodeChild](NiAVObject* child) -> int
        {
            if (child->IsFadeNode())
            {
                hasFadeNodeChild = true;
                return 0;
            }
            return 1;
        });
        if (hasFadeNodeChild)
        {
            return 0;
        }
    }
    outNode->Assign(apNode);
    return 1;
}
}   // namespace f4m_140353490

// @f4 0x140353560
// <lambda_de1f74ccb165044943ffa34ba926fa39>::operator()   tesobjectweap.cpp:1071
namespace f4m_140353570 {
// src: reasoned — stops iteration when the object's virtual query finds a
// value.
uint32_t StopWhenObjectHasValue(bool **found, void *object) {
  typedef void *(*Query)(void *);
  Query *methods = *static_cast<Query **>(object);
  if (methods[6](object)) {
    **found = true;
    return 0;
  }
  return 1;
}
}   // namespace f4m_140353570

// @f4 0x1403537b0
// <lambda_17f8f1b3d0dcfa383457c266680a240b>::operator()   tesobjectweap.cpp:2300
namespace f4m_1403537c0 {
// src: PDB 1.10.155  vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.
extern const unsigned char DAT_142c49db8[];

// src: PDB 1.10.155  BGSEquipSlot::UsesSlot.
extern bool BGSEquipSlot_UsesSlot(void* aSlot, const void* aOtherSlot, bool aCheckBoth);

// Component of a form that exposes the equip slot.  src: PDB 1.10.155
struct EquipSlotComponent
{
    virtual void unused0() {}
    virtual void unused1() {}
    virtual void unused2() {}
    virtual void unused3() {}
    virtual void unused4() {}
    virtual void unused5() {}
    virtual void unused6() {}
    virtual void* getEquipSlot(__int64 aDefault) { return nullptr; }
};

// Layout of the form as used by this predicate.  src: PDB 1.10.155
struct TestedForm
{
    char reserved0[0xF0];
    EquipSlotComponent equipSlot;       // +0xF0
    char reserved1[0x1E8];
    void* matchedDestructor;            // +0x2E0
};

// The array whose elements are TESForm pointers.  src: PDB 1.10.155
struct FormArray
{
    void* allocatorData;                // +0x00
    void** elements;                    // +0x08
    uint32_t capacity;                  // +0x10
    char reserved[0x4];
    BSTArrayBase base;                  // +0x18
};

// The array allocator functor passed by reference to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor
{
    const void* vftable;
    FormArray* allocator;
};

// Captures of the predicate lambda.  src: PDB 1.10.155
struct PredicateCaptures
{
    void** matchedFormDestructor;       // +0x00
    void** sourceFilesElements;         // +0x08
    TestedForm** foundForm;             // +0x10
    FormArray** targetArray;            // +0x18
    TestedForm** firstMismatch;         // +0x20
};

// <lambda_17f8f1b3d0dcfa383457c266680a240b>::operator()  // src: PDB 1.10.155
int lambda_17f8f1b3_op_call(PredicateCaptures* self, TestedForm* apForm)
{
    void* expectedDestructor = *self->matchedFormDestructor;
    if (apForm->matchedDestructor == expectedDestructor)
    {
        void* equipSlot = apForm->equipSlot.getEquipSlot(0);
        void* sourceElements = *self->sourceFilesElements;
        if (sourceElements == nullptr ||
            (equipSlot != nullptr && BGSEquipSlot_UsesSlot(equipSlot, sourceElements, true)))
        {
            *self->foundForm = apForm;
            FormArray* array = *self->targetArray;
            if (array != nullptr)
            {
                uint32_t count = array->capacity;
                AllocatorFunctor functor;
                functor.vftable = DAT_142c49db8;
                functor.allocator = array;
                uint32_t index = array->base.AddUninitialized(
                    reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, 8);
                if (index != (uint32_t)-1)
                {
                    void** destination = array->elements + index;
                    if (destination != nullptr)
                        *destination = apForm;
                }
            }
        }
        else
        {
            if (*self->firstMismatch == nullptr)
                *self->firstMismatch = apForm;
        }
    }
    return *self->foundForm == nullptr || *self->targetArray != nullptr;
}
}   // namespace f4m_1403537c0

// @f4 0x1403538d0
// <lambda_d3dcc05097b6353b366b2e9bbaa480d5>::operator()   tesobjectweap.cpp:2529
namespace f4m_1403538e0 {
namespace BSContainer
{
// src: PDB 1.10.155
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};
}

namespace BSVisit
{
// src: PDB 1.10.155
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
};
}

// NiObjectNET: base class of scene-graph objects holding extra data  // src: PC_PDB_2019
class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arName) const;   // 0x141b97a10
};

// NiAVObject: scene-graph object  // src: PC_PDB_2019
class NiAVObject : public NiObjectNET
{
};

typedef BSTSmartPointer<::BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> ConnectPointParentPtr;

// <lambda_29ed50abf55c93a13eeecc69e36f3717>::operator()  // src: PC_PDB_2019 0x1403539d0
BSContainer::ForEachResult lambda_29ed50ab_op_call(const void* apFunctor, const ConnectPointParentPtr* apParent);

// Extra-data key for connect-point parents ("CPA")  // src: reasoned
extern BSFixedString BSConnectPoint_Parents_TagS;

namespace BSConnectPoint
{
// BSConnectPoint::Parents: connect-point parent array stored as NiExtraData  // src: PC_PDB_2019
class Parents : public NiExtraData
{
public:
    BSTArray<ConnectPointParentPtr, BSTArrayHeapAllocator> kParents;   // 0x18
};

// Visits every connect-point parent attached to apNode using a local copy of the functor.  // src: PC_PDB_2019 0x140356380
template <class Functor>
bool ForEachParent(NiAVObject* apNode, const Functor& arFunctor)
{
    if (apNode != nullptr)
    {
        Parents* pParents = static_cast<Parents*>(apNode->GetExtraData(BSConnectPoint_Parents_TagS));
        if (pParents != nullptr)
        {
            Functor kFunctor = arFunctor;
            ConnectPointParentPtr* pParent;
            if (pParents->kParents.size == 0)
                pParent = nullptr;
            else
                pParent = static_cast<ConnectPointParentPtr*>(pParents->kParents.data);
            ConnectPointParentPtr* pParentEnd;
            if (pParents->kParents.size == 0)
                pParentEnd = nullptr;
            else
                pParentEnd = static_cast<ConnectPointParentPtr*>(pParents->kParents.data) + pParents->kParents.size;
            for (; pParent != pParentEnd; ++pParent)
            {
                if (lambda_29ed50ab_op_call(&kFunctor, pParent) != BSContainer::kContinue)
                    break;
            }
            return true;
        }
    }
    return false;
}
}

// src: PC_PDB_2019 0x1403538e0
class lambda_d3dcc05097b6353b366b2e9bbaa480d5
{
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apNode) const;

    bool* pbFound;          // 0x00
    NiPoint3* pkPosition;   // 0x08
    NiMatrix3* pkRotation;  // 0x10
};

// Visits a weapon-model node and scans its connect-point parents for the shell-casing parent.  // src: PC_PDB_2019 0x1403538e0
BSVisit::BSVisitControl lambda_d3dcc05097b6353b366b2e9bbaa480d5::operator()(NiAVObject* apNode) const
{
    if (apNode != nullptr)
    {
        // Q14: capture &apNode and the three outer closure pointers in a C++11 lambda matching
        // <lambda_29ed50abf55c93a13eeecc69e36f3717>'s layout so &apNode stays live in r15 across GetExtraData.
        bool* pbIsFound = pbFound;
        NiPoint3* pkOutPosition = pkPosition;
        NiMatrix3* pkOutRotation = pkRotation;
        BSConnectPoint::ForEachParent(
            apNode,
            [&apNode, pbIsFound, pkOutPosition, pkOutRotation](const ConnectPointParentPtr&) -> BSContainer::ForEachResult
            {
                return BSContainer::kContinue;
            });
    }
    return *pbFound ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace f4m_1403538e0

// @f4 0x140353bf0
// FindBoneIndex   tesobjectweap.cpp:2654
namespace f4m_140353c00 {
struct IndexQueryCapture {
  int32_t *result;
  void *owner;
  void *context;
};
extern void BSFlattenedBoneTree_ForEachChild(void *owner, const void *key,
                          const IndexQueryCapture *capture);
// src: reasoned — runs an indexed lookup with a not-found sentinel and captured
// context.
int32_t FindIndexWithContext(void *owner, const void *key, void *context) {
  int32_t result = -1;
  IndexQueryCapture capture = {&result, owner, context};
  BSFlattenedBoneTree_ForEachChild(owner, key, &capture);
  return result;
}
}   // namespace f4m_140353c00

// @f4 0x140353c50
// <lambda_78d495c713371e22fe6667e5cdbf1d53>::operator()   tesobjectweap.cpp:2658
namespace f4m_140353c60 {
// src: reasoned name. Search step over an owner's 0xa0-byte entries: when the entry at index has the wanted key the
// index is the result, otherwise a nested search starting at that entry (BSFlattenedBoneTree_ForEachChild) fills it (-1 if none).
// Returns true to keep searching while nothing was found.

struct SearchEntry
{
    char unk00[0x90];
    void* key;             // 90
    char unk98[0xa0 - 0x98];
};

struct SearchOwner
{
    char unk000[0x148];
    SearchEntry* entries;  // 148
};

struct NestedSearchArgs
{
    int32_t* result;
    SearchOwner* owner;
    void* const* key;
};

void BSFlattenedBoneTree_ForEachChild(SearchOwner* owner, int32_t index, NestedSearchArgs* args);

struct FindKeyedEntryFunctor
{
    int32_t* result;
    SearchOwner* owner;
    void* const* key;

    bool operator()(void* unused, int32_t index);
};

bool FindKeyedEntryFunctor::operator()(void* unused, int32_t index)
{
    if (owner->entries[index].key != *key) {
        int32_t found = -1;
        NestedSearchArgs args = { &found, owner, key };
        BSFlattenedBoneTree_ForEachChild(owner, index, &args);
        index = found;
    }
    *result = index;
    return *result < 0;
}
}   // namespace f4m_140353c60

// @f4 0x140353ce0
// <lambda_dcb01f6320720cf928ab0530f5a2c5a7>::operator()   tesobjectweap.cpp:3687
namespace f4m_140353cf0 {
struct Obj { void* f0; };
uint16_t BGSKeyword_GetIndexForTypedKeyword(void* b, int kind);
void BSTArray_Add_4(void* slot, void* b);
// Forwards b to the slot when its kind query returns a valid token.
int lambda_dcb01f63_op_call(Obj* a, void* b)
{
    if (b) {
        uint16_t r = BGSKeyword_GetIndexForTypedKeyword(b, 6);
        if (r != 0xffff)
            BSTArray_Add_4(a->f0, b);
    }
    return 1;
}
}   // namespace f4m_140353cf0

// @f4 0x140353d40
// <lambda_ce02c7b6e7b9767f1869cc9c82dda0a1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140353d50 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ce02c7b6_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140353d50

// @f4 0x140353dc0
// <lambda_d376db1abd9b6769d0f4f5068ee76bc9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140353dd0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d376db1a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140353dd0

// @f4 0x140353e40
// <lambda_3f3880f50f995da467da8f86dd29e3f8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140353e50 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3f3880f5_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140353e50

// @f4 0x140353ed0
// <lambda_e1763dd991c89e810d63715287a7ea8b>::operator()   bgsmod_bridge.h:107
namespace f4m_140353ee0 {
struct Dispatch
{
    void** unknown000;
    void** unknown008;
};

struct Source
{
    uint8_t unknown000[0xc2];
    uint8_t unknown0c2;
};

struct Entry
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

typedef void (*Handler)(void*, Entry*, void*, void*);

extern Handler Property_Bridge_PropertyA[];

int lambda_e1763dd9_op_call(Dispatch* object, Source* source, Entry* entry, void* context)
{
    if (source != NULL)
    {
        uint8_t flag = source->unknown0c2;
        if (flag != 0)
        {
            if (flag != 0x2b)
                return 1;
        }
    }

    uint32_t kind = entry->unknown008 & 0x7ff;
    if (kind >= 0x5f)
        return 1;

    uint64_t index = kind;
    Handler handler = Property_Bridge_PropertyA[index * 6];
    if (handler == NULL)
        return 1;

    handler(*object->unknown000, entry, *object->unknown008, context);
    return 1;
}
}   // namespace f4m_140353ee0

// @f4 0x140353f80
// <lambda_8e7a55f0c6db181198293c633daa7896>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140353f90 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8e7a55f0_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140353f90

// @f4 0x140353fa0
// <lambda_8e7a55f0c6db181198293c633daa7896>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140353fb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8e7a55f0(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140353fb0

// @f4 0x140353ff0
// <lambda_810f933c14a63bdce15ad02854dc9ea0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140354000 {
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

bool lambda_810f933c_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140354000

// @f4 0x140354040
// <lambda_810f933c14a63bdce15ad02854dc9ea0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140354050 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_810f933c(ManagedObject* const& object)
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
}   // namespace f4m_140354050

// @f4 0x1403540a0
// <lambda_7673480f92f06a4aa50dbf76783378ed>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403540b0 {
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

bool lambda_7673480f_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403540b0

// @f4 0x1403540f0
// <lambda_7673480f92f06a4aa50dbf76783378ed>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140354100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7673480f(ManagedObject* const& object)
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
}   // namespace f4m_140354100

// @f4 0x140354170
// <lambda_ad2dd58e845bc41570e89c5843d4ec50>::operator()   aiprocess.h:1441
namespace f4m_140354180 {
class TESForm;
class FormEntryArray;

struct FormEntry140354180 {
    TESForm* form;
};

struct FormTypeCollector140354180 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add_2(FormEntryArray* output, const FormEntry140354180* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140354180(FormTypeCollector140354180* collector, const FormEntry140354180& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add_2(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140354180

// @f4 0x1403541b0
// <lambda_0ab7c7510accb1175a1c1ab9e28cc8c2>::operator()   aiprocess.h:1453
namespace f4m_1403541c0 {
void BSTArray_Add_3(void* apArg1);

int lambda_0ab7c751_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_1403541c0

// @f4 0x140354230
// <lambda_c1c4039a14c30ded4ec0dbb9f28aa2c5>::operator()   bgsmod_container.h:329
namespace f4m_140354240 {
extern "C" int BGSMod_Container_ForEachPropertyMod(void* p, void* v);
extern "C" void BGSMod_Container_ForEachAttachmentMod(void* p, void* out);

struct Self140354240 { void* f00; };
struct Other140354240 { void* unused; };

void lambda_c1c4039a_op_call(Self140354240* self, Other140354240* other)
{
    void* v = self->f00;
    void* p = (char*)other + 0x88;
    if (BGSMod_Container_ForEachPropertyMod(p, v) == 1) {
        void* local = v;
        BGSMod_Container_ForEachAttachmentMod(p, &local);
    }
}
}   // namespace f4m_140354240

// @f4 0x1403542f0
// <lambda_62943b9fc8038042c097969330902c84>::operator()   bgsobjectinstanceextra.h:212
namespace f4m_140354300 {
// The object being acted on, with its type byte.
struct Target
{
    unsigned char pad[0xc2];
    unsigned char type;   // 0xc2
};

// The two pointers handed to the registered handler.
struct Arguments
{
    void** first;         // 0x00
    void** second;        // 0x08
};

// The event data: flags select the handler.
struct Event
{
    unsigned char pad08[8];
    uint32_t flags;       // 0x08
};

// One handler slot: the function pointer and its data.
struct HandlerEntry
{
    void* handler;        // 0x00
    unsigned char pad08[0x28];
};

// The dispatcher state.
struct Dispatcher
{
    int32_t* type;        // 0x00
    bool* firstFlag;      // 0x08
    bool* secondFlag;     // 0x10
    Arguments* arguments; // 0x18
    void** object;        // 0x20
    bool* thirdFlag;      // 0x28
};

typedef void (*Handler)(void* first, void* event, void* second, bool flag);

extern "C" unsigned char Property_Bridge_PropertyA[];

// Dispatches the event to the handler registered for its type.
extern "C" int32_t lambda_62943b9f_op_call(Dispatcher* self, Event* event)
{
    if (*self->type != 3)
    {
        uint32_t selection = (event->flags >> 0xb) & 3;
        if (selection == 1)
            *self->firstFlag = true;
        else if (selection == 2)
            *self->secondFlag = true;
    }

    if (*self->type == 3 || ((event->flags >> 0xb) & 3) == (uint32_t)*self->type)
    {
        bool flag = *self->thirdFlag;
        Target* target = (Target*)*self->object;
        Arguments* arguments = self->arguments;
        if (target == 0 || target->type == 0 || target->type == 0x2b)
        {
            uint32_t index = event->flags & 0x7ff;
            if (index < 0x5f)
            {
                Handler handler = (Handler)((HandlerEntry*)Property_Bridge_PropertyA)[index].handler;
                if (handler != 0)
                    handler(*arguments->first, event, *arguments->second, flag);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140354300

// @f4 0x140354490
// <lambda_097ce7c257488da9d1acf50075aec72a>::operator()   bgsobjectinstanceextra.h:289
namespace f4m_1403544a0 {
extern "C" void BGSMod_Container_ForEachPropertyMod_2(void* self, void* param);

struct FUN_140333ab0_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t lambda_097ce7c2_op_call(FUN_140333ab0_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    BGSMod_Container_ForEachPropertyMod_2(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace f4m_1403544a0

// @f4 0x140354520
// <lambda_249f2ae0969026b99afe1eb4ef8fe9a1>::operator()   aiprocess.h:1441
namespace f4m_140354530 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_3(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_249f2ae0_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_3(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140354530

// @f4 0x140354620
// <lambda_78aefcec113c589649d22438cb511a77>::operator()   bgsobjectinstanceextra.h:190
namespace f4m_140354630 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_2(WorkSection* section, void* context);

int lambda_78aefcec_op_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod_2(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140354630

// @f4 0x1403546c0
// <lambda_9134dd72b4442afb103d95cb509f1e2c>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1403546d0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_8da482c9_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_8da482c9_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_9134dd72_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_9134dd72_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1403546d0

// @f4 0x140354740
// <lambda_30344ac8c300fde5b3447e7c2cab5250>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140354750 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int lambda_78aefcec_op_call(void* object, void* found, uint32_t* source);

int lambda_30344ac8_op_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return lambda_78aefcec_op_call(*object, found, source);
    return 1;
}
}   // namespace f4m_140354750

// @f4 0x140354bc0
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESObjectWEAP *>   bstarray.inl:629
namespace f4m_140354bd0 {
// The interface forms implement when they hold keywords.
class IKeywordFormBase {
public:
    int unk00;
};

// The fields of a weapon before its keyword component (0x158 bytes in the 2019 layout).
class TESObjectWEAPPrefix {
public:
    int unk000;
    char unk004[0x154];
};

// A weapon; its keyword interface object is the second base, at 0x158.
class TESObjectWEAP : public TESObjectWEAPPrefix, public IKeywordFormBase {
};

// The engine's dynamic array over a scrap allocator.
template <class T, class Alloc>
class BSTArray {
public:
    Alloc allocator;
    BSTArrayBase base;

    template <class U>
    unsigned int Add(U* aP0);
};

template <class T, class Alloc>
template <class U>
unsigned int BSTArray<T, Alloc>::Add(U* aP0) {
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<Alloc>(&allocator),
                                           allocator.capacity, sizeof(T));
    if (index != static_cast<uint32_t>(-1)) {
        T* p = &static_cast<T*>(allocator.data)[index];
        if (p)
            *p = aP0;
    }
    return index;
}

// src: PC_PDB_2019 0x140354bd0
template unsigned int BSTArray<IKeywordFormBase const*, BSScrapArrayAllocator>::Add<TESObjectWEAP>(TESObjectWEAP* aP0);
}   // namespace f4m_140354bd0

// @f4 0x140354c40
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESRace *>   bstarray.inl:629
namespace f4m_140354c50 {
// Vtable of the scrap-array allocator functor.
extern const unsigned char DAT_142c49db8[];

// The keyword-form interface of a form.  src: PDB 1.10.155
class IKeywordFormBase {
public:
    void* vftable;
};

namespace {

// Scrap-heap based array allocator.  src: PDB 1.10.155
struct ScrapHeap;

// Array of keyword-form pointers with a scrap-heap allocator.  src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase {
};

// Stored vtable pointer and owner of an allocator functor.
struct AllocatorFunctorStorage {
    const void* vftable;
    KeywordFormArray* allocator;
};

}  // namespace

// The form header and the keyword-form component of a race form.  src: PDB 1.10.155
struct TESForm {
    char pad00[0x80];
};

struct BGSKeywordForm : TESForm, IKeywordFormBase {
};

class TESRace : public BGSKeywordForm {
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESRace *>  src: PDB 1.10.155
uint32_t BSTArray_Add(KeywordFormArray* this_, TESRace* apItem)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c49db8;
    arFunctor.allocator = this_;
    uint32_t uiAllocSize = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), uiAllocSize, 8);
    if (index != 0xFFFFFFFFu) {
        IKeywordFormBase const** slot =
            reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
        if (slot != nullptr)
            *slot = apItem;
    }
    return index;
}
}   // namespace f4m_140354c50

// @f4 0x140354cc0
// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> > >   bstarray.inl:629
namespace f4m_140354cd0 {
// addr: 0x140354cd0
// src: RTTI BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable, reasoned from disassembly

class BSScrapArrayAllocator;

struct BSHandleRefObject140354cd0
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;  // 0x08
};

struct TESForm140354cd0
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

struct Projectile140354cd0 : public TESForm140354cd0, public BSHandleRefObject140354cd0
{
};

struct ProjectileSmartPtr140354cd0
{
    Projectile140354cd0* m_pObject;
};

struct ProjectileArray140354cd0
{
    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...> >
uint32_t BSTArray_Add_5(ProjectileArray140354cd0* arr, ProjectileSmartPtr140354cd0* item)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        Projectile140354cd0* tmp = item->m_pObject;
        if (tmp)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
        Projectile140354cd0** element = reinterpret_cast<Projectile140354cd0**>(arr->data) + index;
        if (element)
        {
            *element = tmp;
            if (tmp)
                _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
            *element = tmp;
        }
        if (tmp)
        {
            BSHandleRefObject140354cd0* ref = tmp;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    if (item->m_pObject)
    {
        BSHandleRefObject140354cd0* ref = item->m_pObject;
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return index;
}
}   // namespace f4m_140354cd0

// @f4 0x140354d90
// BGSMod::Property::Mod::Apply<unsigned char>   bgsmod_property.h:176
namespace f4m_140354da0 {
uint8_t Property_Mod_StepValue_2(void* context, uint8_t a, uint8_t b);

void Property_Mod_Apply(void* context, uint8_t* a, const uint8_t* b)
{
    *a = Property_Mod_StepValue_2(context, *a, *b);
}
}   // namespace f4m_140354da0

// @f4 0x140354db0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:606
namespace f4m_140354dc0 {
struct ScatterEntry_140354dc0 {
    uint32_t key;
    uint32_t val;
    ScatterEntry_140354dc0* next;
};

struct OutFunctor_140354dc0 {
    uint32_t* outVal;
};

struct ScatterTable_140354dc0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_140354dc0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140354dc0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140354dc0& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140354dc0
bool ScatterTable_140354dc0::ConditionalRemoveAt(ScatterEntry_140354dc0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140354dc0& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140354dc0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry_140354dc0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry_140354dc0* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_140354dc0), next, sizeof(ScatterEntry_140354dc0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140354dc0

// @f4 0x140354fe0
// Find<BSTEventSink<WeaponFiredEvent> *,ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *,BSTEventSink<WeaponFiredEvent> *>,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:197
namespace f4m_140354ff0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, uint32_t start, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140354ff0

// @f4 0x140355030
// Find<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:220
namespace f4m_140355040 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140355040

// @f4 0x140355080
// BGSMod::Container::ForAllPropertyMods<<lambda_fb832080b2847d2d5842650945f27d49> >   bgsmod_container.h:325
namespace f4m_140355090 {
uint64_t BGSMod_Container_ForEachPropertyMod();
uint64_t BGSMod_Container_ForEachAttachmentMod(uint64_t, uint64_t);

uint64_t BGSMod_Container_ForAllPropertyMods(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = BGSMod_Container_ForEachPropertyMod();
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = BGSMod_Container_ForEachAttachmentMod(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140355090

// @f4 0x1403550c0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_37f12461d298c280b859a087bc3b2ac4> >   bstarray.h:712
namespace f4m_1403550d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_29ed50ab_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_29ed50ab_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403550d0

// @f4 0x1403553e0
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_8da482c9e285014cd60d4ffe40c2dda6> >   bgsobjectinstanceextra.h:175
namespace f4m_1403553f0 {
struct Target_1403553f0;
struct Object_1403553f0;

// The arguments handed to the visitor.
struct Arguments_1403553f0
{
    bool*             flag;   // 0x00
    Object_1403553f0* object; // 0x08
};

void BGSObjectInstanceExtra_ForEachModIndexData(Target_1403553f0* target, Arguments_1403553f0** arguments);

// Visits the target with the object and the flag.
void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(Target_1403553f0* target, Object_1403553f0* object, bool flag)
{
    Arguments_1403553f0 arguments;
    arguments.flag = &flag;
    arguments.object = object;
    Arguments_1403553f0* pointer = &arguments;
    BGSObjectInstanceExtra_ForEachModIndexData(target, &pointer);
}
}   // namespace f4m_1403553f0

// @f4 0x140355410
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_097ce7c257488da9d1acf50075aec72a> >   bgsobjectinstanceextra.h:188
namespace f4m_140355420 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_140355420

// @f4 0x140355440
// BGSMod::Container::ForEachAttachmentMod<<lambda_c1c4039a14c30ded4ec0dbb9f28aa2c5> >   bgsmod_container.h:221
namespace f4m_140355450 {
class BGSMod;

// Header of one packed section: 24-bit byte size, 8-bit section type (0xFF ends the table).
struct SectionHeader
{
    uint32_t size : 24;
    uint32_t type : 8;
};

// One attachment: the mod attached at this point.
struct AttachmentRecord
{
    BGSMod* mod;
    uint64_t unk08;
};

struct AttachmentRange
{
    AttachmentRange(AttachmentRecord* r, uint32_t n) : records(r), count(n) {}

    AttachmentRecord* records;
    uint32_t count;
};

// The visitor passed down the attachment tree (one captured pointer).
struct ModVisitor
{
    void* capture;
};

struct ModContainer
{
    uint8_t* data;          // 00
    uint32_t headerOffset;  // 08

    AttachmentRange GetAttachments() const
    {
        const uint8_t* base = data;
        if (base)
        {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + headerOffset);
            if (header)
            {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i)
                {
                    uint8_t type = header->type;
                    if (type == 0)
                        return AttachmentRange(reinterpret_cast<AttachmentRecord*>(data + offset), header->size / 16);
                    if (type == 0xFF)
                        break;
                    offset += header->size;
                    ++header;
                }
            }
        }
        return AttachmentRange(0, 0);
    }

    int BGSMod_Container_ForEachPropertyMod(ModVisitor visitor);
    int BGSMod_Container_ForEachAttachmentMod(const ModVisitor& visitor);
};

class BGSMod
{
public:
    uint8_t unk00[0x88];
    ModContainer container;     // 88
};

int ModContainer::BGSMod_Container_ForEachAttachmentMod(const ModVisitor& visitor)
{
    AttachmentRange range = GetAttachments();
    int result = 1;
    for (uint32_t i = 0; result == 1 && i < range.count; ++i)
    {
        BGSMod* mod = range.records[i].mod;
        if (mod)
        {
            void* capture = visitor.capture;
            ModContainer& child = mod->container;
            ModVisitor first = { capture };
            result = child.BGSMod_Container_ForEachPropertyMod(first);
            if (result == 1)
            {
                ModVisitor copy = { capture };
                result = child.BGSMod_Container_ForEachAttachmentMod(copy);
            }
        }
    }
    return result;
}
}   // namespace f4m_140355450

// @f4 0x140355530
// BGSEquipSlot::ForEachBaseSlot<<lambda_ecbb2f29b1fa24d63b37c88a8bfe3a1f>,<lambda_2529ba10e1288eeb20aca7d82d68566e> >   bgsequipslot.h:126
namespace f4m_140355540 {
struct ArrayAllocator // src: reasoned
{
    void* data;
    uint32_t capacity;
};

template <class T>
struct ArrayContainer : ArrayAllocator // src: reasoned
{
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    T* begin() const
    {
        return empty() ? nullptr : static_cast<T*>( data );
    }

    T* end() const
    {
        return empty() ? nullptr : ( static_cast<T*>( data ) + size );
    }
};

struct ConditionNode // src: reasoned
{
    uint64_t unk00[4];
    ArrayContainer<ConditionNode*> children;
    uint32_t flags;
    uint32_t unk3C;
    void* target;

    bool IsEnabled() const
    {
        return ( ( flags >> 1 ) & 1 ) == 0;
    }

    int BGSEquipSlot_ForEachBaseSlot( void* arg2, void*** arg3 );
};

int ConditionNode::BGSEquipSlot_ForEachBaseSlot( void* arg2, void*** arg3 )
{
    if ( !children.empty() )
    {
        if ( IsEnabled() )
        {
            int status = 1;
            ConditionNode** it = children.begin();
            ConditionNode** last = children.end();
            while ( it != last )
            {
                status = ( *it )->BGSEquipSlot_ForEachBaseSlot( arg2, arg3 );
                if ( status != 1 )
                {
                    break;
                }
                ++it;
            }
            return status;
        }
        return 1;
    }
    return ( target != **arg3 ) ? 1 : 0;
}
}   // namespace f4m_140355540

// @f4 0x140355600
// BSFlattenedBoneTree::ForEachChild<<lambda_78d495c713371e22fe6667e5cdbf1d53> >   bsflattenedbonetree.h:353
namespace f4m_140355610 {
namespace BSContainer {
enum ForEachResult : int { Stop, Continue };
}

class NiNode;
template<> class NiPointer<NiNode> {
public:
    NiNode* m_pObject;
};
class BSFlattenedBoneTree {
public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };

    char nodeState[0x140];
    int iBoneCount, iExpandedBoneCount;
    FlattenedBone* pBoneA;

    template<class F>
    BSContainer::ForEachResult ForEachChild(int aBoneIndex, const F& arFunctor) const;
};

// The callback captures an output index, the tree to search, and the requested bone name.
struct FindNamedBone {
    int& result;
    const BSFlattenedBoneTree* tree;
    const BSFixedString& name;
    BSContainer::ForEachResult operator()(int child) const;
};

template<> BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int, const FindNamedBone&) const;

static __forceinline int FindDescendant(const BSFlattenedBoneTree* tree, int child, const BSFixedString& name) {
    if (tree->pBoneA[child].Name.pData == name.pData)
        return child;
    int found = -1;
    FindNamedBone search = {found, tree, name};
    tree->ForEachChild(child, search);
    return found;
}

__forceinline BSContainer::ForEachResult FindNamedBone::operator()(int child) const {
    result = FindDescendant(tree, child, name);
    return result < 0 ? BSContainer::Continue : BSContainer::Stop;
}

// src: PC_PDB_2019 0x140355610
template<> BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const FindNamedBone& arFunctor) const {
    const FlattenedBone& parent = pBoneA[aBoneIndex];
    int count = parent.uiChildCount;
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (count) {
        short child = parent.iFirstChild;
        for (int i = 0; i < count; ++i) {
            const FlattenedBone& bone = pBoneA[child];
            result = arFunctor(child);
            if (result == BSContainer::Stop)
                break;
            child = bone.iNextSibling;
        }
    }
    return result;
}
}   // namespace f4m_140355610

// @f4 0x140355720
// NiNode::ForEachChild<<lambda_de1f74ccb165044943ffa34ba926fa39> >   ninode.inl:64
namespace f4m_140355730 {
struct Component;
struct ComponentValue;

struct ComponentVtable
{
    void* reserved00;
    void* reserved08;
    void* reserved10;
    void* reserved18;
    void* reserved20;
    void* reserved28;
    ComponentValue* (*getValue)(Component* component);
};

struct Component
{
    const ComponentVtable* vtable;
};

struct ComponentCollection
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    uint64_t reserved100;
    uint64_t reserved108;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    Component** entries;
    uint16_t capacity;
    uint16_t size;
};

struct ValueSearch
{
    bool* found;
};

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

inline VisitResult VisitComponent(Component* component, const ValueSearch* search)
{
    if (component->vtable->getValue(component))
    {
        *search->found = true;
        return Stop;
    }
    return Continue;
}

VisitResult NiNode_ForEachChild(ComponentCollection* collection, const ValueSearch* search)
{
    VisitResult result = Continue;
    for (uint32_t index = 0; result == Continue && index < collection->size; ++index)
    {
        Component* component = collection->entries[index];
        if (component)
        {
            result = VisitComponent(component, search);
        }
    }
    return result;
}
}   // namespace f4m_140355730

// @f4 0x140355790
// TESContainer::ForEachContainerObject<<lambda_9cf8ae9f78a4c0d1319514ed0def7dcf> >   tescontainer.h:183
namespace f4m_1403557a0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESLeveledList {
    bool HasObject(uint32_t formID);
};

struct TESForm {
    void* vtable;          // 0x00
    uint32_t flags;        // 0x08
    uint32_t refCount;     // 0x0C
    uint32_t unk10;        // 0x10
    uint32_t formID;       // 0x14
    uint16_t unk18;        // 0x18
    uint8_t formType;      // 0x1A
    uint8_t unk1B;         // 0x1B
    uint8_t unk1C[0x4C];   // 0x1C
};

struct TESLevItem : TESForm {
    TESLeveledList leveledList;  // 0x68
};

struct TESContainerEntry {
    uint64_t unk00;  // 0x00
    TESForm* form;   // 0x08
};

class TESContainer {
public:
    template <class Func>
    BSContainer::ForEachResult ForEachContainerObject(Func const& arFunc);

    void* vtable;                 // 0x00
    TESContainerEntry** entries;  // 0x08
    uint32_t size;                // 0x10
};

struct FindObjectFunc {
    uint32_t* formID;

    BSContainer::ForEachResult operator()(TESForm* form) const {
        return (form->formID == *formID
                || (form->formType == 0x38
                    && static_cast<TESLevItem*>(form)->leveledList.HasObject(*formID)))
                   ? BSContainer::kStop
                   : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1403557a0
template <class Func>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(Func const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < size; ++i) {
        result = arFunc(entries[i]->form);
        if (result == BSContainer::kStop)
            i = size;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<FindObjectFunc>(FindObjectFunc const&);
}   // namespace f4m_1403557a0

// @f4 0x140355820
// TESDataHandler::ForEachFormOfType<<lambda_17f8f1b3d0dcfa383457c266680a240b> >   tesdatahandler.h:413
namespace f4m_140355830 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_17f8f1b3_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_17f8f1b3_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140355830

// @f4 0x140355890
// TESDataHandler::ForEachFormOfType<<lambda_8c043d9193f81a921979c7ae59cfeb7c> >   tesdatahandler.h:413
namespace f4m_1403558a0 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:unsigned FormID()const{return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+20);}};
class TESNPC:public TESForm {};class TESObjectWEAP:public TESForm {};
namespace WeaponUtils {bool HasObject(TESNPC&,unsigned);}
class WeaponOwnerMatch {public:TESNPC*& found;TESObjectWEAP*const& weapon;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x1403558a0
// lambda_8c043d9193f81a921979c7ae59cfeb7c capture equivalent WeaponOwnerMatch.
template<>void TESDataHandler::ForEachFormOfType<WeaponOwnerMatch>(ENUM_FORM_ID type,const WeaponOwnerMatch&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  TESNPC*npc=static_cast<TESNPC*>(form);
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(npc){
   functor.found=WeaponUtils::HasObject(*npc,functor.weapon->FormID())?npc:0;
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_1403558a0

// @f4 0x140355930
// TESDataHandler::ForEachFormOfType<<lambda_8cecbd2a3fd2a78540b1ac5b6725bfef> >   tesdatahandler.h:413
namespace f4m_140355940 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_8cecbd2a_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_2(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_8cecbd2a_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140355940

// @f4 0x1403559a0
// TESDataHandler::ForEachFormOfType<<lambda_be64ae6f12ee87e8991bbd251f786bb4> >   tesdatahandler.h:413
namespace f4m_1403559b0 {
enum ENUM_FORM_ID : int;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08; // meaning unknown
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESRace : public TESForm {};
class IKeywordFormBase;
class IRaceSubGraphDataFunctor;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap; // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class U>
    uint32_t Add(U aItem);

    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

class BGSAnimationSubGraphDataSingleton
{
public:
    void ForEachDataOfRace(uint32_t aiFormID, IRaceSubGraphDataFunctor& arFunctor) const;
};

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70; // BGSAnimationSubGraphDataSingleton::pinstanceS

namespace
{
    struct lambda_be64ae6f12ee87e8991bbd251f786bb4
    {
        BSTArray<const IKeywordFormBase*, BSScrapArrayAllocator>* pKeywords;
        IRaceSubGraphDataFunctor* pFunctor;

        void operator()(TESForm* apForm) const
        {
            if (apForm && apForm->cFormType == 0x11) {
                TESRace* pRace = static_cast<TESRace*>(apForm);
                pKeywords->Add(pRace);
                DAT_1458ced70->ForEachDataOfRace(pRace->iFormID, *pFunctor);
                pKeywords->Clear();
            }
        }
    };
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1403559b0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const lambda_be64ae6f12ee87e8991bbd251f786bb4&);
}   // namespace f4m_1403559b0

// @f4 0x140355a50
// TESDataHandler::ForEachFormOfType<<lambda_f4cfbecd6b50c89926aaa3e725d0cecb> >   tesdatahandler.h:413
namespace f4m_140355a60 {
// TESDataHandler::ForEachFormOfType<<lambda_f4cfbecd6b50c89926aaa3e725d0cecb> >
// src: PC_PDB_2019 0x140355a60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
enum ENUM_FORM_ID { kNONE = 0 };

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};
class TESNPC : public TESForm {};

namespace WeaponUtils { bool HasObject(TESNPC& arNPC, unsigned int auiFormID); }

struct FormArray_140355a60
{
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    TESForm** begin() { return uiSize == 0 ? NULL : pData; }
    TESForm** end() { return uiSize == 0 ? NULL : pData + uiSize; }
};

// lambda: [&pResult, &pWeapon](TESForm* apForm)
struct Lambda_140355a60
{
    TESNPC*& rpResult;
    TESForm& rWeapon;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        TESNPC* pNPC = static_cast<TESNPC*>(apForm);
        if (pNPC)
        {
            rpResult = WeaponUtils::HasObject(*pNPC, rWeapon.formID) ? pNPC : 0;
            return (BSContainer::ForEachResult)(rpResult == 0);
        }
        return BSContainer::kContinue;
    }
};

class TESDataHandler
{
public:
    char pad[0x68];
    FormArray_140355a60 formArrays[200]; // +0x68

    void TESDataHandler_ForEachFormOfType_3(ENUM_FORM_ID aeType, const Lambda_140355a60& arFunc);
};

void TESDataHandler::TESDataHandler_ForEachFormOfType_3(ENUM_FORM_ID aeType, const Lambda_140355a60& arFunc)
{
    FormArray_140355a60& kArray = formArrays[aeType];
    for (TESForm** it = kArray.begin(), **last = kArray.end(); it != last; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}
}   // namespace f4m_140355a60

// @f4 0x140355b00
// BGSKeywordForm::ForEachKeyword<<lambda_dcb01f6320720cf928ab0530f5a2c5a7> >   bgskeywordform.h:81
namespace f4m_140355b10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140355b10Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BGSKeyword::GetIndexForTypedKeyword)
class BGSKeyword {
public:
    enum KeywordType {
        KT_6 = 6
    };

    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown140355b10KeywordArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSKeyword* const& item)
    {
        Unknown140355b10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = static_cast<const BGSKeyword**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The capture of the lambda: the list filled.
struct Unknown140355b10Lambda {
    Unknown140355b10KeywordArray& rKeywords;
};

// Adds the keyword to the list when it is a typed keyword of type 6.
inline void Unknown140355b10Visit(const Unknown140355b10Lambda& arFunc, const BGSKeyword* apKeyword)
{
    if (apKeyword && BGSKeyword::GetIndexForTypedKeyword(apKeyword, BGSKeyword::KT_6) != 0xffff) {
        arFunc.rKeywords.Add(apKeyword);
    }
}

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual BGSKeyword* Unknown38() const;

    // Calls the function on every keyword of the form and then on the extra keyword.  src: PC_PDB_2019 0x140355b10
    void BGSKeywordForm_ForEachKeyword(const Unknown140355b10Lambda& arFunc) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

void BGSKeywordForm::BGSKeywordForm_ForEachKeyword(const Unknown140355b10Lambda& arFunc) const
{
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        Unknown140355b10Visit(arFunc, pKeywordsA[i]);
    }
    Unknown140355b10Visit(arFunc, Unknown38());
}
}   // namespace f4m_140355b10

// @f4 0x140355c30
// BGSObjectInstanceExtra::ForEachMod<<lambda_01fbb2e53df9a35a9f9f3d2a974ee31e> >   bgsobjectinstanceextra.h:162
namespace f4m_140355c40 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_140355c40

// @f4 0x140355c50
// BGSObjectInstanceExtra::ForEachMod<<lambda_78aefcec113c589649d22438cb511a77> >   bgsobjectinstanceextra.h:162
namespace f4m_140355c60 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_2(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &saved);
}
}   // namespace f4m_140355c60

// @f4 0x140355c70
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_30344ac8c300fde5b3447e7c2cab5250> >   bgsobjectinstanceextra.h:144
namespace f4m_140355c80 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_140355c80 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140355c80 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140355c80 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140355c80* table;   
};

int lambda_78aefcec_op_call(void* context, void* record, TableEntry_140355c80* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, void* contextPtr)
{
    TableOwner_140355c80* owner = (TableOwner_140355c80*)object;
    void** context = (void**)contextPtr;
    RecordTable_140355c80* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140355c80* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140355c80*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140355c80* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (lambda_78aefcec_op_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140355c80

// @f4 0x140355d40
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_9134dd72b4442afb103d95cb509f1e2c> >   bgsobjectinstanceextra.h:144
namespace f4m_140355d50 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_8da482c9_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_8da482c9_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_140355d50

// @f4 0x140355e30
// TESLeveledList::ForEachNonListFormRecursive<<lambda_0f2050cf93f33a4f6847f30e23aa24b5> >   tesleveledlist.h:245
namespace f4m_140355e40 {
struct Item {
    uint8_t pad0[0x14];
    int id;
};

struct Entry {
    Item* item;
    uint64_t a;
    uint64_t b;
};

struct Tree {
    uint8_t pad0[0x18];
    Entry* entries;
    uint8_t pad20[0x9];
    uint8_t count;
};

Tree* TESLeveledList_GetFormAsLeveledList(Item* item);
int TESLeveledList_ForEachNonListFormRecursive(Tree* tree, int** key);

int TESLeveledList_ForEachNonListFormRecursive(Tree* tree, int** key)
{
    int result = 1;
    for (uint32_t i = 0; i < tree->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = tree->entries[i].item;
        if (item)
        {
            Tree* sub = TESLeveledList_GetFormAsLeveledList(item);
            if (sub)
            {
                result = TESLeveledList_ForEachNonListFormRecursive(sub, key);
            }
            else
            {
                result = (tree->entries[i].item->id != **key) ? 1 : 0;
            }
        }
    }
    return result;
}
}   // namespace f4m_140355e40

// @f4 0x140356410
// BGSMod::Container::ForEachPropertyMod<<lambda_62943b9fc8038042c097969330902c84> >   bgsmod_container.h:312
namespace f4m_140356420 {
struct RecordTable_140356420 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140356420 {
    uint64_t unk00;     
    uint64_t unk08;     
};

int lambda_62943b9f_op_call(void* context, TableEntry_140356420* entry);

int BGSMod_Container_ForEachPropertyMod_2(RecordTable_140356420* table, void* context)
{
    uint32_t count = 0;
    TableEntry_140356420* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_140356420*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = lambda_62943b9f_op_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace f4m_140356420

// @f4 0x1403564c0
// BGSMod::Container::ForEachPropertyMod<<lambda_fb832080b2847d2d5842650945f27d49> >   bgsmod_container.h:269
namespace f4m_1403564d0 {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class TESLeveledList {
public:
    bool HasObject(unsigned int auiFormID);
};

class TESLevItem : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESLeveledList kLeveledList;
};

namespace BGSMod {
    namespace Property {
        struct Mod {
            TESForm* pForm;
            unsigned int uiData;
            unsigned int uiPad;

            TESForm* QForm() const { return pForm; }
        };
    }

    class Container {
    public:
        uint8_t* pBuffer;
        unsigned int uiBufferSize;

        uint8_t* GetHeaders() const {
            return pBuffer ? (pBuffer + uiBufferSize) : 0;
        }

        template <class T>
        unsigned int GetBuffer(unsigned char aucID, T*& arArray) const {
            uint8_t* pEntry = GetHeaders();
            if (pEntry) {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < 2; ++i) {
                    uint8_t ucType = pEntry[3];
                    if (ucType == aucID) {
                        arArray = reinterpret_cast<T*>(pBuffer + uiOffset);
                        return (*reinterpret_cast<unsigned int*>(pEntry) >> 4) & 0xFFFFF;
                    }
                    if (ucType == 0xFF) {
                        break;
                    }
                    uiOffset += *reinterpret_cast<unsigned int*>(pEntry) & 0xFFFFFF;
                    pEntry += 4;
                }
            }
            arArray = 0;
            return 0;
        }

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(const Functor& arFunctor);
    };
}

struct WeaponModHasFormFunctor {
    bool& bFound;
    unsigned int& uiFormID;

    BSContainer::ForEachResult operator()(const BGSMod::Property::Mod& arMod) const {
        TESForm* pForm = ((arMod.uiData & 0xE000) == 0x8000) ? arMod.QForm() : 0;
        bFound = pForm &&
            (pForm->GetFormID() == uiFormID ||
             (pForm->cFormType == 0x38 && static_cast<TESLevItem*>(pForm)->kLeveledList.HasObject(uiFormID)));
        return bFound ? BSContainer::FER_STOP : BSContainer::FER_CONTINUE;
    }
};

// src: PC_PDB_2019 0x1403564d0
template <>
BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod<WeaponModHasFormFunctor>(
    const WeaponModHasFormFunctor& arFunctor) {
    BGSMod::Property::Mod* pMods;
    unsigned int uiModCount = GetBuffer<BGSMod::Property::Mod>(1, pMods);
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    unsigned int i = 0;
    while (eResult == BSContainer::FER_CONTINUE) {
        if (i >= uiModCount) {
            break;
        }
        eResult = arFunctor(pMods[i]);
        ++i;
    }
    return eResult;
}
}   // namespace f4m_1403564d0

// @f4 0x1403566f0
// TESForm::InitItemTT<BGSAimModel,TESForm::DefaultFormIDResolver<BGSAimModel> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")
namespace f4m_140356700 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSAimModel_DEFINED
#define F4_FORM_REFERENCE_BGSAimModel_DEFINED
class BGSAimModel : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSAimModel>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSAimModel*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356700
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")

// @f4 0x140356770
// TESForm::InitItemTT<BGSZoomData,TESForm::DefaultFormIDResolver<BGSZoomData> >   tesform.h:1165
namespace f4m_140356780 {
class BGSZoomData : public TESForm
{
};

struct PluginFile;

union ZoomDataReference
{
    uint32_t formId;
    BGSZoomData* data;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);
PluginFile* TESForm_GetFile(TESForm* owner, int32_t masterIndex);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);

bool TESForm_InitItemTT_2(ZoomDataReference* reference, uint32_t* formId, TESForm* owner)
{
    *formId = reference->formId;
    if (*formId && owner)
    {
        TESForm_AddCompileIndex(formId, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(*formId);
        BGSZoomData* zoom = dynamic_cast<BGSZoomData*>(form);
        const bool found = zoom != 0 ? true : false;
        reference->data = zoom;
        return found;
    }
    return true;
}
}   // namespace f4m_140356780

// @f4 0x1403567f0
// TESForm::InitItemTT<TESAmmo,TESForm::DefaultFormIDResolver<TESAmmo> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")
namespace f4m_140356800 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESAmmo_DEFINED
#define F4_FORM_REFERENCE_TESAmmo_DEFINED
class TESAmmo : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_3(FormReference<TESAmmo>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESAmmo*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356800
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")

// @f4 0x140356870
// TESForm::InitItemTT<TESLevItem,TESForm::DefaultFormIDResolver<TESLevItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")
namespace f4m_140356880 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESLevItem_DEFINED
#define F4_FORM_REFERENCE_TESLevItem_DEFINED
class TESLevItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_4(FormReference<TESLevItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESLevItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356880
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")

// @f4 0x1403568f0
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSe   bstbtree.h:531
namespace f4m_140356900 {
struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 identifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor(this); }
  bool operator<=(const SubgraphIdentifier &other) const { return identifier <= other.identifier; }
  bool operator==(const SubgraphIdentifier &other) const { return identifier == other.identifier; }
};
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                       BSTScrapSet<SubgraphIdentifier>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    SubgraphScrapTree;

template <>
class BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                     BSTScrapSet<SubgraphIdentifier>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef SubgraphIdentifier Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PC_PDB_2019 0x140356900
template <>
bool SubgraphScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  Node *child = apNode->children[hi];
  EntryAccum accum;
  accum.right = 0;
  if (child) {
    bool ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight(hi, size);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace f4m_140356900

// @f4 0x140356c00
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSe   bstbtree.h:461
namespace f4m_140356c10 {
struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 identifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor(this); }
};
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool BSTBTreePolicy_InsertEntry(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, SubgraphIdentifier const &arKey, SubgraphIdentifier const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> SubgraphTree;
template <>
class BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<SubgraphIdentifier>::Entry Entry;
    struct Node {
        Entry keys[6];
        Node *children[7];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const SubgraphIdentifier &arKey, const SubgraphIdentifier &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x140356c10
bool SubgraphTree::InsertEntry(Node *&arpNode, const SubgraphIdentifier &arKey, const SubgraphIdentifier &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    Node *oldRoot = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 6;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_140356c10

// @f4 0x140356d00
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTS   bstbtree.h:507
namespace f4m_140356d10 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140356d10

// @f4 0x140356da0
// IsInArray<BSTEventSink<WeaponFiredEvent> *,ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *,BSTEventSink<WeaponFiredEvent> *>,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:305
namespace f4m_140356db0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140356db0

// @f4 0x140356e00
// IsInArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator,BSTEventSink<WeaponFiredEvent> *>   bstarrayalg.h:310
namespace f4m_140356e10 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140356e10

// @f4 0x140356e60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140356e70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140356e70
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140356f20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:438
namespace f4m_140356f30 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140356f30

// @f4 0x140357090
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,   bstbtree.h:280
namespace f4m_1403570a0 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_1403570a0

// @f4 0x1403570b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_1403570c0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt(void* map, void* table, uint32_t hash, uint32_t* key, uint64_t a3, uint64_t a4);
void BSTScatterTableBase_Rehash(void* map);
}

struct Map {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* table;
};

// BSTScatterTableBase_SetAtImpl: insert with retry after growing.
void BSTScatterTableBase_SetAtImpl(Map* map, uint32_t* key, uint64_t a3, uint64_t a4)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->table, h, key, a3, a4)) {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1403570c0

// @f4 0x140357250
// `anonymous namespace'::SetRangedData<<lambda_37800fb695c101838aaeeca61df444c7>,unsigned int>   tesobjectweap.cpp:2117
namespace f4m_140357260 {
extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, int, int, int) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct TESObjectWEAP_RangedData {
    void* pad00;
    uint32_t pad08;
    float f0c;
    float f10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint8_t pad2c;
    uint8_t pad2d[3];
};

struct TESObjectWEAP_InstanceData {
    char pad00[0x98];
    TESObjectWEAP_RangedData* pRangedData;
};

struct SetRangedDataLambda {
    uint8_t dummy;
};

void SetRangedData_2(SetRangedDataLambda const& arSetValueFunc, TESObjectWEAP_InstanceData& arData, unsigned int aDefaultValue, unsigned int aSetValue)
{
    if (aSetValue != aDefaultValue && arData.pRangedData == 0)
    {
        ScopedMemoryContext context(0x62);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        TESObjectWEAP_RangedData* ranged = (TESObjectWEAP_RangedData*)MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, 0);
        if (ranged)
        {
            ranged->pad00 = 0;
            ranged->pad08 = 0;
            ranged->f0c = 0.5f;
            ranged->f10 = 1.0f;
            *(uint64_t*)((uint8_t*)ranged + 0x14) = 0x3ea8f5c3;
            ranged->pad1c = 0;
            *(uint64_t*)((uint8_t*)ranged + 0x20) = 0x3e800000;
            ranged->pad28 = 0;
            ranged->pad2c = 1;
        }
        else
        {
            ranged = 0;
        }
        arData.pRangedData = ranged;
    }
    if (arData.pRangedData)
    {
        *(uint32_t*)((uint8_t*)arData.pRangedData + 0x24) = aSetValue;
    }
}
}   // namespace f4m_140357260

// @f4 0x140357570
// `anonymous namespace'::SetRangedData<<lambda_74d393172c24c589b7e5572c283fa44a>,unsigned char>   tesobjectweap.cpp:2117
namespace f4m_140357580 {
struct MemoryManager;
class BGSProjectile;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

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

struct RangedData
{
    RangedData()
        : pOverrideProjectile(0), fOverrideRange(0.0f), fZoomFOVMult(0.5f), fRangeMult(1.0f),
          fMinConeDegrees(0.33f), uiNumProjectiles(0), uiAmmoUsed(0), fSightedTransition(0.25f),
          fRecoilHipMult(0.0f), uiFlags(0), cNumProjectiles(1)
    {
    }

    BGSProjectile* pOverrideProjectile; // 0x00
    float fOverrideRange;               // 0x08
    float fZoomFOVMult;                 // 0x0c
    float fRangeMult;                   // 0x10
    float fMinConeDegrees;              // 0x14
    uint32_t uiNumProjectiles;          // 0x18
    uint32_t uiAmmoUsed;                // 0x1c
    float fSightedTransition;           // 0x20
    float fRecoilHipMult;               // 0x24
    uint32_t uiFlags;                   // 0x28
    uint8_t cNumProjectiles;            // 0x2c
};

inline void* AllocateRangedData(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct WeaponInstanceData
{
    char header[0x98];
    RangedData* pRangedData; // 0x98
};

// Stores the projectile count into the ranged data.
struct SetProjectileCount
{
    void operator()(RangedData& arData, uint8_t aValue) const { arData.cNumProjectiles = aValue; }
};

// Creates the weapon's ranged data when a non-default value is set, then applies the value through the setter.
void SetRangedData_3(const SetProjectileCount& arSetValueFunc, WeaponInstanceData& arData, uint8_t aDefaultValue, uint8_t aSetValue)
{
    if (aSetValue != aDefaultValue && !arData.pRangedData)
    {
        AllocationContextScope scope;
        scope.Enter(0x62);
        void* memory = AllocateRangedData(sizeof(RangedData));
        arData.pRangedData = memory ? new (memory) RangedData : 0;
        scope.Leave();
    }
    if (arData.pRangedData)
    {
        arSetValueFunc(*arData.pRangedData, aSetValue);
    }
}
}   // namespace f4m_140357580

// @f4 0x140357780
// `anonymous namespace'::SetRangedData<<lambda_9a19d451a03cb9aa8ce7a9fb55fb54f5>,BGSProjectile *>   tesobjectweap.cpp:2117
namespace f4m_140357790 {
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
void* MemoryManager_Allocate(char* buffer, size_t size, uint32_t alignment, bool aligned);

struct MemoryContextGuard {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

inline void* AllocateGameMemory(size_t size) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

class BGSProjectile;

struct RangedData {
    BGSProjectile* pOverrideProjectile;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    uint8_t cNumProjectiles;
    uint8_t pad2D;
    uint16_t pad2E;

    void Init() {
        pOverrideProjectile = 0;
        unk08 = 0.0f;
        unk0C = 0.5f;
        unk10 = 1.0f;
        unk14 = 0.33f;
        unk18 = 0.0f;
        unk1C = 0.0f;
        unk20 = 0.25f;
        unk24 = 0.0f;
        unk28 = 0.0f;
        cNumProjectiles = 1;
    }
};

struct WeaponInstanceData {
    uint64_t unk00[19];
    RangedData* pRangedData;
};

struct SetProjectileFunctor {
    void operator()(RangedData& data, BGSProjectile* value) const {
        data.pOverrideProjectile = value;
    }
};

// src: PC_PDB_2019 0x140357790
void SetRangedData_f(const SetProjectileFunctor& arSetValueFunc, WeaponInstanceData& arData, BGSProjectile* aDefaultValue, BGSProjectile* aSetValue) {
    if (aSetValue != aDefaultValue && !arData.pRangedData) {
        MemoryContextGuard guard;
        guard.Enter(0x62);
        RangedData* mem = static_cast<RangedData*>(AllocateGameMemory(sizeof(RangedData)));
        if (mem) {
            mem->Init();
        } else {
            mem = 0;
        }
        arData.pRangedData = mem;
        guard.Leave();
    }
    if (arData.pRangedData) {
        arSetValueFunc(*arData.pRangedData, aSetValue);
    }
}
}   // namespace f4m_140357790

// @f4 0x140357880
// `anonymous namespace'::SetRangedData<<lambda_bd6032fff551e717cae44502f7da739e>,enum WEAPON_RUMBLE_PATTERN>   tesobjectweap.cpp:2117
namespace f4m_140357890 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BGSProjectile;

// src: modding community (TESObjectWEAP::RangedData), defaults from its constructor
class TESObjectWEAP
{
public:
    struct RangedData
    {
        RangedData()
            : pOverrideProjectile(0),
              fFireSeconds(0.0f),
              fRumbleLeftMotorStrength(0.5f),
              fRumbleRightMotorStrength(1.0f),
              fRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              uiRumblePeriod(0),
              uiRumblePattern(0),
              ucNumProjectiles(1)
        {
        }

        static void* operator new(size_t size)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
        }
        static void operator delete(void* block);

        BGSProjectile* pOverrideProjectile;   // +0x00
        float fFireSeconds;                   // +0x08
        float fRumbleLeftMotorStrength;       // +0x0c
        float fRumbleRightMotorStrength;      // +0x10
        float fRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t uiRumblePeriod;              // +0x24
        uint32_t uiRumblePattern;             // +0x28
        uint8_t ucNumProjectiles;             // +0x2c
    };

};

enum WEAPON_RUMBLE_PATTERN
{
    WEAPON_RUMBLE_PATTERN_CONSTANT = 0
};

// src: PC_PDB_2019 (TESObjectWEAP::InstanceData, only the field used here)
struct WeaponInstanceData
{
    char m_unk00[0x98];
    TESObjectWEAP::RangedData* pRangedData;   // +0x98
};

// stands in for the lambda of the caller: stores the rumble pattern
struct SetRumblePatternFunc
{
    void operator()(TESObjectWEAP::RangedData& arRangedData, WEAPON_RUMBLE_PATTERN aValue) const { arRangedData.uiRumblePattern = aValue; }
};

// src: PC_PDB_2019 0x140357890 (`anonymous namespace'::SetRangedData<lambda, WEAPON_RUMBLE_PATTERN>)
void SetRangedData_4(const SetRumblePatternFunc& arSetValueFunc, WeaponInstanceData& arData, WEAPON_RUMBLE_PATTERN aDefaultValue, WEAPON_RUMBLE_PATTERN aSetValue)
{
    if (aSetValue != aDefaultValue && !arData.pRangedData)
    {
        MemoryContextScope scope(0x62);
        arData.pRangedData = new TESObjectWEAP::RangedData;
    }
    if (arData.pRangedData)
        arSetValueFunc(*arData.pRangedData, aSetValue);
}
}   // namespace f4m_140357890

// @f4 0x140357ba0
// BSVisit::TraverseScenegraphNodes<<lambda_addf6805ae2fdb8479e250642c179e3e> >   bsnodevisitation.h:55
namespace f4m_140357bb0 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_addf6805_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_addf6805_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_addf6805_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140357bb0

// @f4 0x140357c60
// BSVisit::TraverseScenegraphNodes<<lambda_d3dcc05097b6353b366b2e9bbaa480d5> >   bsnodevisitation.h:92
namespace f4m_140357c70 {
// BSVisit_TraverseScenegraphNodes_2: walks a scene graph depth first. Each node is handed to lambda_d3dcc050_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_d3dcc050_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_2(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_d3dcc050_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140357c70

// @f4 0x140357d40
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >   bspointerhandlesmartpointer.h:79
namespace f4m_140357d50 {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSPointerHandleSmartPointer_ctor(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(unk_arg1, self);
    return self;
}
}   // namespace f4m_140357d50

// @f4 0x140357d70
// BSScrapArray<NiPointer<Projectile> >::BSScrapArray<NiPointer<Projectile> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140357d80 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140357d80
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357de0
// BSScrapArray<NiPoint2>::BSScrapArray<NiPoint2>   bsscraparray.inl:23
namespace f4m_140357df0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140357df0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140357df0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140357df0* Cls140357df0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140357df0

// @f4 0x140357e10
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140357e20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140357e20

// @f4 0x140357e30
// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140357e40 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_2(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140357e40
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357ea0
// BSTArray<NiPoint2,BSScrapArrayAllocator>::BSTArray<NiPoint2,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140357eb0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140357eb0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140357eb0* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls140357eb0* Cls140357eb0::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140357eb0

// @f4 0x140357f10
// BSTEventSource<WeaponFiredEvent>::BSTEventSource<WeaponFiredEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140357f20 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140357f20
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403580f0
// ConcreteBoundObjectFormFactory<TESObjectWEAP,43,12,1>::ConcreteBoundObjectFormFactory<TESObjectWEAP,43,12,1>   tesobject.h:147
namespace f4m_140358100 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c81738[];
extern unsigned char DAT_142c817d8[];

uint64_t ConcreteBoundObjectFormFactory_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c81738);
    IFormFactory_RegisterFormFactory(0x2b, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c817d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace f4m_140358100

// @f4 0x140358140
// ConcreteFormFactory<TESObjectWEAP,43>::ConcreteFormFactory<TESObjectWEAP,43>   tesform.h:206
namespace f4m_140358150 {
class TESForm;
class TESObjectWEAP;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(43, this);
}
}   // namespace f4m_140358150

// @f4 0x140358270
// TESObjectWEAP::Data::Data
namespace f4m_140358280 {
extern char DAT_142c7f3b8;

struct VtableObject {
    void* vtable;
};

void TESObjectWEAP_InstanceData_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESObjectWEAP_Data_ctor(VtableObject* object)
{
    TESObjectWEAP_InstanceData_ctor(object);
    object->vtable = &DAT_142c7f3b8;
    return object;
}
}   // namespace f4m_140358280

// @f4 0x1403582b0
// BSTScrapSet<SubgraphIdentifier>::Entry::Entry   bstscrapset.h:24
namespace f4m_1403582c0 {
void SubgraphIdentifier_ctor(void* apThis);

void* BSTScrapSet_Entry_ctor(void* apThis)
{
	SubgraphIdentifier_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1403582c0

// @f4 0x140358300
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::EntryAccum   bstbtree.h:135
namespace f4m_140358310 {
void SubgraphIdentifier_ctor(void*);

void* BSTBTreePolicy_EntryAccum_ctor(void* apArg1)
{
    SubgraphIdentifier_ctor(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_140358310

// @f4 0x140358360
// BSScrapArray<NiPoint2>::~BSScrapArray<NiPoint2>
namespace f4m_140358370 {
struct NiPoint2;  // NiPoint2
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiPoint2, BSScrapArrayAllocator>
struct NiPoint2ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiPoint2ArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140358370

// @f4 0x140358390
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403583a0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWeaponFiredEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1403583a0

// @f4 0x1403583d0
// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::~BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1403583e0 {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

typedef void (*FUN_VTABLE_DTOR_1403583e0)(void*);

struct RefCounted_1403583e0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Element_1403583e0 {
    RefCounted_1403583e0* ptr;
};

struct Array_1403583e0 {
    uint64_t unk00;
    Element_1403583e0* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void BSTArray_dtor_2(Array_1403583e0* self)
{
    Element_1403583e0* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1403583e0* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                RefCounted_1403583e0* obj = p->ptr;
                if (obj != nullptr) {
                    RefCounted_1403583e0* inner = reinterpret_cast<RefCounted_1403583e0*>(
                        reinterpret_cast<uint8_t*>(obj) + 0x20);
                    long prev = _InterlockedExchangeAdd(&inner->refCount, -1);
                    if ((prev - 1) & 0x3ff) {
                    } else {
                        FUN_VTABLE_DTOR_1403583e0 dtor =
                            reinterpret_cast<FUN_VTABLE_DTOR_1403583e0>(inner->vtable[1]);
                        dtor(inner);
                    }
                }
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
}
}   // namespace f4m_1403583e0

// @f4 0x140358450
// BSTArray<NiPoint2,BSScrapArrayAllocator>::~BSTArray<NiPoint2,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140358460 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140358460

// @f4 0x1403584b0
// BSTEventSource<WeaponFiredEvent>::~BSTEventSource<WeaponFiredEvent>
namespace f4m_1403584c0 {
struct WeaponFiredEventSink;  // BSTEventSink<WeaponFiredEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct WeaponFiredEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<WeaponFiredEvent>
struct WeaponFiredEventSource {
    BSSpinLock lock;
    WeaponFiredEventSinkPtrArray sinks;
    WeaponFiredEventSinkPtrArray pendingRegisters;
    WeaponFiredEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void WeaponFiredEventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1403584c0

// @f4 0x140358580
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_140358590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140358590

// @f4 0x1403586a0
// ConcreteFormFactory<TESObjectWEAP,43>::~ConcreteFormFactory<TESObjectWEAP,43>   tesform.h:207
namespace f4m_1403586b0 {
class TESForm;
class TESObjectWEAP;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(43);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403586b0

// @f4 0x140358750
// TESObjectWEAP::Data::~Data
namespace f4m_140358760 {
extern void* DAT_142c7f318[];
void TESObjectWEAP_InstanceData_Clear(void* apThis);
void TBO_InstanceData_dtor(void* apThis);

void TESObjectWEAP_Data_dtor(void** apThis)
{
	*apThis = DAT_142c7f318;
	TESObjectWEAP_InstanceData_Clear(apThis);
	TBO_InstanceData_dtor(apThis);
}
}   // namespace f4m_140358760

// @f4 0x1403587a0
// NiPointer<Projectile>::operator=   nismartpointer.h:155
namespace f4m_1403587b0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_op_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_op_assign(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_1403587b0

// @f4 0x140358800
// TESObjectWEAP::Data::operator=
namespace f4m_140358810 {
void TESObjectWEAP_InstanceData_op_assign(void* apThis);

void* TESObjectWEAP_Data_op_assign(void* apThis)
{
	TESObjectWEAP_InstanceData_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_140358810

// @f4 0x140358880
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::operator==   bgsmod_bridge.h:326
namespace f4m_140358890 {
extern int (*imp_stricmp)(const char *, const char *);

bool Bridge_Entry_op_equals(const void *object, const char *other) {
  const char *first = *reinterpret_cast<char *const *>(
      static_cast<const char *>(object) + 0x10);
  return first && other ? imp_stricmp(first, other) == 0 : false;
}
}   // namespace f4m_140358890

// @f4 0x1403588d0
// TESObjectWEAP::RangedData::operator!=   tesobjectweap.h:204
namespace f4m_1403588e0 {
unsigned char TESObjectWEAP_RangedData_op_equals();

bool TESObjectWEAP_RangedData_op_differs()
{
    unsigned char result = TESObjectWEAP_RangedData_op_equals();
    return result == 0;
}
}   // namespace f4m_1403588e0

// @f4 0x1403589b0
// TESForm::DefaultFormIDResolver<BGSAimModel>::operator()   tesform.h:1147
namespace f4m_1403589c0 {
// src: RTTI
class BGSAimModel : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSAimModel.
BGSAimModel* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSAimModel*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1403589c0

// @f4 0x1403589e0
// TESForm::DefaultFormIDResolver<BGSZoomData>::operator()   tesform.h:1147
namespace f4m_1403589f0 {
// src: RTTI
class BGSZoomData : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSZoomData.
BGSZoomData* TESForm_DefaultFormIDResolver_op_call_2(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSZoomData*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1403589f0

// @f4 0x140358a10
// TESForm::DefaultFormIDResolver<TESAmmo>::operator()   tesform.h:1147
namespace f4m_140358a20 {
// src: RTTI
class TESAmmo : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESAmmo.
TESAmmo* TESForm_DefaultFormIDResolver_op_call_3(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESAmmo*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140358a20

// @f4 0x140358a40
// TESForm::DefaultFormIDResolver<TESLevItem>::operator()   tesform.h:1147
namespace f4m_140358a50 {
// src: RTTI
class TESLevItem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESLevItem.
TESLevItem* TESForm_DefaultFormIDResolver_op_call_4(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESLevItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140358a50

// @f4 0x140358a80
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::operator()   bgsmod_bridge.h:298
namespace f4m_140358a90 {
extern "C" void Bridge_Entry_op_call(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace f4m_140358a90

// @f4 0x140358b90
// BSTScatterTableEntry<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140358ba0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, MELEE_ATTACK_SPEED>: one slot of the hash table.
struct UintMELEE_ATTACK_SPEEDEntry {
    uint32_t key;
    uint32_t value;
    UintMELEE_ATTACK_SPEEDEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintMELEE_ATTACK_SPEEDEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintMELEE_ATTACK_SPEEDEntry* UintMELEE_ATTACK_SPEEDEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140358ba0

// @f4 0x140358be0
// ConcreteBoundObjectFormFactory<TESObjectWEAP,43,12,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358bf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteBoundObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358bf0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358c50
// ConcreteFormFactory<TESObjectWEAP,43>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358c60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358c60
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358cc0
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140358cd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358cd0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358d30
// NiPointer<Projectile>::`scalar deleting destructor'
namespace f4m_140358d40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class Counted_140358d40
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_140358d40
{
    char pad00[0x20];
    Counted_140358d40 counted;  // 0x20
};

struct Ref_140358d40
{
    ~Ref_140358d40()
    {
        if (ptr)
        {
            Counted_140358d40* c = &ptr->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    Target_140358d40* ptr;
};

struct Holder_140358d40
{
    static void operator delete(void* p)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }

    void* NiPointer_scalar_deleting_destructor(uint32_t flags);

    Ref_140358d40 ref;
};

void* Holder_140358d40::NiPointer_scalar_deleting_destructor(uint32_t flags)
{
    this->~Holder_140358d40();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140358d40

// @f4 0x140358db0
// TESObjectWEAP::Data::`scalar deleting destructor'
namespace f4m_140358dc0 {
void TESObjectWEAP_InstanceData_Clear(void* object);
extern const void* const DAT_142c7f318[];
void TBO_InstanceData_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI TESObjectWEAPData; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESObjectWEAPData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7f318;
    TESObjectWEAP_InstanceData_Clear(object);
    TBO_InstanceData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358dc0

// @f4 0x140358e20
// BSTScrapSet<SubgraphIdentifier>::Entry::`scalar deleting destructor'
namespace f4m_140358e30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140358e30

// @f4 0x140358e70
// TESObjectWEAP::InstanceData::`scalar deleting destructor'
namespace f4m_140358e80 {
void TESObjectWEAP_InstanceData_Clear(void* object);
extern const void* const DAT_142c7f318[];
void TBO_InstanceData_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI TESObjectWEAPInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESObjectWEAPInstanceData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7f318;
    TESObjectWEAP_InstanceData_Clear(object);
    TBO_InstanceData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140358e80

// @f4 0x140358ee0
// TESObjectWEAP::`scalar deleting destructor'
namespace f4m_140358ef0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectWEAP_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectWEAP_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectWEAP_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140358ef0

// @f4 0x140358f60
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140358f70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140358f70

// @f4 0x140358fc0
// BSTArray<TESObjectWEAP *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140358fd0 {
uint32_t BSTArrayBase_AddUninitialized( void* base, void* functor, uint32_t capacity, uint32_t elemSize );

struct BSTArrayBase // src: RTTI
{
    struct IAllocatorFunctor // src: RTTI
    {
        virtual bool Allocate( uint32_t num, uint32_t elemSize ) = 0;
        virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize ) = 0;
    };

    uint32_t size;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor // src: RTTI
{
    Allocator* allocator;

    BSTArrayAllocatorFunctor( Allocator* alloc ) : allocator( alloc ) {}
    virtual bool Allocate( uint32_t num, uint32_t elemSize );
    virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize );
};

class BSScrapArrayAllocator // src: RTTI
{
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

template <class T>
struct ScrapArray : BSScrapArrayAllocator // src: reasoned
{
    BSTArrayBase base;

    uint32_t BSTArray_Add_7( const T& item );
};

template <class T>
uint32_t ScrapArray<T>::BSTArray_Add_7( const T& item )
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor( this );
    uint32_t idx = BSTArrayBase_AddUninitialized( &base, &functor, capacity, sizeof( T ) );
    if ( idx != static_cast<uint32_t>( -1 ) )
    {
        T* entries = static_cast<T*>( data );
        new ( &entries[idx] ) T( item );
    }
    return idx;
}

template struct ScrapArray<uint64_t>;
}   // namespace f4m_140358fd0

// @f4 0x140359030
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140359040 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWeaponFiredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWeaponFiredEvent*));
}
}   // namespace f4m_140359040

// @f4 0x140359070
// BSTArray<TESObjectWEAP *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140359080 {
struct TESObjectWEAP;  // TESObjectWEAP
class ScrapHeap;

// BSTArray<TESObjectWEAP*, BSScrapArrayAllocator>
struct TESObjectWEAPPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectWEAPPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectWEAP*));
}
}   // namespace f4m_140359080

// @f4 0x1403590b0
// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403590c0 {
struct NiPointerProjectile;  // NiPointer<Projectile>
class ScrapHeap;

// BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>
struct NiPointerProjectileArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerProjectileArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Projectile>) */);
}
}   // namespace f4m_1403590c0

// @f4 0x1403590f0
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140359100 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140359100

// @f4 0x140359140
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140359150 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140359150

// @f4 0x140359190
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::ApplyMods   bgsmod_bridge.h:105
namespace f4m_1403591a0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(void* context, ArgList* args, void* value, bool flag);

void Property_Bridge_ApplyMods(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_1403591a0

// @f4 0x1403591f0
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::ApplyMods   bgsmod_bridge.h:127
namespace f4m_140359200 {
extern "C" unsigned char Property_Bridge_PropertyA[];

typedef void(__fastcall* SetFunc)(void*, const void*, const void*, unsigned char);

// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::ApplyMods  // src: PDB 1.10.155
void Property_Bridge_ApplyMods_2(void* apThis, void* apData, const char* apMods,
                   const void* apObj, unsigned int auiCount)
{
    unsigned int count = auiCount;
    const void* obj = apObj;
    if (count != 0)
    {
        for (__int64 i = count; i != 0; --i)
        {
            unsigned int target = *(const unsigned int*)(apMods + 8);
            target &= 0x7ff;
            if (target < 0x5f)
            {
                unsigned __int64 index = (unsigned __int64)target * 6;
                SetFunc setter = ((SetFunc*)Property_Bridge_PropertyA)[index];
                if (setter != nullptr)
                    setter(apData, apMods, obj, 1);
            }
            apMods += 16;
        }
    }
    if (apData != nullptr)
    {
        void** vtable = *(void***)apData;
        ((void(__fastcall*)(void*, const void*))vtable[0x12])(apData, obj);
    }
}
}   // namespace f4m_140359200

// @f4 0x1403592a0
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403592b0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWeaponFiredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403592b0

// @f4 0x1403592d0
// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403592e0 {
struct RefCountedObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t refCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    RefCountedObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(ItemContainer* container);

void BSTArray_Clear(ItemContainer* container, bool releaseContainer) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    RefCountedObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (releaseContainer) {
            BSScrapArrayAllocator_Deallocate(container);
        }
        container->count = 0;
    }
}
}   // namespace f4m_1403592e0

// @f4 0x140359360
// BSTArray<NiPoint2,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140359370 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void BSScrapArrayAllocator_Deallocate(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void BSTArray_Clear_2(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            BSScrapArrayAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_140359370

// @f4 0x1403593c0
// ConcreteFormFactory<TESObjectWEAP,43>::Create   tesform.h:210
namespace f4m_1403593d0 {
class MemoryManager;
class TESObjectWEAP;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectWEAP* TESObjectWEAP_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectWEAP* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectWEAP* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x300;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return TESObjectWEAP_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403593d0

// @f4 0x140359410
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140359420 {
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
}   // namespace f4m_140359420

// @f4 0x140359470
// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140359480 {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_DestructItems(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_DestructItems(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace f4m_140359480

// @f4 0x140359510
// WeaponUtils::`anonymous namespace'::CollectCalculationIdentifiers::ForEachOperator   tesobjectweap.cpp:491
namespace f4m_140359520 {
extern "C" bool SubGraphDataUtils_GetAllKeywordsMatch(void* self, void* key);
extern "C" void BSTArray_ForEach_2(void* self, void* out);
extern "C" void BSTBTreePolicy_SetAtIfNotPresentImpl_2(void* self, void* a, void* b);

struct Cls_140359520 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Cls_140359520_arg {
    uint8_t unk00[8];
    uint8_t unk08[0x48];
    uint32_t unk50;
};

extern "C" uint32_t WeaponUtils_CollectCalculationIdentifiers_ForEachOperator(Cls_140359520* self, Cls_140359520_arg* arg)
{
    if (arg->unk50 <= 1) {
        if (SubGraphDataUtils_GetAllKeywordsMatch(self->unk10, &arg->unk08)) {
            BSTBTreePolicy_SetAtIfNotPresentImpl_2(self->unk08, arg, arg);
            return 1;
        }
    }
    if (arg->unk50 == 1) {
        uint8_t flag = 0;
        void* ptr = &flag;
        BSTArray_ForEach_2(&arg->unk08, &ptr);
        if (flag == 0) {
            BSTBTreePolicy_SetAtIfNotPresentImpl_2(self->unk08, arg, arg);
        }
    }
    return 1;
}
}   // namespace f4m_140359520

// @f4 0x1403595e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1133
namespace f4m_1403595f0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_1403595f0

// @f4 0x140359710
// TESObjectWEAP::GetBaseInstanceData   tesobjectweap.h:387
namespace f4m_140359720 {
struct Obj { char m_pad[1]; };
Obj* TESObjectWEAP_GetBaseInstanceData(Obj* self) { return (Obj*)((char*)self + 0x198); }
}   // namespace f4m_140359720

// @f4 0x140359720
// TESObjectWEAP::GetBoltChargeSeconds   tesobjectweap.h:566
namespace f4m_140359730 {
// src: reasoned — reads a nested scalar from instance data or the base object.
float GetNestedInstanceOrBaseScalar(const void *owner, const void *instance) {
  const void *data = 0;
  if (instance)
    data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x98);
  if (!data)
    data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(owner) + 0x230);
  return data ? *reinterpret_cast<const float *>(
                    static_cast<const uint8_t *>(data) + 0x1C)
              : 0.0f;
}
}   // namespace f4m_140359730

// @f4 0x140359750
// TESObjectWEAP::GetBoltChargeTime   tesobjectweap.h:573
namespace f4m_140359760 {
// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::RangedData, field read only)
struct RangedData_140359760 {
    uint8_t pad[0x1c];         // src: reasoned
    float fBoltChargeSeconds;  // src: reasoned
};

// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::InstanceData, fields read only)
struct InstanceData_140359760 {
    uint8_t pad00[0x98];                // src: reasoned
    RangedData_140359760* pRangedData;  // src: PC_PDB_2019 0x140359760
    uint8_t padA0[0x28];
    float fSpeed;                       // src: PC_PDB_2019 0x140359760
};

// src: PC_PDB_2019 0x140359760 (TESObjectWEAP, fields read only)
struct Weapon_140359760 {
    uint8_t pad00[0x230];               // src: reasoned
    RangedData_140359760* pRangedData;  // src: PC_PDB_2019 0x140359760
    uint8_t pad238[0x28];
    float fSpeed;                       // src: PC_PDB_2019 0x140359760
    float TESObjectWEAP_GetBoltChargeTime(const InstanceData_140359760* apData) const;
};
// src: PC_PDB_2019 0x140359760 (TESObjectWEAP::GetBoltChargeTime)
float Weapon_140359760::TESObjectWEAP_GetBoltChargeTime(const InstanceData_140359760* apData) const {
    float charge;
    const RangedData_140359760* instRanged = 0;
    if (apData) {
        instRanged = apData->pRangedData;
    }
    if (instRanged) {
        charge = instRanged->fBoltChargeSeconds;
    } else if (pRangedData) {
        charge = pRangedData->fBoltChargeSeconds;
    } else {
        charge = 0.0f;
    }
    float speed;
    if (apData) {
        speed = apData->fSpeed;
    } else {
        speed = fSpeed;
    }
    return charge / speed;
}
}   // namespace f4m_140359760

// @f4 0x1403597a0
// BGSAimModel::GetData   bgsaimmodel.h:101
namespace f4m_1403597b0 {
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void BGSAimModel_Data_op_assign(unsigned __int64, void*);
void BGSAimModel_GetData(Obj* self, unsigned __int64 a) { BGSAimModel_Data_op_assign(a, self->m_arr); }
}   // namespace f4m_1403597b0

// @f4 0x1403597b0
// TESObjectWEAP::GetDescriptionOwnerFile   tesobjectweap.h:377
namespace f4m_1403597c0 {
// The file that owns a weapon's description: the file of its template weapon when it has one, else its own
// (the last file that changed it).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class TESFile;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);   // src: the shared symbol map; -1 is the last file

    unsigned char unknown008[0x18];
};

// src: RTTI (TESObjectWEAP)
class TESObjectWEAP : public TESForm
{
public:
    TESFile* TESObjectWEAP_GetDescriptionOwnerFile();   // GetDescriptionOwnerFile (src: CommonLibF4 TESForms.h, slot 0x18)

    unsigned char unknown020[0x2B8];
    TESObjectWEAP* weaponTemplate;
};

TESFile* TESObjectWEAP::TESObjectWEAP_GetDescriptionOwnerFile()
{
    if (weaponTemplate)
        return weaponTemplate->GetFile(-1);
    return GetFile(-1);
}
}   // namespace f4m_1403597c0

// @f4 0x1403597d0
// TESObjectWEAP::GetEquipSlot   tesobjectweap.h:392
namespace f4m_1403597e0 {
class BGSEquipSlot;

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    BGSEquipSlot* TESObjectWEAP_GetEquipSlot(const void* instanceData) const;
private:
    BGSEquipSlot* equipSlot;
};

BGSEquipSlot* BGSEquipType::TESObjectWEAP_GetEquipSlot(const void* instanceData) const
{
    if (instanceData)
    {
        const char* data = static_cast<const char*>(instanceData);
        return *reinterpret_cast<BGSEquipSlot* const*>(data + 0x70);
    }
    return equipSlot;
}
}   // namespace f4m_1403597e0

// @f4 0x1403597e0
// BGSProjectile::GetExplosionTimer   bgsprojectile.h:192
namespace f4m_1403597f0 {
float BGSProjectile_GetExplosionTimer(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe4);
}
}   // namespace f4m_1403597f0

// @f4 0x1403597f0
// TESObjectWEAP::GetFiringRumbleDuration   tesobjectweap.h:711
namespace f4m_140359800 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x14.  src: reasoned name
struct Part {
    char unknown000[0x14];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct Owner {
    char unknown000[0x230];
    Part* part;

    float TESObjectWEAP_GetFiringRumbleDuration() const;
};

// The part's value, or the default when there is no part.
float Owner::TESObjectWEAP_GetFiringRumbleDuration() const
{
    return part ? part->value : 0.33000001311302185f;
}
}   // namespace f4m_140359800

// @f4 0x140359810
// TESObjectWEAP::GetFiringRumbleLeftMotorStrength   tesobjectweap.h:701
namespace f4m_140359820 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0xc.  src: reasoned name
struct Part {
    char unknown000[0xc];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct Owner {
    char unknown000[0x230];
    Part* part;

    float TESObjectWEAP_GetFiringRumbleLeftMotorStrength() const;
};

// The part's value, or the default when there is no part.
float Owner::TESObjectWEAP_GetFiringRumbleLeftMotorStrength() const
{
    return part ? part->value : 0.5f;
}
}   // namespace f4m_140359820

// @f4 0x140359830
// TESObjectWEAP::GetFiringRumblePeriod   tesobjectweap.h:716
namespace f4m_140359840 {
struct Obj {
    char m_pad_0x0[0x230];
    char* m_value;
};

int TESObjectWEAP_GetFiringRumblePeriod(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x24) : 0; }
}   // namespace f4m_140359840

// @f4 0x140359850
// TESObjectWEAP::GetFiringRumbleRightMotorStrength   tesobjectweap.h:706
namespace f4m_140359860 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x10.  src: reasoned name
struct Part {
    char unknown000[0x10];
    float value;
};

// An object with an optional part at +0x230.  src: reasoned name
struct Owner {
    char unknown000[0x230];
    Part* part;

    float TESObjectWEAP_GetFiringRumbleRightMotorStrength() const;
};

// The part's value, or the default when there is no part.
float Owner::TESObjectWEAP_GetFiringRumbleRightMotorStrength() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140359860

// @f4 0x140359870
// ConcreteFormFactory<TESObjectWEAP,43>::GetFormID   tesform.h:219
namespace f4m_140359880 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectWEAPFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2b);
}
}   // namespace f4m_140359880

// @f4 0x140359880
// ConcreteFormFactory<TESObjectWEAP,43>::GetFormName   tesform.h:215
namespace f4m_140359890 {
class TESObjectWEAP;

enum class ENUM_FORM_ID : int;

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)> {
public:
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* name;
};

const char* ConcreteFormFactory<TESObjectWEAP, static_cast<ENUM_FORM_ID>(43)>::ConcreteFormFactory_GetFormName() const
{
    return name;
}
}   // namespace f4m_140359890

// @f4 0x140359890
// BGSProjectile::GetHasExplosionAltTrigger   bgsprojectile.h:169
namespace f4m_1403598a0 {
struct Record_1403598a0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int flags;
};
unsigned char BGSProjectile_GetHasExplosionAltTrigger(const Record_1403598a0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1403598a0

// @f4 0x1403598a0
// TESObjectWEAP::GetImpactDataSet   tesobjectweap.h:726
namespace f4m_1403598b0 {
struct FUN_1403598b0_Item
{
    uint8_t unk00[0x58];
    void*    value; // 0x58
};

// Reasoned: the item's value, or this object's default (0x1f0) without an item.
struct FUN_1403598b0_Owner
{
    void* TESObjectWEAP_GetImpactDataSet(const FUN_1403598b0_Item* item) const;

    uint8_t unk000[0x1f0];
    void*    defaultValue; // 0x1f0
};

void* FUN_1403598b0_Owner::TESObjectWEAP_GetImpactDataSet(const FUN_1403598b0_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}
}   // namespace f4m_1403598b0

// @f4 0x1403598c0
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::GetLast   bstarray.inl:546
namespace f4m_1403598d0 {
struct FUN_1403598d0_Entry
{
    uint8_t data[0x38];
};

// Reasoned: a BSTArray at 0x08 (data at 0x08, size at 0x18); its last entry.
struct FUN_1403598d0_Owner
{
    FUN_1403598d0_Entry* BSTArray_GetLast();

    uint64_t             unk00;
    FUN_1403598d0_Entry* data;     // 0x08
    uint64_t             capacity; // 0x10
    uint32_t             size;     // 0x18
};

FUN_1403598d0_Entry* FUN_1403598d0_Owner::BSTArray_GetLast()
{
    return &data[size - 1];
}
}   // namespace f4m_1403598d0

// @f4 0x1403598d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_1403598e0 {
struct HashEntry_1403598e0
{
    uint64_t value;     // 00
    HashEntry_1403598e0* next;    // 08
};

struct HashTable_1403598e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1403598e0* BSTScatterTableKernel_GetNewEntry(HashTable_1403598e0* table, HashEntry_1403598e0* entries)
{
    HashEntry_1403598e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1403598e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1403598e0

// @f4 0x140359920
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::GetObjectCategory   tesform.h:235
namespace f4m_140359930 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectWEAPFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140359930

// @f4 0x140359930
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::GetObjectName   tesform.h:233
namespace f4m_140359940 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140359940

// @f4 0x140359940
// ConcreteObjectFormFactory<TESObjectWEAP,43,12,1>::GetObjectType   tesform.h:234
namespace f4m_140359950 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectWEAP factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectWEAPFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xc);
}
}   // namespace f4m_140359950

// @f4 0x140359950
// TESObjectWEAP::GetObjectTypeName   tesobjectweap.h:977
namespace f4m_140359960 {
extern const char* const weaponTypeString[];

const char* TESObjectWEAP_GetObjectTypeName(const void* weapon)
{
    const char* record = static_cast<const char*>(weapon);
    const int8_t type = *reinterpret_cast<const int8_t*>(record + 0x2CF);
    return weaponTypeString[type];
}
}   // namespace f4m_140359960

// @f4 0x140359970
// TESObjectWEAP::GetOverrideProjectile   tesobjectweap.h:599
namespace f4m_140359980 {
// src: reasoned — reads a nested pointer from instance data or the base object.
void *GetNestedInstanceOrBasePointer(const void *owner, const void *instance) {
  if (instance) {
    const void *data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x98);
    if (data)
      return *static_cast<void *const *>(data);
  }
  const void *data = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(owner) + 0x230);
  if (data)
    return *static_cast<void *const *>(data);
  return 0;
}
}   // namespace f4m_140359980

// @f4 0x1403599a0
// TESObjectWEAP::GetPlayable   tesobjectweap.h:868
namespace f4m_1403599b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x110];
    uint32_t m110;
};

struct Object2
{
    uint8_t pad0[0x2a8];
    uint32_t m2a8;
};

bool TESObjectWEAP_GetPlayable(Object2* apArg1, Object* apArg2)
{
    uint8_t playable;
    if (apArg2 != 0)
    {
        playable = (uint8_t)((apArg2->m110 >> 0x14) & 1);
    }
    else
    {
        playable = (uint8_t)((apArg1->m2a8 >> 0x14) & 1);
    }
    return playable == 0;
}
}   // namespace f4m_1403599b0

// @f4 0x1403599d0
// TESObjectWEAP::GetPreventUseInNormalCombat   tesobjectweap.h:899
namespace f4m_1403599e0 {
// An object with packed flags at +0x2a8.  src: reasoned name
struct Flags {
    char unknown000[0x2a8];
    uint32_t bits;

    uint32_t TESObjectWEAP_GetPreventUseInNormalCombat() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::TESObjectWEAP_GetPreventUseInNormalCombat() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_1403599e0

// @f4 0x1403599e0
// ConcreteBoundObjectFormFactory<TESObjectWEAP,43,12,1>::GetPropertyBridge   tesobject.h:149
namespace f4m_1403599f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ConcreteBoundObjectFormFactory_GetPropertyBridge(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1403599f0

// @f4 0x1403599f0
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyCount   bgsmod_bridge.h:139
namespace f4m_140359a00 {
// The form type this object reports.
int Property_Bridge_GetPropertyCount()
{
    return 0x5f;
}
}   // namespace f4m_140359a00

// @f4 0x140359a00
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayName   bgsmod_bridge.h:178
namespace f4m_140359a10 {
class TESBoundObject;
class TBO_InstanceData;
class TESObjectWEAP {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry Property_Bridge_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140359a10
template <>
const char* Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = Property_Bridge_PropertyA[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace f4m_140359a10

// @f4 0x140359a40
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayNameGS   bgsmod_bridge.h:194
namespace f4m_140359a50 {
extern "C" {
    extern const void* DAT_1436e64d8[];
}

void* Property_Bridge_GetPropertyDisplayNameGS(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e64d8[offset];
}
}   // namespace f4m_140359a50

// @f4 0x140359a60
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayScale   bgsmod_bridge.h:206
namespace f4m_140359a70 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_140359a70
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_140359a70
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_140359a70* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_140359a70 Property_Bridge_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader_140359a70
{
	float Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_140359a70::Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const
{
	return Property_Bridge_PropertyA[a_index].GetFloat();
}
}   // namespace f4m_140359a70

// @f4 0x140359a90
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyHigherIsBad   bgsmod_bridge.h:218
namespace f4m_140359aa0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_1436e64e8[];

uint8_t Property_Bridge_GetPropertyHigherIsBad(void* object, uint32_t index)
{
    return DAT_1436e64e8[index].unknown000;
}
}   // namespace f4m_140359aa0

// @f4 0x140359ab0
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyIndex   bgsmod_bridge.h:148
namespace f4m_140359ac0 {
extern uint8_t DAT_1436e64d0[];

uint32_t Property_Bridge_GetPropertyIndex(uint64_t argument1,int64_t argument2)



{

  int value1;

  uint32_t value2;

  int64_t *value3;

  

  value2 = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(DAT_1436e64d0);

  do {

    if ((*value3 != 0) && (argument2 != 0)) {

      value1 = _stricmp((const char*)(*value3), (const char*)(argument2));

      if (value1 == 0) {

        return value2;

      }

    }

    value2 = value2 + 1;

    value3 = value3 + 6;

  } while (value2 < 0x5f);

  return 0xffffffff;

}
}   // namespace f4m_140359ac0

// @f4 0x140359b20
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyName   bgsmod_bridge.h:167
namespace f4m_140359b30 {
extern "C" {
    extern const void* DAT_1436e64d0[];
}

void* Property_Bridge_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e64d0[offset];
}
}   // namespace f4m_140359b30

// @f4 0x140359b40
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyValue   bgsmod_bridge.h:259
namespace f4m_140359b50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry Property_Bridge_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue_140359b50(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140359b50
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue_140359b50(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(Property_Bridge_PropertyA[auiIndex], instance, value);
}
}
}
}   // namespace f4m_140359b50

// @f4 0x140359b70
// TESObjectWEAP::GetReloadSeconds   tesobjectweap.h:549
namespace f4m_140359b80 {
struct Arg1;
struct Type1_98;
struct Object;
struct Type3_230;

struct Arg1
{
	char pad00[0x98];
	Type1_98* p98;
};

struct Type1_98
{
	char pad00[0x18];
	float f18;
};

struct Object
{
	char pad00[0x230];
	Type3_230* p230;
};

struct Type3_230
{
	char pad00[0x18];
	float f18;
};



float TESObjectWEAP_GetReloadSeconds(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_98* v0 = apArg1->p98;
	if (v0)
	{
	return v0->f18;
	}
	}
	Type3_230* v1 = apThis->p230;
	if (v1)
	{
	return v1->f18;
	}
	return 0.0f;
}
}   // namespace f4m_140359b80

// @f4 0x140359ba0
// TESObjectWEAP::GetReloadSpeed   tesobjectweap.h:428
namespace f4m_140359bb0 {
struct Obj_140359bb0 {
    uint8_t unk00[0x25c];
    float value25c;
};

struct Sub_140359bb0 {
    uint8_t unk00[0xc4];
    float valuec4;
};

extern "C" float TESObjectWEAP_GetReloadSpeed(Obj_140359bb0* self, Sub_140359bb0* sub)
{
    if (sub != nullptr) {
        return sub->valuec4;
    }
    return self->value25c;
}
}   // namespace f4m_140359bb0

// @f4 0x140359bc0
// TESObjectWEAP::GetReloadTime   tesobjectweap.h:562
namespace f4m_140359bd0 {
struct SpeedStats {
    uint8_t unk00[0x18];
    float value;
};

struct MovingActor {
    uint8_t unk00[0x98];
    SpeedStats* stats;
    uint8_t unka0[0x24];
    float scale;
};

struct MovementDefaults {
    float TESObjectWEAP_GetReloadTime(MovingActor* actor) const;

    uint8_t unk000[0x230];
    SpeedStats* stats;
    uint8_t unk238[0x24];
    float scale;
};

// The actor's (or the default) speed value divided by its scale.
float MovementDefaults::TESObjectWEAP_GetReloadTime(MovingActor* actor) const {
    float value = 0.0f;
    SpeedStats* source = (actor && actor->stats) ? actor->stats : stats;
    if (source) {
        value = source->value;
    }
    return value / (actor ? actor->scale : scale);
}
}   // namespace f4m_140359bd0

// @f4 0x140359c10
// TESObjectWEAP::GetRumblePattern   tesobjectweap.h:721
namespace f4m_140359c20 {
struct InnerRecord {
    char pad00[0x28];
    uint32_t value;
};

struct OuterRecord {
    char pad00[0x230];
    InnerRecord* inner;
};

int TESObjectWEAP_GetRumblePattern(OuterRecord* self)
{
    InnerRecord* inner = self->inner;
    if (inner)
        return (int)inner->value;
    return 0;
}
}   // namespace f4m_140359c20

// @f4 0x140359c30
// Main::GetSceneIsComplex   main.h:293
namespace f4m_140359c40 {
extern int32_t Main_iSceneIsComplex;

// Reasoned: whether the global counter is nonzero.
bool Main_GetSceneIsComplex()
{
    return Main_iSceneIsComplex != 0;
}
}   // namespace f4m_140359c40

// @f4 0x140359c40
// BSPointerHandleManagerInterface<Projectile,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:427
namespace f4m_140359c50 {
struct RefBase_140359c50 {
    virtual ~RefBase_140359c50();
    virtual void DeleteThis();
    volatile long refCount;

    void IncRef() {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_140359c50 {
    uint8_t pad[0x20];
    RefBase_140359c50 ref;
};

struct HandleEntry_140359c50 {
    uint32_t flags;
    uint32_t pad;
    RefBase_140359c50* objRef;
};

extern HandleEntry_140359c50 BSPointerHandleManager_HandleEntries[];

struct SmartPtr_140359c50 {
    TargetObj_140359c50* ptr;

    void Assign(TargetObj_140359c50* p) {
        TargetObj_140359c50* old = ptr;
        if (old != p) {
            if (p) {
                p->ref.IncRef();
            }
            ptr = p;
            if (old) {
                old->ref.DecRef();
            }
        }
    }

    void Clear() {
        TargetObj_140359c50* old = ptr;
        ptr = NULL;
        if (old) {
            old->ref.DecRef();
        }
    }
};

// Resolves a handle into a ref-counted smart pointer and clears stale entries.
// src: reasoned name
bool __fastcall ResolveHandle_140359c50(const uint32_t* handle, SmartPtr_140359c50& out) {
    uint32_t id = *handle;
    if (id != 0) {
        uint32_t index = id & 0x1FFFFF;
        uint32_t age = id & 0x3E00000;
        HandleEntry_140359c50* entry = &BSPointerHandleManager_HandleEntries[index];
        RefBase_140359c50* r = entry->objRef;
        TargetObj_140359c50* target = r ? reinterpret_cast<TargetObj_140359c50*>(reinterpret_cast<uintptr_t>(r) - 0x20) : NULL;
        out.Assign(target);
        uint32_t flags = entry->flags;
        if ((flags & 0x4000000) == 0 || (flags & 0x3E00000) != age || (static_cast<uint32_t>(out.ptr->ref.refCount) >> 11) != index) {
            out.Assign(NULL);
        }
    } else {
        if (out.ptr) {
            out.Clear();
        }
    }
    return out.ptr != NULL;
}
}   // namespace f4m_140359c50

// @f4 0x140359d80
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetViewablePropertyName   bgsmod_bridge.h:229
namespace f4m_140359d90 {
struct WeaponPropertyBridge;
struct WeaponPropertyOperations
{
    std::aligned_storage<0x10, 8>::type baseOperations;
    const char* (*getEncodedName)(const WeaponPropertyBridge*);
};

struct WeaponPropertyBridge
{
    const WeaponPropertyOperations* operations;

    const char* Property_Bridge_GetViewablePropertyName() const;
};

const char* WeaponPropertyBridge::Property_Bridge_GetViewablePropertyName() const
{
    const char* name = operations->getEncodedName(this);
    switch (name[0])
    {
    case 'e':
    case 'p':
    case 'v':
        return name + 2;
    default:
        return name + 1;
    }
}
}   // namespace f4m_140359d90

// @f4 0x140359db0
// TESLeveledList::HasObject   tesleveledlist.h:263
namespace f4m_140359dc0 {
// src: PC_PDB_2019 0x140359dc0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};

struct LEVELED_OBJECT
{
    TESForm* pForm;
    char pad08[0x10];
};

struct Lambda_140359dc0
{
    unsigned int& raiFormID;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        return apForm->formID != raiFormID ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class TESLeveledList
{
public:
    virtual ~TESLeveledList();
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);
    BSContainer::ForEachResult TESLeveledList_ForEachNonListFormRecursive(Lambda_140359dc0& arFunctor); // ForEachNonListFormRecursive<lambda>
    bool HasObject(unsigned int aiFormID);
    char pad08[0x10];
    LEVELED_OBJECT* pLeveledListA; // +0x18
    char pad20[0x09];
    unsigned char cNumLeveledList; // +0x29
};

bool TESLeveledList::HasObject(unsigned int aiFormID)
{
    Lambda_140359dc0 kFunctor = { aiFormID };
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < cNumLeveledList && eResult == BSContainer::kContinue; ++i)
    {
        TESForm* pForm = pLeveledListA[i].pForm;
        if (pForm)
        {
            TESLeveledList* pList = GetFormAsLeveledList(pForm);
            if (pList)
                eResult = pList->TESLeveledList_ForEachNonListFormRecursive(kFunctor);
            else
                eResult = kFunctor(pLeveledListA[i].pForm);
        }
    }
    return eResult == BSContainer::kStop;
}
}   // namespace f4m_140359dc0

// @f4 0x140359eb0
// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140359ec0 {
struct DispatchView140359ec0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView140359ec0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView140359ec0 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140359ec0

// @f4 0x140359ef0
// WeaponUtils::`anonymous namespace'::InitializeArrays   tesobjectweap.cpp:206
namespace f4m_140359f00 {
struct BSFixedString {
    void* data;
    ~BSFixedString();
};

extern uint8_t DAT_1458e3f10;
extern BSFixedString DAT_1458e3e20;
extern BSFixedString DAT_1458e3e28;
extern BSFixedString DAT_1458e3e30;
extern BSFixedString DAT_1458e3e38;
extern BSFixedString DAT_1458e3e40;
extern BSFixedString DAT_1458e3e48;
extern BSFixedString DAT_1458e3e50;
extern BSFixedString DAT_1458e3e58;
extern BSFixedString DAT_1458e3e60;
extern BSFixedString DAT_1458e3e68;
extern BSFixedString DAT_1458e3e70;
extern BSFixedString DAT_1458e3e78;
extern BSFixedString FixedStrings_strWeapon;
extern BSFixedString FixedStrings_strSwordBone;
extern BSFixedString FixedStrings_strDaggerBone;
extern BSFixedString FixedStrings_strAxeBone;
extern BSFixedString FixedStrings_strMaceBone;
extern BSFixedString FixedStrings_strWeapBackBone;
extern BSFixedString FixedStrings_strBowBone;

extern BSFixedString DAT_1458e3e80;

void BSFixedString_op_assign(BSFixedString* dst, BSFixedString* src);
BSFixedString* BSFixedString_ctor(BSFixedString* out);
void BSFixedString_op_assign_2(BSFixedString* dst, BSFixedString* src);

void WeaponUtils_InitializeArrays()
{
    if (!DAT_1458e3f10) {
        DAT_1458e3f10 = 1;
        BSFixedString_op_assign(&DAT_1458e3e20, &FixedStrings_strWeapon);
        BSFixedString_op_assign(&DAT_1458e3e28, &FixedStrings_strSwordBone);
        BSFixedString_op_assign(&DAT_1458e3e30, &FixedStrings_strDaggerBone);
        BSFixedString_op_assign(&DAT_1458e3e38, &FixedStrings_strAxeBone);
        BSFixedString_op_assign(&DAT_1458e3e40, &FixedStrings_strMaceBone);
        BSFixedString_op_assign(&DAT_1458e3e48, &FixedStrings_strWeapBackBone);
        BSFixedString_op_assign(&DAT_1458e3e50, &FixedStrings_strWeapBackBone);
        BSFixedString_op_assign(&DAT_1458e3e58, &FixedStrings_strBowBone);
        BSFixedString_op_assign(&DAT_1458e3e60, &FixedStrings_strWeapon);
        BSFixedString_op_assign(&DAT_1458e3e68, &FixedStrings_strWeapon);
        BSFixedString_op_assign(&DAT_1458e3e70, &FixedStrings_strWeapon);
        BSFixedString_op_assign(&DAT_1458e3e78, &FixedStrings_strWeapon);
        void* storage[1];
        BSFixedString* temp = (BSFixedString*)storage;
        BSFixedString* value = BSFixedString_ctor(temp);
        BSFixedString_op_assign_2(&DAT_1458e3e80, value);
        temp->~BSFixedString();
    }
}
}   // namespace f4m_140359f00

// @f4 0x14035a0c0
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14035a0d0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14035a0d0

// @f4 0x14035a0f0
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_14035a100 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_14035a100

// @f4 0x14035a170
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_14035a180 {
// A pooled 0x80-byte node.
struct PoolNode
{
    uint8_t unk00[0x30];
    PoolNode* next;   // 0x30
    uint8_t unk38[0x30];
    uint32_t count;   // 0x68
    uint8_t unk6c[0x14];
};

// Node pool: fresh nodes come from the block allocator, released ones are kept on a free list.
struct NodePool
{
    uint8_t unk00[0xc];
    uint32_t allocatedUnits;  // 0x0c
    uint8_t unk10[0x8];
    PoolNode* freeList;       // 0x18

    PoolNode* BSTBTreePolicy_NewNode();
};

PoolNode* BSTObjectArenaScrapAlloc_Allocate(NodePool* pool, size_t size);

// Takes a node from the free list (or allocates one) and resets its link and count.
PoolNode* NodePool::BSTBTreePolicy_NewNode()
{
    PoolNode* node = freeList;
    if (node)
    {
        freeList = node->next;
    }
    else
    {
        node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(PoolNode));
        allocatedUnits += 6;
    }
    node->next = 0;
    node->count = 0;
    return node;
}
}   // namespace f4m_14035a180

// @f4 0x14035a1c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_14035a1d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14035a1d0

// @f4 0x14035a1d0
// BSTEventSource<WeaponFiredEvent>::Notify   bstevent.h:207
namespace f4m_14035a1e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14035a1e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14035a1e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14035a1e0;
class Unknown14035a1e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14035a1e0 {
public:
    virtual ~UnknownSink14035a1e0();
    virtual int ProcessEvent(const UnknownEvent14035a1e0* event, Unknown14035a1e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14035a1e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14035a1e0*> sinks;
    BSTArray<UnknownSink14035a1e0*> pendingRegisters;
    BSTArray<UnknownSink14035a1e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent14035a1e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14035a1e0::BSTEventSource_Notify(const UnknownEvent14035a1e0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14035a1e0

// @f4 0x14035a8f0
// BSTEventSource<WeaponFiredEvent>::RegisterSink   bstevent.h:131
namespace f4m_14035a900 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14035a900

// @f4 0x14035aaa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14035aab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14035aab0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14035ac00
// BSTHashMapBase<BSTHashMapTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTDefaultScatterTable<unsigned int,enum MELEE_ATTACK_SPEED> > >::RemoveAt   bsthashmap.h:228
namespace f4m_14035ac10 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_14035ac10
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_14035ac10
{
	void*           vtbl;   // 00
	Table_14035ac10 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_14035ac10::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_14035ac10* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14035ac10

// @f4 0x14035ac60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:681
namespace f4m_14035ac70 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_14035ac70

// @f4 0x14035ac90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1150
namespace f4m_14035aca0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_14035aca0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_14035aca0::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_14035aca0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14035aca0

// @f4 0x14035acf0
// BSTArray<BSTEventSink<WeaponFiredEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14035ad00 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWeaponFiredEventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWeaponFiredEvent*));
    size -= count;
}
}   // namespace f4m_14035ad00

// @f4 0x14035adc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:370
namespace f4m_14035add0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14035add0

// @f4 0x14035af60
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_14035af70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    void* m0;
    uintptr_t m8;
};

extern "C" bool BSTBTreePolicy_InsertEntry(void*, void*, uint32_t*, void*, void*, void*, void*, unsigned char);
extern "C" void* SubgraphIdentifier_ctor(void*);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, unsigned int);

bool BSTBTreePolicy_SetAtIfNotPresentImpl_2(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj40 tmp;
    uint32_t tmp3;
    uint8_t tmp2;
    StackObj50 tmp4;

    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m30;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 6;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        apArg1->m10 = value4;
        value4->m30 = 0;
    }

    SubgraphIdentifier_ctor(&tmp);
    void* value6 = apArg1->m10;
    tmp4.m0 = &tmp2;
    tmp.m8 = 0;
    tmp3 = 0;
    tmp4.m8 = 1;

    bool result3 = BSTBTreePolicy_InsertEntry(apArg1, value6, &tmp3, &tmp, apArg2, apArg3, &tmp4, 1);

    if (tmp3 != 0)
    {
        Object4* value10;
        if (apArg1->m18 != 0)
        {
            void* value8 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m30;
            value10 = (Object4*)value8;
        }
        else
        {
            void* result4 = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->mc += 6;
            value10 = (Object4*)result4;
        }
        value10->m68 = 1;
        value10->m30 = value6;
        value10->m0 = tmp.m0;
        value10->m38 = (void*)tmp.m8;
        apArg1->m10 = value10;
    }

    apArg1->m8 += tmp4.m8;
    return result3;
}
}   // namespace f4m_14035af70

// @f4 0x14035b090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum MELEE_ATTACK_SPEED,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_14035b0a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14035b0a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14035b0a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14035b0a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_14035b0a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14035b0a0

// @f4 0x14035b230
// BSTArray<NiPoint2,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14035b240 {
struct NiPoint2;  // NiPoint2
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint2, BSScrapArrayAllocator>
struct NiPoint2ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint2ArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 8  /* sizeof(NiPoint2) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 8  /* sizeof(NiPoint2) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14035b240

// @f4 0x14035b320
// BSTBTreePolicy<SubgraphIdentifier,SubgraphIdentifier,BSTScrapSet<SubgraphIdentifier>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_14035b330 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_14035b330

// @f4 0x14035b3c0
// BSTEventSource<WeaponFiredEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14035b3d0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14035b3d0

// @f4 0x1429c6640
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c6650 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c6650

// @f4 0x1429c6660
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c6670 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c6670

// @f4 0x1429c6680
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c6690 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c6690

// @f4 0x1429c6690
// `dynamic initializer for 'MeleeAttackSpeedMap''   tesobjectweap.cpp:144
namespace f4m_1429c66a0 {
void destroy_MeleeAttackSpeedMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MeleeAttackSpeedMap()
{
    atexit_f(destroy_MeleeAttackSpeedMap);
}
}   // namespace f4m_1429c66a0

// @f4 0x1429c66a0
// `anonymous namespace'::`dynamic initializer for 'WEAPON_PROJECTILE_NODE''   tesobjectweap.cpp:171
namespace f4m_1429c66b0 {
class BSFixedString;

extern BSFixedString WEAPON_PROJECTILE_NODE_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_WEAPON_PROJECTILE_NODE();
extern int atexit_f(void (*cleanup)());

void init_WEAPON_PROJECTILE_NODE()
{
    BSFixedString_ctor_2(&WEAPON_PROJECTILE_NODE_f, "ProjectileNode");
    atexit_f(destroy_WEAPON_PROJECTILE_NODE);
}
}   // namespace f4m_1429c66b0

// @f4 0x1429c66d0
// `anonymous namespace'::`dynamic initializer for 'WEAPON_PROJECTILE_NODE_BACKUP''   tesobjectweap.cpp:172
namespace f4m_1429c66e0 {
class BSFixedString;

extern BSFixedString WEAPON_PROJECTILE_NODE_BACKUP_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_WEAPON_PROJECTILE_NODE_BACKUP();
extern int atexit_f(void (*cleanup)());

void init_WEAPON_PROJECTILE_NODE_BACKUP()
{
    BSFixedString_ctor_2(&WEAPON_PROJECTILE_NODE_BACKUP_f, "##ProjectileNode");
    atexit_f(destroy_WEAPON_PROJECTILE_NODE_BACKUP);
}
}   // namespace f4m_1429c66e0

// @f4 0x1429c6700
// `anonymous namespace'::`dynamic initializer for 'WEAPregister''   tesobjectweap.cpp:174
namespace f4m_1429c6710 {
extern unsigned char DAT_1458e3d71[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsWEAP_f();

void init_WEAPregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3d71, 0x2b, GetComponentsWEAP_f);
}
}   // namespace f4m_1429c6710

// @f4 0x1429c6720
// `dynamic initializer for 'WeaponEquipSlot''   tesobjectweap.cpp:133
namespace f4m_1429c6730 {
extern unsigned char WeaponEquipSlot_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WeaponEquipSlot();

void init_WeaponEquipSlot()
{
    BGSDefaultObject_ctor(WeaponEquipSlot_f, "Weapon Equip Slot", 0x7c, "Default Equip Slot for weapons");
    atexit_f(destroy_WeaponEquipSlot);
}
}   // namespace f4m_1429c6730

// @f4 0x1429c6760
// WeaponUtils::`dynamic initializer for 'WeaponFiredEventSource''   tesobjectweap.cpp:257
namespace f4m_1429c6770 {
extern void *volatile WeaponUtils_WeaponFiredEventSource;
extern volatile uint32_t DAT_1458e3e94;
extern char DAT_1458e3e98;
extern char DAT_1458e3ea8;
extern char DAT_1458e3eb0;
extern char DAT_1458e3ec0;
extern char DAT_1458e3ec8;
extern char DAT_1458e3ed8;
extern bool DAT_1458e3ee0;
extern char WeaponUtils_destroy_WeaponFiredEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_f(void *object);

// src: reasoned name: initializes a group of global engine objects.
void WeaponUtils_init_WeaponFiredEventSource() {
  DAT_1458e3e94 = 0;
  (void)WeaponUtils_WeaponFiredEventSource;
  BSTArrayHeapAllocator_ctor(&DAT_1458e3e98);
  BSTArrayBase_ctor(&DAT_1458e3ea8);
  BSTArrayHeapAllocator_ctor(&DAT_1458e3eb0);
  BSTArrayBase_ctor(&DAT_1458e3ec0);
  BSTArrayHeapAllocator_ctor(&DAT_1458e3ec8);
  BSTArrayBase_ctor(&DAT_1458e3ed8);
  DAT_1458e3ee0 = false;
  atexit_f(&WeaponUtils_destroy_WeaponFiredEventSource);
}
}   // namespace f4m_1429c6770

// @f4 0x1429c67e0
// `dynamic initializer for 'WeaponRequiresMods''   tesobjectweap.cpp:136
namespace f4m_1429c67f0 {
extern unsigned char WeaponRequiresMods_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WeaponRequiresMods();

void init_WeaponRequiresMods()
{
    BGSDefaultObject_ctor(WeaponRequiresMods_f, "Weapon Requires Mods Keyword", 4, "Indicates the weapon requires mods to be functional");
    atexit_f(destroy_WeaponRequiresMods);
}
}   // namespace f4m_1429c67f0

// @f4 0x1429c6a20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c6a30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c6a30

// @f4 0x1429c6f10
// `dynamic initializer for 'fCombatSneakStaffMult''   tesobjectweap.cpp:640
namespace f4m_1429c6f20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fCombatSneakStaffMult_f;
void SettingDestructor_fCombatSneakStaffMult();
int atexit_f(void (*apFunc)());

// src: STRING "fCombatSneakStaffMult"
void InitGameSetting_fCombatSneakStaffMult()
{
    GameSettingCollection::Register(&fCombatSneakStaffMult_f, 1.0f);
    atexit_f(SettingDestructor_fCombatSneakStaffMult);
}
}   // namespace f4m_1429c6f20

// @f4 0x1429c6f80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c6f90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c6f90

// @f4 0x1429c6fa0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c6fb0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c6fb0

// @f4 0x1429c7030
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapcNumProjectiles''   tesobjectweapbridge.cxx:594
namespace f4m_1429c7040 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapcNumProjectiles;
void SettingDestructor_fPropModScaleWeapcNumProjectiles();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapcNumProjectiles"
void InitGameSetting_fPropModScaleWeapcNumProjectiles()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapcNumProjectiles, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapcNumProjectiles);
}
}   // namespace f4m_1429c7040

// @f4 0x1429c70a0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapeHitBehavior''   tesobjectweapbridge.cxx:544
namespace f4m_1429c70b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeHitBehavior;
void SettingDestructor_fPropModScaleWeapeHitBehavior();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapeHitBehavior"
void InitGameSetting_fPropModScaleWeapeHitBehavior()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeHitBehavior, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapeHitBehavior);
}
}   // namespace f4m_1429c70b0

// @f4 0x1429c7110
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapeSoundLevel''   tesobjectweapbridge.cxx:608
namespace f4m_1429c7120 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeSoundLevel;
void SettingDestructor_fPropModScaleWeapeSoundLevel();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapeSoundLevel"
void InitGameSetting_fPropModScaleWeapeSoundLevel()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeSoundLevel, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapeSoundLevel);
}
}   // namespace f4m_1429c7120

// @f4 0x1429c71f0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapeType''   tesobjectweapbridge.cxx:548
namespace f4m_1429c7200 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapeType;
void SettingDestructor_fPropModScaleWeapeType();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapeType"
void InitGameSetting_fPropModScaleWeapeType()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapeType, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapeType);
}
}   // namespace f4m_1429c7200

// @f4 0x1429c7260
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelBaseStability''   tesobjectweapbridge.cxx:588
namespace f4m_1429c7270 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelBaseStability;
void SettingDestructor_fPropModScaleWeapfAimModelBaseStability();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelBaseStability"
void InitGameSetting_fPropModScaleWeapfAimModelBaseStability()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelBaseStability);
}
}   // namespace f4m_1429c7270

// @f4 0x1429c72d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeDecreasePerSec''   tesobjectweapbridge.cxx:576
namespace f4m_1429c72e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec;
void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec"
void InitGameSetting_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_1429c72e0

// @f4 0x1429c7340
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeIncreasePerShot''   tesobjectweapbridge.cxx:575
namespace f4m_1429c7350 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot;
void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot"
void InitGameSetting_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_1429c7350

// @f4 0x1429c73b0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeIronSightsMultiplier''   tesobjectweapbridge.cxx:587
namespace f4m_1429c73c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier;
void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_1429c73c0

// @f4 0x1429c7420
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelConeSneakMultiplier''   tesobjectweapbridge.cxx:578
namespace f4m_1429c7430 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier;
void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier"
void InitGameSetting_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_1429c7430

// @f4 0x1429c7490
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelMaxConeDegrees''   tesobjectweapbridge.cxx:574
namespace f4m_1429c74a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees;
void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees"
void InitGameSetting_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_1429c74a0

// @f4 0x1429c7570
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilArcDeg''   tesobjectweapbridge.cxx:585
namespace f4m_1429c7580 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_1429c7580

// @f4 0x1429c75e0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilArcRotateDeg''   tesobjectweapbridge.cxx:586
namespace f4m_1429c75f0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_1429c75f0

// @f4 0x1429c7650
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilDiminishSightsMult''   tesobjectweapbridge.cxx:580
namespace f4m_1429c7660 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_1429c7660

// @f4 0x1429c76c0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilDiminishSpringForce''   tesobjectweapbridge.cxx:579
namespace f4m_1429c76d0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_1429c76d0

// @f4 0x1429c7730
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilHipMult''   tesobjectweapbridge.cxx:583
namespace f4m_1429c7740 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilHipMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_1429c7740

// @f4 0x1429c77a0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilMaxDegPerShot''   tesobjectweapbridge.cxx:581
namespace f4m_1429c77b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_1429c77b0

// @f4 0x1429c7810
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAimModelRecoilMinDegPerShot''   tesobjectweapbridge.cxx:582
namespace f4m_1429c7820 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot;
void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot"
void InitGameSetting_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_1429c7820

// @f4 0x1429c7880
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAttackActionPointCost''   tesobjectweapbridge.cxx:613
namespace f4m_1429c7890 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackActionPointCost;
void SettingDestructor_fPropModScaleWeapfAttackActionPointCost();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackActionPointCost"
void InitGameSetting_fPropModScaleWeapfAttackActionPointCost()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAttackActionPointCost);
}
}   // namespace f4m_1429c7890

// @f4 0x1429c78f0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAttackDelaySec''   tesobjectweapbridge.cxx:539
namespace f4m_1429c7900 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackDelaySec;
void SettingDestructor_fPropModScaleWeapfAttackDelaySec();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackDelaySec"
void InitGameSetting_fPropModScaleWeapfAttackDelaySec()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackDelaySec, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAttackDelaySec);
}
}   // namespace f4m_1429c7900

// @f4 0x1429c7960
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfAttackSeconds''   tesobjectweapbridge.cxx:612
namespace f4m_1429c7970 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfAttackSeconds;
void SettingDestructor_fPropModScaleWeapfAttackSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfAttackSeconds"
void InitGameSetting_fPropModScaleWeapfAttackSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfAttackSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfAttackSeconds);
}
}   // namespace f4m_1429c7970

// @f4 0x1429c79d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfColorRemappingIndex''   tesobjectweapbridge.cxx:619
namespace f4m_1429c79e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfColorRemappingIndex;
void SettingDestructor_fPropModScaleWeapfColorRemappingIndex();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfColorRemappingIndex"
void InitGameSetting_fPropModScaleWeapfColorRemappingIndex()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfColorRemappingIndex);
}
}   // namespace f4m_1429c79e0

// @f4 0x1429c7a40
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfCriticalChargeBonus''   tesobjectweapbridge.cxx:543
namespace f4m_1429c7a50 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfCriticalChargeBonus;
void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalChargeBonus"
void InitGameSetting_fPropModScaleWeapfCriticalChargeBonus()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfCriticalChargeBonus);
}
}   // namespace f4m_1429c7a50

// @f4 0x1429c7ab0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfCriticalDamageMult''   tesobjectweapbridge.cxx:547
namespace f4m_1429c7ac0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfCriticalDamageMult;
void SettingDestructor_fPropModScaleWeapfCriticalDamageMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfCriticalDamageMult"
void InitGameSetting_fPropModScaleWeapfCriticalDamageMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfCriticalDamageMult);
}
}   // namespace f4m_1429c7ac0

// @f4 0x1429c7b90
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfFOVMult''   tesobjectweapbridge.cxx:590
namespace f4m_1429c7ba0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFOVMult;
void SettingDestructor_fPropModScaleWeapfFOVMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFOVMult"
void InitGameSetting_fPropModScaleWeapfFOVMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFOVMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfFOVMult);
}
}   // namespace f4m_1429c7ba0

// @f4 0x1429c7c00
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfFireSeconds''   tesobjectweapbridge.cxx:592
namespace f4m_1429c7c10 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFireSeconds;
void SettingDestructor_fPropModScaleWeapfFireSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFireSeconds"
void InitGameSetting_fPropModScaleWeapfFireSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFireSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfFireSeconds);
}
}   // namespace f4m_1429c7c10

// @f4 0x1429c7c70
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfFullPowerSeconds''   tesobjectweapbridge.cxx:614
namespace f4m_1429c7c80 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfFullPowerSeconds;
void SettingDestructor_fPropModScaleWeapfFullPowerSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfFullPowerSeconds"
void InitGameSetting_fPropModScaleWeapfFullPowerSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfFullPowerSeconds);
}
}   // namespace f4m_1429c7c80

// @f4 0x1429c7ce0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfMaxRange''   tesobjectweapbridge.cxx:538
namespace f4m_1429c7cf0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMaxRange;
void SettingDestructor_fPropModScaleWeapfMaxRange();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMaxRange"
void InitGameSetting_fPropModScaleWeapfMaxRange()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMaxRange, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfMaxRange);
}
}   // namespace f4m_1429c7cf0

// @f4 0x1429c7d50
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfMinPowerPerShot''   tesobjectweapbridge.cxx:615
namespace f4m_1429c7d60 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMinPowerPerShot;
void SettingDestructor_fPropModScaleWeapfMinPowerPerShot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinPowerPerShot"
void InitGameSetting_fPropModScaleWeapfMinPowerPerShot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfMinPowerPerShot);
}
}   // namespace f4m_1429c7d60

// @f4 0x1429c7dc0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfMinRange''   tesobjectweapbridge.cxx:537
namespace f4m_1429c7dd0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfMinRange;
void SettingDestructor_fPropModScaleWeapfMinRange();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfMinRange"
void InitGameSetting_fPropModScaleWeapfMinRange()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfMinRange, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfMinRange);
}
}   // namespace f4m_1429c7dd0

// @f4 0x1429c7e30
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfOutOfRangeDamageMult''   tesobjectweapbridge.cxx:541
namespace f4m_1429c7e40 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult;
void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult"
void InitGameSetting_fPropModScaleWeapfOutOfRangeDamageMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_1429c7e40

// @f4 0x1429c7ea0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfReach''   tesobjectweapbridge.cxx:536
namespace f4m_1429c7eb0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfReach;
void SettingDestructor_fPropModScaleWeapfReach();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReach"
void InitGameSetting_fPropModScaleWeapfReach()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfReach, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfReach);
}
}   // namespace f4m_1429c7eb0

// @f4 0x1429c7f10
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfReloadSpeed''   tesobjectweapbridge.cxx:535
namespace f4m_1429c7f20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfReloadSpeed;
void SettingDestructor_fPropModScaleWeapfReloadSpeed();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfReloadSpeed"
void InitGameSetting_fPropModScaleWeapfReloadSpeed()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfReloadSpeed, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfReloadSpeed);
}
}   // namespace f4m_1429c7f20

// @f4 0x1429c7ff0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfSightedTransitionSeconds''   tesobjectweapbridge.cxx:593
namespace f4m_1429c8000 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds;
void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds"
void InitGameSetting_fPropModScaleWeapfSightedTransitionSeconds()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds);
}
}   // namespace f4m_1429c8000

// @f4 0x1429c8060
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfSoundLevelMult''   tesobjectweapbridge.cxx:610
namespace f4m_1429c8070 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSoundLevelMult;
void SettingDestructor_fPropModScaleWeapfSoundLevelMult();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSoundLevelMult"
void InitGameSetting_fPropModScaleWeapfSoundLevelMult()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSoundLevelMult, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfSoundLevelMult);
}
}   // namespace f4m_1429c8070

// @f4 0x1429c80d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfSpeed''   tesobjectweapbridge.cxx:534
namespace f4m_1429c80e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfSpeed;
void SettingDestructor_fPropModScaleWeapfSpeed();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfSpeed"
void InitGameSetting_fPropModScaleWeapfSpeed()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfSpeed, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfSpeed);
}
}   // namespace f4m_1429c80e0

// @f4 0x1429c8140
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapfWeight''   tesobjectweapbridge.cxx:571
namespace f4m_1429c8150 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapfWeight;
void SettingDestructor_fPropModScaleWeapfWeight();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapfWeight"
void InitGameSetting_fPropModScaleWeapfWeight()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapfWeight, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapfWeight);
}
}   // namespace f4m_1429c8150

// @f4 0x1429c81b0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAmmo''   tesobjectweapbridge.cxx:604
namespace f4m_1429c81c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAmmo;
void SettingDestructor_fPropModScaleWeappAmmo();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAmmo"
void InitGameSetting_fPropModScaleWeappAmmo()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAmmo, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAmmo);
}
}   // namespace f4m_1429c81c0

// @f4 0x1429c8220
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackFailSound''   tesobjectweapbridge.cxx:598
namespace f4m_1429c8230 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackFailSound;
void SettingDestructor_fPropModScaleWeappAttackFailSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackFailSound"
void InitGameSetting_fPropModScaleWeappAttackFailSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackFailSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackFailSound);
}
}   // namespace f4m_1429c8230

// @f4 0x1429c8290
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackLoop''   tesobjectweapbridge.cxx:597
namespace f4m_1429c82a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackLoop;
void SettingDestructor_fPropModScaleWeappAttackLoop();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackLoop"
void InitGameSetting_fPropModScaleWeappAttackLoop()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackLoop, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackLoop);
}
}   // namespace f4m_1429c82a0

// @f4 0x1429c8300
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackSound2D''   tesobjectweapbridge.cxx:596
namespace f4m_1429c8310 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackSound2D;
void SettingDestructor_fPropModScaleWeappAttackSound2D();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound2D"
void InitGameSetting_fPropModScaleWeappAttackSound2D()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackSound2D, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackSound2D);
}
}   // namespace f4m_1429c8310

// @f4 0x1429c8370
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappAttackSound''   tesobjectweapbridge.cxx:595
namespace f4m_1429c8380 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappAttackSound;
void SettingDestructor_fPropModScaleWeappAttackSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappAttackSound"
void InitGameSetting_fPropModScaleWeappAttackSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappAttackSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappAttackSound);
}
}   // namespace f4m_1429c8380

// @f4 0x1429c83e0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappEffect''   tesobjectweapbridge.cxx:607
namespace f4m_1429c83f0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEffect;
void SettingDestructor_fPropModScaleWeappEffect();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappEffect"
void InitGameSetting_fPropModScaleWeappEffect()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEffect, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappEffect);
}
}   // namespace f4m_1429c83f0

// @f4 0x1429c8450
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappEquipSlot''   tesobjectweapbridge.cxx:606
namespace f4m_1429c8460 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEquipSlot;
void SettingDestructor_fPropModScaleWeappEquipSlot();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSlot"
void InitGameSetting_fPropModScaleWeappEquipSlot()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEquipSlot, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappEquipSlot);
}
}   // namespace f4m_1429c8460

// @f4 0x1429c84c0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappEquipSound''   tesobjectweapbridge.cxx:600
namespace f4m_1429c84d0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappEquipSound;
void SettingDestructor_fPropModScaleWeappEquipSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappEquipSound"
void InitGameSetting_fPropModScaleWeappEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappEquipSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappEquipSound);
}
}   // namespace f4m_1429c84d0

// @f4 0x1429c8530
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappFastEquipSound''   tesobjectweapbridge.cxx:602
namespace f4m_1429c8540 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappFastEquipSound;
void SettingDestructor_fPropModScaleWeappFastEquipSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappFastEquipSound"
void InitGameSetting_fPropModScaleWeappFastEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappFastEquipSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappFastEquipSound);
}
}   // namespace f4m_1429c8540

// @f4 0x1429c85a0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappIdleSound''   tesobjectweapbridge.cxx:599
namespace f4m_1429c85b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappIdleSound;
void SettingDestructor_fPropModScaleWeappIdleSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappIdleSound"
void InitGameSetting_fPropModScaleWeappIdleSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappIdleSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappIdleSound);
}
}   // namespace f4m_1429c85b0

// @f4 0x1429c8610
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappImpactDataSet''   tesobjectweapbridge.cxx:603
namespace f4m_1429c8620 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappImpactDataSet;
void SettingDestructor_fPropModScaleWeappImpactDataSet();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappImpactDataSet"
void InitGameSetting_fPropModScaleWeappImpactDataSet()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappImpactDataSet, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappImpactDataSet);
}
}   // namespace f4m_1429c8620

// @f4 0x1429c86f0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeappUnEquipSound''   tesobjectweapbridge.cxx:601
namespace f4m_1429c8700 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeappUnEquipSound;
void SettingDestructor_fPropModScaleWeappUnEquipSound();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeappUnEquipSound"
void InitGameSetting_fPropModScaleWeappUnEquipSound()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeappUnEquipSound, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeappUnEquipSound);
}
}   // namespace f4m_1429c8700

// @f4 0x1429c8760
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapuAimModelConeDecreaseDelayMs''   tesobjectweapbridge.cxx:577
namespace f4m_1429c8770 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs;
void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs"
void InitGameSetting_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_1429c8770

// @f4 0x1429c87d0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapuAimModelRecoilShotsForRunaway''   tesobjectweapbridge.cxx:584
namespace f4m_1429c87e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway;
void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway"
void InitGameSetting_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_1429c87e0

// @f4 0x1429c88b0
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapusAmmoCapacity''   tesobjectweapbridge.cxx:546
namespace f4m_1429c88c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusAmmoCapacity;
void SettingDestructor_fPropModScaleWeapusAmmoCapacity();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAmmoCapacity"
void InitGameSetting_fPropModScaleWeapusAmmoCapacity()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusAmmoCapacity, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapusAmmoCapacity);
}
}   // namespace f4m_1429c88c0

// @f4 0x1429c8920
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapusAttackDamage''   tesobjectweapbridge.cxx:569
namespace f4m_1429c8930 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusAttackDamage;
void SettingDestructor_fPropModScaleWeapusAttackDamage();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapusAttackDamage"
void InitGameSetting_fPropModScaleWeapusAttackDamage()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusAttackDamage, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapusAttackDamage);
}
}   // namespace f4m_1429c8930

// @f4 0x1429c8990
// WeaponProperties::`dynamic initializer for 'fPropModScaleWeapusRank''   tesobjectweapbridge.cxx:545
namespace f4m_1429c89a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting WeaponProperties_fPropModScaleWeapusRank;
void SettingDestructor_fPropModScaleWeapusRank();
int atexit_f(void (*apFunc)());

// src: STRING "fPropModScaleWeapusRank"
void InitGameSetting_fPropModScaleWeapusRank()
{
    GameSettingCollection::Register(&WeaponProperties_fPropModScaleWeapusRank, 1.0f);
    atexit_f(SettingDestructor_fPropModScaleWeapusRank);
}
}   // namespace f4m_1429c89a0

// @f4 0x1429c8a00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c8a10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c8a10

// @f4 0x1429c8a20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c8a30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c8a30

// @f4 0x1429c8b90
// `dynamic initializer for 'fStaggerDaggerAR''   tesobjectweap.cpp:2209
namespace f4m_1429c8ba0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fStaggerDaggerAR_f;
void SettingDestructor_fStaggerDaggerAR();
int atexit_f(void (*apFunc)());

// src: STRING "fStaggerDaggerAR"
void InitGameSetting_fStaggerDaggerAR()
{
    GameSettingCollection::Register(&fStaggerDaggerAR_f, 5.0f);
    atexit_f(SettingDestructor_fStaggerDaggerAR);
}
}   // namespace f4m_1429c8ba0

// @f4 0x1429c8c00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapEnchantment''   tesobjectweapbridge.cxx:609
namespace f4m_1429c8c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapEnchantment[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapEnchantment();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapEnchantment; registers the game setting and its exit handler.
int RegisterSPropModNameWeapEnchantment() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapEnchantment);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapEnchantment);
}
}   // namespace f4m_1429c8c10

// @f4 0x1429c8c60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapcAccuracyBonus''   tesobjectweapbridge.cxx:611
namespace f4m_1429c8c70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapcAccuracyBonus[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapcAccuracyBonus();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapcAccuracyBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcAccuracyBonus() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapcAccuracyBonus);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapcAccuracyBonus);
}
}   // namespace f4m_1429c8c70

// @f4 0x1429c8cc0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapcNumProjectiles''   tesobjectweapbridge.cxx:594
namespace f4m_1429c8cd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapcNumProjectiles[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapcNumProjectiles();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapcNumProjectiles; registers the game setting and its exit handler.
int RegisterSPropModNameWeapcNumProjectiles() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapcNumProjectiles);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapcNumProjectiles);
}
}   // namespace f4m_1429c8cd0

// @f4 0x1429c8d20
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeHitBehavior''   tesobjectweapbridge.cxx:544
namespace f4m_1429c8d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeHitBehavior[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeHitBehavior();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeHitBehavior; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeHitBehavior() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeHitBehavior);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeHitBehavior);
}
}   // namespace f4m_1429c8d30

// @f4 0x1429c8d80
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeSoundLevel''   tesobjectweapbridge.cxx:608
namespace f4m_1429c8d90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeSoundLevel[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeSoundLevel();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeSoundLevel; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeSoundLevel() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeSoundLevel);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeSoundLevel);
}
}   // namespace f4m_1429c8d90

// @f4 0x1429c8de0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeStaggerValue''   tesobjectweapbridge.cxx:618
namespace f4m_1429c8df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeStaggerValue[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeStaggerValue();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeStaggerValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeStaggerValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeStaggerValue);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeStaggerValue);
}
}   // namespace f4m_1429c8df0

// @f4 0x1429c8e40
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapeType''   tesobjectweapbridge.cxx:548
namespace f4m_1429c8e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapeType[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapeType();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapeType; registers the game setting and its exit handler.
int RegisterSPropModNameWeapeType() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapeType);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapeType);
}
}   // namespace f4m_1429c8e50

// @f4 0x1429c8ea0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelBaseStability''   tesobjectweapbridge.cxx:588
namespace f4m_1429c8eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelBaseStability[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelBaseStability();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelBaseStability; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelBaseStability() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelBaseStability);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelBaseStability);
}
}   // namespace f4m_1429c8eb0

// @f4 0x1429c8f00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeDecreasePerSec''   tesobjectweapbridge.cxx:576
namespace f4m_1429c8f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeDecreasePerSec();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeDecreasePerSec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeDecreasePerSec() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_1429c8f10

// @f4 0x1429c8f60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeIncreasePerShot''   tesobjectweapbridge.cxx:575
namespace f4m_1429c8f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeIncreasePerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIncreasePerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIncreasePerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_1429c8f70

// @f4 0x1429c8fc0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeIronSightsMultiplier''   tesobjectweapbridge.cxx:587
namespace f4m_1429c8fd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeIronSightsMultiplier();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeIronSightsMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeIronSightsMultiplier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_1429c8fd0

// @f4 0x1429c9020
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelConeSneakMultiplier''   tesobjectweapbridge.cxx:578
namespace f4m_1429c9030 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelConeSneakMultiplier();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelConeSneakMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeSneakMultiplier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_1429c9030

// @f4 0x1429c9080
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelMaxConeDegrees''   tesobjectweapbridge.cxx:574
namespace f4m_1429c9090 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelMaxConeDegrees();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelMaxConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMaxConeDegrees() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_1429c9090

// @f4 0x1429c90e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelMinConeDegrees''   tesobjectweapbridge.cxx:573
namespace f4m_1429c90f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelMinConeDegrees();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelMinConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMinConeDegrees() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelMinConeDegrees);
}
}   // namespace f4m_1429c90f0

// @f4 0x1429c9140
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilArcDeg''   tesobjectweapbridge.cxx:585
namespace f4m_1429c9150 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcDeg();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcDeg() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_1429c9150

// @f4 0x1429c91a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilArcRotateDeg''   tesobjectweapbridge.cxx:586
namespace f4m_1429c91b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcRotateDeg();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcRotateDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcRotateDeg() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_1429c91b0

// @f4 0x1429c9200
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilDiminishSightsMult''   tesobjectweapbridge.cxx:580
namespace f4m_1429c9210 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSightsMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSightsMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSightsMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_1429c9210

// @f4 0x1429c9260
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilDiminishSpringForce''   tesobjectweapbridge.cxx:579
namespace f4m_1429c9270 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSpringForce();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSpringForce; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSpringForce() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_1429c9270

// @f4 0x1429c92c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilHipMult''   tesobjectweapbridge.cxx:583
namespace f4m_1429c92d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilHipMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilHipMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilHipMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_1429c92d0

// @f4 0x1429c9320
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilMaxDegPerShot''   tesobjectweapbridge.cxx:581
namespace f4m_1429c9330 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMaxDegPerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMaxDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMaxDegPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_1429c9330

// @f4 0x1429c9380
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAimModelRecoilMinDegPerShot''   tesobjectweapbridge.cxx:582
namespace f4m_1429c9390 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMinDegPerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMinDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMinDegPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_1429c9390

// @f4 0x1429c93e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAttackActionPointCost''   tesobjectweapbridge.cxx:613
namespace f4m_1429c93f0 {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* SettingT_pCollection;
extern Registration WeaponProperties_sPropModNameWeapfAttackActionPointCost;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAttackActionPointCost();
void atexit_f(void (*cleanup)());

void WeaponProperties_init_sPropModNameWeapfAttackActionPointCost()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);
    etMemContextS = previousContext;
    atexit_f(WeaponProperties_destroy_sPropModNameWeapfAttackActionPointCost);
}
}   // namespace f4m_1429c93f0

// @f4 0x1429c9440
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAttackDelaySec''   tesobjectweapbridge.cxx:539
namespace f4m_1429c9450 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAttackDelaySec[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAttackDelaySec();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAttackDelaySec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackDelaySec() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAttackDelaySec);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAttackDelaySec);
}
}   // namespace f4m_1429c9450

// @f4 0x1429c94a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfAttackSeconds''   tesobjectweapbridge.cxx:612
namespace f4m_1429c94b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfAttackSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfAttackSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfAttackSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfAttackSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfAttackSeconds);
}
}   // namespace f4m_1429c94b0

// @f4 0x1429c9500
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfColorRemappingIndex''   tesobjectweapbridge.cxx:619
namespace f4m_1429c9510 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfColorRemappingIndex[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfColorRemappingIndex();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfColorRemappingIndex; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfColorRemappingIndex() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfColorRemappingIndex);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfColorRemappingIndex);
}
}   // namespace f4m_1429c9510

// @f4 0x1429c9560
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfCriticalChargeBonus''   tesobjectweapbridge.cxx:543
namespace f4m_1429c9570 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfCriticalChargeBonus[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfCriticalChargeBonus();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfCriticalChargeBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalChargeBonus() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfCriticalChargeBonus);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfCriticalChargeBonus);
}
}   // namespace f4m_1429c9570

// @f4 0x1429c95c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfCriticalDamageMult''   tesobjectweapbridge.cxx:547
namespace f4m_1429c95d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfCriticalDamageMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfCriticalDamageMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfCriticalDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalDamageMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfCriticalDamageMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfCriticalDamageMult);
}
}   // namespace f4m_1429c95d0

// @f4 0x1429c9620
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfDamageToWeaponMult''   tesobjectweapbridge.cxx:540
namespace f4m_1429c9630 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfDamageToWeaponMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfDamageToWeaponMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfDamageToWeaponMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfDamageToWeaponMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfDamageToWeaponMult);
}
}   // namespace f4m_1429c9630

// @f4 0x1429c9680
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfFOVMult''   tesobjectweapbridge.cxx:590
namespace f4m_1429c9690 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFOVMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfFOVMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfFOVMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFOVMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfFOVMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfFOVMult);
}
}   // namespace f4m_1429c9690

// @f4 0x1429c96e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfFireSeconds''   tesobjectweapbridge.cxx:592
namespace f4m_1429c96f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFireSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfFireSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfFireSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFireSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfFireSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfFireSeconds);
}
}   // namespace f4m_1429c96f0

// @f4 0x1429c9740
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfFullPowerSeconds''   tesobjectweapbridge.cxx:614
namespace f4m_1429c9750 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfFullPowerSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfFullPowerSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfFullPowerSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFullPowerSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfFullPowerSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfFullPowerSeconds);
}
}   // namespace f4m_1429c9750

// @f4 0x1429c97a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfMaxRange''   tesobjectweapbridge.cxx:538
namespace f4m_1429c97b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMaxRange[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfMaxRange();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfMaxRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMaxRange() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfMaxRange);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfMaxRange);
}
}   // namespace f4m_1429c97b0

// @f4 0x1429c9800
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfMinPowerPerShot''   tesobjectweapbridge.cxx:615
namespace f4m_1429c9810 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMinPowerPerShot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfMinPowerPerShot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfMinPowerPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinPowerPerShot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfMinPowerPerShot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfMinPowerPerShot);
}
}   // namespace f4m_1429c9810

// @f4 0x1429c9860
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfMinRange''   tesobjectweapbridge.cxx:537
namespace f4m_1429c9870 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfMinRange[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfMinRange();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfMinRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinRange() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfMinRange);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfMinRange);
}
}   // namespace f4m_1429c9870

// @f4 0x1429c98c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfOutOfRangeDamageMult''   tesobjectweapbridge.cxx:541
namespace f4m_1429c98d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfOutOfRangeDamageMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfOutOfRangeDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfOutOfRangeDamageMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_1429c98d0

// @f4 0x1429c9920
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfReach''   tesobjectweapbridge.cxx:536
namespace f4m_1429c9930 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfReach[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfReach();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfReach; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReach() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfReach);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfReach);
}
}   // namespace f4m_1429c9930

// @f4 0x1429c9980
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfReloadSpeed''   tesobjectweapbridge.cxx:535
namespace f4m_1429c9990 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfReloadSpeed[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfReloadSpeed();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfReloadSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReloadSpeed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfReloadSpeed);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfReloadSpeed);
}
}   // namespace f4m_1429c9990

// @f4 0x1429c99e0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSecondaryDamage''   tesobjectweapbridge.cxx:542
namespace f4m_1429c99f0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection;   // the GameSettingCollection singleton
extern Setting WeaponProperties_sPropModNameWeapfSecondaryDamage;   // GameSetting "sPropModNameWeapfSecondaryDamage"
void SettingT_InitCollection();   // creates the GameSettingCollection singleton on first use
void WeaponProperties_destroy_sPropModNameWeapfSecondaryDamage();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "sPropModNameWeapfSecondaryDamage": registers it with the GameSettingCollection.
// src: STRING "sPropModNameWeapfSecondaryDamage" (the key of the setting at WeaponProperties_sPropModNameWeapfSecondaryDamage)
void InitGameSetting_sPropModNameWeapfSecondaryDamage()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&WeaponProperties_sPropModNameWeapfSecondaryDamage);
    etMemContextS = uiSaved;
    atexit_f(WeaponProperties_destroy_sPropModNameWeapfSecondaryDamage);
}
}   // namespace f4m_1429c99f0

// @f4 0x1429c9a40
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSightedTransitionSeconds''   tesobjectweapbridge.cxx:593
namespace f4m_1429c9a50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSightedTransitionSeconds[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfSightedTransitionSeconds();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfSightedTransitionSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSightedTransitionSeconds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfSightedTransitionSeconds);
}
}   // namespace f4m_1429c9a50

// @f4 0x1429c9aa0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSoundLevelMult''   tesobjectweapbridge.cxx:610
namespace f4m_1429c9ab0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSoundLevelMult[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfSoundLevelMult();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfSoundLevelMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSoundLevelMult() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfSoundLevelMult);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfSoundLevelMult);
}
}   // namespace f4m_1429c9ab0

// @f4 0x1429c9b00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfSpeed''   tesobjectweapbridge.cxx:534
namespace f4m_1429c9b10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfSpeed[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfSpeed();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSpeed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfSpeed);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfSpeed);
}
}   // namespace f4m_1429c9b10

// @f4 0x1429c9b60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapfWeight''   tesobjectweapbridge.cxx:571
namespace f4m_1429c9b70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapfWeight[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapfWeight();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapfWeight; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfWeight() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapfWeight);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapfWeight);
}
}   // namespace f4m_1429c9b70

// @f4 0x1429c9bc0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAmmo''   tesobjectweapbridge.cxx:604
namespace f4m_1429c9bd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAmmo[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAmmo();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAmmo; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAmmo() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAmmo);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAmmo);
}
}   // namespace f4m_1429c9bd0

// @f4 0x1429c9c20
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackFailSound''   tesobjectweapbridge.cxx:598
namespace f4m_1429c9c30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackFailSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackFailSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackFailSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackFailSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackFailSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackFailSound);
}
}   // namespace f4m_1429c9c30

// @f4 0x1429c9c80
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackLoop''   tesobjectweapbridge.cxx:597
namespace f4m_1429c9c90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackLoop[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackLoop();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackLoop; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackLoop() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackLoop);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackLoop);
}
}   // namespace f4m_1429c9c90

// @f4 0x1429c9ce0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackSound2D''   tesobjectweapbridge.cxx:596
namespace f4m_1429c9cf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackSound2D[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackSound2D();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackSound2D; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound2D() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackSound2D);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackSound2D);
}
}   // namespace f4m_1429c9cf0

// @f4 0x1429c9d40
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappAttackSound''   tesobjectweapbridge.cxx:595
namespace f4m_1429c9d50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappAttackSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappAttackSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappAttackSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappAttackSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappAttackSound);
}
}   // namespace f4m_1429c9d50

// @f4 0x1429c9da0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappEffect''   tesobjectweapbridge.cxx:607
namespace f4m_1429c9db0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEffect[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappEffect();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappEffect; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEffect() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappEffect);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappEffect);
}
}   // namespace f4m_1429c9db0

// @f4 0x1429c9e00
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappEquipSlot''   tesobjectweapbridge.cxx:606
namespace f4m_1429c9e10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEquipSlot[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappEquipSlot();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappEquipSlot; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSlot() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappEquipSlot);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappEquipSlot);
}
}   // namespace f4m_1429c9e10

// @f4 0x1429c9e60
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappEquipSound''   tesobjectweapbridge.cxx:600
namespace f4m_1429c9e70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappEquipSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappEquipSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappEquipSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappEquipSound);
}
}   // namespace f4m_1429c9e70

// @f4 0x1429c9ec0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappFastEquipSound''   tesobjectweapbridge.cxx:602
namespace f4m_1429c9ed0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappFastEquipSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappFastEquipSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappFastEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappFastEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappFastEquipSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappFastEquipSound);
}
}   // namespace f4m_1429c9ed0

// @f4 0x1429c9f20
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappIdleSound''   tesobjectweapbridge.cxx:599
namespace f4m_1429c9f30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappIdleSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappIdleSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappIdleSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappIdleSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappIdleSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappIdleSound);
}
}   // namespace f4m_1429c9f30

// @f4 0x1429c9f80
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappImpactDataSet''   tesobjectweapbridge.cxx:603
namespace f4m_1429c9f90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappImpactDataSet[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappImpactDataSet();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappImpactDataSet; registers the game setting and its exit handler.
int RegisterSPropModNameWeappImpactDataSet() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappImpactDataSet);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappImpactDataSet);
}
}   // namespace f4m_1429c9f90

// @f4 0x1429c9fe0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappNPCAddAmmoList''   tesobjectweapbridge.cxx:605
namespace f4m_1429c9ff0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappNPCAddAmmoList[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappNPCAddAmmoList();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappNPCAddAmmoList; registers the game setting and its exit handler.
int RegisterSPropModNameWeappNPCAddAmmoList() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappNPCAddAmmoList);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappNPCAddAmmoList);
}
}   // namespace f4m_1429c9ff0

// @f4 0x1429ca040
// WeaponProperties::`dynamic initializer for 'sPropModNameWeappUnEquipSound''   tesobjectweapbridge.cxx:601
namespace f4m_1429ca050 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeappUnEquipSound[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeappUnEquipSound();
int atexit_f(void (*callback)());

// src: string sPropModNameWeappUnEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappUnEquipSound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeappUnEquipSound);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeappUnEquipSound);
}
}   // namespace f4m_1429ca050

// @f4 0x1429ca0a0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapuAimModelConeDecreaseDelayMs''   tesobjectweapbridge.cxx:577
namespace f4m_1429ca0b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapuAimModelConeDecreaseDelayMs();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapuAimModelConeDecreaseDelayMs; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelConeDecreaseDelayMs() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_1429ca0b0

// @f4 0x1429ca100
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapuAimModelRecoilShotsForRunaway''   tesobjectweapbridge.cxx:584
namespace f4m_1429ca110 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapuAimModelRecoilShotsForRunaway();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapuAimModelRecoilShotsForRunaway; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuAimModelRecoilShotsForRunaway() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_1429ca110

// @f4 0x1429ca160
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapuiValue''   tesobjectweapbridge.cxx:570
namespace f4m_1429ca170 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapuiValue[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapuiValue();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapuiValue; registers the game setting and its exit handler.
int RegisterSPropModNameWeapuiValue() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapuiValue);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapuiValue);
}
}   // namespace f4m_1429ca170

// @f4 0x1429ca1c0
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapusAmmoCapacity''   tesobjectweapbridge.cxx:546
namespace f4m_1429ca1d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusAmmoCapacity[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapusAmmoCapacity();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapusAmmoCapacity; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAmmoCapacity() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapusAmmoCapacity);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapusAmmoCapacity);
}
}   // namespace f4m_1429ca1d0

// @f4 0x1429ca220
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapusAttackDamage''   tesobjectweapbridge.cxx:569
namespace f4m_1429ca230 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusAttackDamage[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapusAttackDamage();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapusAttackDamage; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusAttackDamage() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapusAttackDamage);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapusAttackDamage);
}
}   // namespace f4m_1429ca230

// @f4 0x1429ca280
// WeaponProperties::`dynamic initializer for 'sPropModNameWeapusRank''   tesobjectweapbridge.cxx:545
namespace f4m_1429ca290 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char WeaponProperties_sPropModNameWeapusRank[];
void SettingT_InitCollection();
void WeaponProperties_destroy_sPropModNameWeapusRank();
int atexit_f(void (*callback)());

// src: string sPropModNameWeapusRank; registers the game setting and its exit handler.
int RegisterSPropModNameWeapusRank() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(WeaponProperties_sPropModNameWeapusRank);
    etMemContextS = previousCategory;
    return atexit_f(WeaponProperties_destroy_sPropModNameWeapusRank);
}
}   // namespace f4m_1429ca290

// @f4 0x1429ca2e0
// `anonymous namespace'::`dynamic initializer for 'sWeaponFactory''   tesobjectweap.cpp:170
namespace f4m_1429ca2f0 {
extern unsigned char DAT_142c817d8[];
extern unsigned char WeaponBridgeInstance[];
extern void* sWeaponFactory_f;
extern void* DAT_1436e6330;
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sWeaponFactory();

void init_sWeaponFactory()
{
    IFormFactory_RegisterFormFactory(0x2b, &sWeaponFactory_f);
    sWeaponFactory_f = DAT_142c817d8;
    DAT_1436e6330 = WeaponBridgeInstance;
    atexit_f(destroy_sWeaponFactory);
}
}   // namespace f4m_1429ca2f0

// @f4 0x1429ca320
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ca330 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3f04;
extern "C" float DAT_1458e3f08;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3f04 = v;
    DAT_1458e3f08 = v;
}
}   // namespace f4m_1429ca330

// @f4 0x1429ca350
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ca360 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3ef4;
extern "C" float DAT_1458e3ef8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3ef4 = v;
    DAT_1458e3ef8 = v;
}
}   // namespace f4m_1429ca360

// @f4 0x1429ca380
// WeaponUtils::`anonymous namespace'::`dynamic initializer for 'weaponToWeaponBoneName''   tesobjectweap.cpp:203
namespace f4m_1429ca390 {
extern unsigned char DAT_1458e3e20[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void WeaponUtils_destroy_weaponToWeaponBoneName();

void WeaponUtils_init_weaponToWeaponBoneName()
{
    void* cur = DAT_1458e3e20;
    int cur2 = 0xc;
    do
    {
        BSFixedString_ctor(cur);
        cur = (uint8_t*)cur + 0x8;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_f(WeaponUtils_destroy_weaponToWeaponBoneName);
}
}   // namespace f4m_1429ca390

// @f4 0x142b65640
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b65650 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b65650() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b65650

// @f4 0x142b656e0
// `dynamic atexit destructor for 'MeleeAttackSpeedMap''
namespace f4m_142b656f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e5798;
void BSTScatterTableBase_dtor(void *object);

void destroy_MeleeAttackSpeedMap() { BSTScatterTableBase_dtor(&DAT_1436e5798); }
}   // namespace f4m_142b656f0

// @f4 0x142b656f0
// `anonymous namespace'::`dynamic atexit destructor for 'WEAPON_PROJECTILE_NODE''
namespace f4m_142b65700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WEAPON_PROJECTILE_NODE_f;
void BSFixedString_dtor(void *object);

void destroy_WEAPON_PROJECTILE_NODE() { BSFixedString_dtor(&WEAPON_PROJECTILE_NODE_f); }
}   // namespace f4m_142b65700

// @f4 0x142b65700
// `anonymous namespace'::`dynamic atexit destructor for 'WEAPON_PROJECTILE_NODE_BACKUP''
namespace f4m_142b65710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WEAPON_PROJECTILE_NODE_BACKUP_f;
void BSFixedString_dtor(void *object);

void destroy_WEAPON_PROJECTILE_NODE_BACKUP() { BSFixedString_dtor(&WEAPON_PROJECTILE_NODE_BACKUP_f); }
}   // namespace f4m_142b65710

// @f4 0x142b65710
// `dynamic atexit destructor for 'WeaponEquipSlot''
namespace f4m_142b65720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponEquipSlot_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WeaponEquipSlot() { BGSDefaultObject_dtor(&WeaponEquipSlot_f); }
}   // namespace f4m_142b65720

// @f4 0x142b65720
// WeaponUtils::`dynamic atexit destructor for 'WeaponFiredEventSource''
namespace f4m_142b65730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponUtils_WeaponFiredEventSource;
void BSTEventSource_dtor(void *object);

void WeaponUtils_destroy_WeaponFiredEventSource_2() { BSTEventSource_dtor(&WeaponUtils_WeaponFiredEventSource); }
}   // namespace f4m_142b65730

// @f4 0x142b65730
// `dynamic atexit destructor for 'WeaponRequiresMods''
namespace f4m_142b65740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponRequiresMods_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WeaponRequiresMods() { BGSDefaultObject_dtor(&WeaponRequiresMods_f); }
}   // namespace f4m_142b65740

// @f4 0x142b65840
// `dynamic atexit destructor for 'f3PArrowTiltUpAngle''
namespace f4m_142b65850 {
// vftable of SettingT<INISettingCollection>  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a930[];
// the f3PArrowTiltUpAngle INI setting object  // src: PDB 1.10.155
extern unsigned __int64 f3PArrowTiltUpAngle_f;
// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern unsigned __int64 SettingT_pCollection_2;

extern void SettingT_InitCollection_2();         // SettingT<INISettingCollection>::InitCollection
extern void Setting_dtor(void *);   // Setting::~Setting

// A settings entry; only the slots the destructor calls are named.
struct Setting
{
	virtual void Unk_00();                  // 0x00
	virtual void Unk_01();                  // 0x08
	virtual void Remove(Setting *setting);  // 0x10
};

// atexit destructor for f3PArrowTiltUpAngle: restores the base vftable, drops the
// setting from the INI collection and runs the base destructor.
void destroy_f3PArrowTiltUpAngle()
{
	*(const void **)&f3PArrowTiltUpAngle_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	((Setting *)SettingT_pCollection_2)->Remove((Setting *)&f3PArrowTiltUpAngle_f);
	Setting_dtor(&f3PArrowTiltUpAngle_f);
}
}   // namespace f4m_142b65850

// @f4 0x142b65b40
// `dynamic atexit destructor for 'fCombatSneakStaffMult''
namespace f4m_142b65b50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fCombatSneakStaffMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fCombatSneakStaffMult_f;

void SettingDestructor_fCombatSneakStaffMult()
{
    fCombatSneakStaffMult_f = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&fCombatSneakStaffMult_f);

    Setting_dtor(&fCombatSneakStaffMult_f);
}
}   // namespace f4m_142b65b50

// @f4 0x142b65b80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapcAccuracyBonus''
namespace f4m_142b65b90 {
struct GameSetting
{
    const void* vtable;
};

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting WeaponProperties_fPropModScaleWeapcAccuracyBonus;
extern GameSettings* SettingT_pCollection;
extern const void* DAT_142c4a918;

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void WeaponProperties_destroy_fPropModScaleWeapcAccuracyBonus()
{
    WeaponProperties_fPropModScaleWeapcAccuracyBonus.vtable = &DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
    return Setting_dtor(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
}
}   // namespace f4m_142b65b90

// @f4 0x142b65bc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapcNumProjectiles''
namespace f4m_142b65bd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapcNumProjectiles" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapcNumProjectiles;

void SettingDestructor_fPropModScaleWeapcNumProjectiles()
{
    WeaponProperties_fPropModScaleWeapcNumProjectiles = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapcNumProjectiles);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapcNumProjectiles);
}
}   // namespace f4m_142b65bd0

// @f4 0x142b65c00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeHitBehavior''
namespace f4m_142b65c10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeHitBehavior;

void SettingDestructor_fPropModScaleWeapeHitBehavior()
{
    WeaponProperties_fPropModScaleWeapeHitBehavior = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeHitBehavior);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeHitBehavior);
}
}   // namespace f4m_142b65c10

// @f4 0x142b65c40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeSoundLevel''
namespace f4m_142b65c50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeSoundLevel;

void SettingDestructor_fPropModScaleWeapeSoundLevel()
{
    WeaponProperties_fPropModScaleWeapeSoundLevel = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeSoundLevel);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeSoundLevel);
}
}   // namespace f4m_142b65c50

// @f4 0x142b65c80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeStaggerValue''
namespace f4m_142b65c90 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> WeaponProperties_fPropModScaleWeapeStaggerValue;

// At-exit destructor of a game setting.
void WeaponProperties_destroy_fPropModScaleWeapeStaggerValue()
{
    WeaponProperties_fPropModScaleWeapeStaggerValue.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b65c90

// @f4 0x142b65cc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapeType''
namespace f4m_142b65cd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapeType;

void SettingDestructor_fPropModScaleWeapeType()
{
    WeaponProperties_fPropModScaleWeapeType = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapeType);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapeType);
}
}   // namespace f4m_142b65cd0

// @f4 0x142b65d00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelBaseStability''
namespace f4m_142b65d10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelBaseStability;

void SettingDestructor_fPropModScaleWeapfAimModelBaseStability()
{
    WeaponProperties_fPropModScaleWeapfAimModelBaseStability = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelBaseStability);
}
}   // namespace f4m_142b65d10

// @f4 0x142b65d40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeDecreasePerSec''
namespace f4m_142b65d50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec;

void SettingDestructor_fPropModScaleWeapfAimModelConeDecreasePerSec()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_142b65d50

// @f4 0x142b65d80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeIncreasePerShot''
namespace f4m_142b65d90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot;

void SettingDestructor_fPropModScaleWeapfAimModelConeIncreasePerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_142b65d90

// @f4 0x142b65dc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeIronSightsMultiplier''
namespace f4m_142b65dd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier;

void SettingDestructor_fPropModScaleWeapfAimModelConeIronSightsMultiplier()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_142b65dd0

// @f4 0x142b65e00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelConeSneakMultiplier''
namespace f4m_142b65e10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier;

void SettingDestructor_fPropModScaleWeapfAimModelConeSneakMultiplier()
{
    WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_142b65e10

// @f4 0x142b65e40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelMaxConeDegrees''
namespace f4m_142b65e50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees;

void SettingDestructor_fPropModScaleWeapfAimModelMaxConeDegrees()
{
    WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_142b65e50

// @f4 0x142b65e80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelMinConeDegrees''
namespace f4m_142b65e90 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeapfAimModelMinConeDegrees()
{
    WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
}
}   // namespace f4m_142b65e90

// @f4 0x142b65ec0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilArcDeg''
namespace f4m_142b65ed0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcDeg()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_142b65ed0

// @f4 0x142b65f00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilArcRotateDeg''
namespace f4m_142b65f10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilArcRotateDeg()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_142b65f10

// @f4 0x142b65f40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilDiminishSightsMult''
namespace f4m_142b65f50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSightsMult()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_142b65f50

// @f4 0x142b65f80
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilDiminishSpringForce''
namespace f4m_142b65f90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilDiminishSpringForce()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_142b65f90

// @f4 0x142b65fc0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilHipMult''
namespace f4m_142b65fd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilHipMult()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_142b65fd0

// @f4 0x142b66000
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilMaxDegPerShot''
namespace f4m_142b66010 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMaxDegPerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_142b66010

// @f4 0x142b66040
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAimModelRecoilMinDegPerShot''
namespace f4m_142b66050 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot;

void SettingDestructor_fPropModScaleWeapfAimModelRecoilMinDegPerShot()
{
    WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_142b66050

// @f4 0x142b66080
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAttackActionPointCost''
namespace f4m_142b66090 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackActionPointCost;

void SettingDestructor_fPropModScaleWeapfAttackActionPointCost()
{
    WeaponProperties_fPropModScaleWeapfAttackActionPointCost = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackActionPointCost);
}
}   // namespace f4m_142b66090

// @f4 0x142b660c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAttackDelaySec''
namespace f4m_142b660d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackDelaySec;

void SettingDestructor_fPropModScaleWeapfAttackDelaySec()
{
    WeaponProperties_fPropModScaleWeapfAttackDelaySec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackDelaySec);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackDelaySec);
}
}   // namespace f4m_142b660d0

// @f4 0x142b66100
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfAttackSeconds''
namespace f4m_142b66110 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfAttackSeconds;

void SettingDestructor_fPropModScaleWeapfAttackSeconds()
{
    WeaponProperties_fPropModScaleWeapfAttackSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfAttackSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfAttackSeconds);
}
}   // namespace f4m_142b66110

// @f4 0x142b66140
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfColorRemappingIndex''
namespace f4m_142b66150 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfColorRemappingIndex;

void SettingDestructor_fPropModScaleWeapfColorRemappingIndex()
{
    WeaponProperties_fPropModScaleWeapfColorRemappingIndex = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfColorRemappingIndex);
}
}   // namespace f4m_142b66150

// @f4 0x142b66180
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfCriticalChargeBonus''
namespace f4m_142b66190 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfCriticalChargeBonus;

void SettingDestructor_fPropModScaleWeapfCriticalChargeBonus()
{
    WeaponProperties_fPropModScaleWeapfCriticalChargeBonus = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfCriticalChargeBonus);
}
}   // namespace f4m_142b66190

// @f4 0x142b661c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfCriticalDamageMult''
namespace f4m_142b661d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfCriticalDamageMult;

void SettingDestructor_fPropModScaleWeapfCriticalDamageMult()
{
    WeaponProperties_fPropModScaleWeapfCriticalDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfCriticalDamageMult);
}
}   // namespace f4m_142b661d0

// @f4 0x142b66200
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfDamageToWeaponMult''
namespace f4m_142b66210 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfDamageToWeaponMult;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeapfDamageToWeaponMult()
{
    WeaponProperties_fPropModScaleWeapfDamageToWeaponMult.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
}
}   // namespace f4m_142b66210

// @f4 0x142b66240
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfFOVMult''
namespace f4m_142b66250 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFOVMult;

void SettingDestructor_fPropModScaleWeapfFOVMult()
{
    WeaponProperties_fPropModScaleWeapfFOVMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFOVMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFOVMult);
}
}   // namespace f4m_142b66250

// @f4 0x142b66280
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfFireSeconds''
namespace f4m_142b66290 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFireSeconds;

void SettingDestructor_fPropModScaleWeapfFireSeconds()
{
    WeaponProperties_fPropModScaleWeapfFireSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFireSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFireSeconds);
}
}   // namespace f4m_142b66290

// @f4 0x142b662c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfFullPowerSeconds''
namespace f4m_142b662d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfFullPowerSeconds;

void SettingDestructor_fPropModScaleWeapfFullPowerSeconds()
{
    WeaponProperties_fPropModScaleWeapfFullPowerSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfFullPowerSeconds);
}
}   // namespace f4m_142b662d0

// @f4 0x142b66300
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfMaxRange''
namespace f4m_142b66310 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMaxRange;

void SettingDestructor_fPropModScaleWeapfMaxRange()
{
    WeaponProperties_fPropModScaleWeapfMaxRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMaxRange);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMaxRange);
}
}   // namespace f4m_142b66310

// @f4 0x142b66340
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfMinPowerPerShot''
namespace f4m_142b66350 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMinPowerPerShot;

void SettingDestructor_fPropModScaleWeapfMinPowerPerShot()
{
    WeaponProperties_fPropModScaleWeapfMinPowerPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMinPowerPerShot);
}
}   // namespace f4m_142b66350

// @f4 0x142b66380
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfMinRange''
namespace f4m_142b66390 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfMinRange;

void SettingDestructor_fPropModScaleWeapfMinRange()
{
    WeaponProperties_fPropModScaleWeapfMinRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfMinRange);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfMinRange);
}
}   // namespace f4m_142b66390

// @f4 0x142b663c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfOutOfRangeDamageMult''
namespace f4m_142b663d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult;

void SettingDestructor_fPropModScaleWeapfOutOfRangeDamageMult()
{
    WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_142b663d0

// @f4 0x142b66400
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfReach''
namespace f4m_142b66410 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfReach;

void SettingDestructor_fPropModScaleWeapfReach()
{
    WeaponProperties_fPropModScaleWeapfReach = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfReach);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfReach);
}
}   // namespace f4m_142b66410

// @f4 0x142b66440
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfReloadSpeed''
namespace f4m_142b66450 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfReloadSpeed;

void SettingDestructor_fPropModScaleWeapfReloadSpeed()
{
    WeaponProperties_fPropModScaleWeapfReloadSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfReloadSpeed);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfReloadSpeed);
}
}   // namespace f4m_142b66450

// @f4 0x142b66480
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSecondaryDamage''
namespace f4m_142b66490 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeapfSecondaryDamage;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeapfSecondaryDamage()
{
    WeaponProperties_fPropModScaleWeapfSecondaryDamage.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
}
}   // namespace f4m_142b66490

// @f4 0x142b664c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSightedTransitionSeconds''
namespace f4m_142b664d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds;

void SettingDestructor_fPropModScaleWeapfSightedTransitionSeconds()
{
    WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSightedTransitionSeconds);
}
}   // namespace f4m_142b664d0

// @f4 0x142b66500
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSoundLevelMult''
namespace f4m_142b66510 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSoundLevelMult;

void SettingDestructor_fPropModScaleWeapfSoundLevelMult()
{
    WeaponProperties_fPropModScaleWeapfSoundLevelMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSoundLevelMult);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSoundLevelMult);
}
}   // namespace f4m_142b66510

// @f4 0x142b66540
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfSpeed''
namespace f4m_142b66550 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfSpeed;

void SettingDestructor_fPropModScaleWeapfSpeed()
{
    WeaponProperties_fPropModScaleWeapfSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfSpeed);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfSpeed);
}
}   // namespace f4m_142b66550

// @f4 0x142b66580
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapfWeight''
namespace f4m_142b66590 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapfWeight;

void SettingDestructor_fPropModScaleWeapfWeight()
{
    WeaponProperties_fPropModScaleWeapfWeight = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapfWeight);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapfWeight);
}
}   // namespace f4m_142b66590

// @f4 0x142b665c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAmmo''
namespace f4m_142b665d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAmmo" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAmmo;

void SettingDestructor_fPropModScaleWeappAmmo()
{
    WeaponProperties_fPropModScaleWeappAmmo = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAmmo);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAmmo);
}
}   // namespace f4m_142b665d0

// @f4 0x142b66600
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackFailSound''
namespace f4m_142b66610 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackFailSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackFailSound;

void SettingDestructor_fPropModScaleWeappAttackFailSound()
{
    WeaponProperties_fPropModScaleWeappAttackFailSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackFailSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackFailSound);
}
}   // namespace f4m_142b66610

// @f4 0x142b66640
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackLoop''
namespace f4m_142b66650 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackLoop" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackLoop;

void SettingDestructor_fPropModScaleWeappAttackLoop()
{
    WeaponProperties_fPropModScaleWeappAttackLoop = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackLoop);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackLoop);
}
}   // namespace f4m_142b66650

// @f4 0x142b66680
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackSound2D''
namespace f4m_142b66690 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackSound2D" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackSound2D;

void SettingDestructor_fPropModScaleWeappAttackSound2D()
{
    WeaponProperties_fPropModScaleWeappAttackSound2D = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackSound2D);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackSound2D);
}
}   // namespace f4m_142b66690

// @f4 0x142b666c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappAttackSound''
namespace f4m_142b666d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappAttackSound;

void SettingDestructor_fPropModScaleWeappAttackSound()
{
    WeaponProperties_fPropModScaleWeappAttackSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappAttackSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappAttackSound);
}
}   // namespace f4m_142b666d0

// @f4 0x142b66700
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappEffect''
namespace f4m_142b66710 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEffect;

void SettingDestructor_fPropModScaleWeappEffect()
{
    WeaponProperties_fPropModScaleWeappEffect = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEffect);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEffect);
}
}   // namespace f4m_142b66710

// @f4 0x142b66740
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappEquipSlot''
namespace f4m_142b66750 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEquipSlot;

void SettingDestructor_fPropModScaleWeappEquipSlot()
{
    WeaponProperties_fPropModScaleWeappEquipSlot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEquipSlot);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEquipSlot);
}
}   // namespace f4m_142b66750

// @f4 0x142b66780
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappEquipSound''
namespace f4m_142b66790 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappEquipSound;

void SettingDestructor_fPropModScaleWeappEquipSound()
{
    WeaponProperties_fPropModScaleWeappEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappEquipSound);
}
}   // namespace f4m_142b66790

// @f4 0x142b667c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappFastEquipSound''
namespace f4m_142b667d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappFastEquipSound;

void SettingDestructor_fPropModScaleWeappFastEquipSound()
{
    WeaponProperties_fPropModScaleWeappFastEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappFastEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappFastEquipSound);
}
}   // namespace f4m_142b667d0

// @f4 0x142b66800
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappIdleSound''
namespace f4m_142b66810 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappIdleSound;

void SettingDestructor_fPropModScaleWeappIdleSound()
{
    WeaponProperties_fPropModScaleWeappIdleSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappIdleSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappIdleSound);
}
}   // namespace f4m_142b66810

// @f4 0x142b66840
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappImpactDataSet''
namespace f4m_142b66850 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappImpactDataSet;

void SettingDestructor_fPropModScaleWeappImpactDataSet()
{
    WeaponProperties_fPropModScaleWeappImpactDataSet = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappImpactDataSet);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappImpactDataSet);
}
}   // namespace f4m_142b66850

// @f4 0x142b66880
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappNPCAddAmmoList''
namespace f4m_142b66890 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_fPropModScaleWeappNPCAddAmmoList;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_fPropModScaleWeappNPCAddAmmoList()
{
    WeaponProperties_fPropModScaleWeappNPCAddAmmoList.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
    Setting_dtor(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
}
}   // namespace f4m_142b66890

// @f4 0x142b668c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeappUnEquipSound''
namespace f4m_142b668d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeappUnEquipSound;

void SettingDestructor_fPropModScaleWeappUnEquipSound()
{
    WeaponProperties_fPropModScaleWeappUnEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeappUnEquipSound);

    Setting_dtor(&WeaponProperties_fPropModScaleWeappUnEquipSound);
}
}   // namespace f4m_142b668d0

// @f4 0x142b66900
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapuAimModelConeDecreaseDelayMs''
namespace f4m_142b66910 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs;

void SettingDestructor_fPropModScaleWeapuAimModelConeDecreaseDelayMs()
{
    WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_142b66910

// @f4 0x142b66940
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapuAimModelRecoilShotsForRunaway''
namespace f4m_142b66950 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway;

void SettingDestructor_fPropModScaleWeapuAimModelRecoilShotsForRunaway()
{
    WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_142b66950

// @f4 0x142b66980
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapuiValue''
namespace f4m_142b66990 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> WeaponProperties_fPropModScaleWeapuiValue;

// At-exit destructor of a game setting.
void WeaponProperties_destroy_fPropModScaleWeapuiValue()
{
    WeaponProperties_fPropModScaleWeapuiValue.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b66990

// @f4 0x142b669c0
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapusAmmoCapacity''
namespace f4m_142b669d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusAmmoCapacity;

void SettingDestructor_fPropModScaleWeapusAmmoCapacity()
{
    WeaponProperties_fPropModScaleWeapusAmmoCapacity = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusAmmoCapacity);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusAmmoCapacity);
}
}   // namespace f4m_142b669d0

// @f4 0x142b66a00
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapusAttackDamage''
namespace f4m_142b66a10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusAttackDamage;

void SettingDestructor_fPropModScaleWeapusAttackDamage()
{
    WeaponProperties_fPropModScaleWeapusAttackDamage = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusAttackDamage);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusAttackDamage);
}
}   // namespace f4m_142b66a10

// @f4 0x142b66a40
// WeaponProperties::`dynamic atexit destructor for 'fPropModScaleWeapusRank''
namespace f4m_142b66a50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fPropModScaleWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_fPropModScaleWeapusRank;

void SettingDestructor_fPropModScaleWeapusRank()
{
    WeaponProperties_fPropModScaleWeapusRank = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_fPropModScaleWeapusRank);

    Setting_dtor(&WeaponProperties_fPropModScaleWeapusRank);
}
}   // namespace f4m_142b66a50

// @f4 0x142b66b40
// `dynamic atexit destructor for 'fStaggerDaggerAR''
namespace f4m_142b66b50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fStaggerDaggerAR" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fStaggerDaggerAR_f;

void SettingDestructor_fStaggerDaggerAR()
{
    fStaggerDaggerAR_f = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&fStaggerDaggerAR_f);

    Setting_dtor(&fStaggerDaggerAR_f);
}
}   // namespace f4m_142b66b50

// @f4 0x142b66b80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapEnchantment''
namespace f4m_142b66b90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapEnchantment" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapEnchantment;

void SettingDestructor_sPropModNameWeapEnchantment()
{
    WeaponProperties_sPropModNameWeapEnchantment = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapEnchantment);

    Setting_dtor(&WeaponProperties_sPropModNameWeapEnchantment);
}
}   // namespace f4m_142b66b90

// @f4 0x142b66bc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapcAccuracyBonus''
namespace f4m_142b66bd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapcAccuracyBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapcAccuracyBonus;

void SettingDestructor_sPropModNameWeapcAccuracyBonus()
{
    WeaponProperties_sPropModNameWeapcAccuracyBonus = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapcAccuracyBonus);

    Setting_dtor(&WeaponProperties_sPropModNameWeapcAccuracyBonus);
}
}   // namespace f4m_142b66bd0

// @f4 0x142b66c00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapcNumProjectiles''
namespace f4m_142b66c10 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeapcNumProjectiles;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeapcNumProjectiles()
{
    WeaponProperties_sPropModNameWeapcNumProjectiles.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapcNumProjectiles);
    Setting_dtor(&WeaponProperties_sPropModNameWeapcNumProjectiles);
}
}   // namespace f4m_142b66c10

// @f4 0x142b66c40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeHitBehavior''
namespace f4m_142b66c50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeHitBehavior" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeHitBehavior;

void SettingDestructor_sPropModNameWeapeHitBehavior()
{
    WeaponProperties_sPropModNameWeapeHitBehavior = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeHitBehavior);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeHitBehavior);
}
}   // namespace f4m_142b66c50

// @f4 0x142b66c80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeSoundLevel''
namespace f4m_142b66c90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeSoundLevel" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeSoundLevel;

void SettingDestructor_sPropModNameWeapeSoundLevel()
{
    WeaponProperties_sPropModNameWeapeSoundLevel = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeSoundLevel);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeSoundLevel);
}
}   // namespace f4m_142b66c90

// @f4 0x142b66cc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeStaggerValue''
namespace f4m_142b66cd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeStaggerValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeStaggerValue;

void SettingDestructor_sPropModNameWeapeStaggerValue()
{
    WeaponProperties_sPropModNameWeapeStaggerValue = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeStaggerValue);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeStaggerValue);
}
}   // namespace f4m_142b66cd0

// @f4 0x142b66d00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapeType''
namespace f4m_142b66d10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapeType" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapeType;

void SettingDestructor_sPropModNameWeapeType()
{
    WeaponProperties_sPropModNameWeapeType = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapeType);

    Setting_dtor(&WeaponProperties_sPropModNameWeapeType);
}
}   // namespace f4m_142b66d10

// @f4 0x142b66d40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelBaseStability''
namespace f4m_142b66d50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelBaseStability" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelBaseStability;

void SettingDestructor_sPropModNameWeapfAimModelBaseStability()
{
    WeaponProperties_sPropModNameWeapfAimModelBaseStability = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelBaseStability);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelBaseStability);
}
}   // namespace f4m_142b66d50

// @f4 0x142b66d80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeDecreasePerSec''
namespace f4m_142b66d90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeDecreasePerSec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec;

void SettingDestructor_sPropModNameWeapfAimModelConeDecreasePerSec()
{
    WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeDecreasePerSec);
}
}   // namespace f4m_142b66d90

// @f4 0x142b66dc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeIncreasePerShot''
namespace f4m_142b66dd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeIncreasePerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot;

void SettingDestructor_sPropModNameWeapfAimModelConeIncreasePerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeIncreasePerShot);
}
}   // namespace f4m_142b66dd0

// @f4 0x142b66e00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeIronSightsMultiplier''
namespace f4m_142b66e10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeIronSightsMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier;

void SettingDestructor_sPropModNameWeapfAimModelConeIronSightsMultiplier()
{
    WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeIronSightsMultiplier);
}
}   // namespace f4m_142b66e10

// @f4 0x142b66e40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelConeSneakMultiplier''
namespace f4m_142b66e50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelConeSneakMultiplier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier;

void SettingDestructor_sPropModNameWeapfAimModelConeSneakMultiplier()
{
    WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelConeSneakMultiplier);
}
}   // namespace f4m_142b66e50

// @f4 0x142b66e80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelMaxConeDegrees''
namespace f4m_142b66e90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelMaxConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees;

void SettingDestructor_sPropModNameWeapfAimModelMaxConeDegrees()
{
    WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelMaxConeDegrees);
}
}   // namespace f4m_142b66e90

// @f4 0x142b66ec0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelMinConeDegrees''
namespace f4m_142b66ed0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelMinConeDegrees" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees;

void SettingDestructor_sPropModNameWeapfAimModelMinConeDegrees()
{
    WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelMinConeDegrees);
}
}   // namespace f4m_142b66ed0

// @f4 0x142b66f00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilArcDeg''
namespace f4m_142b66f10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilArcDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcDeg()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcDeg);
}
}   // namespace f4m_142b66f10

// @f4 0x142b66f40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilArcRotateDeg''
namespace f4m_142b66f50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilArcRotateDeg" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg;

void SettingDestructor_sPropModNameWeapfAimModelRecoilArcRotateDeg()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilArcRotateDeg);
}
}   // namespace f4m_142b66f50

// @f4 0x142b66f80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilDiminishSightsMult''
namespace f4m_142b66f90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSightsMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSightsMult()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSightsMult);
}
}   // namespace f4m_142b66f90

// @f4 0x142b66fc0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilDiminishSpringForce''
namespace f4m_142b66fd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilDiminishSpringForce" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce;

void SettingDestructor_sPropModNameWeapfAimModelRecoilDiminishSpringForce()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilDiminishSpringForce);
}
}   // namespace f4m_142b66fd0

// @f4 0x142b67000
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilHipMult''
namespace f4m_142b67010 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilHipMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult;

void SettingDestructor_sPropModNameWeapfAimModelRecoilHipMult()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilHipMult);
}
}   // namespace f4m_142b67010

// @f4 0x142b67040
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilMaxDegPerShot''
namespace f4m_142b67050 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilMaxDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMaxDegPerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilMaxDegPerShot);
}
}   // namespace f4m_142b67050

// @f4 0x142b67080
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAimModelRecoilMinDegPerShot''
namespace f4m_142b67090 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAimModelRecoilMinDegPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot;

void SettingDestructor_sPropModNameWeapfAimModelRecoilMinDegPerShot()
{
    WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAimModelRecoilMinDegPerShot);
}
}   // namespace f4m_142b67090

// @f4 0x142b670c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAttackActionPointCost''
namespace f4m_142b670d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAttackActionPointCost" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackActionPointCost;

void SettingDestructor_sPropModNameWeapfAttackActionPointCost()
{
    WeaponProperties_sPropModNameWeapfAttackActionPointCost = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackActionPointCost);
}
}   // namespace f4m_142b670d0

// @f4 0x142b67100
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAttackDelaySec''
namespace f4m_142b67110 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAttackDelaySec" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackDelaySec;

void SettingDestructor_sPropModNameWeapfAttackDelaySec()
{
    WeaponProperties_sPropModNameWeapfAttackDelaySec = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackDelaySec);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackDelaySec);
}
}   // namespace f4m_142b67110

// @f4 0x142b67140
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfAttackSeconds''
namespace f4m_142b67150 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfAttackSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfAttackSeconds;

void SettingDestructor_sPropModNameWeapfAttackSeconds()
{
    WeaponProperties_sPropModNameWeapfAttackSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfAttackSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfAttackSeconds);
}
}   // namespace f4m_142b67150

// @f4 0x142b67180
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfColorRemappingIndex''
namespace f4m_142b67190 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfColorRemappingIndex" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfColorRemappingIndex;

void SettingDestructor_sPropModNameWeapfColorRemappingIndex()
{
    WeaponProperties_sPropModNameWeapfColorRemappingIndex = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfColorRemappingIndex);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfColorRemappingIndex);
}
}   // namespace f4m_142b67190

// @f4 0x142b671c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfCriticalChargeBonus''
namespace f4m_142b671d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfCriticalChargeBonus" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfCriticalChargeBonus;

void SettingDestructor_sPropModNameWeapfCriticalChargeBonus()
{
    WeaponProperties_sPropModNameWeapfCriticalChargeBonus = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfCriticalChargeBonus);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfCriticalChargeBonus);
}
}   // namespace f4m_142b671d0

// @f4 0x142b67200
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfCriticalDamageMult''
namespace f4m_142b67210 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfCriticalDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfCriticalDamageMult;

void SettingDestructor_sPropModNameWeapfCriticalDamageMult()
{
    WeaponProperties_sPropModNameWeapfCriticalDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfCriticalDamageMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfCriticalDamageMult);
}
}   // namespace f4m_142b67210

// @f4 0x142b67240
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfDamageToWeaponMult''
namespace f4m_142b67250 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeapfDamageToWeaponMult;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeapfDamageToWeaponMult()
{
    WeaponProperties_sPropModNameWeapfDamageToWeaponMult.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
    Setting_dtor(&WeaponProperties_sPropModNameWeapfDamageToWeaponMult);
}
}   // namespace f4m_142b67250

// @f4 0x142b67280
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfFOVMult''
namespace f4m_142b67290 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfFOVMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFOVMult;

void SettingDestructor_sPropModNameWeapfFOVMult()
{
    WeaponProperties_sPropModNameWeapfFOVMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFOVMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFOVMult);
}
}   // namespace f4m_142b67290

// @f4 0x142b672c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfFireSeconds''
namespace f4m_142b672d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfFireSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFireSeconds;

void SettingDestructor_sPropModNameWeapfFireSeconds()
{
    WeaponProperties_sPropModNameWeapfFireSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFireSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFireSeconds);
}
}   // namespace f4m_142b672d0

// @f4 0x142b67300
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfFullPowerSeconds''
namespace f4m_142b67310 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfFullPowerSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfFullPowerSeconds;

void SettingDestructor_sPropModNameWeapfFullPowerSeconds()
{
    WeaponProperties_sPropModNameWeapfFullPowerSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfFullPowerSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfFullPowerSeconds);
}
}   // namespace f4m_142b67310

// @f4 0x142b67340
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfMaxRange''
namespace f4m_142b67350 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfMaxRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMaxRange;

void SettingDestructor_sPropModNameWeapfMaxRange()
{
    WeaponProperties_sPropModNameWeapfMaxRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMaxRange);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMaxRange);
}
}   // namespace f4m_142b67350

// @f4 0x142b67380
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfMinPowerPerShot''
namespace f4m_142b67390 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfMinPowerPerShot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMinPowerPerShot;

void SettingDestructor_sPropModNameWeapfMinPowerPerShot()
{
    WeaponProperties_sPropModNameWeapfMinPowerPerShot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMinPowerPerShot);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMinPowerPerShot);
}
}   // namespace f4m_142b67390

// @f4 0x142b673c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfMinRange''
namespace f4m_142b673d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfMinRange" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfMinRange;

void SettingDestructor_sPropModNameWeapfMinRange()
{
    WeaponProperties_sPropModNameWeapfMinRange = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfMinRange);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfMinRange);
}
}   // namespace f4m_142b673d0

// @f4 0x142b67400
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfOutOfRangeDamageMult''
namespace f4m_142b67410 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfOutOfRangeDamageMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult;

void SettingDestructor_sPropModNameWeapfOutOfRangeDamageMult()
{
    WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfOutOfRangeDamageMult);
}
}   // namespace f4m_142b67410

// @f4 0x142b67440
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfReach''
namespace f4m_142b67450 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfReach" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfReach;

void SettingDestructor_sPropModNameWeapfReach()
{
    WeaponProperties_sPropModNameWeapfReach = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfReach);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfReach);
}
}   // namespace f4m_142b67450

// @f4 0x142b67480
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfReloadSpeed''
namespace f4m_142b67490 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfReloadSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfReloadSpeed;

void SettingDestructor_sPropModNameWeapfReloadSpeed()
{
    WeaponProperties_sPropModNameWeapfReloadSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfReloadSpeed);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfReloadSpeed);
}
}   // namespace f4m_142b67490

// @f4 0x142b674c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSecondaryDamage''
namespace f4m_142b674d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSecondaryDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSecondaryDamage;

void SettingDestructor_sPropModNameWeapfSecondaryDamage()
{
    WeaponProperties_sPropModNameWeapfSecondaryDamage = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSecondaryDamage);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSecondaryDamage);
}
}   // namespace f4m_142b674d0

// @f4 0x142b67500
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSightedTransitionSeconds''
namespace f4m_142b67510 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSightedTransitionSeconds" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSightedTransitionSeconds;

void SettingDestructor_sPropModNameWeapfSightedTransitionSeconds()
{
    WeaponProperties_sPropModNameWeapfSightedTransitionSeconds = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSightedTransitionSeconds);
}
}   // namespace f4m_142b67510

// @f4 0x142b67540
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSoundLevelMult''
namespace f4m_142b67550 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSoundLevelMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSoundLevelMult;

void SettingDestructor_sPropModNameWeapfSoundLevelMult()
{
    WeaponProperties_sPropModNameWeapfSoundLevelMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSoundLevelMult);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSoundLevelMult);
}
}   // namespace f4m_142b67550

// @f4 0x142b67580
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfSpeed''
namespace f4m_142b67590 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfSpeed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfSpeed;

void SettingDestructor_sPropModNameWeapfSpeed()
{
    WeaponProperties_sPropModNameWeapfSpeed = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfSpeed);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfSpeed);
}
}   // namespace f4m_142b67590

// @f4 0x142b675c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapfWeight''
namespace f4m_142b675d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapfWeight" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapfWeight;

void SettingDestructor_sPropModNameWeapfWeight()
{
    WeaponProperties_sPropModNameWeapfWeight = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapfWeight);

    Setting_dtor(&WeaponProperties_sPropModNameWeapfWeight);
}
}   // namespace f4m_142b675d0

// @f4 0x142b67600
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAmmo''
namespace f4m_142b67610 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAmmo;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAmmo()
{
    WeaponProperties_sPropModNameWeappAmmo.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAmmo);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAmmo);
}
}   // namespace f4m_142b67610

// @f4 0x142b67640
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackFailSound''
namespace f4m_142b67650 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackFailSound;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAttackFailSound()
{
    WeaponProperties_sPropModNameWeappAttackFailSound.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackFailSound);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackFailSound);
}
}   // namespace f4m_142b67650

// @f4 0x142b67680
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackLoop''
namespace f4m_142b67690 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackLoop;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAttackLoop()
{
    WeaponProperties_sPropModNameWeappAttackLoop.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackLoop);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackLoop);
}
}   // namespace f4m_142b67690

// @f4 0x142b676c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackSound2D''
namespace f4m_142b676d0 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting WeaponProperties_sPropModNameWeappAttackSound2D;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void WeaponProperties_destroy_sPropModNameWeappAttackSound2D()
{
    WeaponProperties_sPropModNameWeappAttackSound2D.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackSound2D);
    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackSound2D);
}
}   // namespace f4m_142b676d0

// @f4 0x142b67700
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappAttackSound''
namespace f4m_142b67710 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappAttackSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappAttackSound;

void SettingDestructor_sPropModNameWeappAttackSound()
{
    WeaponProperties_sPropModNameWeappAttackSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappAttackSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappAttackSound);
}
}   // namespace f4m_142b67710

// @f4 0x142b67740
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappEffect''
namespace f4m_142b67750 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappEffect" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEffect;

void SettingDestructor_sPropModNameWeappEffect()
{
    WeaponProperties_sPropModNameWeappEffect = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappEffect);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEffect);
}
}   // namespace f4m_142b67750

// @f4 0x142b67780
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappEquipSlot''
namespace f4m_142b67790 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappEquipSlot" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEquipSlot;

void SettingDestructor_sPropModNameWeappEquipSlot()
{
    WeaponProperties_sPropModNameWeappEquipSlot = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappEquipSlot);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEquipSlot);
}
}   // namespace f4m_142b67790

// @f4 0x142b677c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappEquipSound''
namespace f4m_142b677d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappEquipSound;

void SettingDestructor_sPropModNameWeappEquipSound()
{
    WeaponProperties_sPropModNameWeappEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappEquipSound);
}
}   // namespace f4m_142b677d0

// @f4 0x142b67800
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappFastEquipSound''
namespace f4m_142b67810 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappFastEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappFastEquipSound;

void SettingDestructor_sPropModNameWeappFastEquipSound()
{
    WeaponProperties_sPropModNameWeappFastEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappFastEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappFastEquipSound);
}
}   // namespace f4m_142b67810

// @f4 0x142b67840
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappIdleSound''
namespace f4m_142b67850 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappIdleSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappIdleSound;

void SettingDestructor_sPropModNameWeappIdleSound()
{
    WeaponProperties_sPropModNameWeappIdleSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappIdleSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappIdleSound);
}
}   // namespace f4m_142b67850

// @f4 0x142b67880
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappImpactDataSet''
namespace f4m_142b67890 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappImpactDataSet" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappImpactDataSet;

void SettingDestructor_sPropModNameWeappImpactDataSet()
{
    WeaponProperties_sPropModNameWeappImpactDataSet = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappImpactDataSet);

    Setting_dtor(&WeaponProperties_sPropModNameWeappImpactDataSet);
}
}   // namespace f4m_142b67890

// @f4 0x142b678c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappNPCAddAmmoList''
namespace f4m_142b678d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappNPCAddAmmoList" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappNPCAddAmmoList;

void SettingDestructor_sPropModNameWeappNPCAddAmmoList()
{
    WeaponProperties_sPropModNameWeappNPCAddAmmoList = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappNPCAddAmmoList);

    Setting_dtor(&WeaponProperties_sPropModNameWeappNPCAddAmmoList);
}
}   // namespace f4m_142b678d0

// @f4 0x142b67900
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeappUnEquipSound''
namespace f4m_142b67910 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeappUnEquipSound" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeappUnEquipSound;

void SettingDestructor_sPropModNameWeappUnEquipSound()
{
    WeaponProperties_sPropModNameWeappUnEquipSound = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeappUnEquipSound);

    Setting_dtor(&WeaponProperties_sPropModNameWeappUnEquipSound);
}
}   // namespace f4m_142b67910

// @f4 0x142b67940
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapuAimModelConeDecreaseDelayMs''
namespace f4m_142b67950 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapuAimModelConeDecreaseDelayMs" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs;

void SettingDestructor_sPropModNameWeapuAimModelConeDecreaseDelayMs()
{
    WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuAimModelConeDecreaseDelayMs);
}
}   // namespace f4m_142b67950

// @f4 0x142b67980
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapuAimModelRecoilShotsForRunaway''
namespace f4m_142b67990 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapuAimModelRecoilShotsForRunaway" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway;

void SettingDestructor_sPropModNameWeapuAimModelRecoilShotsForRunaway()
{
    WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuAimModelRecoilShotsForRunaway);
}
}   // namespace f4m_142b67990

// @f4 0x142b679c0
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapuiValue''
namespace f4m_142b679d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapuiValue" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapuiValue;

void SettingDestructor_sPropModNameWeapuiValue()
{
    WeaponProperties_sPropModNameWeapuiValue = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapuiValue);

    Setting_dtor(&WeaponProperties_sPropModNameWeapuiValue);
}
}   // namespace f4m_142b679d0

// @f4 0x142b67a00
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapusAmmoCapacity''
namespace f4m_142b67a10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapusAmmoCapacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusAmmoCapacity;

void SettingDestructor_sPropModNameWeapusAmmoCapacity()
{
    WeaponProperties_sPropModNameWeapusAmmoCapacity = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapusAmmoCapacity);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusAmmoCapacity);
}
}   // namespace f4m_142b67a10

// @f4 0x142b67a40
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapusAttackDamage''
namespace f4m_142b67a50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapusAttackDamage" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusAttackDamage;

void SettingDestructor_sPropModNameWeapusAttackDamage()
{
    WeaponProperties_sPropModNameWeapusAttackDamage = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapusAttackDamage);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusAttackDamage);
}
}   // namespace f4m_142b67a50

// @f4 0x142b67a80
// WeaponProperties::`dynamic atexit destructor for 'sPropModNameWeapusRank''
namespace f4m_142b67a90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPropModNameWeapusRank" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *WeaponProperties_sPropModNameWeapusRank;

void SettingDestructor_sPropModNameWeapusRank()
{
    WeaponProperties_sPropModNameWeapusRank = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&WeaponProperties_sPropModNameWeapusRank);

    Setting_dtor(&WeaponProperties_sPropModNameWeapusRank);
}
}   // namespace f4m_142b67a90

// @f4 0x142b67af0
// `TESObjectWEAP::EjectShellCasing'::`8'::`dynamic atexit destructor for 'strCasingConnect''
namespace f4m_142b67b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCasingConnect_f;
void BSFixedString_dtor(void *object);

void EjectShellCasing_8_destroy_strCasingConnect() { BSFixedString_dtor(&strCasingConnect_f); }
}   // namespace f4m_142b67b00

// @f4 0x142b67b00
// WeaponUtils::`anonymous namespace'::`dynamic atexit destructor for 'weaponToWeaponBoneName''
namespace f4m_142b67b10 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint8_t DAT_1458e3e88;

extern "C" void WeaponUtils_destroy_weaponToWeaponBoneName()
{
    uint8_t* p = &DAT_1458e3e88;
    int32_t count = 0xC;
    do {
        p -= 8;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142b67b10
