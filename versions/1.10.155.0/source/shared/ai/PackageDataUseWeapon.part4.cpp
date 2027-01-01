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
