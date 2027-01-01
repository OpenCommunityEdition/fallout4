#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>
#include "BSScrapArray.h"
#include <stdlib.h>

// @f4 0x1406a6b60
// BGSPackageDataList::BGSPackageDataList   bgsnamedpackagedata.cpp:40
namespace f4m_1406a6b70 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And12(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint16_t*>(fields + 16) = 0;
    fields[18] = 0;
    return fields;
}
}   // namespace f4m_1406a6b70

// @f4 0x1406a6b80
// BGSPackageDataList::~BGSPackageDataList   bgsnamedpackagedata.cpp:44
namespace f4m_1406a6b90 {
void BGSPackageDataList_DeleteData();

void BGSPackageDataList_dtor(void)
{
    BGSPackageDataList_DeleteData();
    return;
}
}   // namespace f4m_1406a6b90

// @f4 0x1406a6f20
// BGSPackageDataList::InitItems   bgsnamedpackagedata.cpp:171
namespace f4m_1406a6f30 {
class DispatchInterface1406a6f30_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void BGSPackageDataList_InitItems(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value231 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    if (static_cast<uint16_t>(0) >= value231) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value321 + (static_cast<uint64_t>(loopValue1) * 8));
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface1406a6f30_2d*>(value381)->Invoke(arg2);
            const uint16_t value481 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < static_cast<uint32_t>(value481)) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1406a6f30

// @f4 0x1406a6f70
// BGSPackageDataList::Copy   bgsnamedpackagedata.cpp:179
namespace f4m_1406a6f80 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The game's global array operators, inlined.  src: symbol map (??_U, ??_V)
inline void* operator new[](size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void Copy(const IPackageData* apSource);
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual const BSFixedString& GetTypeName() const;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    void Copy(const BGSPackageDataList& apSource);
    void DeleteData();

    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a6f80
void BGSPackageDataList::Copy(const BGSPackageDataList& apSource)
{
    DeleteData();
    const uint16_t uiSize = apSource.uiDataSize;
    pDataA = new IPackageData*[uiSize];
    pUIDsA = new uint8_t[uiSize];
    for (uint16_t i = 0; i < uiSize; ++i) {
        IPackageData* pCopy = 0;
        IPackageData* pData = apSource.pDataA[i];
        if (pData) {
            const IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetFactory(pData->GetTypeName());
            if (pCreator) pCopy = pCreator->Create();
            pCopy->Copy(pData);
        }
        pDataA[i] = pCopy;
    }
    for (uint16_t i = 0; i < uiSize; ++i) pUIDsA[i] = apSource.pUIDsA[i];
    uiDataSize = uiSize;
    ucNextUID = apSource.ucNextUID;
}
}   // namespace f4m_1406a6f80

// @f4 0x1406a7110
// BGSPackageDataList::GetByUID   bgsnamedpackagedata.cpp:230
namespace f4m_1406a7120 {
struct Object
{
    void** values;
    uint8_t* keys;
    uint16_t count;
};

void* BGSPackageDataList_GetByUID(Object* object, uint8_t key)
{
    void* result = nullptr;
    uint16_t count = object->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (object->keys[i] == key)
        {
            result = object->values[i];
            i = count;
        }
    }
    return result;
}
}   // namespace f4m_1406a7120

// @f4 0x1406a7150
// BGSPackageDataList::Remove   bgsnamedpackagedata.cpp:242
namespace f4m_1406a7160 {
struct PackageData
{
    virtual ~PackageData();
};

struct PackageDataList
{
    PackageData** entries;
    uint8_t* entryFlags;
    uint16_t count;
};

void BGSPackageDataList_Remove(PackageDataList* list, PackageData* entry)
{
    const uint32_t count = list->count;
    uint32_t index = 0;
    if (count)
    {
        PackageData** entries = list->entries;
        do
        {
            if (entries[index] == entry)
                goto removeEntry;
        } while (++index < count);
        return;

    removeEntry:
        for (uint32_t next = index + 1; next < list->count; ++next)
        {
            list->entries[next - 1] = list->entries[next];
            list->entryFlags[next - 1] = list->entryFlags[next];
        }
        delete entry;
        --list->count;
    }
}
}   // namespace f4m_1406a7160

// @f4 0x1406a71e0
// BGSPackageDataList::RemoveByUID   bgsnamedpackagedata.cpp:257
namespace f4m_1406a71f0 {
class IPackageData
{
public:
    virtual ~IPackageData();
};

class BGSPackageDataList
{
public:
    void RemoveByUID(unsigned char aiUid);

    IPackageData** pDataA;          // 0x00
    unsigned char* pUIDsA;          // 0x08
    uint16_t uiDataSize;            // 0x10
    unsigned char ucNextUID;        // 0x12
};

// src: PC_PDB_2019 0x1406a71f0
void BGSPackageDataList::RemoveByUID(unsigned char aiUid)
{
    uint32_t index = 0;
    while (index < uiDataSize)
    {
        if (pUIDsA[index] == aiUid)
        {
            IPackageData* data = pDataA[index];
            for (uint32_t i = index + 1; i < uiDataSize; ++i)
            {
                pDataA[i - 1] = pDataA[i];
                pUIDsA[i - 1] = pUIDsA[i];
            }
            if (data)
                delete data;
            --uiDataSize;
            return;
        }
        ++index;
    }
}
}   // namespace f4m_1406a71f0

