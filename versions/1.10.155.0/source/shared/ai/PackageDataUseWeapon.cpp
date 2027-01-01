#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140723fc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140723fd0 {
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
}   // namespace f4m_140723fd0

// @f4 0x140724010
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140724020 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140724020

// @f4 0x140724060
// TESUseWeaponPackageData::TESUseWeaponPackageData   packagedatauseweapon.cpp:57
namespace f4m_140724070 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
};
extern void* DAT_142cfc3b8[];

Object* TESUseWeaponPackageData_ctor(Object* apThis)
{
	apThis->u18 = 0x1010000;
	apThis->u1c = 0x10000;
	apThis->pVtable = DAT_142cfc3b8;
	apThis->u20 = 0x60001;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u30 = 0;
	apThis->u24 = 0x3f800000;
	apThis->u28 = 0x40000000;
	return apThis;
}
}   // namespace f4m_140724070

// @f4 0x1407240b0
// TESUseWeaponPackageData::TESUseWeaponPackageData   packagedatauseweapon.cpp:76
namespace f4m_1407240c0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned char u18;
	unsigned char u19;
	unsigned char u1a;
	unsigned char u1b;
	unsigned char u1c;
	unsigned char u1d;
	unsigned short u1e;
	unsigned short u20;
	unsigned short u22;
	unsigned int u24;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	unsigned char u5;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

extern void* DAT_142cfc3b8[];

Object* TESUseWeaponPackageData_ctor_2(Object* apThis, Arg1* apArg1)
{
	apThis->pVtable = DAT_142cfc3b8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u30 = (unsigned __int64)apArg1->u14;
	apThis->u18 = (unsigned char)apArg1->u0;
	apThis->u19 = (unsigned char)apArg1->u1;
	apThis->u1a = (unsigned char)apArg1->u2;
	apThis->u1b = (unsigned char)apArg1->u3;
	apThis->u1c = (unsigned char)apArg1->u4;
	apThis->u1d = (unsigned char)apArg1->u5;
	apThis->u1e = (unsigned short)apArg1->u6;
	apThis->u20 = (unsigned short)apArg1->u8;
	apThis->u22 = (unsigned short)apArg1->ua;
	apThis->u24 = apArg1->uc;
	apThis->u28 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_1407240c0

// @f4 0x140724130
// TESUseWeaponPackageData::TESUseWeaponPackageData   packagedatauseweapon.cpp:96
namespace f4m_140724140 {
extern unsigned char DAT_142cfc3b8[];

uint64_t TESUseWeaponPackageData_ctor_3(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfc3b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint8_t value241 = *reinterpret_cast<const uint8_t*>(arg2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value241));
    const uint8_t value301 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x19) = static_cast<uint8_t>(static_cast<uint32_t>(value301));
    const uint8_t value371 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = static_cast<uint8_t>(static_cast<uint32_t>(value371));
    const uint8_t value441 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1b) = static_cast<uint8_t>(static_cast<uint32_t>(value441));
    const uint8_t value511 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value511));
    const uint16_t value581 = *reinterpret_cast<const uint16_t*>(arg2 + 0x6);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1d) = static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value511)) & 0xffffffffffffff00ULL) | static_cast<uint8_t>(value581 <= 0)));
    const uint16_t value691 = *reinterpret_cast<const uint16_t*>(arg2 + 0x6);
    *reinterpret_cast<uint16_t*>(arg1 + 0x1e) = static_cast<uint16_t>(static_cast<uint32_t>(value691));
    const uint16_t value771 = *reinterpret_cast<const uint16_t*>(arg2 + 0x8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(static_cast<uint32_t>(value771));
    const uint16_t value851 = *reinterpret_cast<const uint16_t*>(arg2 + 0xa);
    *reinterpret_cast<uint16_t*>(arg1 + 0x22) = static_cast<uint16_t>(static_cast<uint32_t>(value851));
    const uint32_t value931 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value931;
    const uint32_t value991 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value991;
    return arg1;
}
}   // namespace f4m_140724140

