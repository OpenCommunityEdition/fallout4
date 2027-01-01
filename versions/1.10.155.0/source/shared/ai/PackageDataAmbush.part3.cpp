#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"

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