// @f4 0x1406a7280
// BGSPackageDataList::SetByUID   bgsnamedpackagedata.cpp:273
namespace f4m_1406a7290 {
// addr: 0x1406a7290
// src: reasoned from list setter shape
struct Data_1406a7290 { virtual void* Destroy(unsigned int flags); };
struct List_1406a7290 {
    Data_1406a7290** items;
    uint8_t* uids;
    uint16_t count;
};
bool BGSPackageDataList_SetByUID(List_1406a7290* self, uint8_t uid, Data_1406a7290* value)
{
    bool found = false;
    for (unsigned int i = 0; i < self->count; ++i) {
        if (self->uids[i] == uid) {
            if (self->items[i])
                self->items[i]->Destroy(1);
            self->items[i] = value;
            found = true;
            i = self->count;
        }
    }
    return found;
}
}   // namespace f4m_1406a7290

// @f4 0x1406a7310
// BGSPackageDataList::Add   bgsnamedpackagedata.cpp:287
namespace f4m_1406a7320 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The game's global array operators, inlined.  src: symbol map (??_U, ??_V)
inline void* operator new[](size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    uint8_t Add(IPackageData* apData, uint8_t aiUID);

protected:
    uint8_t GetNextUID();

public:
    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a7320
uint8_t BGSPackageDataList::Add(IPackageData* apData, uint8_t aiUID)
{
    uint8_t uiUID = aiUID;
    if (uiUID == 0xff) uiUID = GetNextUID();
    if (uiUID < 0xff) {
        IPackageData** pNewData = new IPackageData*[uiDataSize + 1];
        uint8_t* pNewUIDs = new uint8_t[uiDataSize + 1];
        for (uint32_t i = 0; i < uiDataSize; ++i) {
            pNewData[i] = pDataA[i];
            pNewUIDs[i] = pUIDsA[i];
        }
        pNewData[uiDataSize] = apData;
        pNewUIDs[uiDataSize] = uiUID;
        ++uiDataSize;
        delete[] pDataA;
        delete[] pUIDsA;
        pDataA = pNewData;
        pUIDsA = pNewUIDs;
    }
    return uiUID;
}
}   // namespace f4m_1406a7320

// @f4 0x1406a74c0
// BGSPackageDataList::GetUIDForData   bgsnamedpackagedata.cpp:326
namespace f4m_1406a74d0 {
template <class T>
struct Arr_1406a74d0 {
    void* data;
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

struct Table_1406a74d0 {
    Arr_1406a74d0<uint64_t> keys;
    Arr_1406a74d0<uint8_t> values;
    uint16_t size;

    uint8_t BGSPackageDataList_GetUIDForData(uint64_t key);
};
uint8_t Table_1406a74d0::BGSPackageDataList_GetUIDForData(uint64_t key) {
    uint32_t n = size;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n; ++i) {
        if (keys[i] == key) {
            found = i;
            i = n;
        }
    }
    return found < n ? values[found] : 0xff;
}
}   // namespace f4m_1406a74d0

// @f4 0x1406a7520
// BGSPackageDataList::MoveTowardFront   bgsnamedpackagedata.cpp:332
namespace f4m_1406a7530 {
struct IPackageData
{
    virtual ~IPackageData();
};

class BGSPackageDataList
{
public:
    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;

    bool MoveTowardFront(IPackageData const* apData);
};

// src: PC_PDB_2019 0x1406a7530
bool BGSPackageDataList::MoveTowardFront(IPackageData const* apData)
{
    unsigned int size = uiDataSize;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;
    if (size) {
        do {
            if (pDataA[i] == apData) {
                found = i;
                i = size;
            }
            ++i;
        } while (i < size);
        if (found == 0)
            goto notFound;
    }
    if (found >= size) {
notFound:
        return false;
    }
    unsigned int prev = found - 1;
    if (prev >= size)
        return true;
    IPackageData* tmp = pDataA[prev];
    pDataA[prev] = pDataA[found];
    pDataA[found] = tmp;
    unsigned char* uids = pUIDsA;
    unsigned char* a = &uids[found];
    unsigned char* b = &uids[prev];
    unsigned char t = *a;
    *a = *b;
    *b = t;
    return true;
}
}   // namespace f4m_1406a7530

// @f4 0x1406a75c0
// BGSPackageDataList::MoveTowardEnd   bgsnamedpackagedata.cpp:344
namespace f4m_1406a75d0 {
// addr: 0x1406a75d0
// src: public symbol BGSPackageDataList::MoveTowardEnd, PC_PDB_2019 0x1406a75d0

class IPackageData_1406a75d0;

class BGSPackageDataList_1406a75d0
{
public:
    IPackageData_1406a75d0** pDataA;   // +0x00
    unsigned char* pUIDsA;             // +0x08
    unsigned short uiDataSize;         // +0x10
    unsigned char ucNextUID;           // +0x12

    unsigned int GetIndex(const IPackageData_1406a75d0* apData) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiDataSize; ++i) {
            if (pDataA[i] == apData) {
                uiIndex = i;
                i = uiDataSize;
            }
        }
        return uiIndex;
    }

    static void SwapUID(unsigned char& a, unsigned char& b)
    {
        unsigned char ucTemp = b;
        b = a;
        a = ucTemp;
    }

    void Swap(unsigned int a, unsigned int b)
    {
        if (a < uiDataSize && b < uiDataSize) {
            IPackageData_1406a75d0* pTemp = pDataA[a];
            pDataA[a] = pDataA[b];
            pDataA[b] = pTemp;
            SwapUID(pUIDsA[a], pUIDsA[b]);
        }
    }

    bool BGSPackageDataList_MoveTowardEnd(const IPackageData_1406a75d0* apData);
};