// @f4 0x140724240
// TESUseWeaponPackageData::Copy   packagedatauseweapon.cpp:126
namespace f4m_140724250 {
class TESPackageData{public:virtual ~TESPackageData();};extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(p,false);}struct Target{void* field0;void* field8;void* field10;void PackageTarget_dtor();Target* PackageTarget_ctor();void PackageTarget_Copy(const Target*);};struct Location{virtual ~Location();void* field8;void* field10;void* field18;Location* PackageLocation_ctor();void PackageLocation_Copy(const Location*,bool);};class TESUseWeaponPackageData:public TESPackageData{public:Target* target;Location* location;unsigned char b18,b19,b1a,b1b,b1c,b1d;unsigned short s1e,s20,s22;float f24,f28;void* p30;void TESUseWeaponPackageData_Copy(TESPackageData*);};void TESUseWeaponPackageData::TESUseWeaponPackageData_Copy(TESPackageData* value){TESUseWeaponPackageData* other=dynamic_cast<TESUseWeaponPackageData*>(value);if(!other)return;{Target* old=target;if(old){old->PackageTarget_dtor();Free(old);}}target=0;if(other->target){Target* p=(Target*)Allocate(sizeof(Target));target=p?p->PackageTarget_ctor():0;target->PackageTarget_Copy(other->target);}p30=other->p30;delete location;location=0;if(other->location){Location* p=(Location*)Allocate(sizeof(Location));location=p?p->PackageLocation_ctor():0;location->PackageLocation_Copy(other->location,false);}b18=other->b18;b19=other->b19;b1a=other->b1a;b1b=other->b1b;b1c=other->b1c;b1d=other->b1d;s1e=other->s1e;s20=other->s20;s22=other->s22;f24=other->f24;f28=other->f28;}
}   // namespace f4m_140724250

// @f4 0x140724560
// TESUseWeaponPackageData::InitItem   packagedatauseweapon.cpp:233
namespace f4m_140724570 {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t PackageTarget_InitItem(uint64_t);

extern unsigned char DAT_1436d53f8[];
extern unsigned char DAT_1436cb140[];

uint64_t TESUseWeaponPackageData_InitItem(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
        const uint64_t callResult1 = TESForm_GetFormByNumericID(value2);
        const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d53f8), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult2;
        return callResult2;
    }
    const uint64_t callResult1 = PackageTarget_InitItem(value1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    const uint64_t callResult2 = TESForm_GetFormByNumericID(value3);
    const uint64_t callResult3 = RTDynamicCast(callResult2, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d53f8), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult3;
    return callResult3;
}
}   // namespace f4m_140724570

// @f4 0x1407245b0
// TESUseWeaponPackageData::SetAttackTarget   packagedatauseweapon.cpp:403
namespace f4m_1407245c0 {
struct PackageTarget;

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned arg3, bool arg4);
void MemoryManager_Deallocate(unsigned char* buffer, void* ptr, bool arg3);
PackageTarget* PackageTarget_ctor(PackageTarget* p);
void PackageTarget_dtor(PackageTarget* p);
void PackageTarget_Copy(PackageTarget* dst, PackageTarget* src);
}

struct TESUseWeaponPackageData
{
    char base[8];
    PackageTarget* pAttackTarget;

    void SetAttackTarget(PackageTarget* apTarg);
};

// src: PDB 1.10.155 - TESUseWeaponPackageData::SetAttackTarget
void TESUseWeaponPackageData::SetAttackTarget(PackageTarget* apTarg)
{
    if (apTarg != nullptr)
    {
        if (pAttackTarget == nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

            PackageTarget* target = (PackageTarget*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
            if (target != nullptr)
                target = PackageTarget_ctor(target);
            pAttackTarget = target;
        }

        PackageTarget_Copy(pAttackTarget, apTarg);
    }
    else
    {
        PackageTarget* target = pAttackTarget;
        if (target != nullptr)
        {
            PackageTarget_dtor(target);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, target, false);
        }
        memset(&pAttackTarget, 0, sizeof(pAttackTarget));
    }
}
}   // namespace f4m_1407245c0

// @f4 0x140724680
// TESUseWeaponPackageData::SaveGame   packagedatauseweapon.cpp:425
namespace f4m_140724690 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer*, unsigned);
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* data;
    unsigned capacity, position;
    void BGSSaveGameBuffer_SaveDataEndian(const void* source, unsigned bytes, unsigned elementSize, unsigned flags);
    template<class T> void SaveData(const T* source, unsigned bytes, unsigned flags = 0) {
        if (bytes == sizeof(T)) {
            T value = *source;
            unsigned end = position + sizeof(T);
            if (end > capacity)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(data + position) = value;
            position = end;
        } else {
            BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
        }
    }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct PackageTarget;
