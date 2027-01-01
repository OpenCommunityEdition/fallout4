#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140723510
// TESFollowPackageData::TESFollowPackageData   packagedatafollow.cpp:43
namespace f4m_140723520 {
class TESFollowPackageData {
public:
    TESFollowPackageData(float v)
    {
        value = v;
        field08 = 0;
    }
    virtual void Reset() {}
    uint64_t field08;
    float value;
};

TESFollowPackageData* TESFollowPackageData_ctor_2(TESFollowPackageData* rcx, int32_t edx)
{
    __assume(rcx != 0);
    float v = *(float*)&edx;
    new (rcx) TESFollowPackageData(v);
    return rcx;
}
}   // namespace f4m_140723520

// @f4 0x1407236e0
// TESFollowPackageData::SaveGame   packagedatafollow.cpp:147
namespace f4m_1407236f0 {
// src: PC_PDB_2019 0x1407236f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0 and for bool 0x140006c00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (the virtual destructor, SaveGame); a private stand-in until include/ has it
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (base, members, SaveGame)
class TESFollowPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    PackageLocation* pStartLocation;
    float fTriggerRadius;
};

// Saves the trigger radius, whether there is a start location and, if there is, the location. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void TESFollowPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&fTriggerRadius, sizeof(fTriggerRadius), 0);
    bool bhasLocation = pStartLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
        pStartLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1407236f0