// BGSPackageDataList::MoveTowardEnd
bool BGSPackageDataList_1406a75d0::BGSPackageDataList_MoveTowardEnd(const IPackageData_1406a75d0* apData)
{
    unsigned int uiIndex = GetIndex(apData);
    if (uiIndex == 0xFFFFFFFF || uiIndex + 1 >= uiDataSize) {
        return false;
    }
    Swap(uiIndex, uiIndex + 1);
    return true;
}
}   // namespace f4m_1406a75d0

// @f4 0x1406a7650
// BGSPackageDataList::DeleteData   bgsnamedpackagedata.cpp:383
namespace f4m_1406a7660 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint8_t DAT_1438cce00[];
extern "C" uint8_t DAT_1438cc980[];

struct Cls_1406a7660 {
    void** data;
    void* unk08;
    uint16_t count;
    uint8_t unk12;
};

extern "C" void BGSPackageDataList_DeleteData(Cls_1406a7660* self)
{
    if (self->count != 0) {
        for (uint32_t i = 0; i < self->count; ++i) {
            void* p = self->data[i];
            if (p != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
            }
        }
        void** data = self->data;
        if (*reinterpret_cast<int*>(DAT_1438cce00) != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, data, false);
        void* unk08 = self->unk08;
        if (*reinterpret_cast<int*>(DAT_1438cce00) != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, unk08, false);
    }
    self->data = nullptr;
    self->unk08 = nullptr;
    self->count = 0;
    self->unk12 = 0;
}
}   // namespace f4m_1406a7660

// @f4 0x1406a7730
// BGSPackageDataList::RemapInterruptData   bgsnamedpackagedata.cpp:358
namespace f4m_1406a7740 {
struct Element
{
    virtual void unknown0();
    virtual void unknown8();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void Notify(unsigned int a, unsigned int b, unsigned int* value);
};

struct ItemList
{
    Element**        items;
    unsigned __int64 unknown08;
    unsigned short   count;
};

void BGSPackageDataList_RemapInterruptData(ItemList* list, unsigned int a, unsigned int b, const unsigned int* value)
{
    for (unsigned int index = 0; index < list->count; ++index)
    {
        Element* element = list->items[index];
        if (element != 0)
        {
            unsigned int argument = *value;
            element->Notify(a, b, &argument);
        }
    }
}
}   // namespace f4m_1406a7740

// @f4 0x1406a77b0
// BGSPackageDataList::QUsesCurrLoc   bgsnamedpackagedata.cpp:367
namespace f4m_1406a77c0 {
class Entry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool unknown060();
};

struct Array
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint16_t count;
};

bool BGSPackageDataList_QUsesCurrLoc(Array* array)
{
    uint32_t index = 0;
    bool found = false;
    while (index < array->count)
    {
        Entry* entry = array->entries[index];
        if (entry && entry->unknown060())
        {
            index = array->count;
            found = true;
        }
        ++index;
    }
    return found;
}
}   // namespace f4m_1406a77c0

// @f4 0x1406a7820
// BGSPackageDataList::SaveGame   bgsnamedpackagedata.cpp:415
namespace f4m_1406a7830 {
// src: symbol map (BSFixedString)
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveString(const char* apString, uint32_t auiFlags);
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiOffset);

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8) {
            SaveDataEndian(&arValue, sizeof(T), sizeof(T), 0);
        } else {
            const T value = arValue;
            const uint32_t uiNewSize = uiSize + sizeof(T);
            if (uiNewSize > uiCapacity) ExpandBuffer(uiNewSize);
            *(T*)(pBuffer + uiSize) = value;
            uiSize = uiNewSize;
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint8_t Header[0x10];
    void* pForm;
};

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    // Whether this data differs from the baseline data of the same type.
    virtual bool vf04(const IPackageData* apBaseline) const;
    virtual void vf05();
    virtual void vf06();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual const BSFixedString& GetTypeName() const;
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    IPackageData* GetByUID(uint8_t aiUID) const
    {
        IPackageData* pData = 0;
        for (uint32_t i = 0; i < uiDataSize; ++i) {
            if (pUIDsA[i] == aiUID) {
                pData = pDataA[i];
                i = uiDataSize;
            }
        }
        return pData;
    }
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const BGSPackageDataList* apBaselineData);

    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a7830
void BGSPackageDataList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const BGSPackageDataList* apBaselineData)
{
    uint32_t uiSaved = 0;
    const uint32_t uiOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (uint32_t i = 0; i < uiDataSize; ++i) {
        IPackageData* pData = pDataA[i];
        uint8_t uID = pUIDsA[i];
        const BSFixedString& rTypeName = pData->GetTypeName();
        IPackageData* pBaseline = apBaselineData->GetByUID(uID);
        if (!(pBaseline->GetTypeName() == rTypeName) || pData->vf04(pBaseline)) {
            ++uiSaved;
            apSaveGameBuffer->SaveData(uID);
            apSaveGameBuffer->SaveString(rTypeName.QString(), 0);
            pData->SaveGame(apSaveGameBuffer);
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiSaved, uiOffset);
}
}   // namespace f4m_1406a7830

// @f4 0x1406a7980
// BGSPackageDataList::SaveGameAllData   bgsnamedpackagedata.cpp:446
namespace f4m_1406a7990 {
// src: PC_PDB_2019 0x1406a7990 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// unsigned char 0x140043f00; SaveSimpleData<unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);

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

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (QString)
class BSFixedString
{
public:
    const char* QString() const;

private:
    void* pData;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 6, SaveGame in slot 7, slots 8 to 10, QType in slot 11)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual const BSFixedString& QType() const = 0;
};