struct PackageLocation;
struct TESForm;
extern void PackageTarget_SaveGame(PackageTarget*, BGSSaveFormBuffer*);
extern void PackageLocation_SaveGame(PackageLocation*, BGSSaveFormBuffer*);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer*, TESForm*, bool);

struct TESUseWeaponPackageData {
    virtual ~TESUseWeaponPackageData();
    PackageTarget* target;
    PackageLocation* location;
    bool flags[6];
    unsigned short burstCount, volleyMin, volleyMax;
    float waitMin, waitMax;
    TESForm* weapon;
    void SaveGame(BGSSaveFormBuffer* output);
};

// src: RTTI, save virtual and New Vegas use-weapon package counterpart
void TESUseWeaponPackageData::SaveGame(BGSSaveFormBuffer* output) {
    output->SaveData(&flags[0], sizeof(flags[0]));
    output->SaveData(&flags[1], sizeof(flags[1]));
    output->SaveData(&flags[2], sizeof(flags[2]));
    output->SaveData(&flags[3], sizeof(flags[3]));
    output->SaveData(&flags[4], sizeof(flags[4]));
    output->SaveData(&flags[5], sizeof(flags[5]));
    output->SaveData(&burstCount, sizeof(burstCount));
    output->SaveData(&volleyMin, sizeof(volleyMin));
    output->SaveData(&volleyMax, sizeof(volleyMax));
    output->SaveData(&waitMin, sizeof(waitMin));
    output->SaveData(&waitMax, sizeof(waitMax));
    BGSSaveGameBuffer_SaveFormID(output, weapon, false);
    bool hasTarget = target != 0;
    output->SaveData(&hasTarget, sizeof(hasTarget));
    if (hasTarget)
        PackageTarget_SaveGame(target, output);
    bool hasLocation = location != 0;
    output->SaveData(&hasLocation, sizeof(hasLocation));
    if (hasLocation)
        PackageLocation_SaveGame(location, output);
}
}   // namespace f4m_140724690

// @f4 0x1407248e0
// TESUseWeaponPackageData::LoadGame   packagedatauseweapon.cpp:453
namespace f4m_1407248f0 {
// Loads a saved record from a save-game reader: a run of 1-, 2- and 4-byte fields, a weapon form, then two
// optional parts that are created and loaded only when their presence flag is set.

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

// Allocates a block from the game heap.
inline void* HeapAllocate_1407248f0(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, 0);
}

// src: RTTI TESObjectWEAP
class TESObjectWEAP : public TESForm
{
public:
    virtual ~TESObjectWEAP();
};

struct Reader_1407248f0;

void BGSLoadGameBuffer_LoadDataEndian(Reader_1407248f0* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader_1407248f0* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader_1407248f0* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct PartA_1407248f0;
struct PartB_1407248f0;

PartA_1407248f0* PackageTarget_ctor(void* memory);
void PackageTarget_LoadGame(PartA_1407248f0* part, Reader_1407248f0* reader);
PartB_1407248f0* PackageLocation_ctor(void* memory);
void PackageLocation_LoadGame(PartB_1407248f0* part, Reader_1407248f0* reader);

struct Record_1407248f0
{
    void* unk00;            // 00
    PartA_1407248f0* partA; // 08
    PartB_1407248f0* partB; // 10
    uint8_t unk18;          // 18
    uint8_t unk19;          // 19
    uint8_t unk1a;          // 1A
    uint8_t unk1b;          // 1B
    uint8_t unk1c;          // 1C
    uint8_t unk1d;          // 1D
    uint16_t unk1e;         // 1E
    uint16_t unk20;         // 20
    uint16_t unk22;         // 22
    uint32_t unk24;         // 24
    uint32_t unk28;         // 28
    TESObjectWEAP* weapon;  // 30
};

void TESUseWeaponPackageData_LoadGame(Record_1407248f0* record, Reader_1407248f0* reader)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk18, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk19, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk1a, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk1b, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk1c, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk1d, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk1e, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk20, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk22, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk24, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk28, 4, 4);
    record->weapon = dynamic_cast<TESObjectWEAP*>(ReadForm(reader));

    bool hasPartA = false;
    BGSLoadGameBuffer_LoadDataEndian(reader, &hasPartA, 1, 1);
    if (hasPartA) {
        void* memory = HeapAllocate_1407248f0(0x18);
        PartA_1407248f0* part = memory ? PackageTarget_ctor(memory) : 0;
        record->partA = part;
        PackageTarget_LoadGame(part, reader);
    }

    bool hasPartB = false;
    BGSLoadGameBuffer_LoadDataEndian(reader, &hasPartB, 1, 1);
    if (hasPartB) {
        void* memory = HeapAllocate_1407248f0(0x20);
        PartB_1407248f0* part = memory ? PackageLocation_ctor(memory) : 0;
        record->partB = part;
        PackageLocation_LoadGame(part, reader);
    }
}
}   // namespace f4m_1407248f0

