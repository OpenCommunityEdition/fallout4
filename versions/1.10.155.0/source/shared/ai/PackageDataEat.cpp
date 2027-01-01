#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <stddef.h>

// @f4 0x140722de0
// TESEatPackageData::TESEatPackageData   packagedataeat.cpp:30
namespace f4m_140722df0 {
extern void* DAT_142cfc298[];

void** TESEatPackageData_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cfc298;
	return apThis;
}
}   // namespace f4m_140722df0

// @f4 0x140722e40
// TESEatPackageData::Copy   packagedataeat.cpp:41
namespace f4m_140722e50 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// A heap-allocated record with a virtual destructor.
class EatRecord
{
public:
    virtual ~EatRecord();
};

EatRecord* PackageLocation_ctor(void* memory);
void PackageLocation_Copy(EatRecord* record, EatRecord* source, int32_t flags);

class TESPackageData
{
public:
    virtual ~TESPackageData();
};

class TESEatPackageData : public TESPackageData
{
public:
    EatRecord* record;
};

class PackageHolder
{
public:
    void* unk00;
    EatRecord* record;

    void TESEatPackageData_Copy(TESPackageData* source);
};

inline void* AllocateRecord(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Copies the eat-package record of the source into this holder, replacing any record held.
void PackageHolder::TESEatPackageData_Copy(TESPackageData* source)
{
    TESEatPackageData* eat = dynamic_cast<TESEatPackageData*>(source);
    if (eat)
    {
        if (record)
        {
            delete record;
            record = 0;
        }
        if (eat->record)
        {
            void* memory = AllocateRecord(0x20);
            record = memory ? PackageLocation_ctor(memory) : 0;
            PackageLocation_Copy(record, eat->record, 0);
        }
    }
}
}   // namespace f4m_140722e50

// @f4 0x140722f10
// TESEatPackageData::Compare   packagedataeat.cpp:60
namespace f4m_140722f20 {
// src: New Vegas reference; FO4 target uses its address-specific name.
class AF50Location
{
  public:
    bool PackageLocation_Compare(AF50Location* pkOther);
};

class TESPackageData
{
  public:
    virtual ~TESPackageData();
};

class TESEatPackageData : public TESPackageData
{
  public:
    virtual ~TESEatPackageData();
    bool TESEatPackageData_Compare(TESPackageData* pkOtherData);

    AF50Location* m_pkLocation;
};


bool TESEatPackageData::TESEatPackageData_Compare(TESPackageData* pkOtherData)
{
    TESEatPackageData* pkOther = dynamic_cast<TESEatPackageData*>(pkOtherData);
    if (!pkOther)
        return true;

    if (m_pkLocation)
    {
        if (m_pkLocation->PackageLocation_Compare(pkOther->m_pkLocation))
            return true;
    }
    else if (pkOther->m_pkLocation)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140722f20

// @f4 0x140722f80
// TESEatPackageData::InitItem   packagedataeat.cpp:80
namespace f4m_140722f90 {
// src: RTTI .?AVTESEatPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESEatPackageData {
public:
    virtual void TESEatPackageData_InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESEatPackageData::TESEatPackageData_InitItem()
{
}
}   // namespace f4m_140722f90

// @f4 0x140722f90
// TESEatPackageData::SaveGame   packagedataeat.cpp:119
namespace f4m_140722fa0 {
class TESForm;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy(TESPackageData* apSource, TESForm* apOwner);
    virtual bool Compare(TESPackageData* apOther);
    virtual void InitItem(TESForm* apForm);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESEatPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pSearchLocation;
};

// src: PC_PDB_2019 0x140722fa0
void TESEatPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140722fa0

// @f4 0x140723010
// TESEatPackageData::LoadGame   packagedataeat.cpp:129
namespace f4m_140723020 {
struct Local18;
struct Object;

struct Local18
{
	unsigned char u0;
	char pad01[0x7];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned __int64 BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 PackageLocation_ctor(unsigned __int64);
unsigned __int64 PackageLocation_LoadGame(unsigned __int64, unsigned __int64);

void TESEatPackageData_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	kLocal18.u0 = 0;
	unsigned __int64 r0 = BGSLoadGameBuffer_LoadDataEndian(auiArg1, &kLocal18, 1, 1);
	unsigned __int64 v1;
	v1 = r0;
	if (kLocal18.u0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	v0 = r2;
	if (r2)
	{
	unsigned __int64 r3 = PackageLocation_ctor(r2);
	v0 = r3;
	}
	apThis->u8 = v0;
	unsigned __int64 r4 = PackageLocation_LoadGame(v0, auiArg1);
	v1 = r4;
	}
}
}   // namespace f4m_140723020

// @f4 0x1407230a0
// TESEatPackageData::`scalar deleting destructor'
namespace f4m_1407230b0 {
extern "C" void* DAT_142cfc298;
extern "C" void* DAT_142cfc048;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct TESEatPackageData_1407230b0 {
    void* vtable;
    void* unk08;
};

extern "C" TESEatPackageData_1407230b0* TESEatPackageData_scalar_deleting_destructor(TESEatPackageData_1407230b0* self, uint32_t flags)
{
    self->vtable = &DAT_142cfc298;
    void* p = self->unk08;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142cfc048;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1407230b0