// src: PDB 1.10.155 (members, SaveGameAllData; the size, 0x18)
class BGSPackageDataList
{
public:
    void SaveGameAllData(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;
};

// Saves every package data of the list (its unique id, its type's name and the data itself) behind a count reserved
// in front of them and filled in after them. Each item's type is read before its id is saved, as the game's code does.
// The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSPackageDataList::SaveGameAllData(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int countPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (unsigned int i = 0; i < uiDataSize; ++i)
    {
        IPackageData* data = pDataA[i];
        unsigned char uID = pUIDsA[i];
        const BSFixedString& type = data->QType();
        apSaveGameBuffer->SaveData(&uID, sizeof(uID), 0);
        apSaveGameBuffer->SaveString(type.QString(), 0);
        data->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiDataSize, countPosition);
}
}   // namespace f4m_1406a7990

// @f4 0x1406a7a70
// BGSPackageDataList::LoadGame   bgsnamedpackagedata.cpp:470
namespace f4m_1406a7a80 {
// A loaded object: deleted through slot 0, loaded through slot 8 (vtable offset 0x40).
class LoadedObject {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Load(void* stream);          // 8
};

// A factory: slot 1 makes a new object.
class LoadedObjectFactory {
public:
    virtual void Unk00();
    virtual LoadedObject* Create();  // 1
};

// A factory table entry (24 bytes): the name, the factory and the chain link.
struct FactoryEntry {
    const char* name;               // 00
    LoadedObjectFactory* factory;   // 08
    FactoryEntry* next;             // 10 (NULL: empty)
};

// The factory registry: a scatter table with inline storage, keyed by pooled name.
struct FactoryRegistry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    FactoryEntry* sentinel;      // 0018
    char storage[0x1800];        // 0020
    FactoryEntry* entries;       // 1820
};

// The owner of the loaded objects: one object per type.
struct LoadedObjectOwner {
    LoadedObject** objects;      // 00
    uint8_t* types;              // 08
    uint16_t count;              // 10
};

// A pooled name (BSFixedString).
struct LoadedObjectName {
    const char* data;   // 00
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream) throw();                                                  // reads a count
void BSFixedString_ctor(LoadedObjectName* name) throw();                                           // BSFixedString's constructor
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t count) throw();          // reads raw data
void BGSLoadGameBuffer_LoadStringA(void* stream, LoadedObjectName* name) throw();                              // reads a name
FactoryRegistry* BSTSingletonImplicit_QInstance() throw();                                                      // the factory registry
void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed) throw();                   // hashes a pooled name
void BGSPackageDataList_Add(LoadedObjectOwner* owner, LoadedObject* object, uint8_t type) throw();      // adds an object
void BSFixedString_dtor(LoadedObjectName* name) throw();                                            // BSFixedString's destructor

// The registry entry for a name, or NULL.
inline FactoryEntry* FactoryFind(FactoryRegistry* registry, const LoadedObjectName& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    FactoryEntry* result = NULL;
    if (registry->entries) {
        FactoryEntry* entry = &registry->entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->name == key.data) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return result;
}

// src: reasoned name (loads an owner's objects; the real name is not known yet).
// Reads the object count, then for each a type byte and a factory name: makes the object with that factory, loads
// it, and either replaces the owner's object of the same type (deleting the old one) or adds it.
void BGSPackageDataList_LoadGame(LoadedObjectOwner* owner, void* stream)
{
    const uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    if (count) {
        size_t remaining = count;
        do {
            LoadedObjectName name;
            BSFixedString_ctor(&name);
            uint8_t type;
            BGSLoadGameBuffer_LoadDataEndian(stream, &type, 1, 1);
            BGSLoadGameBuffer_LoadStringA(stream, &name);
            LoadedObject* object = NULL;
            FactoryEntry* entry = FactoryFind(BSTSingletonImplicit_QInstance(), name);
            if (entry && entry->factory) {
                object = entry->factory->Create();
            }
            object->Load(stream);
            bool replaced = false;
            const uint8_t objectType = type;
            for (uint32_t i = 0; i < owner->count; ++i) {
                if (owner->types[i] == objectType) {
                    if (owner->objects[i]) {
                        owner->objects[i]->DeleteThis(1);
                    }
                    owner->objects[i] = object;
                    replaced = true;
                    i = owner->count;
                }
            }
            if (!replaced) {
                BGSPackageDataList_Add(owner, object, type);
            }
            BSFixedString_dtor(&name);
        } while (--remaining);
    }
}
}   // namespace f4m_1406a7a80

// @f4 0x1406a7c10
// BGSPackageDataList::GetNextUID   bgsnamedpackagedata.cpp:118
namespace f4m_1406a7c20 {
// src: PC_PDB_2019 0x1406a7c20
// Hands out the next package data id that no entry in the list uses yet (0xff when all are taken).

class BGSPackageDataList
{
public:
    unsigned char GetNextUID();

    void* pFirst;
    unsigned char* pUIDs;
    uint16_t usCount;
    unsigned char ucNextUID;
};

unsigned char BGSPackageDataList::GetNextUID()
{
    unsigned char ucUID = ucNextUID;
    bool bInUse = true;
    unsigned int uiTries = 0;
    while (bInUse && uiTries < 0xff)
    {
        ucUID = ucNextUID;
        unsigned int uiCount = usCount;
        ++uiTries;
        unsigned char ucNext = ucUID + 1;
        ucNextUID = ucNext;
        if (ucNextUID >= 0xff)
            ucNextUID = 0;
        bInUse = false;
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            if (pUIDs[i] == ucUID)
            {
                bInUse = true;
                i = uiCount;
            }
        }
    }
    if (bInUse)
        ucUID = 0xff;
    return ucUID;
}
}   // namespace f4m_1406a7c20

