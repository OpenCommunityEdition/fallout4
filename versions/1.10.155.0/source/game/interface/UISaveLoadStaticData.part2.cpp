#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <intrin.h>

// @f4 0x1412bdb50
// UISaveLoadStaticData::SaveGame   uisaveloadstaticdata.cpp:25
namespace f4m_1412bdb60 {
// src: PC_PDB_2019 0x1412bdb60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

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

// src: PDB 1.10.155 (SaveGame)
class HelpMessageManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class FavoritesManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class HolotapeDataManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// The three managers' singleton instances: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<T,
// BSTSingletonSDMOpStaticBuffer<T> > >::QInstancePtr for each (src: PDB 1.10.155), one instance each, not named in the
// shared map
extern HelpMessageManager* DAT_1459da118;
extern FavoritesManager* DAT_145a5fc90;
extern HolotapeDataManager* DAT_145a67e60;

namespace UISaveLoadStaticData
{
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Marks the interface's data as present, then lets the help message, favorites and holotape managers save theirs.
// The metadata argument is unused by this write and the game's code shows no value for it: written 0.
void UISaveLoadStaticData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        bool bmisc = true;
        apSaveGameBuffer->SaveData(&bmisc, sizeof(bmisc), 0);
        DAT_1459da118->SaveGame(apSaveGameBuffer);
        DAT_145a5fc90->SaveGame(apSaveGameBuffer);
        DAT_145a67e60->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1412bdb60

// @f4 0x1412bdbd0
// UISaveLoadStaticData::LoadGame   uisaveloadstaticdata.cpp:45
namespace f4m_1412bdbe0 {
void BGSLoadGameBuffer_LoadDataEndian(char*, uint8_t*, uint32_t, uint32_t);
void QuestMenuUtils_SetDisplayingMiscObjectives(uint8_t);
void HelpMessageManager_LoadGame(char*, char*);
void FavoritesManager_LoadGame(char*, char*);
void HolotapeDataManager_LoadGame(char*, char*);
extern char* DAT_1459da118;
extern char* DAT_145a5fc90;
extern char* DAT_145a67e60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void UISaveLoadStaticData_LoadGame(char* arg0)
{
    uint8_t out1;
    if (arg0 != 0) {
        out1 = 0x0;
        BGSLoadGameBuffer_LoadDataEndian(arg0, &out1, 1, 1);
        uint8_t value2 = out1;
        QuestMenuUtils_SetDisplayingMiscObjectives(value2);
        char* value4 = DAT_1459da118;
        HelpMessageManager_LoadGame(value4, arg0);
        char* value6 = DAT_145a5fc90;
        FavoritesManager_LoadGame(value6, arg0);
        char* value8 = DAT_145a67e60;
        HolotapeDataManager_LoadGame(value8, arg0);
    }
}
}   // namespace f4m_1412bdbe0

// @f4 0x142bf6920
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf6930 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf6930
