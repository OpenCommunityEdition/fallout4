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