// @f4 0x1406a7d30
// BGSPackageDataNameMap::Remove   bgsnamedpackagedata.cpp:787
namespace f4m_1406a7d40 {
// Removes the entry of the given type from the owner's list; returns whether there was one.

struct TypedEntry
{
	void* data;     // 00
	uint8_t type;   // 08
	uint8_t unk09;  // 09
	uint16_t unk0A; // 0A
	uint32_t unk0C; // 0C
};

struct TypedEntryArray
{
	void BSTArray_Remove(uint32_t a_index, uint32_t a_count);  // remove

	uint32_t IndexOf(uint8_t a_type) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
			if (data[i].type == a_type)
				found = i;
		}
		return found;
	}

	TypedEntry* data;   // 00
	uint32_t capacity;  // 08
	uint32_t unk0C;     // 0C
	uint32_t size;      // 10
};

struct TypedEntryOwner
{
	bool BGSPackageDataNameMap_Remove(uint8_t a_type);

	uint64_t unk00;           // 00
	TypedEntryArray entries;  // 08
};

bool TypedEntryOwner::BGSPackageDataNameMap_Remove(uint8_t a_type)
{
	uint32_t index = entries.IndexOf(a_type);
	bool found = index != 0xFFFFFFFF;
	if (index != 0xFFFFFFFF)
		entries.BSTArray_Remove(index, 1);
	return found;
}
}   // namespace f4m_1406a7d40

// @f4 0x1406a7da0
// BGSPackageDataNameMap::Compare   bgsnamedpackagedata.cpp:798
namespace f4m_1406a7db0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }

    // The index of the first element equal to the item, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted, 4 bytes: the reference count)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

// The names a package gives its data, by data index.  src: PC_PDB_2019 (BGSPackageDataNameMap, 32 bytes: NameMap at 0x8)
class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    // src: PC_PDB_2019 (BGSPackageDataNameMap::NameMapData, 16 bytes; fields from the offsets this function reads)
    struct NameMapData
    {
        // Entries are matched by their data index.
        bool operator==(const NameMapData& arRhs) const { return cDataIndex == arRhs.cDataIndex; }

        BSFixedString strName;
        unsigned char cDataIndex;
        unsigned char cDataType;
    };

    bool Compare(BGSPackageDataNameMap& arOtherMap) const;

    BSTArray<NameMapData> NameMap;
};

// Compares the entries of two name maps by data index. As in the game, equal sizes return true at once;
// otherwise true when an entry is missing from the other map or its type or name differs.
// src: PC_PDB_2019 0x1406a7db0
bool BGSPackageDataNameMap::Compare(BGSPackageDataNameMap& arOtherMap) const
{
    const BSTArray<NameMapData>& kOtherMap = arOtherMap.NameMap;
    bool bResult = NameMap.size == kOtherMap.size;
    if (!bResult)
    {
        for (BSTArray<NameMapData>::const_iterator it = NameMap.begin(), itEnd = NameMap.end(); it != itEnd; ++it)
        {
            const unsigned int uiIndex = kOtherMap.GetItemIndex(*it);
            bResult = uiIndex == 0xffffffff;
            if (bResult)
                break;
            const NameMapData& rOther = kOtherMap[uiIndex];
            bResult = it->cDataType != rOther.cDataType || it->strName.pData != rOther.strName.pData;
            if (bResult)
                break;
        }
    }
    return bResult;
}
}   // namespace f4m_1406a7db0

// @f4 0x1406a7e80
// BGSPackageDataNameMap::Copy   bgsnamedpackagedata.cpp:822
namespace f4m_1406a7e90 {
namespace BSStringPool
{
    class Entry;
}

// The engine's interned string handle; the shared header does not declare its destructor yet (Q5: private copy).
// src: PC_PDB_2019 (BSFixedString, 8 bytes)
class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

// A heap-allocated BSTArray (the members this file uses).
// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);

    T* begin() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data) + size;
        return p;
    }
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted, 4 bytes)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BGSPackageDataNameMap, 0x20 bytes)
class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    struct NameMapData;

    void Copy(BGSPackageDataNameMap& arOtherMap);

    BSTArray<NameMapData, BSTArrayHeapAllocator> NameMap;   // 0x08
};

// One named package data entry (0x10 bytes).
struct BGSPackageDataNameMap::NameMapData
{
    BSFixedString Name;
    void* pData;
};

// Replaces this map's entries with copies of the other map's.
// src: PC_PDB_2019 0x1406a7e90
void BGSPackageDataNameMap::Copy(BGSPackageDataNameMap& arOtherMap)
{
    BSTArray<NameMapData, BSTArrayHeapAllocator>& rNameMap = NameMap;   // Q14: array reached through a reference
    NameMapData* pEntry = static_cast<NameMapData*>(rNameMap.data);
    if (pEntry)
    {
        const uint32_t uiSize = rNameMap.size;
        for (uint32_t i = 0; i < uiSize; ++i, ++pEntry)
            pEntry->~NameMapData();
        rNameMap.size = 0;
    }

    const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&rNameMap);
    rNameMap.SetAllocSize(kFunctor, rNameMap.capacity, arOtherMap.NameMap.size, sizeof(NameMapData));

    NameMapData* pOther = arOtherMap.NameMap.begin();
    NameMapData* const pOtherEnd = arOtherMap.NameMap.end();
    for (; pOther != pOtherEnd; ++pOther)
        rNameMap.Add(*pOther);
}
}   // namespace f4m_1406a7e90

