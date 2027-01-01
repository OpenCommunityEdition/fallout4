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

// @f4 0x1403599f0
// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyCount   bgsmod_bridge.h:139
namespace f4m_140359a00 {
// The form type this object reports.
int Property_Bridge_GetPropertyCount()
{
    return 0x5f;
}
}   // namespace f4m_140359a00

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
