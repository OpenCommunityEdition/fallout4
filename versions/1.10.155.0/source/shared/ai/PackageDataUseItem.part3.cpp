#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140723c10
// TESUseItemPackageData::TESUseItemPackageData   packagedatauseitem.cpp:30
namespace f4m_140723c20 {
extern void* DAT_142cfc378[];

void** TESUseItemPackageData_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cfc378;
	return apThis;
}
}   // namespace f4m_140723c20

// @f4 0x140723c70
// TESUseItemPackageData::Copy   packagedatauseitem.cpp:41
namespace f4m_140723c80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class PackageLocation {
public:
    virtual ~PackageLocation();
};
PackageLocation* PackageLocation_ctor(void* memory);
void PackageLocation_Copy(PackageLocation* location, PackageLocation* source, int32_t flags);

class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESUseItemPackageData : public TESPackageData {
public:
    PackageLocation* location;
    void TESUseItemPackageData_Copy(TESPackageData* source);
};

inline void* AllocatePackageLocation()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
}

void TESUseItemPackageData::TESUseItemPackageData_Copy(TESPackageData* source)
{
    TESUseItemPackageData* useItem = dynamic_cast<TESUseItemPackageData*>(source);
    if (useItem) {
        if (location) {
            delete location;
            location = 0;
        }
        if (useItem->location) {
            void* memory = AllocatePackageLocation();
            location = memory ? PackageLocation_ctor(memory) : 0;
            PackageLocation_Copy(location, useItem->location, 0);
        }
    }
}
}   // namespace f4m_140723c80

// @f4 0x140723d40
// TESUseItemPackageData::Compare   packagedatauseitem.cpp:60
namespace f4m_140723d50 {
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

class TESUseItemPackageData : public TESPackageData
{
  public:
    virtual ~TESUseItemPackageData();
    bool TESUseItemPackageData_Compare(TESPackageData* pkOtherData);

    AF50Location* m_pkLocation;
};


bool TESUseItemPackageData::TESUseItemPackageData_Compare(TESPackageData* pkOtherData)
{
    TESUseItemPackageData* pkOther = dynamic_cast<TESUseItemPackageData*>(pkOtherData);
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
}   // namespace f4m_140723d50

// @f4 0x140723db0
// TESUseItemPackageData::InitItem   packagedatauseitem.cpp:80
namespace f4m_140723dc0 {
// src: RTTI .?AVTESUseItemPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESUseItemPackageData {
public:
    virtual void TESUseItemPackageData_InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESUseItemPackageData::TESUseItemPackageData_InitItem()
{
}
}   // namespace f4m_140723dc0

// @f4 0x140723dc0
// TESUseItemPackageData::SaveGame   packagedatauseitem.cpp:119
namespace f4m_140723dd0 {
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

class TESUseItemPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pSearchLocation;
};

// src: PC_PDB_2019 0x140723dd0
void TESUseItemPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140723dd0

// @f4 0x140723e40
// TESUseItemPackageData::LoadGame   packagedatauseitem.cpp:129
namespace f4m_140723e50 {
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

void TESUseItemPackageData_LoadGame(Object* apThis, unsigned __int64 auiArg1)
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
}   // namespace f4m_140723e50

// @f4 0x140723ed0
// TESUseItemPackageData::`scalar deleting destructor'
namespace f4m_140723ee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cfc048[];
extern unsigned char DAT_142cfc378[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESUseItemPackageData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfc378;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
    }
    apArg1->m0 = DAT_142cfc048;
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
}   // namespace f4m_140723ee0
