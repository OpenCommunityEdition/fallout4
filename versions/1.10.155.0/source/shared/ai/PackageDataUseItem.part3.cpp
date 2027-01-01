#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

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
