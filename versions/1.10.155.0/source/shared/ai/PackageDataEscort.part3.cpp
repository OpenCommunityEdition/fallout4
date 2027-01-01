#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140723330
// TESEscortPackageData::SaveGame   packagedataescort.cpp:149
namespace f4m_140723340 {
// src: PC_PDB_2019 0x140723340 (function name, parameter and local names)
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
// (SaveData for int 0x140025db0 and for bool 0x140006c00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aiUnusuedMetaDataArg);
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
class TESEscortPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    PackageLocation* pSearchLocation;
    int iFollowPackRadius;
};

// Saves the follow radius, whether there is a search location and, if there is, the location. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void TESEscortPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&iFollowPackRadius, sizeof(iFollowPackRadius), 0);
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140723340