// @f4 0x140724b10
// UseWeaponActorPackageData::UseWeaponActorPackageData   packagedatauseweapon.cpp:491
namespace f4m_140724b20 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int BSUntypedPointerHandle_hNull;
extern void* DAT_142cfc448[];

Object* UseWeaponActorPackageData_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cfc448;
	apThis->u8 = BSUntypedPointerHandle_hNull;
	return apThis;
}
}   // namespace f4m_140724b20

// @f4 0x140724b30
// UseWeaponActorPackageData::~UseWeaponActorPackageData   packagedatauseweapon.cpp:495
namespace f4m_140724b40 {
struct DispatchObject140724b40 { const void* dispatch; };
extern const char DAT_142cfc448[];
void ActorPackageData_dtor(DispatchObject140724b40* self);

void UseWeaponActorPackageData_dtor(DispatchObject140724b40* self)
{
    self->dispatch = DAT_142cfc448;
    ActorPackageData_dtor(self);
}
}   // namespace f4m_140724b40

// @f4 0x140724b50
// UseWeaponActorPackageData::HandleDeletedReference   packagedatauseweapon.cpp:499
namespace f4m_140724b60 {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t UseWeaponActorPackageData_GetPackageType();  // vtable slot 1
    virtual void UseWeaponActorPackageData_SaveGame();  // vtable slot 5
    virtual void UseWeaponActorPackageData_HandleDeletedReference();  // vtable slot 9
};

// Does nothing in this class.
void UseWeaponActorPackageData::UseWeaponActorPackageData_HandleDeletedReference()
{
}
}   // namespace f4m_140724b60

// @f4 0x140724b60
// UseWeaponActorPackageData::SaveGame   packagedatauseweapon.cpp:504
namespace f4m_140724b70 {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t UseWeaponActorPackageData_GetPackageType();  // vtable slot 1
    virtual void UseWeaponActorPackageData_SaveGame();  // vtable slot 5
    virtual void UseWeaponActorPackageData_HandleDeletedReference();  // vtable slot 9
};

// Does nothing in this class.
void UseWeaponActorPackageData::UseWeaponActorPackageData_SaveGame()
{
}
}   // namespace f4m_140724b70

// @f4 0x140724b70
// UseWeaponActorPackageData::LoadGame   packagedatauseweapon.cpp:510
namespace f4m_140724b80 {
extern int BSUntypedPointerHandle_hNull;

// An object whose 32-bit value at +0x8 is reset from a global default.
struct DefaultedValue_140724b80
{
	void* unk00;   // 00
	int m_value;   // 08

