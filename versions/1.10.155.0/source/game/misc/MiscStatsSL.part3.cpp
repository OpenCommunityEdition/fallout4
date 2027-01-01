#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140d55830
// MiscStatManager::Revert   miscstatssl.cpp:51
namespace f4m_140d55840 {
// vftable of MiscStatManager::`anonymous namespace'::RevertStatVisitor.  src: RTTI
extern const void* const DAT_142d3db78[];

// src: RTTI - MiscStatManager::`anonymous namespace'::RevertStatVisitor (only a vftable).
struct RevertStatVisitor140d55840 {
    const void* const* vftable;
};
// Visit every misc stat.
void MiscStatManager_VisitStats(RevertStatVisitor140d55840* visitor);

// src: RTTI - revert every misc stat.
void MiscStatManager_Revert()
{
    RevertStatVisitor140d55840 visitor;
    visitor.vftable = DAT_142d3db78;
    MiscStatManager_VisitStats(&visitor);
}
}   // namespace f4m_140d55840

// @f4 0x140d55860
// MiscStatManager::SaveGame   miscstatssl.cpp:59
namespace f4m_140d55870 {
struct Object;
struct Visitor;
struct Num;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct Visitor
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Num
{
    volatile unsigned int value; // +0x0
};

extern unsigned char DAT_142d3db68[];
void* MiscStatManager_VisitStats(void*);
unsigned int MiscStatManager_GetNumberOfStats(void*);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

void MiscStatManager_SaveGame(Object* apArg1)
{
    Visitor visit;
    Num uiNum;
    unsigned int result = MiscStatManager_GetNumberOfStats(apArg1);
    uiNum.value = result;
    int value2 = apArg1->m14 + 4;
    if ((unsigned int)value2 > apArg1->m10)
    {
        BGSSaveGameBuffer_ExpandBuffer(apArg1, value2);
    }
    auto t1 = apArg1->m14;
    (*(int*)((uint8_t*)apArg1->m8 + ((unsigned int)t1))) = result;
    apArg1->m14 = value2;
    visit.m8 = apArg1;
    visit.m0 = DAT_142d3db68;
    MiscStatManager_VisitStats(&visit);
}
}   // namespace f4m_140d55870

// @f4 0x140d55c50
// MiscStatManager::`anonymous namespace'::SaveStatVisitor::Visit   miscstatssl.cpp:24
namespace f4m_140d55c60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveString(const char* apString, unsigned int auiMaxLength) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace MiscStatManager
{
    enum MISC_STAT_TYPE
    {
    };

    // src: PC_PDB_2019 (MiscStatManager::MiscStatVisitor)
    class MiscStatVisitor
    {
    public:
        virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType) = 0;
    };

    namespace
    {
        // Saves each stat: its name, its type and its value (the buffer at 0x8).
        class SaveStatVisitor : public MiscStatVisitor
        {
        public:
            virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType);

            BGSSaveGameBuffer* pBuffer;   // 0x08
        };

        // src: PC_PDB_2019 0x140d55c60
        BSContainer::ForEachResult SaveStatVisitor::Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType)
        {
            pBuffer->SaveString(arStatID.QString(), 0);
            pBuffer->SaveData(static_cast<unsigned char>(aeType));
            pBuffer->SaveData(iValue);
            return BSContainer::Continue;
        }
    }
}
}   // namespace f4m_140d55c60

// @f4 0x142aa3720
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa3730 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aa3730

// @f4 0x142aa3750
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa3760 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa3760

// @f4 0x142bdc3c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdc3d0 {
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
}   // namespace f4m_142bdc3d0