// @f4 0x1406a7fb0
// BGSPackageDataNameMap::GetName   bgsnamedpackagedata.cpp:848
namespace f4m_1406a7fc0 {
class BSFixedString {
public:
    const char* QString() const;

    const char* pData;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t aIndex) const {
        return static_cast<const T*>(data)[aIndex];
    }

    template <class TKey>
    uint32_t Find(const TKey& arKey) const {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == arKey) {
                uiFound = i;
            }
        }
        return uiFound;
    }
};

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString Name;
        unsigned char ucUID;

        bool operator==(unsigned char aucUID) const {
            return ucUID == aucUID;
        }
    };

    const char* GetName(unsigned char aucUID) const;

    uint32_t uiRefCount;
    BSTArray<NameMapData> NameMap;
};

// src: PC_PDB_2019 0x1406a7fc0
const char* BGSPackageDataNameMap::GetName(unsigned char aucUID) const {
    const char* pResult = "<unknown>";
    uint32_t uiFound = NameMap.Find(aucUID);
    if (uiFound != 0xFFFFFFFF) {
        pResult = NameMap[uiFound].Name.QString();
    }
    return pResult;
}
}   // namespace f4m_1406a7fc0

// @f4 0x1406a8020
// BGSPackageDataNameMap::SetPublic   bgsnamedpackagedata.cpp:859
namespace f4m_1406a8030 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add();
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t GetSize() const { return size; }
    template <class K>
    uint32_t Find(const K& key, uint32_t start = 0) const
    {
        uint32_t result = (uint32_t)-1;
        for (uint32_t i = start; i < size && result == (uint32_t)-1; ++i)
        {
            if (((const T*)data)[i] == key)
                result = i;
        }
        return result;
    }
};

class BSIntrusiveRefCounted
{
public:
    uint32_t refCount;
};

class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    struct NameMapData
    {
        char sName[8];
        uint8_t ucUID;          // 0x08
        bool bPublic;           // 0x09
        char pad[6];
        bool operator==(uint8_t aucUID) const { return ucUID == aucUID; }
    };

    void SetPublic(uint8_t aucUID, bool abPublic);

    BSTArray<NameMapData, BSTArrayHeapAllocator> NameMap;   // 0x08
};

// src: PC_PDB_2019 0x1406a8030
void BGSPackageDataNameMap::SetPublic(uint8_t aucUID, bool abPublic)
{
    uint32_t index = NameMap.Find(aucUID);
    if (index == (uint32_t)-1)
    {
        index = NameMap.Add();
        NameMap[index].ucUID = aucUID;
    }
    NameMap[index].bPublic = abPublic;
}
}   // namespace f4m_1406a8030

// @f4 0x1406a80b0
// BGSPackageDataNameMap::SetName   bgsnamedpackagedata.cpp:870
namespace f4m_1406a80c0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Entry_1406a80c0
{
    BSFixedString name;         // 0x00
    uint8_t key;                // 0x08
};

template <class T>
struct EntryArray_1406a80c0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t Find(uint8_t key);
};

template <class T>
uint32_t EntryArray_1406a80c0<T>::Find(uint8_t key)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = 0; i < size && result == 0xffffffff; ++i)
    {
        if ((*this)[i].key == key)
            result = i;
    }
    return result;
}

struct Registry_1406a80c0
{
    char pad00[8];
    EntryArray_1406a80c0<Entry_1406a80c0> entries;    // 0x08

    BSFixedString& BGSPackageDataNameMap_SetName(uint8_t key, const char* name);
};

uint32_t BSTArray_Add(EntryArray_1406a80c0<Entry_1406a80c0>* list);

// Finds (or adds) the entry for key and assigns its name.
BSFixedString& Registry_1406a80c0::BGSPackageDataNameMap_SetName(uint8_t key, const char* name)
{
    uint32_t index = entries.Find(key);
    if (index == 0xffffffff)
    {
        index = BSTArray_Add(&entries);
        entries[index].key = key;
    }
    return entries[index].name = name;
}
}   // namespace f4m_1406a80c0

// @f4 0x1406a8330
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::ConstructItems<BGSPackageDataNameMap::NameMapData const &>   bstarray.inl:1352
namespace f4m_1406a8340 {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* data;
};

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        unsigned char flags;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1406a8340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructItems<const BGSPackageDataNameMap::NameMapData&>(
    unsigned, unsigned, const BGSPackageDataNameMap::NameMapData&);
}   // namespace f4m_1406a8340

// @f4 0x1406a8390
// Find<BGSPackageDataNameMap::NameMapData,BGSPackageDataNameMap::NameMapData::FindUIDFunctor,BSTArrayHeapAllocator,unsigned char>   bstarrayalg.h:197
namespace f4m_1406a83a0 {
struct SearchEntry
{
    void* value;
    uint8_t key;
    uint8_t unknown009[0x7];
};

struct SearchObject
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int Find_f(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint64_t offset = (uint64_t)startIndex << 4;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1406a83a0

// @f4 0x1406a83e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:342
namespace f4m_1406a83f0 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_1406a83f0

// @f4 0x1406a8450
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:962
namespace f4m_1406a8460 {
// BSTScatterTableBase_KillTable: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void BSTScatterTableBase_KillTable(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x1808];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1406a8460

// @f4 0x1406a84f0
// BSScrapArray<IPackageData *>::BSScrapArray<IPackageData *>   bsscraparray.inl:35
namespace f4m_1406a8500 {
class IPackageData;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IPackageData*>: a BSTArray<IPackageData*, BSScrapArrayAllocator>.
class IPackageDataPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IPackageDataPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IPackageDataPtrScrapArray* IPackageDataPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(IPackageData*));
    return this;
}
}   // namespace f4m_1406a8500

// @f4 0x1406a8560
// BSTArray<IPackageData *,BSScrapArrayAllocator>::BSTArray<IPackageData *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1406a8570 {
class IPackageData;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IPackageData*, BSScrapArrayAllocator>
class IPackageDataPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IPackageDataPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IPackageDataPtrScrapBSTArray* IPackageDataPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(IPackageData*));
    return this;
}
}   // namespace f4m_1406a8570