	void UseWeaponActorPackageData_LoadGame();
};

// Copies the global default into the value at +0x8.
void DefaultedValue_140724b80::UseWeaponActorPackageData_LoadGame()
{
	m_value = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140724b80

// @f4 0x140724b80
// UseWeaponActorPackageData::InitLoadGame   packagedatauseweapon.cpp:515
namespace f4m_140724b90 {
extern int BSUntypedPointerHandle_hNull;

// An object whose 32-bit value at +0x8 is reset from a global default.
struct DefaultedValue_140724b90
{
	void* unk00;   // 00
	int m_value;   // 08

	void UseWeaponActorPackageData_InitLoadGame();
};

// Copies the global default into the value at +0x8.
void DefaultedValue_140724b90::UseWeaponActorPackageData_InitLoadGame()
{
	m_value = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140724b90

// @f4 0x140724b90
// <lambda_32413bb19d99b569864514a3947f4bf0>::<lambda_32413bb19d99b569864514a3947f4bf0>   aiprocess.h:1380
namespace f4m_140724ba0 {
struct PointerAtStart {
  void *pointer;
};

void *lambda_32413bb1_ctor(PointerAtStart *object, void *value) {
  object->pointer = value;
  return object;
}
}   // namespace f4m_140724ba0

// @f4 0x140724ba0
// <lambda_32413bb19d99b569864514a3947f4bf0>::operator()   aiprocess.h:1380
namespace f4m_140724bb0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_32413bb1_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140724bb0

// @f4 0x140724bd0
// <lambda_374ded76fa0a01865ca0eda9ea7b1bb7>::operator()   aiprocess.h:1395
namespace f4m_140724be0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_374ded76_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140724be0

// @f4 0x140724c00
// <lambda_dccd8acd06ce4c78372a57d8ba157956>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140724c10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_dccd8acd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140724c10

// @f4 0x140724c80
// <lambda_9aa8a79918336fee80d6510fffb473a1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140724c90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9aa8a799_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140724c90

// @f4 0x140724d30
// <lambda_8dac12c0e63ef71fb2e95ea81b1607f6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140724d40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140724d40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140724d40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140724d40* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140724d40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8dac12c0_op_call(void* context, Entry140724d40** item)
{
    EntryManager140724d40* manager = DAT_1438ccfd0;
    Entry140724d40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140724d40

// @f4 0x140724d80
// <lambda_8dac12c0e63ef71fb2e95ea81b1607f6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140724d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8dac12c0(ManagedObject* const& object)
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
}   // namespace f4m_140724d90

// @f4 0x140724e00
// <lambda_ffe042d3d3e80e8812298b8ac6c29ef1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140724e10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ffe042d3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140724e10

// @f4 0x140724e20
// <lambda_ffe042d3d3e80e8812298b8ac6c29ef1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140724e30 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ffe042d3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140724e30

// @f4 0x140724e70
// <lambda_f5cd2171ae8a05009390a293919e2415>::operator()   aiprocess.h:1441
namespace f4m_140724e80 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_f5cd2171_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140724e80

// @f4 0x140724eb0
// <lambda_54e3f174b6d06f955526b1d3c99a8553>::operator()   aiprocess.h:1453
namespace f4m_140724ec0 {
void BSTArray_Add_2(void* apArg1);

int lambda_54e3f174_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140724ec0

// @f4 0x140724ef0
// <lambda_4a7745f2c708c6e7c46384573508c035>::operator()   aiprocess.h:1441
namespace f4m_140724f00 {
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

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_4a7745f2_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140724f00

// @f4 0x140724f20
// BGSLoadGameBuffer::LoadFormID<TESObjectWEAP>   bgsloadgamebuffer.h:123
namespace f4m_140724f30 {
// src: RTTI
class TESObjectWEAP : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESObjectWEAP; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, TESObjectWEAP** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESObjectWEAP*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140724f30

// @f4 0x140724f90
// ActorPackageData::`scalar deleting destructor'
namespace f4m_140724fa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ActorPackageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ActorPackageData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ActorPackageData_dtor(apArg1, apArg2);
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
}   // namespace f4m_140724fa0

// @f4 0x140724ff0
// TESUseWeaponPackageData::`scalar deleting destructor'
namespace f4m_140725000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TESUseWeaponPackageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESUseWeaponPackageData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESUseWeaponPackageData_dtor(apArg1, apArg2);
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
}   // namespace f4m_140725000

// @f4 0x140725050
// UseWeaponActorPackageData::`scalar deleting destructor'
namespace f4m_140725060 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ActorPackageData_dtor(void* object);

// src: RTTI (UseWeaponActorPackageData, vtable slot 0 is its scalar deleting destructor)
class UseWeaponActorPackageData
{
public:
	virtual ~UseWeaponActorPackageData() { ActorPackageData_dtor(this); }

	void* UseWeaponActorPackageData_scalar_deleting_destructor(unsigned int flags);
};

void* UseWeaponActorPackageData::UseWeaponActorPackageData_scalar_deleting_destructor(unsigned int flags)
{
	this->UseWeaponActorPackageData::~UseWeaponActorPackageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140725060

// @f4 0x1407250b0
// ActorPackageData::ClearProcedureExecState   actorpackagedata.h:58
namespace f4m_1407250c0 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void ActorPackageData_SetProcedureExecState();  // vtable slot 3
    virtual void ActorPackageData_ClearProcedureExecState();  // vtable slot 4
    virtual void ActorPackageData_InitLoadGame();  // vtable slot 7
    virtual void ActorPackageData_ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::ActorPackageData_ClearProcedureExecState()
{
}
}   // namespace f4m_1407250c0

// @f4 0x1407250c0
// UseWeaponActorPackageData::GetPackageType   packagedatauseweapon.h:171
namespace f4m_1407250d0 {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t UseWeaponActorPackageData_GetPackageType();  // vtable slot 1
    virtual void UseWeaponActorPackageData_SaveGame();  // vtable slot 5
    virtual void UseWeaponActorPackageData_HandleDeletedReference();  // vtable slot 9
};

// Returns the constant 16 for this class.
uint32_t UseWeaponActorPackageData::UseWeaponActorPackageData_GetPackageType()
{
    return 16;
}
}   // namespace f4m_1407250d0

// @f4 0x1407250d0
// ActorPackageData::GetProcedureExecState   actorpackagedata.h:56
namespace f4m_1407250e0 {
class ActorPackageData;

int ActorPackageData_GetProcedureExecState(const ActorPackageData*)
{
    return 0;
}
}   // namespace f4m_1407250e0

// @f4 0x1407250e0
// ActorPackageData::InitLoadGame   actorpackagedata.h:62
namespace f4m_1407250f0 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void ActorPackageData_SetProcedureExecState();  // vtable slot 3
    virtual void ActorPackageData_ClearProcedureExecState();  // vtable slot 4
    virtual void ActorPackageData_InitLoadGame();  // vtable slot 7
    virtual void ActorPackageData_ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::ActorPackageData_InitLoadGame()
{
}
}   // namespace f4m_1407250f0

// @f4 0x1407250f0
// ActorPackageData::ResetPackData   actorpackagedata.h:63
namespace f4m_140725100 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void ActorPackageData_SetProcedureExecState();  // vtable slot 3
    virtual void ActorPackageData_ClearProcedureExecState();  // vtable slot 4
    virtual void ActorPackageData_InitLoadGame();  // vtable slot 7
    virtual void ActorPackageData_ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::ActorPackageData_ResetPackData()
{
}
}   // namespace f4m_140725100

// @f4 0x140725100
// ActorPackageData::SetProcedureExecState   actorpackagedata.h:57
namespace f4m_140725110 {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void ActorPackageData_SetProcedureExecState();  // vtable slot 3
    virtual void ActorPackageData_ClearProcedureExecState();  // vtable slot 4
    virtual void ActorPackageData_InitLoadGame();  // vtable slot 7
    virtual void ActorPackageData_ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::ActorPackageData_SetProcedureExecState()
{
}
}   // namespace f4m_140725110

// @f4 0x142a630e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a630f0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a630f0

// @f4 0x142a63110
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a63120 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a63120

// @f4 0x142a63120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63130 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63130

// @f4 0x142a63130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a63140 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a63140

// @f4 0x142a63140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a63150 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a63150

// @f4 0x142a63150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a63160 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a63160

// @f4 0x142a63160
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a63170 {
extern float DEG_15_f;
extern float DEG_1_f;

// Static initializer: scales the source value by 15.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a63170

// @f4 0x142a63180
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a63190 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a63190

// @f4 0x142a631a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a631b0 {
extern char EmptyIdentifierSC_f;
void SubgraphIdentifier_ctor(void *object, int value);

void SubgraphDataUtils_init_EmptyIdentifierSC() { SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0); }
}   // namespace f4m_142a631b0

// @f4 0x142a631b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a631c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a631c0

// @f4 0x142bbccc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbccd0 {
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
void DestroyNiPtrArray_142bbccd0() {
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
}   // namespace f4m_142bbccd0

// @f4 0x142bbcd20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbcd30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbcd30

// @f4 0x142bbcd30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbcd40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbcd40

// @f4 0x142bbcd40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbcd50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbcd50

// @f4 0x142bbcd50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbcd60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbcd60
