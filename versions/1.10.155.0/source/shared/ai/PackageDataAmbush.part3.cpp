#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14071fa70
// TESAmbushPackageData::Copy   packagedataambush.cpp:41
namespace f4m_14071fa80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_143743128[];
extern unsigned char DAT_143743150[];
extern unsigned char DAT_1438cc980[];
void* PackageLocation_ctor(void*);
void* PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* RTDynamicCast(void*, int, void*, void*, int);

void TESAmbushPackageData_Copy(Object* apArg1, void* apArg2)
{
    Object3* result = (Object3*)(RTDynamicCast(apArg2, 0, DAT_143743128, DAT_143743150, 0));
    void* value9 = 0;
    if (result != 0)
    {
        if (apArg1->m8 != 0)
        {
            apArg1->m8->vf0(0 + 1);
            apArg1->m8 = 0;
        }
        void* value8 = 0;
        if (result->m8 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value6 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value6 = result5;
            }
            apArg1->m8 = (Object2*)value6;
            PackageLocation_Copy(value6, result->m8, 0);
            value8 = value6;
        }
        value9 = value8;
    }
}
}   // namespace f4m_14071fa80

// @f4 0x14071fbc0
// TESAmbushPackageData::SaveGame   packagedataambush.cpp:119
namespace f4m_14071fbd0 {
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

class TESAmbushPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pAmbushLocation;
};

// src: PC_PDB_2019 0x14071fbd0
void TESAmbushPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pAmbushLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pAmbushLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_14071fbd0

// @f4 0x14071fc40
// TESAmbushPackageData::LoadGame   packagedataambush.cpp:129
namespace f4m_14071fc50 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* source, void* destination, uint32_t size, uint32_t count);
extern "C" void* PackageLocation_ctor(void* object);
extern "C" void PackageLocation_LoadGame(void* object, void* source);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The object receiving the new element.  src: reasoned name
struct Holder
{
    uint8_t m_auGap00[8];
    void* m_pField08;  // 0x08
};

// src: reasoned name — creates the element when the source byte is set.
void TESAmbushPackageData_LoadGame(Holder* self, void* source)
{
    uint8_t value = 0;
    BGSLoadGameBuffer_LoadDataEndian(source, &value, 1, 1);

    if (value == 0)
        return;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* object = ((MemoryManager*)DAT_1438cc980)->Allocate(0x20, 0, false);
    if (object)
        object = PackageLocation_ctor(object);

    self->m_pField08 = object;
    PackageLocation_LoadGame(object, source);
}
}   // namespace f4m_14071fc50