// @f4 0x1406a8700
// BGSPackageDataNameMap::NameMapData::NameMapData
namespace f4m_1406a8710 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_1406a8710 {
    void* data;
    uint8_t unk08;
    uint8_t unk09;
};

extern "C" BSFixedString_1406a8710* BGSPackageDataNameMap_NameMapData_ctor(BSFixedString_1406a8710* self, const BSFixedString_1406a8710* other)
{
    BSFixedString_ctor_2(self, other);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    return self;
}
}   // namespace f4m_1406a8710

// @f4 0x1406a8740
// BGSPackageDataNameMap::NameMapData::NameMapData   bgsnamedpackagedata.h:174
namespace f4m_1406a8750 {
struct FUN_1406a8750_Object;
void BSFixedString_ctor(FUN_1406a8750_Object* object);

// Reasoned: constructor; after the base part, sets the two bytes at 0x08 (0xff, 0x01).
struct FUN_1406a8750_Object
{
    FUN_1406a8750_Object* BGSPackageDataNameMap_NameMapData_ctor_2();

    uint64_t unk00;
    uint8_t  low;  // 0x08
    uint8_t  high; // 0x09
};

FUN_1406a8750_Object* FUN_1406a8750_Object::BGSPackageDataNameMap_NameMapData_ctor_2()
{
    BSFixedString_ctor(this);
    low = 0xff;
    high = 1;
    return this;
}
}   // namespace f4m_1406a8750

// @f4 0x1406a8760
// BSScrapArray<IPackageData *>::~BSScrapArray<IPackageData *>
namespace f4m_1406a8770 {
struct IPackageData;  // IPackageData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<IPackageData*, BSScrapArrayAllocator>
struct IPackageDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IPackageDataPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1406a8770

// @f4 0x1406a8790
// BSTArray<IPackageData *,BSScrapArrayAllocator>::~BSTArray<IPackageData *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1406a87a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1406a87a0

// @f4 0x1406a8820
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:1024
namespace f4m_1406a8830 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedEntry {
    BSFixedString key;
    uint64_t value;
    NamedEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(NamedEntry* entry, uint64_t* value);

struct NamedTable {
    void BSTScatterTableBase_dtor();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk10[0x1808];
    NamedEntry* entries;
};

// Destroys every used entry and resets the table.
void NamedTable::BSTScatterTableBase_dtor() {
    NamedEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        capacity = 0;
        free = 0;
        entries = 0;
        freeIndex = 0;
    } else {
        capacity = 0;
        free = 0;
        freeIndex = 0;
    }
}
}   // namespace f4m_1406a8830

// @f4 0x1406a89c0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406a89d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406a89d0

// @f4 0x1406a8a20
// BGSPackageDataNameMap::NameMapData::`scalar deleting destructor'
namespace f4m_1406a8a30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const char* text;

    FixedString* BGSPackageDataNameMap_NameMapData_scalar_deleting_destructor(uint32_t deleteFlags);
};

void BSFixedString_dtor(FixedString* text);

FixedString* FixedString::BGSPackageDataNameMap_NameMapData_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406a8a30

// @f4 0x1406a8a80
// BSTArray<IPackageData *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1406a8a90 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1406a8a90

// @f4 0x1406a8ae0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1406a8af0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BSFixedString_ctor_2(void* a1, const void* a2);

struct Functor_1406a8af0 {
    void* vftable;
    void* m_o8;
    Functor_1406a8af0(void* a) : vftable(&DAT_142c4a948), m_o8(a) {}
    ~Functor_1406a8af0() { vftable = &DAT_142c496c8; }
};

struct Elem_1406a8af0 {
    uint64_t m_o0;
    uint8_t m_o8;
    uint8_t m_o9;
};

struct Obj_1406a8af0 {
    Elem_1406a8af0* m_o0;
    uint32_t m_o8;

    uint32_t BSTArray_Add_3(const Elem_1406a8af0* src);
};

uint32_t Obj_1406a8af0::BSTArray_Add_3(const Elem_1406a8af0* src) {
    uint32_t idx;
    {
        Functor_1406a8af0 f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x10, &f, m_o8, 0x10);
    }
    if (idx != 0xFFFFFFFF) {
        Elem_1406a8af0* dst = reinterpret_cast<Elem_1406a8af0*>(reinterpret_cast<char*>(m_o0) + (static_cast<uint64_t>(idx) << 4));
        if (dst) {
            BSFixedString_ctor_2(dst, src);
            dst->m_o8 = src->m_o8;
            dst->m_o9 = src->m_o9;
        }
    }
    return idx;
}
}   // namespace f4m_1406a8af0

// @f4 0x1406a8b90
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1406a8ba0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1406a8ba0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString default constructor)
class BSFixedString {
public:
    BSFixedString() throw();

    const char* data;
};

// A named package data entry.  src: PC_PDB_2019 BGSPackageDataNameMap::NameMapData
struct Unknown1406a8ba0NameMapData {
    Unknown1406a8ba0NameMapData() : ucUID(0xff), bPublic(true) {}

    BSFixedString strName;
    uint8_t ucUID;
    bool bPublic;
};

// A BSTArray of name map entries on the heap allocator.
class Unknown1406a8ba0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default entry and returns its index.
    // src: PC_PDB_2019 0x1406a8ba0 (BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_Add();
};

uint32_t Unknown1406a8ba0Array::BSTArray_Add()
{
    Unknown1406a8ba0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1406a8ba0NameMapData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1406a8ba0NameMapData*>(data) + index) Unknown1406a8ba0NameMapData();
    }
    return index;
}
}   // namespace f4m_1406a8ba0

// @f4 0x1406a8c20
// BSTArray<IPackageData *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406a8c30 {
struct IPackageData;  // IPackageData
class ScrapHeap;

// BSTArray<IPackageData*, BSScrapArrayAllocator>
struct IPackageDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IPackageDataPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IPackageData*));
}
}   // namespace f4m_1406a8c30

// @f4 0x1406a8c60
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406a8c70 {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPackageDataNameMap_NameMapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace f4m_1406a8c70

// @f4 0x1406a8ca0
// BSTArray<IPackageData *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406a8cb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1406a8cb0

// @f4 0x1406a8cd0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406a8ce0 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1406a8ce0

// @f4 0x1406a8d40
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1406a8d50 {
class BSFixedString { const void* entry; };
extern void BSFixedString_ctor(BSFixedString* string) throw();

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        bool enabled;

        NameMapData() {
            BSFixedString_ctor(&name);
            index = 0xff;
            enabled = true;
        }
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1406a8d50
void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSPackageDataNameMap::NameMapData Element;
    Element* next = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Element;
}
}   // namespace f4m_1406a8d50

// @f4 0x1406a8d90
// BSTCreateFactoryManager<BSFixedString,IPackageData,256>::Create   bstcreatefactory.h:79
namespace f4m_1406a8da0 {
class BSFixedString;
class FactoryManager_1406a8da0;

class FactoryCreator_1406a8da0
{
public:
    virtual ~FactoryCreator_1406a8da0();
    virtual void* Create();
};

FactoryManager_1406a8da0* BSTSingletonImplicit_QInstance();
FactoryCreator_1406a8da0* BSTFactoryManager_GetFactory(FactoryManager_1406a8da0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1406a8da0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1406a8da0* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1406a8da0

// @f4 0x1406a8e00
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406a8e10 {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_1406a8e10

// @f4 0x1406a8e60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:301
namespace f4m_1406a8e70 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1406a8e70

// @f4 0x1406a8ec0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:1133
namespace f4m_1406a8ed0 {
// BSTScatterTableBase_GetAtImpl: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1406a8ed0

// @f4 0x1406a8f60
// BSTFactoryManager<BSFixedString,IBSTCreator<IPackageData>,256,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1406a8f70 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1406a8f70 { uint64_t key; void* value; Entry_1406a8f70* next; };

struct Table_1406a8f70 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1406a8f70* sentinel;
    uint8_t pad18[0x1800];
    Entry_1406a8f70* entries;

    __forceinline Entry_1406a8f70* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1406a8f70* result = 0;
        if (entries) {
            Entry_1406a8f70* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1406a8f70 {
    uint8_t pad0[0x8];
    Table_1406a8f70 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1406a8f70(Owner_1406a8f70* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1406a8f70* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1406a8f70

// @f4 0x1406a9020
// BSTArray<IPackageData *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406a9030 {
struct DispatchView1406a9030 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1406a9030* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1406a9030 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_1406a9030

// @f4 0x1406a9060
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406a9070 {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSPackageDataNameMap_NameMapDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace f4m_1406a9070

// @f4 0x1406a9090
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IPackageData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixed   bstscattertable.h:148
namespace f4m_1406a90a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1406a90a0

// @f4 0x1406a90a0
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IPackageData>,256,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1406a90b0 {
// src: PC_PDB_2019 0x1406a90b0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IPackageData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IPackageData;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143734e18;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143734e18), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a01750;
extern uint32_t DAT_145a02f88;
extern FactoryInstance DAT_145a01760;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a01750;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a01750, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a01750;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a02f88 & 1))
    {
        DAT_145a02f88 |= 1;
        new (&DAT_145a01760) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a01750 = 2;
    }
    return DAT_145a01760;
}
}   // namespace f4m_1406a90b0

// @f4 0x1406a91d0
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406a91e0 {
// BSTArray_Remove: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
// otherwise the run's pairs are destroyed and the pairs after them move down. The array uses include/ BSTArray.h;
// BSFixedString's destructor is bound by name; the pair and the owning struct are private stand-ins in own words.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

struct StringPair
{
    BSFixedString key;
    void* value;
};

static inline void DestroyPairs(StringPair* first, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        first[i].~StringPair();
}

struct StringPairArray
{
    void BSTArray_Remove(uint32_t index, uint32_t count);

    StringPair* data() { return static_cast<StringPair*>(allocator.data); }

    void clear()
    {
        if (allocator.data)
        {
            DestroyPairs(data(), base.size);
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void StringPairArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + index;
        DestroyPairs(first, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(StringPair));
        base.size -= count;
    }
}
}   // namespace f4m_1406a91e0

// @f4 0x1406a9290
// BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1406a92a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1406a92a0

// @f4 0x142bb8410
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IPackageData>,256,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bb8420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01768;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145a01768); }
}   // namespace f4m_142bb8420
