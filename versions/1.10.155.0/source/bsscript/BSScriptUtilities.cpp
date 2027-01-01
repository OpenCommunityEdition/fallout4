#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <memory>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <functional>

// @f4 0x14270dea0
// BSScript::Internal::ReadableStringTable::ReadableStringTable   bsscriptutilities.cpp:262
namespace f4m_14270deb0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" TargetStruct* Internal_ReadableStringTable_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_14270deb0

// @f4 0x14270dec0
// BSScript::Internal::ReadableStringTable::Init   bsscriptutilities.cpp:269
namespace f4m_14270ded0 {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};
}

// Stand-in: only the virtual read slot is used here.
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int PageCount>
class BSTObjectArena
{
public:
    T* Allocate() { return new (Reserve()) T; }

private:
    void* Reserve();
};

namespace BSScript
{
namespace Internal
{

enum StringIndexSize
{
    SIS_SMALL = 0,
    SIS_LARGE = 1,
    SIS_NONE = 2
};

class ReadableStringTable
{
public:
    class StringEntry
    {
    public:
        const char* pOriginalData;
        BSFixedString ConvertedString;
    };

    class StringTableScrapPage
    {
    public:
        StringTableScrapPage() { pEnd = (const char*)&pCurr; pCurr = Buffer; }
        bool ReadStringIntoBuffer(const BSStorage& aInput, unsigned int auiLength, StringEntry& arEntry);

        char Buffer[0x1000];
        char* pCurr;
        const char* pEnd;
    };

    void Clear();
    bool Init(const BSStorage& aInput, StringIndexSize aIndexSize);

private:
    BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>& GetScrapPageArena();
    BSScrapArray<StringEntry>& GetEntryArray();

    void* spScrapPages;
    void* spEntries;
    StringIndexSize IndexSize;
};

}
}

extern const char cEmptyStringC[];
extern const char DAT_142c4bb83[];
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;

void BSFixedString_ctor(BSFixedString* apString, const char* apText);
void BSFixedString_op_assign(BSFixedString* apDest, const BSFixedString* apSource);
int atexit_f(void (*apFunc)());
void QEmptyString_2_destroy_empty();

using namespace BSScript::Internal;

// src: PC_PDB_2019 0x14270ded0
bool ReadableStringTable::Init(const BSStorage& aInput, StringIndexSize aIndexSize)
{
    Clear();

    IndexSize = aIndexSize;
    unsigned int count = 0;
    bool success = true;
    bool ok = true;
    unsigned short stringLength;

    switch (aIndexSize)
    {
    case SIS_SMALL:
        {
            int result = aInput.Read(sizeof(unsigned short), &stringLength);
            unsigned short count16 = 0;
            if (result == 0)
                count16 = stringLength;
            count = count16;
            ok = result == 0;
        }
        break;
    case SIS_LARGE:
        {
            unsigned int storedCount;
            int result = aInput.Read(sizeof(unsigned int), &storedCount);
            if (result == 0)
                count = storedCount;
            ok = result == 0;
        }
        break;
    default:
        break;
    }
    success = ok;

    if (count == 0)
        return success;

    BSScrapArray<StringEntry>& entries = GetEntryArray();
    BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>& arena = GetScrapPageArena();
    entries.SetSize(count);

    unsigned int index = 0;
    StringTableScrapPage* page = arena.Allocate();

    do
    {
        if (aInput.Read(2, &stringLength) == 0)
        {
            struct StringLength
            {
                unsigned short length;
                size_t StorageSize() const { return size_t(length) + 1; } // Include the terminator.
            };
            const StringLength text = { stringLength };
            if (text.length != 0)
            {
                if (&page->pCurr[text.StorageSize()] > page->pEnd)
                    page = arena.Allocate();
                success = page->ReadStringIntoBuffer(aInput, text.length, entries[index]);
            }
            else
            {
                StringEntry& entry = entries[index];
                entry.pOriginalData = cEmptyStringC;
                if ((DAT_1458d4178 & 1) == 0)
                {
                    DAT_1458d4178 |= 1;
                    BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
                    atexit_f(QEmptyString_2_destroy_empty);
                }
                BSFixedString_op_assign(&entry.ConvertedString, &DAT_1458d4170);
            }
        }
        if (!success)
            break;
        ++index;
    } while (index < count);

    return success;
}
}   // namespace f4m_14270ded0

// @f4 0x14270e0a0
// BSScript::Internal::ReadableStringTable::Clear   bsscriptutilities.cpp:313
namespace f4m_14270e0b0 {
void DestroyAllocatedStringPairs(void* pairsField, void* pairs);
void BSTObjectArena_dtor(void* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// An owner of a heap-allocated object and a table of allocated string pairs.
struct StringPairOwner
{
    void* object;
    void* pairs;
};

// Releases the string pairs, then destroys and frees the owned object.
void Internal_ReadableStringTable_Clear(StringPairOwner* owner)
{
    if (owner->pairs)
    {
        DestroyAllocatedStringPairs(&owner->pairs, owner->pairs);
        owner->pairs = 0;
    }
    void* object = owner->object;
    if (object)
    {
        BSTObjectArena_dtor(object);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(object, false);
        owner->object = 0;
    }
}
}   // namespace f4m_14270e0b0

// @f4 0x14270e120
// BSScript::Internal::ReadableStringTable::ReadString   bsscriptutilities.cpp:323
namespace f4m_14270e130 {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString&);
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void StorageSlot1();
    virtual void StorageSlot2();
    virtual void StorageSlot3();
    virtual int Read(uint32_t size, void* buffer) const;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();
extern void BSFixedString_ctor(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

namespace BSScript {
namespace Internal {
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& aInput, BSFixedString& arString) const;

private:
    struct StringEntry {
        const BSFixedString& GetString() const;
        uint64_t storage[2];
    };

    struct EntryArray {
        void* allocator;
        StringEntry* data;
        uint64_t capacity;
        uint32_t size;
    };

    enum StringIndexSize { Index16, Index32 };
    void* spScrapPages;
    EntryArray* spEntries;
    StringIndexSize IndexSize;
};

// src: PC_PDB_2019 0x14270e130
bool ReadableStringTable::ReadString(const BSStorage& aInput, BSFixedString& arString) const
{
    uint32_t index = 0;
    bool success = true;
    switch (IndexSize) {
    case Index16: {
        uint16_t value;
        const int status = aInput.Read(sizeof(value), &value);
        uint16_t shortIndex = static_cast<uint16_t>(index);
        if (status == 0)
            shortIndex = value;
        index = shortIndex;
        success = status == 0;
        break;
    }
    case Index32: {
        uint32_t value;
        const int status = aInput.Read(index + sizeof(value), &value);
        if (status == 0)
            index = value;
        success = status == 0;
        break;
    }
    }

    if (success && spEntries && index < spEntries->size) {
        arString = spEntries->data[index].GetString();
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        arString = DAT_1458d4170;
    }
    return success;
}
}
}
}   // namespace f4m_14270e130

// @f4 0x14270e210
// BSScript::Internal::ReadableStringTable::SkipString   bsscriptutilities.cpp:341
namespace f4m_14270e220 {
// Stream with a vtable; reads report zero on success.
// src: RTTI
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t unk00() const;
    virtual uint64_t unk08() const;
    virtual int unk10(uint64_t offset, int origin) const;
    virtual int unk18(uint64_t numBytes, void* buffer) const;
};

namespace BSScript {
namespace Internal {

enum StringIndexSize_14270e220
{
    SIS_SMALL = 0,
    SIS_LARGE = 1
};

class ReadableStringTable_14270e220
{
public:
    bool SkipString(const BSStorage& aInput) const;

    void* spScrapPages;
    void* spEntries;
    StringIndexSize_14270e220 IndexSize;
};

// src: PC_PDB_2019 0x14270e220
bool ReadableStringTable_14270e220::SkipString(const BSStorage& aInput) const
{
    uint16_t smallIndex;
    uint32_t largeIndex;
    bool result = true;
    switch (IndexSize) {
    case SIS_SMALL:
        result = aInput.unk18(sizeof(smallIndex), &smallIndex) == 0;
        break;
    case SIS_LARGE:
        result = aInput.unk18(sizeof(largeIndex), &largeIndex) == 0;
        break;
    }
    return result;
}

}
}
}   // namespace f4m_14270e220

// @f4 0x14270e270
// BSScript::Internal::ReadableStringTable::ReadSizedInt   bsscriptutilities.cpp:353
namespace f4m_14270e280 {
// src: PC_PDB_2019 0x14270e280
// Reads either a 16-bit or 32-bit unsigned integer from aInput according to IndexSize.

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual int32_t ReadBytes(uint32_t size, void* buffer) const;

    template <class T>
    int32_t Read(T& outVal) const
    {
        T temp;
        int32_t err = ReadBytes(sizeof(T), &temp);
        if (err == 0)
            outVal = temp;
        return err;
    }
};

namespace BSScript
{
    namespace Internal
    {
        enum StringIndexSize
        {
            kIndexSize16 = 0,
            kIndexSize32 = 1
        };

        class ReadableStringTable
        {
        public:
            uint64_t spScrapPages;
            uint64_t spEntries;
            StringIndexSize IndexSize;

        private:
            bool ReadSizedInt(const BSStorage& aInput, unsigned int& arValue) const;
        };

        bool ReadableStringTable::ReadSizedInt(const BSStorage& aInput, unsigned int& arValue) const
        {
            bool ok = true;
            switch (IndexSize)
            {
            case kIndexSize16:
            {
                uint16_t shortVal = 0;
                ok = (aInput.Read(shortVal) == 0);
                arValue = shortVal;
                break;
            }
            case kIndexSize32:
                ok = (aInput.Read(arValue) == 0);
                break;
            }
            return ok;
        }
    }
}
}   // namespace f4m_14270e280

// @f4 0x14270e300
// BSScript::Internal::ReadableStringTable::StringEntry::StringEntry   bsscriptutilities.cpp:196
namespace f4m_14270e310 {
extern "C" {
    void BSFixedString_ctor_2(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
};

TargetObject* ReadableStringTable_StringEntry_ctor(TargetObject* self) {
    self->unk_field_0 = 0;
    BSFixedString_ctor_2(&self->unk_field_1);
    return self;
}
}   // namespace f4m_14270e310

// @f4 0x14270e330
// BSScript::Internal::ReadableStringTable::StringEntry::GetString   bsscriptutilities.cpp:203
namespace f4m_14270e340 {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSFixedString_ctor(uint64_t, uint64_t);
void BSFixedString_op_assign_2(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t * ReadableStringTable_StringEntry_GetString(uint64_t *argument1)

{
  int value1;
  uint64_t value2;
  uint8_t auStackX_8 [8];
  
  if (((char *)*argument1 != (char *)0x0) && (*(char *)*argument1 != '\0')) {
    value1 = (int)(BSFixedString_QLength((uint64_t)(argument1 + 1)));
    if (value1 == 0) {
      value2 = BSFixedString_ctor((uint64_t)(auStackX_8),(uint64_t)(*argument1));
      BSFixedString_op_assign_2((uint64_t)(argument1 + 1),(uint64_t)(value2));
      BSFixedString_dtor((uint64_t)(auStackX_8));
    }
    return argument1 + 1;
  }
  return argument1 + 1;
}
}   // namespace f4m_14270e340

// @f4 0x14270e3a0
// BSScript::Internal::ReadableStringTable::StringEntry::SetStringData   bsscriptutilities.cpp:214
namespace f4m_14270e3b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void ReadableStringTable_StringEntry_SetStringData(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->m8, DAT_1458d4170);
}
}   // namespace f4m_14270e3b0

// @f4 0x14270e560
// BSScript::Internal::ReadableStringTable::GetScrapPageArena   bsscriptutilities.cpp:375
namespace f4m_14270e570 {
extern "C" MemoryManager DAT_1438cc980;

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Initialises the lazily created block.  src: traced callee
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* block);

// Stores the new block in the slot, releasing the old one.  src: traced callee
extern "C" void std_unique_ptr_reset(void** slot, void* value);

// The lazily created block.  src: reasoned name
struct LazyBlock {
    void* heap;        // 0x00
    void* field08;     // 0x08
    void* field10;     // 0x10
    void* field18;     // 0x18
    void* field20;     // 0x20
    void* field28;     // 0x28
    void* field30;     // 0x30
    uint32_t field38;  // 0x38
    uint32_t pad3c;    // 0x3c
};

// Returns the slot's block, creating it on first use.  src: reasoned name
void* LazySlot_Get(void** self)
{
    if (*self == NULL) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        LazyBlock* block = (LazyBlock*)DAT_1438cc980.Allocate(0x40, 0, false);
        if (block != NULL) {
            BSTObjectArenaScrapAllocBase_ctor(block);

            block->field18 = NULL;
            block->field20 = NULL;
            block->field28 = NULL;
            block->field08 = NULL;
            block->field10 = &block->field08;
            block->field30 = NULL;
            block->field38 = 0;
        } else {
            block = NULL;
        }

        std_unique_ptr_reset(self, block);
    }

    return *self;
}
}   // namespace f4m_14270e570

// @f4 0x14270e610
// BSScript::Internal::ReadableStringTable::GetEntryArray   bsscriptutilities.cpp:387
namespace f4m_14270e620 {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class ScrapHeap;
class MemoryManager;

void MemoryManager_UpdateInitState(void* buffer, uint32_t* initFence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* mgr);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t align);
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align) {
        return ScrapHeap_Allocate(this, size, align);
    }
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap() {
        return MemoryManager_GetThreadScrapHeap(this);
    }
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() throw() : allocator(0), data(0), capacity(0) {}

    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() : Allocator() {
        BSTArrayBase_ctor(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() throw() : BSTArray<T, BSScrapArrayAllocator>() {}
};

void std_default_delete_op_call(void* deleter, void* ptr);

template <class T>
class SimpleUniquePtr {
public:
    void reset(T* ptr) {
        if (ptr != m_ptr) {
            if (m_ptr != 0) {
                std_default_delete_op_call(this, m_ptr);
            }
            m_ptr = ptr;
        }
    }

    T* m_ptr;
};

namespace BSScript {
    namespace Internal {
        class ReadableStringTable {
        public:
            class StringEntry;

        private:
            BSScrapArray<StringEntry>& GetEntryArray();

            void* spScrapPages;
            SimpleUniquePtr<BSScrapArray<StringEntry> > spEntries;
            uint32_t IndexSize;
        };
    }
}

inline void* operator new(size_t size, ScrapHeap* heap) {
    void* mem = heap->Allocate(size + 8, 8);
    if (mem != 0) {
        *reinterpret_cast<ScrapHeap**>(mem) = heap;
        mem = reinterpret_cast<uint8_t*>(mem) + 8;
    }
    return mem;
}

inline void operator delete(void*, ScrapHeap*) {}

// src: PC_PDB_2019 0x14270e620
BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>&
BSScript::Internal::ReadableStringTable::GetEntryArray()
{
    if (spEntries.m_ptr == 0) {
        spEntries.reset(new (MemoryManager::GetSingleton()->GetThreadScrapHeap()) BSScrapArray<StringEntry>());
    }
    return *spEntries.m_ptr;
}
}   // namespace f4m_14270e620

// @f4 0x14270e6e0
// BSScript::Internal::WritableStringTable::WritableStringTable   bsscriptutilities.cpp:400
namespace f4m_14270e6f0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

Object* Internal_WritableStringTable_ctor(Object* object, uint32_t value)
{
    memset(object, 0, 0x10);
    object->unknown010 = value;
    return object;
}
}   // namespace f4m_14270e6f0

// @f4 0x14270e830
// BSScript::Internal::WritableStringTable::Clear   bsscriptutilities.cpp:426
namespace f4m_14270e840 {
// Internal_WritableStringTable_Clear: releases the two owned objects: the first is torn down and returned to the
// small-block pool; the second is torn down and its block (whose header just before it names
// the owning allocator) is freed.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);
void ScrapHeap_Deallocate(void* a_allocator, void* a_block);

struct PooledPart
{
    void BSTObjectArena_dtor_2();
};

struct AllocatedPartBody
{
    void BSTScatterTableBase_dtor();
};

struct AllocatedPart
{
    void* unk00;
    AllocatedPartBody body;
};

struct AllocatedPartHeader
{
    void* allocator;
    AllocatedPart part;
};

struct PartOwner
{
    void Internal_WritableStringTable_Clear();

    PooledPart* pooled;
    AllocatedPart* allocated;
};

void PartOwner::Internal_WritableStringTable_Clear()
{
    PooledPart* first = pooled;
    if (first) {
        first->BSTObjectArena_dtor_2();
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, first, 0);
        pooled = 0;
    }
    AllocatedPart* second = allocated;
    if (second) {
        second->body.BSTScatterTableBase_dtor();
        AllocatedPartHeader* header = reinterpret_cast<AllocatedPartHeader*>(reinterpret_cast<char*>(second) - 8);
        ScrapHeap_Deallocate(header->allocator, header);
        allocated = 0;
    }
}
}   // namespace f4m_14270e840

// @f4 0x14270e8c0
// BSScript::Internal::WritableStringTable::Write   bsscriptutilities.cpp:435
namespace f4m_14270e8d0 {
class BSStorage;

namespace BSScript {
namespace Internal {

struct ScrapHeap;

// Scrap-heap allocator the arena pages come from.
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;  // 00
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

// Page-based arena of interned strings, 32 per page.
class BSTObjectArena
{
public:
    struct Page
    {
        BSFixedString buffer[32];  // 000
        Page* pNext;               // 100

        char* Begin() { return reinterpret_cast<char*>(buffer); }
        char* End() { return reinterpret_cast<char*>(&pNext); }
    };

    struct Iterator
    {
        BSFixedString* pCurrPos;  // 00
        Page* pCurrPage;          // 08

        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(BSFixedString* a_pos, Page* a_page) : pCurrPos(a_pos), pCurrPage(a_page) {}

        bool operator!=(const Iterator& a_rhs) const { return pCurrPos != a_rhs.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= reinterpret_cast<BSFixedString*>(pCurrPage->End())) {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage != nullptr)
                    pCurrPos = reinterpret_cast<BSFixedString*>(pCurrPage->Begin());
            }
            return *this;
        }
    };

    // A position that left the current page is moved onto the next page.
    static char* NormalizePos(Page* pPage, char* pPos)
    {
        if (pPage != nullptr && pPos >= pPage->End()) {
            Page* pNext = pPage->pNext;
            if (pNext != nullptr)
                pPos = pNext->Begin();
        }
        return pPos;
    }

    // An empty arena has nothing to walk, so it yields the end position.
    Iterator Begin()
    {
        return pCurrHeadPos == pCurrAddPos
                   ? Iterator(reinterpret_cast<BSFixedString*>(NormalizePos(pCurr, pCurrAddPos)), nullptr)
                   : Iterator(pHead != nullptr ? reinterpret_cast<BSFixedString*>(pCurrHeadPos) : nullptr, pHead);
    }

    Iterator End()
    {
        return Iterator(reinterpret_cast<BSFixedString*>(NormalizePos(pCurr, pCurrAddPos)), nullptr);
    }

    ScrapHeap* scrapHeap;  // 00
    Page* pHead;           // 08
    Page** ppTail;         // 10
    Page* pCurr;           // 18
    Page* pAvail;          // 20
    char* pCurrAddPos;     // 28
    char* pCurrHeadPos;    // 30
    unsigned int Size;     // 38
};

// String table of the script VM that can be written to a save.
class WritableStringTable
{
public:
    bool Write(BSStorage& arOutput) const;

    BSTObjectArena* spStringTable;  // 00
    void* spStrReferenceMap;        // 08
    int IndexSize;                  // 10
};

}  // namespace Internal
}  // namespace BSScript

bool Internal_WritableStringTable_WriteSizedInt(const BSScript::Internal::WritableStringTable* self, unsigned int index, BSStorage& arOutput);
int BSStorage_WriteString(BSStorage& arOutput, const char* str, bool isBinary);
const char* BSFixedString_QString(const BSFixedString* str);

// src: PC_PDB_2019 0x14270e8d0
bool BSScript::Internal::WritableStringTable::Write(BSStorage& arOutput) const
{
    bool result = Internal_WritableStringTable_WriteSizedInt(this, spStringTable->Size, arOutput);

    BSTObjectArena& arena = *spStringTable;
    for (BSTObjectArena::Iterator it = arena.Begin(), itEnd = arena.End(); it != itEnd && result; ++it) {
        result = BSStorage_WriteString(arOutput, BSFixedString_QString(it.pCurrPos), true) == 0;
    }
    return result;
}
}   // namespace f4m_14270e8d0

// @f4 0x14270e9d0
// BSScript::Internal::WritableStringTable::WriteString   bsscriptutilities.cpp:460
namespace f4m_14270e9e0 {
struct BSFixedString { const char* pData; };
class BSStorage;

struct StringEntry {
    const char* key;
    unsigned int value;
    StringEntry* next;
};

struct StringRefMap {
    char pad0[0xc];
    unsigned int mask;
    char pad1[0x8];
    StringEntry* sentinel;
    char pad2[0x8];
    StringEntry* buckets;

    bool GetAt(const BSFixedString& k, unsigned int hash, unsigned int& out) const
    {
        StringEntry* found = 0;
        if (buckets) {
            StringEntry* e = &buckets[hash & (mask - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k.pData) { found = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool result = found != 0;
        if (result) {
            out = found->value;
        }
        return result;
    }
};

namespace BSScript { namespace Internal {
class WritableStringTable {
public:
    void* spStringTable;
    StringRefMap* spStrReferenceMap;
    unsigned int IndexSize;
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;

private:
    bool WriteSizedInt(unsigned int value, BSStorage& arOutput) const;
};
}}

void BSCRC32_GenerateCRC(unsigned int& out, unsigned long long data, unsigned int seed);

// src: PC_PDB_2019 0x14270e9e0
bool BSScript::Internal::WritableStringTable::WriteString(BSStorage& arOutput, const BSFixedString& aString) const
{
    StringRefMap* map = spStrReferenceMap;
    unsigned int index = 0;
    unsigned int hash;
    BSCRC32_GenerateCRC(hash, *(unsigned long long*)&aString, 0);
    bool ok = map->GetAt(aString, hash, index);
    if (ok) {
        ok = WriteSizedInt(index, arOutput);
    }
    return ok;
}
}   // namespace f4m_14270e9e0

// @f4 0x14270ea80
// BSScript::Internal::WritableStringTable::GetStringTable   bsscriptutilities.cpp:475
namespace f4m_14270ea90 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(char* pool, unsigned int* state);
extern "C" void* MemoryManager_Allocate(char* pool, size_t size, unsigned int alignment, bool aligned);
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* arena);
extern "C" void std_unique_ptr_reset_2(void* owner, void* ptr);

struct BSTObjectArenaScrapAlloc
{
    void* heap;
};

struct BSTObjectArenaScrapAllocBase
{
    void* heap;
};

template <class T, class A, int N>
class BSTObjectArena : public BSTObjectArenaScrapAllocBase
{
public:
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace std {
template <class T> struct default_delete
{
    void operator()(T* p) const;
};
template <class T, class D> class unique_ptr
{
public:
    T* ptr;
    void reset(T* p);
};
}

namespace BSScript { namespace Internal {

class WritableStringTable
{
public:
    typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Arena;

    std::unique_ptr<Arena, std::default_delete<Arena> > spStringTable;
    void* spStrReferenceMap;
    const void* IndexSize;

    Arena& GetStringTable();
};

// src: PC_PDB_2019 0x14270ea90
BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& WritableStringTable::GetStringTable()
{
    if (!spStringTable.ptr)
    {
        if (DAT_1438cce00 != 2u)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        Arena* arena = static_cast<Arena*>(MemoryManager_Allocate(DAT_1438cc980, 0x40u, 0u, false));
        if (arena)
        {
            BSTObjectArenaScrapAllocBase_ctor(arena);
            arena->pCurr = 0;
            arena->pAvail = 0;
            arena->pCurrAddPos = 0;
            arena->pHead = 0;
            arena->ppTail = &arena->pHead;
            arena->pCurrHeadPos = 0;
            arena->Size = 0;
        }
        else
        {
            arena = 0;
        }
        std_unique_ptr_reset_2(this, arena);
    }
    return *spStringTable.ptr;
}

} }
}   // namespace f4m_14270ea90

// @f4 0x14270eb30
// BSScript::Internal::WritableStringTable::GetReferenceMap   bsscriptutilities.cpp:487
namespace f4m_14270eb40 {
// src: PC_PDB_2019 0x14270eb40
// BSScript/BSScriptUtilities.cpp

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019
class ScrapHeap
{
public:
    void* Allocate(size_t auiSize, size_t auiAlignment) throw();
    void Deallocate(void* apMemory) throw();
};

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    ScrapHeap* GetThreadScrapHeap() throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019
class BSFixedString;
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N> struct BSTScatterTableTraits;

template <class Key, class Value> class BSTScrapHashMap;

// src: PC_PDB_2019 (reduced: the layout of the scrap-heap table)
template <class Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase() throw();

    uint32_t uiPad08;
    uint32_t uiCapacity;    // 0c
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    void* pSentinel;        // 18
    ScrapHeap* pHeap;       // 20
    void* pEntries;         // 28

    template <class Key, class Value> friend class BSTScrapHashMap;
};

// src: PC_PDB_2019
template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;

    BSTScrapHashMap() throw();

    // scrap-heap blocks remember their heap in the 8 bytes before the object
    static __forceinline void* operator new(size_t auiSize) throw()
    {
        ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
        ScrapHeap** ppBlock = (ScrapHeap**)pHeap->Allocate(auiSize + sizeof(ScrapHeap*), 8);
        if (ppBlock)
        {
            *ppBlock = pHeap;
            ++ppBlock;
        }
        return ppBlock;
    }

    static void operator delete(void* apMemory)
    {
        ScrapHeap** ppBlock = (ScrapHeap**)apMemory - 1;
        (*ppBlock)->Deallocate(ppBlock);
    }

    uint64_t uiPad00;
    Table table;            // 08
};

namespace BSScript
{
    namespace Internal
    {
        template <class T, class Alloc, unsigned int N> class BSTObjectArena;

        // src: PC_PDB_2019
        class WritableStringTable
        {
        public:
            BSTScrapHashMap<BSFixedString, unsigned int>& GetReferenceMap();

            void* spStringTable;   // 00 std::unique_ptr<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> >
            std::unique_ptr<BSTScrapHashMap<BSFixedString, unsigned int> > spStrReferenceMap;   // 08
        };

        BSTScrapHashMap<BSFixedString, unsigned int>& WritableStringTable::GetReferenceMap()
        {
            if (!spStrReferenceMap)
                spStrReferenceMap.reset(new BSTScrapHashMap<BSFixedString, unsigned int>());
            return *spStrReferenceMap;
        }
    }
}
}   // namespace f4m_14270eb40

// @f4 0x14270ec40
// BSScript::Internal::WritableStringTable::WriteSizedInt   bsscriptutilities.cpp:522
namespace f4m_14270ec50 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSScript
{
    namespace Internal
    {
        // How many bytes a string index takes (value names assumed).
        enum StringIndexSize
        {
            INDEX_SIZE_16 = 0,
            INDEX_SIZE_32 = 1,
        };

        // src: PC_PDB_2019 (WritableStringTable, 24 bytes: the index size at 0x10)
        class WritableStringTable
        {
        public:
        private:
            bool WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const;

        public:
            void* spStringTable;               // 0x00
            void* spStrReferenceMap;           // 0x08
            const StringIndexSize IndexSize;   // 0x10
        };

        // Writes a string index in the table's index size.
        // src: PC_PDB_2019 0x14270ec50
        bool WritableStringTable::WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const
        {
            bool bResult = true;
            switch (IndexSize)
            {
            case INDEX_SIZE_16:
            {
                const unsigned short usValue = static_cast<unsigned short>(aValue);
                bResult = arOutput.WriteValue(usValue) == BSStorageDefs::kSuccess;
                break;
            }
            case INDEX_SIZE_32:
            {
                const unsigned int uiValue = aValue;
                bResult = arOutput.WriteValue(uiValue) == BSStorageDefs::kSuccess;
                break;
            }
            }
            return bResult;
        }
    }
}
}   // namespace f4m_14270ec50

// @f4 0x14270ed30
// BSScript::Internal::ReadableTypeTable::ReadableTypeTable   bsscriptutilities.cpp:558
namespace f4m_14270ed40 {
void* Internal_ReadableTypeTable_ctor(void** self) { *self = NULL; return self; }
}   // namespace f4m_14270ed40

// @f4 0x14270ed50
// BSScript::Internal::ReadableTypeTable::~ReadableTypeTable   bsscriptutilities.cpp:562
namespace f4m_14270ed60 {
struct Object_14270ed60 {
    char pad00[8];
    char list[8];  // 08
};
void BSTScatterTableKernel_NoOpFunctor(void* item);
void BSTScatterTableBase_KillTable(void* list, void (*visit)(void* item), bool flag);
void ScrapHeap_Deallocate(void* heap, void* block);

// Deletes the held object: visits its list with BSTScatterTableKernel_NoOpFunctor, frees its block (header 8 bytes before it), clears the holder.
void Internal_ReadableTypeTable_dtor(Object_14270ed60** holder)
{
    Object_14270ed60* object = *holder;
    if (object) {
        BSTScatterTableBase_KillTable(object->list, BSTScatterTableKernel_NoOpFunctor, true);
        char* block = reinterpret_cast<char*>(object) - 8;
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
        *holder = 0;
    }
}
}   // namespace f4m_14270ed60

// @f4 0x14270eda0
// BSScript::Internal::ReadableTypeTable::Init   bsscriptutilities.cpp:572
namespace f4m_14270edb0 {
__int64 Internal_ReadableTypeTable_GetSaveTypeInfo(__int64);
unsigned char Internal_ReadableTypeTable_ReadObjTable(__int64, __int64, __int64, __int64, int);
unsigned char Internal_ReadableTypeTable_ReadStructTable(__int64, __int64, __int64, __int64, int);
void BSTScatterTableBase_ReserveImpl(__int64, int);

unsigned char Internal_ReadableTypeTable_Init(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    __int64 v1008;
    
    unsigned int v1010;
    
    
    unsigned int v1013;
    __int64 v1014;
    
    
    unsigned int v1017;
    unsigned int v1022;
    __int64 v1031;
    int v_lh1;
    __int64 v1032;
    unsigned int v1033;
    
    unsigned int v1039;
    unsigned char v1048;
    
    __int64 v1054;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1078;
    
    __int64 v1084;
    __int64 v1093;
    
    __int64 v1095;
    
    
    
    
    
    
    unsigned char v1126;
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    
    v1010 = (unsigned int)((unsigned int)0);
    
    
    v1013 = (unsigned int)(v1010 + (unsigned int)4);
    v1014 = (__int64)((__int64)&v_lh1);
    
    
    v1017 = (unsigned int)(v1010);
    v1022 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1008) + 32)))((__int64)(a1), (int)((int)(v1013)), (__int64)(v1014));
    if (v1022 == (unsigned int)0) {
        v1031 = (__int64)(*(__int64*)((char*)(a1)));
        v1010 = (unsigned int)(v_lh1);
        v1032 = (__int64)((__int64)&v_lh1);
        v1033 = (unsigned int)((int)4);
        
        v1039 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1031) + 32)))((__int64)(a1), (int)((int)(v1033)), (__int64)(v1032));
        if (v1039 == (unsigned int)0) {
            v1017 = (unsigned int)(v_lh1);
            v1048 = (unsigned char)((unsigned char)1);
            goto L14270ee12;
        }
    }
    v1048 = (unsigned char)((unsigned char)0);
    L14270ee12:;
    
    v1054 = (__int64)Internal_ReadableTypeTable_GetSaveTypeInfo((__int64)(a0));
    v1063 = (unsigned int)(v1017 + v1010);
    v1064 = (__int64)(v1054 + (__int64)8);
    BSTScatterTableBase_ReserveImpl((__int64)(v1064), (int)((int)(v1063)));
    v1078 = (__int64)(*(__int64*)((char*)(a2)));
    
    v1084 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1078) + 168)))((__int64)(a2));
    v1093 = (__int64)(v1084);
    if (v1048 != (unsigned char)0) {
        
        v1095 = (__int64)(v1084);
        
        
        v1084 = (unsigned char)Internal_ReadableTypeTable_ReadObjTable((__int64)(a0), (__int64)(a1), (__int64)(v1095), (__int64)(a3), (int)((int)(v1010)));
        if ((unsigned char)(v1084) != (unsigned char)0) {
            
            
            
            
            v1084 = (unsigned char)Internal_ReadableTypeTable_ReadStructTable((__int64)(a0), (__int64)(a1), (__int64)(v1093), (__int64)(a3), (int)((int)(v1017)));
            if ((unsigned char)(v1084) != (unsigned char)0) {
                v1126 = (unsigned char)((unsigned char)1);
                goto L14270ee72;
            }
        }
    }
    v1126 = (unsigned char)((unsigned char)0);
    L14270ee72:;
    return (unsigned char)(v1126);
}
}   // namespace f4m_14270edb0

// @f4 0x14270ee80
// BSScript::Internal::ReadableTypeTable::Clear   bsscriptutilities.cpp:594
namespace f4m_14270ee90 {
struct Object_14270ee90 {
    char pad00[8];
    char list[8];  // 08
};
void BSTScatterTableKernel_NoOpFunctor(void* item);
void BSTScatterTableBase_KillTable(void* list, void (*visit)(void* item), bool flag);
void ScrapHeap_Deallocate(void* heap, void* block);

// Deletes the held object: visits its list with BSTScatterTableKernel_NoOpFunctor, frees its block (header 8 bytes before it), clears the holder.
void Internal_ReadableTypeTable_Clear(Object_14270ee90** holder)
{
    Object_14270ee90* object = *holder;
    if (object) {
        BSTScatterTableBase_KillTable(object->list, BSTScatterTableKernel_NoOpFunctor, true);
        char* block = reinterpret_cast<char*>(object) - 8;
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
        *holder = 0;
    }
}
}   // namespace f4m_14270ee90

// @f4 0x14270f330
// BSScript::Internal::ReadableTypeTable::GetSaveTypeInfo   bsscriptutilities.cpp:644
namespace f4m_14270f340 {
// The allocator registry and the state word consulted before it is used.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

// Engine allocator helpers used by the lazy construction path.
void MemoryManager_UpdateInitState(void* registry, void* state);
void* MemoryManager_GetThreadScrapHeap(void* registry);
void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t alignment);
void* BSTScrapHashMap_ctor(void* storage);

// Holder of a lazily created singleton: the cached pointer lives at offset zero.
struct LazySingleton {
    void* instance;

    // Returns the cached object, creating it on first use.
    void* Internal_ReadableTypeTable_GetSaveTypeInfo();
};

void* LazySingleton::Internal_ReadableTypeTable_GetSaveTypeInfo() {
    if (!instance) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        void* allocator = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        const uint32_t bytes = 0x38;
        void* block = ScrapHeap_Allocate(allocator, bytes, bytes - 0x30);
        if (block) {
            *static_cast<void**>(block) = allocator;
            block = static_cast<unsigned char*>(block) + 8;
            instance = block ? BSTScrapHashMap_ctor(block) : nullptr;
        } else {
            instance = nullptr;
        }
    }
    return instance;
}
}   // namespace f4m_14270f340

// @f4 0x14270f3d0
// BSScript::Internal::ReadableTypeTable::ReadObjTable   bsscriptutilities.cpp:658
namespace f4m_14270f3e0 {
// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    void BSFixedString_ctor_2();
    void BSFixedString_dtor();

private:
    const void* entry; // src: reasoned from the interned string handle
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess }; // src: reasoned from the read result
class StreamBuffer;
}

// src: PC_PDB_2019 0x14270f3e0
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0; // src: reasoned from the storage interface
    virtual uint64_t GetPosition() const = 0;
    virtual void Seek(uint64_t position) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, void* buffer) const = 0;

private:
    long refCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

class ScrapHeap;
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern const char DAT_1438bd5b8;

// src: PC_PDB_2019 0x141b0e470
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetSingleton(bool initialized)
    {
        if (!initialized)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 0x142708740
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry, int Alignment> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator>
struct BSTScatterTableTraits;

template <class Key, class Value> class BSTScrapHashMap;

template <class Traits> class BSTScatterTableBase {
    template <class Key, class Value> friend class BSTScrapHashMap;
protected:
    explicit BSTScatterTableBase(bool initialized) :
        capacity(0), freeCount(0), nextFree(0), endSentinel(&DAT_1438bd5b8)
    {
        ScrapHeap* heap = MemoryManager::GetSingleton(initialized).GetThreadScrapHeap();
        entries = 0;
        scrapHeap = heap;
    }

    void BSTScatterTableBase_dtor();

private:
    unsigned int growThreshold; // src: reasoned from the table state
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const void* endSentinel;
    ScrapHeap* scrapHeap;
    void* entries;
};

template <class Key, class Value>
class BSTScrapHashMap {
public:
    BSTScrapHashMap() : table(DAT_1438cce00 == 2) {}
    void Release() { table.BSTScatterTableBase_dtor(); }

private:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Key>,
                                 BSTScatterTableScrapAllocator<Entry, 8> > Traits;
    void* unk00;
    BSTScatterTableBase<Traits> table;
};

struct BSTSmartPointerIntrusiveRefCount; // src: PC_PDB_2019 0x14270f340

// src: PC_PDB_2019 0x14270f340
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    void Reset() { pointer = 0; }

    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer; // src: reasoned from the intrusive pointer layout
};

namespace BSScript {

// src: PC_PDB_2019 0x1426f42d0
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int>& variables,
                         bool includeParents) const;

    bool IsLinked() const { return linkState == kLinked; } // src: reasoned from the link-state check

    long refCount;

private:
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
    BSFixedString documentation;
    BSFixedString initialState;
    void* unk30;
    void* unk38;
    enum { kLinked = 3 };
    unsigned int linkState : 2;
};

class ICachedErrorMessage;
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message);
extern const void* const DAT_14307bc10;

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    void BSScript_ICachedErrorMessage_ctor();
    void Release() { BSScript_ICachedErrorMessage_dtor(this); }

protected:
    const void* const* dispatch; // src: reasoned from the message interface layout
};

// src: PC_PDB_2019 0x14270f3e0
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name,
                                     BSTSmartPointer<ObjectTypeInfo>& type) = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
                                         unsigned int severity) const = 0;

private:
    long refCount;
};

namespace Internal {

// src: PC_PDB_2019 0x14270e130
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& input, BSFixedString& string) const;
};

// src: PC_PDB_2019 0x14270f3e0
class ReadableTypeTable {
    class SaveTypeInfo;
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo> > SaveTypeMap;

    SaveTypeMap* pSaveTypeInfo;
    SaveTypeMap& GetSaveTypeInfo();
    bool ReadObjTable(const BSStorage& aInput, const ReadableStringTable& aStringTable,
                      IVirtualMachine& arVM, unsigned int auiCount);
};

// src: reasoned from the missing-type message captures
struct MissingObjectType {
    const BSFixedString* name;
};

class MissingObjectTypeMessage : public ICachedErrorMessage {
public:
    void Initialize(const MissingObjectType& format)
    {
        BSScript_ICachedErrorMessage_ctor();
        dispatch = &DAT_14307bc10;
        formatter = &format;
        message.BSFixedString_ctor_2();
    }

    void Release()
    {
        message.BSFixedString_dtor();
        ICachedErrorMessage::Release();
    }

private:
    const MissingObjectType* formatter;
    BSFixedString message;
};

// src: reasoned from the variable parser's callback captures
struct ValidateObjectVariable {
    const BSTSmartPointer<ObjectTypeInfo>* loadedType;
};

template <class SaveTypeMap> struct AddObjectVariable {
    const BSFixedString& parentName;
    SaveTypeMap& saveTypes;
    const BSFixedString& objectName;
};

typedef BSTScrapHashMap<BSFixedString, unsigned int> VariableLookup;

bool BSScript_Internal_ReadAndParseVars(const BSStorage& input, const ReadableStringTable& strings, IVirtualMachine& vm,
                   unsigned int count, const BSFixedString& name, bool isStruct, bool typeIsLinked,
                   const VariableLookup& vars, const ValidateObjectVariable& validate,
                   const void* add);

// src: PC_PDB_2019 0x14270f3e0
bool ReadableTypeTable::ReadObjTable(const BSStorage& aInput,
                                     const ReadableStringTable& aStringTable,
                                     IVirtualMachine& arVM, unsigned int auiCount)
{
    SaveTypeMap& saveTypes = GetSaveTypeInfo();
    bool success = true;
    for (unsigned int index = 0; success && index < auiCount; ++index)
    {
        BSFixedString sobjTypeName;
        BSTSmartPointer<ObjectTypeInfo> ploadedObjType;
        // src: reasoned from the fields read after the object name
        struct ObjectTypeHeader {
            BSFixedString parentName;
            unsigned int variableCount;
        } header;
        BSFixedString& sparentTypeName = header.parentName;
        unsigned int& storedCount = header.variableCount;
        unsigned int varCount = 0;
        sobjTypeName.BSFixedString_ctor_2();
        sparentTypeName.BSFixedString_ctor_2();
        const bool headerRead = aStringTable.ReadString(aInput, sobjTypeName) &&
                                aStringTable.ReadString(aInput, sparentTypeName) &&
                                aInput.Read(sizeof(storedCount), &storedCount) == BSStorageDefs::kSuccess;
        if (headerRead)
            varCount = storedCount;

        ploadedObjType.Reset();
        success = arVM.GetScriptObjectType(sobjTypeName, ploadedObjType) &&
                  ploadedObjType.get() && ploadedObjType->IsLinked();

        // src: reasoned from the shared state of variable validation and lookup
        struct VariableReadState {
            ValidateObjectVariable validate;
            VariableLookup lookup;
        } variableState;
        VariableLookup& varLookup = variableState.lookup;
        if (!success)
        {
            // src: reasoned from the message and its formatter capture
            struct MissingObjectTypeReport {
                MissingObjectTypeMessage message;
                MissingObjectType formatter;
            } report;
            report.formatter.name = &sobjTypeName;
            report.message.Initialize(report.formatter);
            arVM.PostCachedErrorToLogger(report.message, 1);
            report.message.Release();
        }
        else
        {
            ploadedObjType->GetVariableHash(varLookup, false);
        }

        variableState.validate.loadedType = &ploadedObjType;
        AddObjectVariable<SaveTypeMap> addFunctor = {sparentTypeName, saveTypes, sobjTypeName};
        success = headerRead &&
                  BSScript_Internal_ReadAndParseVars(aInput, aStringTable, arVM, varCount, sobjTypeName, false, success,
                                varLookup, variableState.validate, &addFunctor);
        varLookup.Release();
        ploadedObjType.Release();
        sparentTypeName.BSFixedString_dtor();
        sobjTypeName.BSFixedString_dtor();
    }
    return success;
}

}
}
}   // namespace f4m_14270f3e0

// @f4 0x14270f650
// BSScript::Internal::ReadableTypeTable::ReadStructTable   bsscriptutilities.cpp:710
namespace f4m_14270f660 {
extern void BSFixedString_ctor_2(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern char DAT_1438bd5b8;
extern const void *DAT_14307bc28[];
class BSStorage {
public:
  struct Methods {
    void *prefix[4];
    unsigned (*Read)(const BSStorage *, unsigned, void *);
  } *methods;
};
namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  volatile long refCount;
  long DecRef() { return _InterlockedDecrement(&refCount); }
  char structMetadata[0x68 - 12];
  unsigned eLinkedValid;
};
struct StructPointer {
  StructTypeInfo *ptr;
  StructPointer() : ptr(0) {}
  void Release() {
    StructTypeInfo *type = ptr;
    if (type && type->DecRef() == 0)
      delete type;
  }
};
struct ErrorMessage {
  const void **methods;
  const BSFixedString **capture;
  BSFixedString cache;
};
extern void BSScript_ICachedErrorMessage_ctor(ErrorMessage *);
extern void BSScript_ICachedErrorMessage_dtor(ErrorMessage *);
class IVirtualMachine {
public:
  struct Methods {
    void *prefix[19];
    bool (*GetStruct)(IVirtualMachine *, const BSFixedString &,
                      StructPointer &);
    void *misc[41];
    void (*Trace)(IVirtualMachine *, const ErrorMessage &, unsigned);
  } *methods;
};
namespace Internal {
class ReadableStringTable {
public:
  bool ReadString(const BSStorage &, BSFixedString &) const;
};
struct VariableTable {
  struct Table {
    unsigned policy, capacity, freeCount, lastFree;
    void *sentinel;
    ScrapHeap *heap;
    void *entries;
    Table()
        : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_1438bd5b8),
          heap(MemoryManager::Instance().GetThreadScrapHeap()), entries(0) {}
    void BSTScatterTableBase_dtor();
  };
  void *mapPolicy;
  Table table;
  void Release() { table.BSTScatterTableBase_dtor(); }
};
extern void BSScript_StructTypeInfo_GetVariableHash(const StructTypeInfo *, VariableTable &);
struct SaveMap;
struct ValidateVariables {
  StructPointer &type;
};
struct AddVariables {
  SaveMap &map;
  const BSFixedString &name;
};
extern bool BSScript_Internal_ReadAndParseVars_2(const BSStorage &, const ReadableStringTable &,
                          IVirtualMachine &, unsigned, const BSFixedString &,
                          bool, bool, const VariableTable &,
                          const ValidateVariables &, const AddVariables &);
class ReadableTypeTable {
  SaveMap *pSaveTypeInfo;
  SaveMap &Internal_ReadableTypeTable_GetSaveTypeInfo();
  bool ReadStructTable(const BSStorage &, const ReadableStringTable &,
                       IVirtualMachine &, unsigned);
};
// src: PC_PDB_2019 0x14270f660
bool ReadableTypeTable::ReadStructTable(const BSStorage &aInput,
                                        const ReadableStringTable &aStringTable,
                                        IVirtualMachine &arVM,
                                        unsigned auiCount) {
  SaveMap &types = Internal_ReadableTypeTable_GetSaveTypeInfo();
  bool ok = true;
  for (unsigned i = 0; ok && i < auiCount; ++i) {
    unsigned count = 0;
    BSFixedString sstructTypeName;
    BSFixedString_ctor_2(&sstructTypeName);
    unsigned storedCount;
    bool read =
        aStringTable.ReadString(aInput, sstructTypeName) &&
        aInput.methods->Read(&aInput, sizeof(storedCount), &storedCount) == 0;
    if (read)
      count = storedCount;
    StructPointer ploadedStructType;
    bool linked =
        arVM.methods->GetStruct(&arVM, sstructTypeName, ploadedStructType) &&
        ploadedStructType.ptr && ploadedStructType.ptr->eLinkedValid == 3;
    VariableTable varLookup;
    if (!linked) {
      const BSFixedString *name = &sstructTypeName;
      ErrorMessage message;
      BSScript_ICachedErrorMessage_ctor(&message);
      message.methods = DAT_14307bc28;
      message.capture = &name;
      BSFixedString_ctor_2(&message.cache);
      arVM.methods->Trace(&arVM, message, 1);
      BSFixedString_dtor(&message.cache);
      BSScript_ICachedErrorMessage_dtor(&message);
    } else
      BSScript_StructTypeInfo_GetVariableHash(ploadedStructType.ptr, varLookup);
    ValidateVariables validateFunctor = {ploadedStructType};
    AddVariables addFunctor = {types, sstructTypeName};
    ok = read &&
         BSScript_Internal_ReadAndParseVars_2(aInput, aStringTable, arVM, count, sstructTypeName, true,
                       linked, varLookup, validateFunctor, addFunctor);
    varLookup.Release();
    ploadedStructType.Release();
    BSFixedString_dtor(&sstructTypeName);
  }
  return ok;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14270f660

// @f4 0x14270fa00
// BSScript::Internal::WritableTypeTable::WritableTypeTable   bsscriptutilities.cpp:772
namespace f4m_14270fa10 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Internal_WritableTypeTable_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14270fa10

// @f4 0x14270fa20
// BSScript::Internal::WritableTypeTable::~WritableTypeTable   bsscriptutilities.cpp:776
namespace f4m_14270fa30 {
uint64_t BSTScatterTableBase_dtor_2(uint64_t);
uint64_t ScrapHeap_Deallocate(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_dtor_3(uint64_t);

void Internal_WritableTypeTable_dtor(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        BSTScatterTableBase_dtor_3(value101 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value101 - 0x8);
        ScrapHeap_Deallocate(value301, value101 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value501 == 0)) {
        BSTScatterTableBase_dtor_2(value501 + 0x8);
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501 - 0x8);
        ScrapHeap_Deallocate(value681, value501 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    }
}
}   // namespace f4m_14270fa30

// @f4 0x14270fa90
// BSScript::Internal::WritableTypeTable::AddToTypeTable   bsscriptutilities.cpp:784
namespace f4m_14270faa0 {
// src: PC_PDB_2019 0x14270faa0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, template argument and layout names of the
// stand-in types; the typedef names in the scatter-table traits and the local name for the object map are
// ours; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

class ScrapHeap;

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60; src: PDB 1.10.155 (class BSFixedString, its member, the
// constructors, the destructor and QString; the kit's BSFixedString.h is flag-only and declares no member,
// so this private stand-in carries the PDB's)
class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& arString) throw();
    BSFixedString(const char* apString);
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& arString);

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

    // src: PDB 1.10.155 (function templates CRC, with the local uiCRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>) throw()
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue) throw()
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, its member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() throw() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() throw() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const throw() { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    const TKey& QKey() const { return Key; }
    const TValue& QValue() const { return Value; }

    TKey Key;
    TValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator: the member and the static member)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    static const bool bAllocatorFreeMemoryOnClearC;

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits, the static member; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;

    static const bool bFreeMemoryOnClearC;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the nested functor and
// the member template SetAtIfNotPresent; the typedef names are ours)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::LookupType KeyType;
    typedef typename TTraits::StoredType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPreviousValueFunctor>
    int SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
                          TPreviousValueFunctor& arPreviousValueHandler) throw();

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table member, Rehash and
// SetAtIfNotPresentImpl; the typedef names are ours)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::LookupType KeyType;
    typedef typename TTraits::StoredType ValueType;
    typedef typename TTraits::EntryType EntryType;
    typedef typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    EntryType* pTable;

protected:
    template <class TPreviousValueFunctor>
    bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValue) throw()
    {
        const unsigned int uiHash = this->Hash(aKey);
        int iResult = this->SetAtIfNotPresent(pTable, uiHash, aKey, aValue, arPreviousValue);
        while (iResult == 0)
        {
            Rehash();
            iResult = this->SetAtIfNotPresent(pTable, uiHash, aKey, aValue, arPreviousValue);
        }
        return iResult == 1;
    }

    bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue) throw()
    {
        NoOpPreviousValueFunctor functor;
        return SetAtIfNotPresentImpl<NoOpPreviousValueFunctor>(aKey, aValue, functor);
    }

private:
    void Rehash() throw();
};

template <class TTraits>
template <class TPreviousValueFunctor>
int BSTScatterTableKernel<TTraits>::SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
                                                       TPreviousValueFunctor& arPreviousValueHandler) throw()
{
    // the game's kept copy (0x142713940, 368 bytes with exception regions) is out of line: a stand-in with the same
    // reads and writes (aKey and aValue are read, the pair is stored into a free slot of the table)
    if (uiSize == 0 || uiFree == 0)
        return 0;
    unsigned int uiMask = uiSize - 1;
    unsigned int uiIndex = auiHashValue & uiMask;
    EntryType* pEntry = apTable + uiIndex;
    for (unsigned int uiProbe = 0; uiProbe < uiSize; ++uiProbe)
    {
        if (pEntry == pTerminator)
            break;
        if (pEntry->QKey().pData == aKey.pData)
            return 2;
        if (pEntry->pNext == 0)
            break;
        pEntry = pEntry->pNext;
    }
    unsigned int uiFreeIndex = uiLastFree;
    EntryType* pFree = 0;
    while (uiFreeIndex < uiSize)
    {
        EntryType* pCandidate = apTable + uiFreeIndex;
        if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QValue().pPtr == 0)
        {
            pFree = pCandidate;
            break;
        }
        ++uiFreeIndex;
    }
    if (!pFree && uiLastFree > uiSize)
    {
        for (unsigned int uiI = uiSize; uiI > 0; --uiI)
        {
            EntryType* pCandidate = apTable + (uiI - 1);
            if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QKey().pData == 0)
            {
                pFree = pCandidate;
                uiFreeIndex = uiI - 1;
                break;
            }
        }
    }
    if (!pFree)
    {
        for (unsigned int uiI = 0; uiI < uiSize; ++uiI)
        {
            EntryType* pCandidate = apTable + uiI;
            if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QValue().pPtr == 0)
            {
                pFree = pCandidate;
                uiFreeIndex = uiI;
                break;
            }
        }
    }
    if (!pFree)
        return 0;
    __try
    {
        *const_cast<KeyType*>(&pFree->QKey()) = aKey;
        *const_cast<ValueType*>(&pFree->QValue()) = aValue;
    }
    __except (1)
    {
        return 0;
    }
    uiLastFree = uiFreeIndex + 1;
    --uiFree;
    return 1;
}

// src: PDB 1.10.155 (class template BSTDefaultScrapScatterTable: the base)
template <class TKey, class TValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKey>,
                                                       BSTScatterTableScrapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TKey, class TValue, template <class, class> class TTable>
struct BSTHashMapTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TTable<TKey, TValue> TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and SetAtIfNotPresent)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAtIfNotPresent(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) throw()
    {
        return this->SetAtIfNotPresentImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: the base)
template <class TKey, class TValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable> >
{
};

// src: PDB 1.10.155 (the intrusive-refcount policy template, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr) throw()
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr) throw()
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, its member pPtr, the constructors, the destructor, the
// assignments, the conversion and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) throw() : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) throw() : pPtr(arPtr.pPtr) { RefCountPolicy<T>::Acquire(arPtr.pPtr); }
    ~BSTSmartPointer() throw() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr) throw()
    {
        if (arPtr.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arPtr.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr) throw()
    {
        if (apPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const throw() { return pPtr; }
    operator void*() const throw() { return pPtr; }

    T* pPtr;
};

class BSStorage;

namespace BSScript
{
    class Array;
    class IComplexType;
    class IFunction;
    class IHandleReaderWriter;
    class Object;
    class ObjectTypeInfo;
    class PropertyGroupInfo;
    class Stack;
    class Struct;
    class StructTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo, its union; the enumerators are not used here)
    class TypeInfo
    {
    public:
        enum RawType
        {
        };

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (class Variable, its members; the size, 0x10)
    class Variable
    {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (class IComplexType, its base and virtual slots; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType() throw();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PC_PDB_2019 0x142710580
    bool TypeAsString(const TypeInfo& akTypeInfo, BSFixedString& arsTypeAsString) throw();

    namespace Internal
    {
        class CodeTasklet;
        class ReadableStringTable;
        class ReadableTypeTable;
        class WritableTypeTable;
        // src: PDB 1.10.155 (enumeration BSScript::Internal::StringIndexSize)
        enum StringIndexSize
        {
            Small = 0,
            Large = 1
        };

        // src: PDB 1.10.155 (class WritableStringTable, its member at its offset and AddToStringTable; the
        // size, 0x18)
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& aString) throw();

            uint8_t unknown000[0x10];
            const StringIndexSize IndexSize;
            uint8_t unknown014[4];
        };
    }

    // src: PDB 1.10.155 (the destructor, virtual slots 1 to 25 (overload groups in descending slot order),
    // the size, 0x8)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage&, const BSScript::IHandleReaderWriter&, bool) = 0;
        virtual bool LoadGame(const BSStorage&, const BSScript::IHandleReaderWriter&, bool&, bool&) = 0;
        virtual void MarkSaveInvalid(BSStorage&) = 0;
        virtual unsigned short GetSaveGameVersion() const = 0;
        virtual void CleanupSave() = 0;
        virtual void CleanupLoad() = 0;
        virtual void DropAllRunningData() = 0;
        virtual unsigned __int64 GetSaveHandleForObject(const BSScript::Object*) const = 0;
        virtual void SetSaveHandleForObject(const BSScript::Object*, unsigned __int64) = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, const BSScript::TypeInfo&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForStruct(const BSScript::Struct*) const = 0;
        virtual void SetSaveHandleForStruct(const BSScript::Struct*, unsigned __int64) = 0;
        virtual bool GetStructBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForArray(const BSScript::Array*) const = 0;
        virtual void SetSaveHandleForArray(const BSScript::Array*, unsigned __int64) = 0;
        virtual bool GetArrayBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetStackByID(unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual BSScript::Internal::WritableStringTable& GetWritableStringTable() throw() = 0;
        virtual const BSScript::Internal::WritableStringTable& GetWritableStringTable() const throw() = 0;
        virtual const BSScript::Internal::ReadableStringTable& GetReadableStringTable() const = 0;
        virtual BSScript::Internal::WritableTypeTable& GetWritableTypeTable() = 0;
        virtual const BSScript::Internal::WritableTypeTable& GetWritableTypeTable() const = 0;
        virtual const BSScript::Internal::ReadableTypeTable& GetReadableTypeTable() const = 0;
        virtual bool CreateEmptyTasklet(BSScript::Stack*, BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>&) = 0;
    };

    namespace Internal
    {
        class ReadableTypeTable;
    }

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members, the nested structs and enumeration, the
    // methods QVariables, QVariableUserFlags and the member template ForEachVariable; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum ParentTraversalOrder
        {
            PARENTS_FIRST = 0,
            THIS_TYPE_ONLY = 1,
            PARENTS_LAST = 2
        };

        struct UserFlagInfo
        {
            unsigned __int64 uiData;
        };

        struct VariableInfo
        {
            BSFixedString name;
            TypeInfo type;
            bool isConst;
            uint8_t unknown011[7];
        };

        struct InitialValueInfo
        {
            unsigned int uiVariableIndex;
            uint8_t unknown004[4];
            Variable initialValue;
        };

        // src: PDB 1.10.155 (class PropertyTypeInfo, its nested enumeration and members; the size, 0x40)
        class PropertyTypeInfo
        {
        public:
            enum Permissions
            {
            };

            BSFixedString sParentObjName;
            BSFixedString sPropertyName;
            TypeInfo kType;
            Permissions ePermissions;
            uint8_t unknown01c[4];
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
            unsigned int uiAutoVarIndex;
            unsigned int uiUserFlags;
            BSFixedString sDocString;
        };

        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };

        struct NamedStateInfo
        {
            BSFixedString name;
            unsigned int uiMemberFunctionCount : 9;
            unsigned int uiMemberFunctionOffset : 23;
            uint8_t unknown00c[4];
        };

        virtual ~ObjectTypeInfo() throw();
        virtual TypeInfo::RawType GetRawType() const;

        const VariableInfo* QVariables() const
        {
            return reinterpret_cast<const VariableInfo*>(reinterpret_cast<const UserFlagInfo*>(pData) +
                                                          uiUserFlagCount);
        }

        const void* QVariableUserFlags() const
        {
            return reinterpret_cast<const char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                   uiVariableCount * sizeof(VariableInfo) + uiInitialValueCount * sizeof(InitialValueInfo) +
                   uiPropertyCount * sizeof(PropertyInfo) +
                   uiStaticFunctionCount * sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                   uiEmptyStateMemberFunctionCount *
                       sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                   uiNamedStateCount * sizeof(NamedStateInfo);
        }

        template <class TFunctor>
        BSContainer::ForEachResult ForEachVariable(TFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const throw();
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
            kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

    template <class TFunctor>
    BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(TFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const throw()
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (eLinkedValid == 3)
        {
            if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
                eResult = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);

            const VariableInfo* pVariables = QVariables();
            const VariableInfo* pEnd = pVariables + uiVariableCount;
            const unsigned __int64* puiData = reinterpret_cast<const unsigned __int64*>(QVariableUserFlags());
            const unsigned __int64* puiCursor = puiData;
            unsigned __int64 uiBitInWord = 0;
            for (const VariableInfo* pVariable = pVariables; pVariable != pEnd; ++pVariable)
            {
                if (eResult != BSContainer::Continue)
                    break;

                unsigned int uiFlags = 0;
                if (uiVariableUserFlagCount > 0)
                {
            if (uiVariableUserFlagCount < 32)
            {
                unsigned __int64 uiValue = *puiCursor >> uiBitInWord;
                if (uiBitInWord + uiVariableUserFlagCount > 64)
                    uiValue += puiCursor[1] << (64 - uiBitInWord);
                const unsigned __int64 uiSum = uiBitInWord + uiVariableUserFlagCount;
                uiBitInWord = uiSum & 0x3f;
                puiCursor += uiSum >> 6;
                uiFlags = static_cast<unsigned int>(uiValue) & ((1u << uiVariableUserFlagCount) - 1);
            }
            else
            {
                unsigned __int64 uiValue = *puiCursor >> uiBitInWord;
                if (uiBitInWord + 32 > 64)
                    uiValue += puiCursor[1] << (64 - uiBitInWord);
                const unsigned __int64 uiSum = uiBitInWord + 32;
                uiBitInWord = uiSum & 0x3f;
                puiCursor += uiSum >> 6;
                uiFlags = static_cast<unsigned int>(uiValue);
            }
                }
                eResult = arFunctor(pVariable->name, pVariable->type, uiFlags, pVariable->isConst);
            }

            if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eResult == BSContainer::Continue)
                return pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
        }
        return eResult;
    }

    namespace Internal
    {
        // src: PDB 1.10.155 (class WritableTypeTable, its members and GetObjMap; the size, 0x10)
        class WritableTypeTable
        {
        public:
            void AddToTypeTable(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType,
                                BSScript::IVMSaveLoadInterface& aSaveLoadInterface);

        private:
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetObjMap() throw();

            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pObjTypeMap;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pStructTypeMap;
        };
    }
}

// The lambda of AddToTypeTable, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.
// The function is WritableTypeTable::AddToTypeTable.
class lambda_7c11f344ebd99a45ac3aa48b25bd7c6b
{
public:
    BSScript::Internal::WritableStringTable& rstringTable;

    lambda_7c11f344ebd99a45ac3aa48b25bd7c6b(BSScript::Internal::WritableStringTable& arStringTable)
        : rstringTable(arStringTable)
    {
    }

    BSContainer::ForEachResult operator()(const BSFixedString& asName, const BSScript::TypeInfo& akType,
                                          unsigned int auiUserFlags, bool abIsConst) const throw();
};

// src: PC_PDB_2019 0x142711400
BSContainer::ForEachResult lambda_7c11f344ebd99a45ac3aa48b25bd7c6b::operator()(const BSFixedString& asName,
                                                                                 const BSScript::TypeInfo& akType,
                                                                                 unsigned int, bool) const throw()
{
    BSScript::Internal::WritableStringTable& rStr = rstringTable;
    rStr.AddToStringTable(asName);
    BSFixedString sTypeName;
    BSScript::TypeAsString(akType, sTypeName);
    rStr.AddToStringTable(sTypeName);
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x14270faa0
void BSScript::Internal::WritableTypeTable::AddToTypeTable(
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType,
    BSScript::IVMSaveLoadInterface& aSaveLoadInterface)
{
    BSScript::Internal::WritableStringTable& rstringTable = aSaveLoadInterface.GetWritableStringTable(); // Q14: reference to the writable string table, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pcurType = apType;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >& rObjTypeMap = GetObjMap(); // Q14: reference to the object type map, kept for the bytes (the PDB lists no such local)
    while (pcurType)
    {
        if (!rObjTypeMap.SetAtIfNotPresent(pcurType->sName, pcurType))
            break;
        rstringTable.AddToStringTable(pcurType->sName);
        pcurType->ForEachVariable(lambda_7c11f344ebd99a45ac3aa48b25bd7c6b(rstringTable),
                                  BSScript::ObjectTypeInfo::THIS_TYPE_ONLY);
        pcurType = pcurType->pParentTypeInfo;
    }
}
}   // namespace f4m_14270faa0

// @f4 0x14270fce0
// BSScript::Internal::WritableTypeTable::AddToTypeTable   bsscriptutilities.cpp:815
namespace f4m_14270fcf0 {
class DispatchInterface14270fcf0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Internal_WritableTypeTable_GetStructMap(uint64_t);
uint64_t BSTScatterTableBase_SetAtIfNotPresentImpl(uint64_t, uint64_t, uint64_t);
uint64_t Internal_WritableStringTable_AddToStringTable(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_ForEachImpl(uint64_t, uint64_t);

uint64_t Internal_WritableTypeTable_AddToTypeTable(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14270fcf0_1b*>(arg3)->Invoke();
    const uint64_t callResult2 = Internal_WritableTypeTable_GetStructMap(arg1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value4 == 0) {
        return callResult2;
    }
    const uint64_t callResult3 = BSTScatterTableBase_SetAtIfNotPresentImpl(callResult2 + 0x8, (value4 + 16), arg2);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return callResult3;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2);
    Internal_WritableStringTable_AddToStringTable(callResult1, (value6 + 16));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2);
    localState1.value1 = value8;
    localState2 = callResult1;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    const uint64_t callResult5 = BSTScatterTableBase_ForEachImpl((value8 + 0x40), reinterpret_cast<uintptr_t>(&localState1));
    return callResult5;
}
}   // namespace f4m_14270fcf0

// @f4 0x14270fd80
// BSScript::Internal::WritableTypeTable::Clear   bsscriptutilities.cpp:838
namespace f4m_14270fd90 {
uint64_t BSTScatterTableBase_dtor_2(uint64_t);
uint64_t ScrapHeap_Deallocate(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_dtor_3(uint64_t);

void Internal_WritableTypeTable_Clear(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        BSTScatterTableBase_dtor_3(value101 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value101 - 0x8);
        ScrapHeap_Deallocate(value301, value101 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value501 == 0)) {
        BSTScatterTableBase_dtor_2(value501 + 0x8);
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501 - 0x8);
        ScrapHeap_Deallocate(value681, value501 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    }
}
}   // namespace f4m_14270fd90

// @f4 0x14270fdf0
// BSScript::Internal::WritableTypeTable::Write   bsscriptutilities.cpp:856
namespace f4m_14270fe00 {
struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

class Stream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Write(uint64_t size, const void* data);

    uint64_t unk08;
    StreamBuffer* buffer;
    uint8_t buffered;
};

struct Range {
    uint8_t pad[0xc];
    uint32_t end;
    uint32_t begin;
};

struct Owner {
    Range* first;
    Range* second;
};

int BSStorage_PrepareStreamBuffer(Stream* s, uint64_t size);
bool Internal_WritableTypeTable_WriteObjMap(Owner* self, Stream* s, void* extra);
bool Internal_WritableTypeTable_WriteStructMap(Owner* self, Stream* s, void* extra);

bool Internal_WritableTypeTable_Write(Owner* self, Stream* stream, void* extra)
{
    uint32_t firstCount;
    uint32_t secondCount = 0;
    Range* r = self->first;
    if (!r) {
        if (!self->second) return false;
        firstCount = 0;
    } else {
        firstCount = r->end - r->begin;
    }
    r = self->second;
    if (r)
        secondCount = r->end - r->begin;

    uint32_t value = firstCount;
    int rc;
    if (stream->buffered && stream->buffer) {
        rc = BSStorage_PrepareStreamBuffer(stream, 4);
        if (!rc) {
            StreamBuffer* b = stream->buffer;
            *(uint32_t*)b->cursor = value;
            b->cursor += 4;
        }
    } else {
        rc = stream->Write(4, &value);
    }
    if (rc == 0) {
        value = secondCount;
        if (stream->buffered && stream->buffer) {
            rc = BSStorage_PrepareStreamBuffer(stream, 4);
            if (!rc) {
                StreamBuffer* b = stream->buffer;
                *(uint32_t*)b->cursor = value;
                b->cursor += 4;
            }
        } else {
            rc = stream->Write(4, &value);
        }
        if (rc == 0) {
            if (Internal_WritableTypeTable_WriteObjMap(self, stream, extra)) {
                if (Internal_WritableTypeTable_WriteStructMap(self, stream, extra))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14270fe00

// @f4 0x14270ff20
// BSScript::Internal::WritableTypeTable::GetObjMap   bsscriptutilities.cpp:876
namespace f4m_14270ff30 {
// The allocator registry and the state word consulted before it is used.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

// Engine allocator helpers used by the lazy construction path.
void MemoryManager_UpdateInitState(void* registry, void* state);
void* MemoryManager_GetThreadScrapHeap(void* registry);
void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t alignment);
void* BSTScrapHashMap_ctor_2(void* storage);

// Holder of a lazily created singleton: the cached pointer lives at offset zero.
struct LazySingleton {
    void* instance;

    // Returns the cached object, creating it on first use.
    void* Internal_WritableTypeTable_GetObjMap();
};

void* LazySingleton::Internal_WritableTypeTable_GetObjMap() {
    if (!instance) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        void* allocator = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        const uint32_t bytes = 0x38;
        void* block = ScrapHeap_Allocate(allocator, bytes, bytes - 0x30);
        if (block) {
            *static_cast<void**>(block) = allocator;
            block = static_cast<unsigned char*>(block) + 8;
            instance = block ? BSTScrapHashMap_ctor_2(block) : nullptr;
        } else {
            instance = nullptr;
        }
    }
    return instance;
}
}   // namespace f4m_14270ff30

// @f4 0x142710060
// BSScript::Internal::WritableTypeTable::WriteObjMap   bsscriptutilities.cpp:898
namespace f4m_142710070 {
class BSStorage;

// src: PDB 1.10.155
namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 1,
		kBreak = 0
	};
}

namespace BSScript
{
	class IVMSaveLoadInterface;

	namespace Internal
	{
		class ObjectTypeInfo;
		class WritableStringTable;

		struct FixedString
		{
			const void* pData;
		};

		struct ObjectTypePointer
		{
			ObjectTypeInfo* pPtr;
		};

		struct TypeMapEntry
		{
			FixedString first;
			ObjectTypePointer second;
			TypeMapEntry* pNext;
		};

		struct ObjectTypeMap
		{
			int8_t gap0[12];
			uint32_t uiSize;
			uint8_t gap10[0x18];
			TypeMapEntry* pTable;
		};

		uint8_t IsEmpty(const TypeMapEntry* pCurr, const TypeMapEntry* pEnd)
		{
			return pCurr < pEnd && !(&pCurr->pNext)[0];
		}

		class TypeMapIterator
		{
		public:
			TypeMapIterator() : pCurr(nullptr), pEnd(nullptr) {}
			TypeMapIterator(TypeMapEntry* pCurr, TypeMapEntry* pEnd) : pCurr(pCurr), pEnd(pEnd) {}

			uint8_t operator!=(const TypeMapIterator& rRhs) const { return (&rRhs.pCurr)[0] != pCurr; }

			TypeMapIterator& operator++()
			{
				do
					++pCurr;
				while (IsEmpty(pCurr, pEnd));

				return *this;
			}

			TypeMapEntry* __restrict pCurr;
			TypeMapEntry* pEnd;
		};

		TypeMapIterator Begin(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable;
				(&it.pEnd)[0] = pTable + (&arMap.uiSize)[0];
				while (IsEmpty((&it.pCurr)[0], (&it.pEnd)[0]))
				++it.pCurr;
			}
			return it;
		}

		TypeMapIterator End(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable + (arMap.uiSize);
			}
			(&it.pEnd)[0] = it.pCurr;
			return it;
		}

		struct WriteObjMapCapture
		{
			bool* pbSuccess;
			WritableStringTable* pStringTable;
			BSStorage* pOutput;
		};

		class WritableTypeTable
		{
		private:
			bool WriteObjMap(BSStorage& arOutput, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const;

			ObjectTypeMap* __restrict pObjTypeMap;
			void* pStructTypeMap;
		};
	}
}

// src: PDB 1.10.155
class BSScript::IVMSaveLoadInterface
{
public:
	void* pVtbl;
};

extern "C" BSContainer::ForEachResult lambda_7a04f86c_op_call(
	BSScript::Internal::WriteObjMapCapture* pCapture,
	const BSScript::Internal::FixedString* pName,
	const BSScript::Internal::ObjectTypePointer* __restrict pType);
// src: PC_PDB_2019 0x142710070
bool BSScript::Internal::WritableTypeTable::WriteObjMap(
	BSStorage& arOutput,
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const
{
	bool bSuccess = true;

	BSScript::Internal::WriteObjMapCapture capture;
	capture.pbSuccess = &bSuccess;
	BSScript::Internal::WritableStringTable* pStringTable = ((BSScript::Internal::WritableStringTable* (__fastcall*)(const BSScript::IVMSaveLoadInterface*))
		((void**)aSaveLoadInterface.pVtbl)[152 / 8])(&aSaveLoadInterface);

	(&capture.pOutput)[0] = &arOutput;
	const BSScript::Internal::ObjectTypeMap* __restrict pObjTypeMap = (&this->pObjTypeMap)[0];
	capture.pStringTable = pStringTable;
	BSScript::Internal::TypeMapEntry* pTable = pObjTypeMap->pTable;

	BSScript::Internal::TypeMapIterator it = BSScript::Internal::Begin(*pObjTypeMap, pTable);
	BSScript::Internal::TypeMapIterator itEnd = BSScript::Internal::End(*pObjTypeMap, pTable);

	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
	while (itEnd != it && eResult == BSContainer::ForEachResult::kContinue)
	{
		eResult = lambda_7a04f86c_op_call(&capture, &it.pCurr->first, &it.pCurr->second);

		++it;
	}

	return bSuccess;
}
}   // namespace f4m_142710070

// @f4 0x142710140
// BSScript::Internal::WritableTypeTable::WriteStructMap   bsscriptutilities.cpp:941
namespace f4m_142710150 {
class BSStorage;

// src: PDB 1.10.155
namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 1,
		kBreak = 0
	};
}

namespace BSScript
{
	class IVMSaveLoadInterface;

	namespace Internal
	{
		class ObjectTypeInfo;
		class WritableStringTable;

		struct FixedString
		{
			const void* pData;
		};

		struct ObjectTypePointer
		{
			ObjectTypeInfo* pPtr;
		};

		struct TypeMapEntry
		{
			FixedString first;
			ObjectTypePointer second;
			TypeMapEntry* pNext;
		};

		struct ObjectTypeMap
		{
			int8_t gap0[12];
			uint32_t uiSize;
			uint8_t gap10[0x18];
			TypeMapEntry* pTable;
		};

		uint8_t IsEmpty(const TypeMapEntry* pCurr, const TypeMapEntry* pEnd)
		{
			return pCurr < pEnd && !(&pCurr->pNext)[0];
		}

		class TypeMapIterator
		{
		public:
			TypeMapIterator() : pCurr(nullptr), pEnd(nullptr) {}
			TypeMapIterator(TypeMapEntry* pCurr, TypeMapEntry* pEnd) : pCurr(pCurr), pEnd(pEnd) {}

			uint8_t operator!=(const TypeMapIterator& rRhs) const { return (&rRhs.pCurr)[0] != pCurr; }

			TypeMapIterator& operator++()
			{
				do
					++pCurr;
				while (IsEmpty(pCurr, pEnd));

				return *this;
			}

			TypeMapEntry* __restrict pCurr;
			TypeMapEntry* pEnd;
		};

		TypeMapIterator Begin(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable;
				(&it.pEnd)[0] = pTable + (&arMap.uiSize)[0];
				while (IsEmpty((&it.pCurr)[0], (&it.pEnd)[0]))
				++it.pCurr;
			}
			return it;
		}

		TypeMapIterator End(const ObjectTypeMap& arMap, TypeMapEntry* pTable)
		{
			TypeMapIterator it;
			if (pTable)
			{
				(&it.pCurr)[0] = pTable + (arMap.uiSize);
			}
			(&it.pEnd)[0] = it.pCurr;
			return it;
		}

		struct WriteStructMapCapture
		{
			bool* pbSuccess;
			WritableStringTable* pStringTable;
			BSStorage* pOutput;
		};

		class WritableTypeTable
		{
		private:
			bool WriteStructMap(BSStorage& arOutput, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const;

			ObjectTypeMap* pObjTypeMap;
			ObjectTypeMap* __restrict pStructTypeMap;
		};
	}
}

// src: PDB 1.10.155
class BSScript::IVMSaveLoadInterface
{
public:
	void* pVtbl;
};

extern "C" BSContainer::ForEachResult lambda_0a851708_op_call(
	BSScript::Internal::WriteStructMapCapture* pCapture,
	const BSScript::Internal::FixedString* pName,
	const BSScript::Internal::ObjectTypePointer* __restrict pType);
// src: PC_PDB_2019 0x142710150
bool BSScript::Internal::WritableTypeTable::WriteStructMap(
	BSStorage& arOutput,
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface) const
{
	bool bSuccess = true;

	BSScript::Internal::WriteStructMapCapture capture;
	capture.pbSuccess = &bSuccess;
	BSScript::Internal::WritableStringTable* pStringTable = ((BSScript::Internal::WritableStringTable* (__fastcall*)(const BSScript::IVMSaveLoadInterface*))
		((void**)aSaveLoadInterface.pVtbl)[152 / 8])(&aSaveLoadInterface);

	(&capture.pOutput)[0] = &arOutput;
	const BSScript::Internal::ObjectTypeMap* __restrict pTypeMap = (&this->pStructTypeMap)[0];
	capture.pStringTable = pStringTable;
	BSScript::Internal::TypeMapEntry* pTable = pTypeMap->pTable;

	BSScript::Internal::TypeMapIterator it = BSScript::Internal::Begin(*pTypeMap, pTable);
	BSScript::Internal::TypeMapIterator itEnd = BSScript::Internal::End(*pTypeMap, pTable);

	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
	while (itEnd != it && eResult == BSContainer::ForEachResult::kContinue)
	{
		eResult = lambda_0a851708_op_call(&capture, &it.pCurr->first, &it.pCurr->second);

		++it;
	}

	return bSuccess;
}
}   // namespace f4m_142710150

// @f4 0x142710220
// BSScript::Internal::NativeFunctionStub::GetName   bsscriptutilities.cpp:974
namespace f4m_142710230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Internal_NativeFunctionStub_GetName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_142710230

// @f4 0x142710230
// BSScript::Internal::NativeFunctionStub::GetObjectTypeName   bsscriptutilities.cpp:978
namespace f4m_142710240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* Internal_NativeFunctionStub_GetObjectTypeName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_142710240

// @f4 0x142710240
// BSScript::Internal::NativeFunctionStub::GetStateName   bsscriptutilities.cpp:982
namespace f4m_142710250 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* Internal_NativeFunctionStub_GetStateName(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_142710250

// @f4 0x142710250
// BSScript::Internal::NativeFunctionStub::GetReturnType   bsscriptutilities.cpp:986
namespace f4m_142710260 {
// An eight-byte value returned through memory.
struct Value_142710260
{
    Value_142710260(const Value_142710260& other) : value(other.value) {}

    uint64_t value;
};

struct Object_142710260
{
    Value_142710260 Internal_NativeFunctionStub_GetReturnType() const;

    uint8_t unk00[0x28];
    Value_142710260 value; // 0x28
};

// Returns a copy of the value.
Value_142710260 Object_142710260::Internal_NativeFunctionStub_GetReturnType() const
{
    return value;
}
}   // namespace f4m_142710260

// @f4 0x142710270
// BSScript::Internal::NativeFunctionStub::GetParamCount   bsscriptutilities.cpp:990
namespace f4m_142710280 {
// src: RTTI (the class is BSScript::Internal::NativeFunctionStub). Stand-in for
// that class, which holds a word-sized value at offset 0x38.
struct NativeFunctionStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

// Returns the word-sized value at offset 0x38.
uint16_t Internal_NativeFunctionStub_GetParamCount(NativeFunctionStub* self)
{
    return self->unk38;
}
}   // namespace f4m_142710280

// @f4 0x142710280
// BSScript::Internal::NativeFunctionStub::GetParam   bsscriptutilities.cpp:998
namespace f4m_142710290 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void Internal_VDescTable_GetParam(void*);

void Internal_NativeFunctionStub_GetParam(Object* apArg1)
{
    Internal_VDescTable_GetParam(&apArg1->m30);
}
}   // namespace f4m_142710290

// @f4 0x142710290
// BSScript::Internal::NativeFunctionStub::GetStackFrameSize   bsscriptutilities.cpp:1004
namespace f4m_1427102a0 {
namespace BSScript {
namespace Internal {

// Descriptor for a native (code-implemented) Papyrus function. Only the
// layout this accessor needs is declared here; the parameter array lives at
// 0x30 with its element count stored as a 16-bit value at 0x38.
class NativeFunctionStub
{
public:
	virtual ~NativeFunctionStub();

	uint32_t Internal_NativeFunctionStub_GetStackFrameSize() const;

	uint64_t unk08;   // 0x08
	uint64_t unk10;   // 0x10  function name
	uint64_t unk18;   // 0x18  documentation string
	uint64_t unk20;   // 0x20
	uint64_t unk28;   // 0x28  return type info
	uint64_t unk30;   // 0x30  parameter array data
	uint16_t unk38;   // 0x38  parameter count
};

static_assert(offsetof(NativeFunctionStub, unk38) == 0x38, "parameter count must sit at 0x38");

// Returns the number of parameters registered for this native function.
uint32_t NativeFunctionStub::Internal_NativeFunctionStub_GetStackFrameSize() const
{
	return unk38;
}

}
}
}   // namespace f4m_1427102a0

// @f4 0x1427102a0
// BSScript::Internal::NativeFunctionStub::GetIsNative   bsscriptutilities.cpp:1008
namespace f4m_1427102b0 {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const NativeFunctionStub*)
{
    return true;
}
}
}
}   // namespace f4m_1427102b0

// @f4 0x1427102b0
// BSScript::Internal::NativeFunctionStub::GetIsStatic   bsscriptutilities.cpp:1012
namespace f4m_1427102c0 {
// src: RTTI (these are slots of BSScript::Internal::NativeFunctionStub). Stand-in
// for the wider part of that object, which holds a byte at offset 0x40.
struct NativeFunctionStubBytes {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint32_t unk3c;
    uint8_t unk40;
};

// Returns the byte at offset 0x40.
uint8_t Internal_NativeFunctionStub_GetIsStatic(NativeFunctionStubBytes* self)
{
    return self->unk40;
}
}   // namespace f4m_1427102c0

// @f4 0x1427102c0
// BSScript::Internal::NativeFunctionStub::GetIsEmpty   bsscriptutilities.cpp:1016
namespace f4m_1427102d0 {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const NativeFunctionStub*)
{
    return false;
}
}
}
}   // namespace f4m_1427102d0

// @f4 0x1427102d0
// BSScript::Internal::NativeFunctionStub::GetFunctionType   bsscriptutilities.cpp:1020
namespace f4m_1427102e0 {
namespace BSScript {
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

namespace Internal {
class NativeFunctionStub;

// src: RTTI and the modding community Papyrus function interface
IFunction::FunctionType GetFunctionType(const NativeFunctionStub*)
{
    return IFunction::FunctionType::kNormal;
}
}
}
}   // namespace f4m_1427102e0

// @f4 0x1427102e0
// BSScript::Internal::NativeFunctionStub::GetUserFlags   bsscriptutilities.cpp:1024
namespace f4m_1427102f0 {
// Reads the 32-bit field at offset 0x44.
// src: reasoned name (field getter)

uint32_t Internal_NativeFunctionStub_GetUserFlags(void* self)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x44);
}
}   // namespace f4m_1427102f0

// @f4 0x1427102f0
// BSScript::Internal::NativeFunctionStub::GetDocString   bsscriptutilities.cpp:1028
namespace f4m_142710300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* Internal_NativeFunctionStub_GetDocString(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_142710300

// @f4 0x142710300
// BSScript::Internal::NativeFunctionStub::InsertLocals   bsscriptutilities.cpp:1032
namespace f4m_142710310 {
namespace BSScript {
namespace Internal {
class NativeFunctionStub;
}
}

void Internal_NativeFunctionStub_InsertLocals(BSScript::Internal::NativeFunctionStub*)
{
}
}   // namespace f4m_142710310

// @f4 0x142710310
// BSScript::Internal::NativeFunctionStub::Call   bsscriptutilities.cpp:1042
namespace f4m_142710320 {
// src: PC_PDB_2019 0x142710320
// BSScript::Internal::NativeFunctionStub::Call

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* QString() const throw();

    void* m_data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T const& aFunctor) throw()
        : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const {}

    T m_functor;
    BSFixedString m_msg;
};

} // namespace Internal

class Variable {
public:
    Variable() throw() {}

    union {
        struct {
            unsigned int type;
            unsigned int reserved;
        };
        unsigned __int64 q0;
    };
    unsigned __int64 q1;

private:
    void Assign(Variable const& arOther) throw();
    friend struct VariableAccess;
};

class ErrorLogger {
public:
    enum Severity : unsigned int {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

private:
    void PostCachedError(ICachedErrorMessage const& aMsg, Severity aSeverity) throw();
    friend struct ErrorLoggerAccess;
};

struct VariableAccess {
    static void assign(Variable& arDest, Variable const& arSource) throw() {
        arDest.Assign(arSource);
    }
};

struct ErrorLoggerAccess {
    static void post(ErrorLogger& aLogger,
                     ICachedErrorMessage const& aMsg,
                     ErrorLogger::Severity aSeverity) throw() {
        aLogger.PostCachedError(aMsg, aSeverity);
    }
};

} // namespace BSScript

int FormatTextBuffer(char* aBuffer, unsigned __int64 aSize, const char* aFormat, ...) throw();

extern __declspec(thread) int32_t etMemContextS;
extern "C" int atexit(void (*aFn)());
extern "C" char QNoneValue_2_destroy_noneVar;

extern "C" {
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
}

struct Stack_142710320 {
    char pad[0x70];
    BSScript::Variable result;
};

struct Stub_142710320 {
    char pad[0x10];
    BSFixedString sName;
};

struct ContextGuard {
    uint32_t prev;
    ContextGuard() throw() : prev(etMemContextS) { etMemContextS = 0x12; }
    ~ContextGuard() throw() { etMemContextS = prev; }
};

int Internal_NativeFunctionStub_Call(Stub_142710320* aThis, Stack_142710320*& aStack,
                  BSScript::ErrorLogger* aLogger, void* aVM, bool aInTasklet)
{
    ContextGuard guard;

    const char* name = aThis->sName.QString();

    char errorText[0x400];
    FormatTextBuffer(errorText, 0x400, "error: Unbound native function \"%s\" called", name);

    {
        BSScript::Internal::CachedErrorMessageImpl<char*> msg(errorText);
        BSScript::ErrorLoggerAccess::post(*aLogger, msg, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        *(unsigned __int64*)&DAT_145a69250 = 0;
        *(unsigned int*)&DAT_145a69250 = 0;
        *(unsigned __int64*)((char*)&DAT_145a69250 + 8) = 0;
        atexit((void (*)())&QNoneValue_2_destroy_noneVar);
    }

    BSScript::VariableAccess::assign(aStack->result, DAT_145a69250);
    return 0;
}
}   // namespace f4m_142710320

// @f4 0x142710440
// BSScript::Internal::NativeFunctionStub::GetSourceFilename   bsscriptutilities.cpp:1063
namespace f4m_142710450 {
extern char sNativeFileNameC_f;

class BGSProcedureRangeExecState
{
public:
    const void* Internal_NativeFunctionStub_GetSourceFilename() const;
};

const void* BGSProcedureRangeExecState::Internal_NativeFunctionStub_GetSourceFilename() const
{
    return &sNativeFileNameC_f;
}
}   // namespace f4m_142710450

// @f4 0x142710450
// BSScript::Internal::NativeFunctionStub::TranslateIPToLineNumber   bsscriptutilities.cpp:1069
namespace f4m_142710460 {
// Clears the result and returns false.
bool Internal_NativeFunctionStub_TranslateIPToLineNumber(void* unk1, void* unk2, float* result)
{
    *result = 0.0f;
    return false;
}
}   // namespace f4m_142710460

// @f4 0x142710550
// BSScript::Internal::NativeFunctionStub::CanBeCalledFromTasklets   bsscriptutilities.cpp:1087
namespace f4m_142710560 {
// src: RTTI (these are slots of BSScript::Internal::NativeFunctionStub). Stand-in
// for the wider part of that object, which holds a flag byte at offset 0x41.
struct NativeFunctionStubFlags {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t unk3a;
    uint32_t unk3c;
    uint8_t unk40;
    uint8_t flag41;
};

// Returns the flag byte at offset 0x41.
uint8_t Internal_NativeFunctionStub_CanBeCalledFromTasklets(NativeFunctionStubFlags* self)
{
    return self->flag41;
}
}   // namespace f4m_142710560

// @f4 0x142710560
// BSScript::Internal::NativeFunctionStub::SetCallableFromTasklets   bsscriptutilities.cpp:1091
namespace f4m_142710570 {
// Writes the byte field at offset 0x41.
// src: reasoned name (field setter)

void Internal_NativeFunctionStub_SetCallableFromTasklets(void* self, char value)
{
    *reinterpret_cast<char*>(static_cast<char*>(self) + 0x41) = value;
}
}   // namespace f4m_142710570

// @f4 0x142710570
// BSScript::TypeAsString   bsscriptutilities.cpp:1115
namespace f4m_142710580 {
class BSFixedString {
    const char *text;

  public:
    BSFixedString &operator=(const BSFixedString &);
    BSFixedString &operator=(const char *);
    const char *QString() const;
};

namespace BSScript {
class ObjectTypeInfo {
  public:
    char header[0x10];
    BSFixedString name;
};
class StructTypeInfo {
  public:
    char header[0x10];
    BSFixedString name;
};
class TypeInfo {
  public:
    enum RawType {
        None,
        Object,
        String,
        Integer,
        Float,
        Bool,
        Var,
        Struct,
        ObjectArray = 11,
        StringArray,
        IntegerArray,
        FloatArray,
        BoolArray,
        VarArray,
        StructArray
    };
    RawType GetRawType() const;
    ObjectTypeInfo *GetObjectTypeInfo() const;
    ObjectTypeInfo *GetArrayObjectTypeInfo() const;
    StructTypeInfo *GetStructTypeInfo() const;
    StructTypeInfo *GetArrayStructTypeInfo() const;
};
bool TypeAsString(const TypeInfo &, BSFixedString &);
} // namespace BSScript
extern int BSsprintf_f(char *, unsigned __int64, const char *, ...);
extern BSFixedString sBadTypeC_f;
extern BSFixedString sNoneTypeC_f;
extern BSFixedString sStringTypeC_f;
extern BSFixedString sStringArrayTypeC_f;
extern BSFixedString sIntTypeC_f;
extern BSFixedString sIntArrayTypeC_f;
extern BSFixedString sFloatTypeC_f;
extern BSFixedString sFloatArrayTypeC_f;
extern BSFixedString sBoolTypeC_f;
extern BSFixedString sBoolArrayTypeC_f;
extern BSFixedString sVarTypeC_f;
extern BSFixedString sVarArrayTypeC_f;

// src: PC_PDB_2019 0x142710580
bool BSScript::TypeAsString(const TypeInfo &akTypeInfo, BSFixedString &arsTypeAsString) {
    bool success = true;
    switch (akTypeInfo.GetRawType()) {
    case TypeInfo::None:
        arsTypeAsString = sNoneTypeC_f;
        break;
    case TypeInfo::String:
        arsTypeAsString = sStringTypeC_f;
        break;
    case TypeInfo::StringArray:
        arsTypeAsString = sStringArrayTypeC_f;
        break;
    case TypeInfo::Integer:
        arsTypeAsString = sIntTypeC_f;
        break;
    case TypeInfo::IntegerArray:
        arsTypeAsString = sIntArrayTypeC_f;
        break;
    case TypeInfo::Float:
        arsTypeAsString = sFloatTypeC_f;
        break;
    case TypeInfo::FloatArray:
        arsTypeAsString = sFloatArrayTypeC_f;
        break;
    case TypeInfo::Bool:
        arsTypeAsString = sBoolTypeC_f;
        break;
    case TypeInfo::BoolArray:
        arsTypeAsString = sBoolArrayTypeC_f;
        break;
    case TypeInfo::Var:
        arsTypeAsString = sVarTypeC_f;
        break;
    case TypeInfo::VarArray:
        arsTypeAsString = sVarArrayTypeC_f;
        break;
    case TypeInfo::Object: {
        ObjectTypeInfo *info = akTypeInfo.GetObjectTypeInfo();
        if (info) {
            arsTypeAsString = info->name;
        } else {
            arsTypeAsString = sBadTypeC_f;
        }
        break;
    }
    case TypeInfo::ObjectArray: {
        ObjectTypeInfo *info = akTypeInfo.GetArrayObjectTypeInfo();
        if (info) {
            char sarrayType[1024];
            BSsprintf_f(sarrayType, sizeof(sarrayType), "%s%s", info->name.QString(), "[]");
            arsTypeAsString = sarrayType;
        } else {
            arsTypeAsString = sBadTypeC_f;
        }
        break;
    }
    case TypeInfo::Struct: {
        StructTypeInfo *info = akTypeInfo.GetStructTypeInfo();
        if (info) {
            arsTypeAsString = info->name;
        } else {
            arsTypeAsString = sBadTypeC_f;
        }
        break;
    }
    case TypeInfo::StructArray: {
        StructTypeInfo *info = akTypeInfo.GetArrayStructTypeInfo();
        if (info) {
            char sarrayType[1024];
            BSsprintf_f(sarrayType, sizeof(sarrayType), "%s%s", info->name.QString(), "[]");
            arsTypeAsString = sarrayType;
        } else {
            arsTypeAsString = sBadTypeC_f;
        }
        break;
    }
    default:
        arsTypeAsString = sBadTypeC_f;
        success = false;
    }
    return success;
}
}   // namespace f4m_142710580

// @f4 0x142710a50
// BSScript::StringIsArrayType   bsscriptutilities.cpp:1285
namespace f4m_142710a60 {
namespace BSScript
{
	class BSFixedString;
}

class MemoryManager
{
public:
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
};

void MemoryManager_AutoScrapBuffer_ctor(MemoryManager::AutoScrapBuffer* buffer, size_t size, unsigned int alignment);
void MemoryManager_AutoScrapBuffer_dtor(MemoryManager::AutoScrapBuffer* buffer);
void BSFixedString_op_shift_left(BSScript::BSFixedString* string, const char* text);

namespace BSScript
{
	// Splits "Element[]" into its element type and reports whether asType is an array type.
	char StringIsArrayType(const char* asType, BSFixedString* asElementType)  // src: PDB 1.10.155
	{
		size_t len = strlen(asType);
		if (len <= 2 || asType[len - 2] != '[' || asType[len - 1] != ']')
			return 0;

		MemoryManager::AutoScrapBuffer buffer;
		MemoryManager_AutoScrapBuffer_ctor(&buffer, len, 8u);
		char* pPtr = static_cast<char*>(buffer.pPtr);
		size_t count = len - 2;
		strncpy_s(pPtr, count + 1, asType, count);
		pPtr[len - 2] = 0;
		BSFixedString_op_shift_left(asElementType, pPtr);
		MemoryManager_AutoScrapBuffer_dtor(&buffer);
		return 1;
	}
}
}   // namespace f4m_142710a60

// @f4 0x142710b10
// BSScript::StringIsStructType   bsscriptutilities.cpp:1304
namespace f4m_142710b20 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

bool BSScript_StringIsStructType(const char* text, BSFixedString* out)
{
    const char* separator = strchr(text, '#');
    if (separator && separator != text)
    {
        char buffer[1024];
        size_t length = separator - text;
        strncpy_s(buffer, length + 1, text, length);
        *out = buffer;
        return true;
    }
    return false;
}
}   // namespace f4m_142710b20

// @f4 0x142710b90
// BSScript::MakeFullyQualifiedStructName   bsscriptutilities.cpp:1321
namespace f4m_142710ba0 {
extern unsigned char QEmptyString_2_destroy_empty_2[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
void BSsprintf_f(__int64, __int64, const char*, __int64, __int64);
void MemoryManager_AutoScrapBuffer_ctor(__int64, __int64, int);
void MemoryManager_AutoScrapBuffer_dtor(__int64);
void BSFixedString_ctor(__int64, __int64);
__int64 BSFixedString_ctor_3(__int64, __int64);
void BSFixedString_op_shift_left(__int64, __int64);
extern "C" int atexit(void(*)());

__int64 BSScript_MakeFullyQualifiedStructName(__int64 a0, __int64 a1, __int64 a2)
{
    const char* s1 = (const char*)a1;
    const char* s2 = (const char*)a2;
    unsigned int v1006 = (unsigned int)DAT_1458d4178;
    unsigned char t1 = (unsigned char)((unsigned char)v1006 & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        unsigned int v1010 = (unsigned int)(v1006 | (unsigned int)1);
        DAT_1458d4178 = (int)v1010;
        BSFixedString_ctor((__int64)DAT_1458d4170, (__int64)DAT_142c4bb83);
        atexit((void(*)())(uintptr_t)QEmptyString_2_destroy_empty_2);
    }
    BSFixedString_ctor_3(a0, (__int64)DAT_1458d4170);
    if (s1 != 0 && *s1 != 0 && s2 != 0 && *s2 != 0) {
        __int64 n1 = (__int64)strlen(s1);
        __int64 n2 = (__int64)strlen(s2);
        __int64 sumMinus2 = n1 + n2 - 2;
        __int64 size = sumMinus2 + 4;
        __int64 v_lh0;
        MemoryManager_AutoScrapBuffer_ctor((__int64)&v_lh0, size, 8);
        __int64 v1074 = v_lh0;
        BSsprintf_f(v1074, size, "%s#%s", a1, a2);
        BSFixedString_op_shift_left(a0, v1074);
        MemoryManager_AutoScrapBuffer_dtor((__int64)&v_lh0);
    }
    return a0;
}
}   // namespace f4m_142710ba0

// @f4 0x142710cb0
// BSScript::IsTypeOrParentType   bsscriptutilities.cpp:1337
namespace f4m_142710cc0 {
struct RefNode {
    virtual ~RefNode();
    long refCount;
    void* target;
    RefNode* next;
};

struct RefOwner {
    void* key;
};

struct RefHolder {
    void* reserved;
    RefNode* head;
};

// FindRefCountedOwner: walks a refcounted node chain looking for the owner key.
// src: reasoned name from the refcounted chain and key comparison.
bool FindRefCountedOwner(RefOwner* owner, RefHolder* holder)
{
    bool matched = false;
    RefNode* node = holder->head;
    if (node != nullptr) {
        _InterlockedIncrement(&node->refCount);
        while (node != nullptr) {
            if (matched) {
                if (node != nullptr && _InterlockedDecrement(&node->refCount) == 0)
                    delete node;
                break;
            }

            void* key = owner->key;
            matched = (node->target == key);
            RefNode* next = node->next;
            if (next != node) {
                RefNode* old = node;
                node = next;
                if (node != nullptr)
                    _InterlockedIncrement(&node->refCount);
                if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
                    delete old;
            }
        }
    }
    return matched;
}
}   // namespace f4m_142710cc0

// @f4 0x142710d60
// BSScript::Internal::`anonymous namespace'::AddVarToStringTable   bsscriptutilities.cpp:29
namespace f4m_142710d70 {
struct MapEntry_1427150d0;

struct FixedStringHandle_142710d70
{
    uint64_t unk00;
};

void Internal_WritableStringTable_AddToStringTable(void* target, FixedStringHandle_142710d70* source);
void BSFixedString_ctor_2(void*);
void BSScript_TypeAsString(void* target, FixedStringHandle_142710d70* value);
void BSFixedString_dtor(MapEntry_1427150d0*);

void BSScript_Internal_AddVarToStringTable(void* target, FixedStringHandle_142710d70* source, void* secondary)
{
    FixedStringHandle_142710d70 value;
    Internal_WritableStringTable_AddToStringTable(target, source);
    BSFixedString_ctor_2((void*)&value);
    BSScript_TypeAsString(secondary, &value);
    Internal_WritableStringTable_AddToStringTable(target, &value);
    BSFixedString_dtor((MapEntry_1427150d0*)&value);
}
}   // namespace f4m_142710d70

// @f4 0x142710dc0
// BSScript::Internal::`anonymous namespace'::WriteVarType   bsscriptutilities.cpp:45
namespace f4m_142710dd0 {
extern "C" bool Internal_WritableStringTable_WriteString(void* a, void* b, void* c);
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" void BSScript_TypeAsString(void* self, void* str);
extern "C" void BSFixedString_dtor(void* self);

struct BSFixedString_142710dd0 {
    void* data;
};

extern "C" bool BSScript_Internal_WriteVarType(void* a, void* b, void* c, void* d)
{
    bool first = Internal_WritableStringTable_WriteString(d, a, b);
    BSFixedString_142710dd0 str;
    BSFixedString_ctor_2(&str);
    BSScript_TypeAsString(c, &str);
    bool result;
    if (first && Internal_WritableStringTable_WriteString(d, a, &str)) {
        result = true;
    } else {
        result = false;
    }
    BSFixedString_dtor(&str);
    return result;
}
}   // namespace f4m_142710dd0

// @f4 0x142710e60
// <lambda_b9d7b298c6aca4ae4b8b5eb206b97e8c>::operator()   bsscriptutilities.cpp:677
namespace f4m_142710e70 {
extern "C" int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_14307bad0[];

struct FUN_1426f12f0_Struct
{
    void* unk00;
};

extern "C" void* lambda_b9d7b298_op_call(FUN_1426f12f0_Struct* self, void* param_rdx)
{
    char buffer[0x400];
    void* name = BSFixedString_QString(self->unk00);
    BSsprintf_f(buffer, 0x400, DAT_14307bad0, name);
    return BSFixedString_op_shift_left(param_rdx, buffer);
}
}   // namespace f4m_142710e70

// @f4 0x142710ec0
// <lambda_4b21981f771aaa593772e757d4e205b7>::operator()   bsscriptutilities.cpp:688
namespace f4m_142710ed0 {
struct Holder_142710ed0 {
    void** table;
};
void** BSScript_ObjectTypeInfo_GetVariable(void* table, void** out, void* key, bool flag);

// True when the lookup of key yields the expected value.
bool lambda_4b21981f_op_call(Holder_142710ed0* holder, void* key, void** expected)
{
    void* table = *holder->table;
    void* found;
    return *expected == *BSScript_ObjectTypeInfo_GetVariable(table, &found, key, true);
}
}   // namespace f4m_142710ed0

// @f4 0x142711110
// <lambda_03f6be1707c4dadc1e6a4f21830461d0>::operator()   bsscriptutilities.cpp:728
namespace f4m_142711120 {
extern "C" int BSsprintf_f(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_14307bb30[];

struct FUN_1426f12f0_Struct
{
    void* unk00;
};

extern "C" void* lambda_03f6be17_op_call(FUN_1426f12f0_Struct* self, void* param_rdx)
{
    char buffer[0x400];
    void* name = BSFixedString_QString(self->unk00);
    BSsprintf_f(buffer, 0x400, DAT_14307bb30, name);
    return BSFixedString_op_shift_left(param_rdx, buffer);
}
}   // namespace f4m_142711120

// @f4 0x142711170
// <lambda_32c3ff86649bb0c7fd35fc2d3fc22be3>::operator()   bsscriptutilities.cpp:739
namespace f4m_142711180 {
// addr: 0x142711180
// src: reasoned name -- virtual dispatch helper followed by a first-word comparison

void* BSScript_StructTypeInfo_GetVariable(void* fn, void* out, void* arg2, bool flag);

struct Obj_142711180 { void* vtable; };
struct VT_142711180 { void* fn0; };

bool lambda_32c3ff86_op_call(Obj_142711180* obj, void* arg2, const void** arg3)
{
    void* fn = ((VT_142711180*)obj->vtable)->fn0;
    void* local;
    void* result = BSScript_StructTypeInfo_GetVariable(fn, &local, arg2, true);
    return *arg3 == *(const void**)result;
}
}   // namespace f4m_142711180

// @f4 0x1427113f0
// <lambda_7c11f344ebd99a45ac3aa48b25bd7c6b>::operator()   bsscriptutilities.cpp:801
namespace f4m_142711400 {
// src: PC_PDB_2019 0x142711400
// Adds the name to the string table, builds a type-name string in a
// temporary, adds that too, then releases the temporary.

struct ScriptStringTemp {
    void* data;

};

void* Internal_WritableStringTable_AddToStringTable(void* table, const void* name);
void BSFixedString_ctor_2(ScriptStringTemp* self);
void BSFixedString_dtor(ScriptStringTemp* self);
void BSScript_TypeAsString(const void* type, ScriptStringTemp* out);

int lambda_7c11f344_op_call(void* self, const void* asName, const void* akType, const void* formal)
{
    void* table = *(void**)self;
    const void* type = akType;
    Internal_WritableStringTable_AddToStringTable(table, asName);
    ScriptStringTemp tmp;
    BSFixedString_ctor_2(&tmp);
    BSScript_TypeAsString(type, &tmp);
    Internal_WritableStringTable_AddToStringTable(table, &tmp);
    BSFixedString_dtor(&tmp);
    return 1;
}
}   // namespace f4m_142711400

// @f4 0x142711460
// <lambda_8e604b273dbc34aa327c5fd7664a9bf5>::operator()   bsscriptutilities.cpp:828
namespace f4m_142711470 {
class BSFixedString {
    const void* entry;
};

namespace BSScript {
class StringTable;
class TypeInfo;
}

extern void Internal_WritableStringTable_AddToStringTable(BSScript::StringTable* table, const BSFixedString& name);
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string);
extern bool BSScript_TypeAsString(const BSScript::TypeInfo& type, BSFixedString& name);
extern void BSFixedString_dtor(BSFixedString* string);

// src: Reasoned from interning a name and its script type name in the same table.
int CollectScriptTypeStrings(BSScript::StringTable* const& table, const BSFixedString& name,
                             const BSScript::TypeInfo& type) {
    BSScript::StringTable* const strings = table;
    Internal_WritableStringTable_AddToStringTable(strings, name);

    BSFixedString typeName;
    BSFixedString_ctor_2(&typeName);
    BSScript_TypeAsString(type, typeName);
    Internal_WritableStringTable_AddToStringTable(strings, typeName);
    BSFixedString_dtor(&typeName);

    return 1;
}
}   // namespace f4m_142711470

// @f4 0x142711720
// <lambda_70ad86ec2f799eff528bcdb1c8d167f9>::operator()   bsscriptutilities.cpp:922
namespace f4m_142711730 {
uint64_t BSScript_ObjectTypeInfo_GetVariable(uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t lambda_70ad86ec_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    BSScript_ObjectTypeInfo_GetVariable(value2, arg2, arg3, 1);
    return arg2;
}
}   // namespace f4m_142711730

// @f4 0x142711910
// <lambda_3074a605494485a85aab1149d9707d0a>::operator()   bsscriptutilities.cpp:958
namespace f4m_142711920 {
void BSScript_StructTypeInfo_GetVariable(void* target, void* result, void* argument, bool flag);

// Calls BSScript_StructTypeInfo_GetVariable on the object behind the holder with the flag set, returning the result.
void* lambda_3074a605_op_call(void*** holder, void* result, void* argument)
{
    BSScript_StructTypeInfo_GetVariable(**holder, result, argument, true);
    return result;
}
}   // namespace f4m_142711920

// @f4 0x142711960
// <lambda_63002ed5d3307afd072cc64e8bdbfd3e>::operator()   bsscriptutilities.cpp:135
namespace f4m_142711970 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* str);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void* BSFixedString_QString(void* p);

struct Holder {
    void* a;
    uint8_t* b;
    void* c;
    void* d;
    void lambda_63002ed5_op_call(BSFixedString* str);
};

void Holder::lambda_63002ed5_op_call(BSFixedString* __restrict str)
{
    auto t1 = this->d;
    void* x = BSFixedString_QString(t1);
    void* y = BSFixedString_QString(this->c);
    char buf[0x400];
    void* z = BSFixedString_QString(this->a);
    const char* kind = (*this->b != 0) ? "struct" : "script";
    FormatTextBuffer(buf, 0x400, "Type of variable %s on %s %s, which is %s, doesn't match the type loaded in the actual object. This variable will be skipped.", z, kind, y, x);
    *str = buf;
}
}   // namespace f4m_142711970

// @f4 0x142711a30
// <lambda_9a47f5ff7c66bf2cb93e09073acc8348>::operator()   bsscriptutilities.cpp:151
namespace f4m_142711a40 {
class BSFixedString;
int BSsprintf(char *, unsigned __int64, char const *, ...);
void lambda_9a47f5ff_op_call(uint64_t *a1,uint8_t *a2);
class BSFixedString {
public:
    char const * QString() const;
};

uint8_t * BSFixedString_op_shift_left(uint8_t *, char *);

void lambda_9a47f5ff_op_call(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { char *v; } w_v2;
    char *v3;
    char *v4;
    char s408 [1024];

    v1 = ((char *)(((BSFixedString *)((uint8_t *)a1[3]))->QString()));
    w_v2.v = ((char *)(((BSFixedString *)((uint8_t *)a1[2]))->QString()));
    v3 = ((char *)(((BSFixedString *)((uint8_t *)*a1))->QString()));
    v4 = "script";
    BSsprintf(s408, 0x400, (char const *)("Variable %s on %s %s has an invalid type %s loaded from save. This variable will be skipped."), v3, (*(char *)a1[1] != '\0' ? "struct" : v4), w_v2.v, v1);
    BSFixedString_op_shift_left(a2,s408);
    return;
}
}   // namespace f4m_142711a40

// @f4 0x142711b00
// <lambda_a37fb42c2da9174967d3aa76047bd6c6>::operator()   bsscriptutilities.cpp:167
namespace f4m_142711b10 {
// src: PC_PDB_2019 0x142711b10
// <lambda_a37fb42c2da9174967d3aa76047bd6c6>::operator()

int BSsprintf_f(char* buffer, size_t count, const char* format, ...);
void* BSFixedString_op_shift_left(void* fixedString, const char* str);
const char* BSFixedString_QString(const void* fixedString);

struct lambda_a37fb42c2da9174967d3aa76047bd6c6
{
    const void* varName;
    const bool* isStruct;
    const void* ownerName;

    void operator()(void* arsError) const;
};

void lambda_a37fb42c2da9174967d3aa76047bd6c6::operator()(void* arsError) const
{
    char serror[1024];

    const char* ownerString = BSFixedString_QString(ownerName);
    const char* varString = BSFixedString_QString(varName);
    BSsprintf_f(serror, sizeof(serror),
                  "Variable %s on %s %s loaded from save not found within the actual object. This variable will be skipped.",
                  varString,
                  *isStruct ? "struct" : "script",
                  ownerString);
    BSFixedString_op_shift_left(arsError, serror);
}
}   // namespace f4m_142711b10

// @f4 0x142711bb0
// <lambda_a3f8a9556727149a929f3e584d5f20f1>::operator()   bsscriptutilities.cpp:135
namespace f4m_142711bc0 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* str);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void* BSFixedString_QString(void* p);

struct Holder {
    void* a;
    uint8_t* b;
    void* c;
    void* d;
    void lambda_a3f8a955_op_call(BSFixedString* str);
};

void Holder::lambda_a3f8a955_op_call(BSFixedString* __restrict str)
{
    auto t1 = this->d;
    void* x = BSFixedString_QString(t1);
    void* y = BSFixedString_QString(this->c);
    char buf[0x400];
    void* z = BSFixedString_QString(this->a);
    const char* kind = (*this->b != 0) ? "struct" : "script";
    FormatTextBuffer(buf, 0x400, "Type of variable %s on %s %s, which is %s, doesn't match the type loaded in the actual object. This variable will be skipped.", z, kind, y, x);
    *str = buf;
}
}   // namespace f4m_142711bc0

// @f4 0x142711c80
// <lambda_ade2ac68c4df15c8b4fa64ac167fc9aa>::operator()   bsscriptutilities.cpp:151
namespace f4m_142711c90 {
class BSFixedString;
int BSsprintf(char *, unsigned __int64, char const *, ...);
void lambda_ade2ac68_op_call(uint64_t *a1,uint8_t *a2);
class BSFixedString {
public:
    char const * QString() const;
};

uint8_t * BSFixedString_op_shift_left(uint8_t *, char *);

void lambda_ade2ac68_op_call(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { char *v; } w_v2;
    char *v3;
    char *v4;
    char s408 [1024];

    v1 = ((char *)(((BSFixedString *)((uint8_t *)a1[3]))->QString()));
    w_v2.v = ((char *)(((BSFixedString *)((uint8_t *)a1[2]))->QString()));
    v3 = ((char *)(((BSFixedString *)((uint8_t *)*a1))->QString()));
    v4 = "script";
    BSsprintf(s408, 0x400, (char const *)("Variable %s on %s %s has an invalid type %s loaded from save. This variable will be skipped."), v3, (*(char *)a1[1] != '\0' ? "struct" : v4), w_v2.v, v1);
    BSFixedString_op_shift_left(a2,s408);
    return;
}
}   // namespace f4m_142711c90

// @f4 0x142711d50
// <lambda_50d9a6d427b61527c6e9ac9590e6235d>::operator()   bsscriptutilities.cpp:167
namespace f4m_142711d60 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_14307bd20[]; // "%s %s %s"-style format

const char* BSFixedString_QString(void* str);                   // the text of a fixed string
void        BSFixedString_op_shift_left(void* str, const char* text); // sets a fixed string

// src: reasoned (a script type description)
struct TypeInfo_142711d60
{
    void lambda_50d9a6d4_op_call(void* out) const;

    void*       name;     // 0x00
    const bool* isStruct; // 0x08
    void*       owner;    // 0x10
};

// Formats "<name> <script|struct> <owner>" into the output string.
void TypeInfo_142711d60::lambda_50d9a6d4_op_call(void* out) const
{
    const char* ownerName = BSFixedString_QString(owner);
    const char* typeName = BSFixedString_QString(name);
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307bd20, typeName, *isStruct ? "struct" : "script", ownerName);
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142711d60

// @f4 0x142711e00
// <lambda_c8ed4544199c542435fde7aca0cda427>::operator()   bsscriptutilities.cpp:69
namespace f4m_142711e10 {
// src: RTTI (BSFixedString), only the pointer is needed here
struct BSFixedString
{
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// A scrap-heap BSTArray of strings: allocator pointer, then data, capacity and size.
struct BSScrapStringArray
{
    void* allocator;        // 00
    BSFixedString* data;    // 08
    uint32_t capacity;      // 10
    uint32_t capacityPad;   // 14
    uint32_t size;          // 18
};

const BSFixedString& BSFixedString_QEmptyString();                                     // the shared empty string
inline bool IsEmptyAt(const BSFixedString* data, uint32_t index)
{
    return data[index] == BSFixedString_QEmptyString();
}

void BSFixedString_op_assign(BSFixedString* dest, const BSFixedString& source);      // BSFixedString::operator=

namespace BSContainer
{
    // src: modding community (CommonLibF4 BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Fills one still-empty slot of a string array that starts at a base index; the result
// says whether the slot was in range and empty.  src: reasoned name
struct FillEmptyStringSlotFunctor
{
    bool* ok;                       // 00
    const uint32_t* baseIndex;      // 08
    BSScrapStringArray* strings;    // 10

    BSContainer::ForEachResult operator()(const BSFixedString& value, uint32_t index) const;
};

BSContainer::ForEachResult FillEmptyStringSlotFunctor::operator()(const BSFixedString& value, uint32_t index) const
{
    *ok = index >= *baseIndex;
    if (*ok)
    {
        index -= *baseIndex;
        *ok = index < strings->size && IsEmptyAt(strings->data, index);
        if (*ok)
            BSFixedString_op_assign(&strings->data[index], value);
    }
    return *ok ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_142711e10

// @f4 0x142711fb0
// <lambda_d2d5ece542a1c304a444a470c969396c>::operator()   bsscriptutilities.cpp:69
namespace f4m_142711fc0 {
class BSFixedString;
int lambda_d2d5ece5_op_call(uint64_t *a1,uint8_t *a2,uint32_t a3);
class BSFixedString {
public:
    static BSFixedString const & QEmptyString();
};

uint8_t * BSFixedString_op_assign(uint8_t *, uint8_t *);

int lambda_d2d5ece5_op_call(uint64_t *a1,uint8_t *a2,uint32_t a3)
{
    int64_t v1;
    uint8_t *v2;
    uint32_t v3;

    *(bool *)*a1 = a3 >= *(uint32_t *)a1[1];
    if (*(char *)*a1 == '\0') goto LAB_14271204a;
    a3 = a3 - *(int *)a1[1];
    if (a3 < *(uint32_t *)(a1[2] + 0x18)) {
        v1 = *(int64_t *)(a1[2] + 8);
        v2 = ((uint8_t *)&(BSFixedString::QEmptyString()));
        if (*(int64_t *)(v1 + (uint64_t)a3 * 8) != *(int64_t *)v2) goto LAB_142712022;
        v3 = 1;
    }
    else {
LAB_142712022:
        v3 = 0;
    }
    *(uint8_t *)*a1 = v3;
    if (*(char *)*a1 != '\0') {
        BSFixedString_op_assign((uint8_t *)(*(int64_t *)(a1[2] + 8) + (uint64_t)a3 * 8),a2);
    }
LAB_14271204a:
    return *(char *)*a1 != '\0';
}
}   // namespace f4m_142711fc0

// @f4 0x142712090
// <lambda_8ff2bca491e60d2d2184e20189ebdc60>::operator()   bsscriptutilities.cpp:85
namespace f4m_1427120a0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    void* p;
};

BSFixedString_FUN_141b41e60* BSFixedString_ctor_2(BSFixedString_FUN_141b41e60* s) throw();

class Name_1427120a0 : public BSFixedString_FUN_141b41e60
{
public:
    Name_1427120a0() throw() { BSFixedString_ctor_2(this); }
};

struct Info_1427120a0 { void* b; };

struct Lookup_1427120a0
{
    bool Internal_WritableStringTable_WriteString(void* key, const BSFixedString_FUN_141b41e60& name) throw();
};

struct Source_1427120a0
{
    void BSScript_StructTypeInfo_GetVariable(Info_1427120a0* out, const BSFixedString_FUN_141b41e60& name, bool flag) throw();
};

struct Holder_1427120a0 { Source_1427120a0* source; };

void BSScript_TypeAsString(Info_1427120a0* info, BSFixedString_FUN_141b41e60* out) throw();

class Functor_1427120a0
{
public:
    bool lambda_8ff2bca4_op_call(const BSFixedString_FUN_141b41e60& name);

    bool* result;               // 0x00
    void* key;                  // 0x08
    Holder_1427120a0** holder;  // 0x10
    Lookup_1427120a0* lookup;   // 0x18
};

bool Functor_1427120a0::lambda_8ff2bca4_op_call(const BSFixedString_FUN_141b41e60& name)
{
    Info_1427120a0 info;
    (*holder)->source->BSScript_StructTypeInfo_GetVariable(&info, name, true);
    Lookup_1427120a0* l = lookup;
    void* k = key;
    bool ok;
    {
        bool found = l->Internal_WritableStringTable_WriteString(k, name);
        Name_1427120a0 tmp;
        BSScript_TypeAsString(&info, &tmp);
        if (found && l->Internal_WritableStringTable_WriteString(k, tmp))
            ok = true;
        else
            ok = false;
    }
    *result = ok;
    return *result != 0;
}
}   // namespace f4m_1427120a0

// @f4 0x142712160
// <lambda_eda8ee2808138dbe92d732277d4391bf>::operator()   bsscriptstructtypeinfo.h:132
namespace f4m_142712170 {
class BSFixedString;
void BSFixedString_ctor_2(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString() throw() { BSFixedString_ctor_2(this); }
    ~BSFixedString() throw();

    void* data;
};

struct Writer;
void Internal_WritableStringTable_AddToStringTable(Writer* writer, const BSFixedString* text) throw();

// The type of a script variable.
struct VariableType {
    uint64_t storage[3];
};

void BSScript_TypeAsString(VariableType* type, BSFixedString* name) throw();

// One variable of a script type.
struct VariableInfo {
    uint64_t unk00;
    uint64_t unk08;
    VariableType type;
};

struct ScriptType {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VariableInfo* variables;
    uint64_t unk28;
    uint32_t variableCount;
};

// Writes each variable's name followed by the name of its type.
struct WriteVariableFunctor {
    uint32_t lambda_eda8ee28_op_call(const BSFixedString& name, uint32_t index) throw();

    ScriptType* type;
    Writer** writer;
};

uint32_t WriteVariableFunctor::lambda_eda8ee28_op_call(const BSFixedString& name, uint32_t index) throw()
{
    if (index < type->variableCount) {
        VariableInfo* variables = type->variables;
        Writer* output = *writer;
        Internal_WritableStringTable_AddToStringTable(output, &name);
        BSFixedString typeName;
        BSScript_TypeAsString(&variables[index].type, &typeName);
        Internal_WritableStringTable_AddToStringTable(output, &typeName);
    }
    return 1;
}
}   // namespace f4m_142712170

// @f4 0x1427121e0
// BSTArray<unsigned int,BSScrapArrayAllocator>::AppendTo<unsigned int,BSTObjectArenaScrapAlloc,32>   bstarray.inl:238
namespace f4m_1427121f0 {
// src: PC_PDB_2019 0x1427121f0
// BSTArray<unsigned int,BSScrapArrayAllocator>::AppendTo<unsigned int,BSTObjectArenaScrapAlloc,32>
// (BSScript/BSScriptUtilities.cpp)

class ScrapHeap;

struct BSTObjectArenaScrapAlloc {
    ScrapHeap* pScrapHeap;
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T aData[PageSize];
        Page* pNext;
        Page() : pNext(0) {}
    };

    Page* NewPage()
    {
        Page* reuse = pAvail;
        void* mem = reuse;
        if (reuse) {
            pAvail = reuse->pNext;
        } else {
            mem = this->Allocate(sizeof(Page));
        }
        Page* page = mem ? new (mem) Page : 0;
        if (page) {
            *ppTail = page;
            ppTail = &page->pNext;
        }
        return page;
    }

    T* AddItem();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <class T, class Alloc, unsigned int PageSize>
T* BSTObjectArena<T, Alloc, PageSize>::AddItem()
{
    if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr) + sizeof(T) * PageSize) {
        Page* page = NewPage();
        pCurr = page;
        pCurrAddPos = reinterpret_cast<char*>(page);
        if (!pCurrHeadPos) {
            pCurrHeadPos = reinterpret_cast<char*>(page);
        }
    }
    T* slot = reinterpret_cast<T*>(pCurrAddPos);
    ++Size;
    pCurrAddPos += sizeof(T);
    return slot;
}

template <class T>
struct BSTArrayConstIterator {
    const T* pCurr;
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurr != rhs.pCurr; }
    void operator++() { ++pCurr; }
    const T& operator*() const { return *pCurr; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class T2, class Alloc2, unsigned int N>
    bool AppendTo(BSTObjectArena<T2, Alloc2, N>& arDestObjectArena) const;
    const T* begin() const { if (!size) return 0; return static_cast<const T*>(this->data); }
    const T* end() const { if (!size) return 0; return static_cast<const T*>(this->data) + size; }

};

template <class T, class Allocator>
template <class T2, class Alloc2, unsigned int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<T2, Alloc2, N>& arDestObjectArena) const
{
    BSTArrayConstIterator<T> it = { begin() };
    const T* last = end();
    for (; it.pCurr != last; ++it) {
        T2* slot = arDestObjectArena.AddItem();
        if (slot) {
            *slot = *it;
        }
    }
    return true;
}

template bool BSTArray<unsigned int, BSScrapArrayAllocator>::AppendTo<unsigned int, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace f4m_1427121f0

// @f4 0x142712400
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1505
namespace f4m_142712410 {
int lambda_0a851708_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_2(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_0a851708_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_142712410

// @f4 0x1427124a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1505
namespace f4m_142712550 {
int lambda_7a04f86c_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_3(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_7a04f86c_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_142712550

// @f4 0x142712540
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1505
namespace f4m_1427124b0 {
extern "C" uint32_t lambda_c8ed4544_op_call(void* visitor, const uint64_t* key, uint32_t val);
struct _1427124b0_Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    _1427124b0_Entry* next;
};

struct _1427124b0_Iter {
    _1427124b0_Entry* cur;
    _1427124b0_Entry* end;

    _1427124b0_Iter(_1427124b0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427124b0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427124b0_Entry* entries;

    _1427124b0_Iter Begin() const {
        return _1427124b0_Iter(entries, cap);
    }

    _1427124b0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1427124b0
void _1427124b0_TraverseEntries(_1427124b0_Table* table, void* visitor) {
    _1427124b0_Iter it = table->Begin();
    _1427124b0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_c8ed4544_op_call(visitor, &it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1427124b0

// @f4 0x1427125e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1505
namespace f4m_1427125f0 {
extern "C" uint32_t lambda_d2d5ece5_op_call(void* visitor, const uint64_t* key, uint32_t val);
struct _1427125f0_Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    _1427125f0_Entry* next;
};

struct _1427125f0_Iter {
    _1427125f0_Entry* cur;
    _1427125f0_Entry* end;

    _1427125f0_Iter(_1427125f0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1427125f0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1427125f0_Entry* entries;

    _1427125f0_Iter Begin() const {
        return _1427125f0_Iter(entries, cap);
    }

    _1427125f0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1427125f0
void _1427125f0_TraverseEntries(_1427125f0_Table* table, void* visitor) {
    _1427125f0_Iter it = table->Begin();
    _1427125f0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_d2d5ece5_op_call(visitor, &it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1427125f0

// @f4 0x142712680
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1505
namespace f4m_142712690 {
// BSTScatterTableBase_ForEachImpl
// src: PC_PDB_2019 0x142712690


namespace BSScript {
    class TypeInfo {
    public:
        uint64_t raw;
    };

    bool TypeAsString(const TypeInfo& typeInfo, BSFixedString& outStr);

    namespace Internal {
        class WritableStringTable {
        public:
            void AddToStringTable(const BSFixedString& str);
        };
    }
}

extern "C" {
    void BSFixedString_ctor_2(BSFixedString* self);
    void BSFixedString_dtor(BSFixedString* self);
}

struct PropertyEntry {
    uint64_t pad00[2];
    BSScript::TypeInfo type;
    uint64_t pad18[2];
};

struct ObjectTypeInfo {
    uint64_t pad00[4];
    PropertyEntry* properties;
    uint64_t pad28;
    uint32_t propertyCount;
};

struct StringTableHolder {
    BSScript::Internal::WritableStringTable* table;
};

struct PropertyStringVisitor {
    ObjectTypeInfo* objTypeInfo;
    StringTableHolder* strTblHolder;
};

struct PropertyNameEntry {
    BSFixedString key;
    uint32_t value;
    uint32_t pad0C;
    PropertyNameEntry* next;
};

struct PropertyNameTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    PropertyNameEntry* entries;

    void BSTScatterTableBase_ForEachImpl(PropertyStringVisitor* vis) const;
};

void PropertyNameTable::BSTScatterTableBase_ForEachImpl(PropertyStringVisitor* vis) const
{
    PropertyNameEntry* cur = NULL;
    PropertyNameEntry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    PropertyNameEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        ObjectTypeInfo* ti = vis->objTypeInfo;
        uint32_t idx = cur->value;
        if (idx < ti->propertyCount) {
            PropertyEntry* props = ti->properties;
            BSScript::Internal::WritableStringTable* wt = vis->strTblHolder->table;
            wt->AddToStringTable(cur->key);
            BSFixedString typeName;
            BSFixedString_ctor_2(&typeName);
            BSScript::TypeAsString(props[idx].type, typeName);
            wt->AddToStringTable(typeName);
            BSFixedString_dtor(&typeName);
        }
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_142712690

// @f4 0x1427128d0
// BSScript::StructTypeInfo::ForEachVariable<<lambda_8e604b273dbc34aa327c5fd7664a9bf5> >   bsscriptstructtypeinfo.h:130
namespace f4m_1427128e0 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x40];
    char member[1];  // 40
};
void* BSTScatterTableBase_ForEachImpl(void* member, Pair_1428484b0* pair);

// Calls BSTScatterTableBase_ForEachImpl on the member at +0x40 with the object and argument as a pair.
void* BSScript_StructTypeInfo_ForEachVariable(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl(object->member, &pair);
}
}   // namespace f4m_1427128e0

// @f4 0x142712900
// BSScript::StructTypeInfo::ForEachVariable<<lambda_8e604b273dbc34aa327c5fd7664a9bf5> >   bsscriptstructtypeinfo.h:128
namespace f4m_142712910 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x40];
    char member[1];  // 40
};
void* BSTScatterTableBase_ForEachImpl(void* member, Pair_1428484b0* pair);

// Calls BSTScatterTableBase_ForEachImpl on the member at +0x40 with the object and argument as a pair.
void* BSScript_StructTypeInfo_ForEachVariable_2(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl(object->member, &pair);
}
}   // namespace f4m_142712910

// @f4 0x142712930
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:342
namespace f4m_142712940 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_142712940

// @f4 0x1427129a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:962
namespace f4m_1427129b0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427129b0
{
    virtual ~SharedObject_1427129b0();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427129b0
{
    BSFixedString key;              // 0x00
    SharedObject_1427129b0* value;  // 0x08
    MapEntry_1427129b0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1427129b0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1427129b0* buckets;    // 0x20
};

typedef void (*EntryCallback_1427129b0)(MapEntry_1427129b0* entry, SharedObject_1427129b0** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_2(HashMap_1427129b0* map, EntryCallback_1427129b0 callback, bool freeBuckets)
{
    MapEntry_1427129b0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    SharedObject_1427129b0* object = entry->value;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1427129b0

// @f4 0x142712b60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:962
namespace f4m_142712b70 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* data, void* ptr);

struct Cls_142712b70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem_142712b70 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_142712b70 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSTScatterTableBase_KillTable_3(Cls_142712b70* self, void (*fn)(void*, void*), uint8_t flag)
{
    Elem_142712b70* elem = static_cast<Elem_142712b70*>(self->unk20);
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk10 != nullptr) {
                    fn(elem, &elem->unk08);
                    void* rc = elem->unk08;
                    elem->unk10 = nullptr;
                    if (rc != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_142712b70*>(rc)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(rc);
                            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
                        }
                    }
                    BSFixedString_dtor(elem);
                }
                elem = reinterpret_cast<Elem_142712b70*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_142712b70

// @f4 0x142712c30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_03f6be1707c4dadc1e6a4f21830461d0> >   bsscriptivirtualmachine.h:537
namespace f4m_142712c40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bc28;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bc28;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712c40

// @f4 0x142712cb0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_50d9a6d427b61527c6e9ac9590e6235d> >   bsscriptivirtualmachine.h:537
namespace f4m_142712cc0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bdc8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bdc8;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712cc0

// @f4 0x142712d30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_63002ed5d3307afd072cc64e8bdbfd3e> >   bsscriptivirtualmachine.h:537
namespace f4m_142712d40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307be10;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307be10;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712d40

// @f4 0x142712db0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_9a47f5ff7c66bf2cb93e09073acc8348> >   bsscriptivirtualmachine.h:537
namespace f4m_142712dc0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bdf8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bdf8;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712dc0

// @f4 0x142712e30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_a37fb42c2da9174967d3aa76047bd6c6> >   bsscriptivirtualmachine.h:537
namespace f4m_142712e40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bde0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_5(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bde0;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712e40

// @f4 0x142712eb0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_a3f8a9556727149a929f3e584d5f20f1> >   bsscriptivirtualmachine.h:537
namespace f4m_142712ec0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bd98;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_6(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bd98;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712ec0

// @f4 0x142712f30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_ade2ac68c4df15c8b4fa64ac167fc9aa> >   bsscriptivirtualmachine.h:537
namespace f4m_142712f40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bc10;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_7(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bc10;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712f40

// @f4 0x142712fb0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_b9d7b298c6aca4ae4b8b5eb206b97e8c> >   bsscriptivirtualmachine.h:537
namespace f4m_142712fc0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bdb0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_8(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bdb0;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142712fc0

// @f4 0x1427137b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:438
namespace f4m_1427137c0 {
struct FixedStr_1427137c0 {
    void* pData;
};

struct RefObj_1427137c0 {
    volatile long refCount;
};

struct SmartPtr_1427137c0 {
    RefObj_1427137c0* ptr;
    __forceinline SmartPtr_1427137c0(const SmartPtr_1427137c0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_3(FixedStr_1427137c0* dst, const FixedStr_1427137c0* src);
void BSTSmartPointer_op_assign(SmartPtr_1427137c0* dst, const SmartPtr_1427137c0* src);
}

struct ScatterEntry_1427137c0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1427137c0* dst, ScatterEntry_1427137c0* next, const FixedStr_1427137c0* key, const SmartPtr_1427137c0* value);

struct ScatterEntry_1427137c0 {
    FixedStr_1427137c0 key;
    SmartPtr_1427137c0 value;
    ScatterEntry_1427137c0* next;

    __forceinline ScatterEntry_1427137c0(ScatterEntry_1427137c0* nextEntry, const FixedStr_1427137c0& newKey, const SmartPtr_1427137c0& newValue)
        : value(newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_1427137c0 {
    void* pData;
    __forceinline FixedStrWrap_1427137c0(const FixedStrWrap_1427137c0& o) {
        BSFixedString_ctor_3((FixedStr_1427137c0*)this, (const FixedStr_1427137c0*)&o);
    }
};

struct ScatterEntryB_1427137c0 {
    FixedStrWrap_1427137c0 key;
    SmartPtr_1427137c0 value;
    ScatterEntryB_1427137c0* next;

    __forceinline ScatterEntryB_1427137c0(ScatterEntryB_1427137c0* nextEntry, const FixedStrWrap_1427137c0& newKey, const SmartPtr_1427137c0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1427137c0;
extern ScatterEntryB_1427137c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1427137c0* table, ScatterEntryB_1427137c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1427137c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_1427137c0* sentinel;
    bool SetAt(ScatterEntryB_1427137c0* entries, uint32_t hash, const FixedStrWrap_1427137c0* key, const SmartPtr_1427137c0* value);
};

// src: PC_PDB_2019 0x1427137c0
bool ScatterTable_1427137c0::SetAt(ScatterEntryB_1427137c0* entries, uint32_t hash, const FixedStrWrap_1427137c0* key, const SmartPtr_1427137c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_1427137c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_1427137c0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_1427137c0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_1427137c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_1427137c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry((ScatterEntry_1427137c0*)freeEntry, (ScatterEntry_1427137c0*)entry->next, (const FixedStr_1427137c0*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_1427137c0), entry, sizeof(ScatterEntryB_1427137c0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry((ScatterEntry_1427137c0*)entry, (ScatterEntry_1427137c0*)sentinel, (const FixedStr_1427137c0*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427137c0

// @f4 0x142713930
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:527
namespace f4m_142713940 {
struct FixedStr_142713940;
extern "C" void BSFixedString_ctor_3(FixedStr_142713940* dst, const FixedStr_142713940* src);
struct FixedStr_142713940 {
    void* pData;
    __forceinline FixedStr_142713940(const FixedStr_142713940& o) { BSFixedString_ctor_3(this, &o); }
};
struct RefObj_142713940 {
    uint64_t unk00;
    volatile long refCount;
};
struct ValT_142713940 {
    RefObj_142713940* ptr;
    __forceinline ValT_142713940(const ValT_142713940& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142713940;
extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_142713940* dst, ScatterEntry_142713940* next, const FixedStr_142713940* key, const ValT_142713940* value);

struct ScatterEntry_142713940 {
    FixedStr_142713940 key;
    ValT_142713940 value;
    ScatterEntry_142713940* next;
    __forceinline ScatterEntry_142713940(ScatterEntry_142713940* nextEntry, const FixedStr_142713940& newKey, const ValT_142713940& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142713940;
extern ScatterEntry_142713940* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_142713940* table, ScatterEntry_142713940* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142713940 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142713940* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142713940* entries, uint32_t hash, const FixedStr_142713940* key, const ValT_142713940* value);
};

// src: PC_PDB_2019 0x142713940
int ScatterTable_142713940::SetAtIfNotPresent(ScatterEntry_142713940* entries, uint32_t hash, const FixedStr_142713940* key, const ValT_142713940* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142713940* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142713940(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142713940* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142713940* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142713940* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142713940), entry, sizeof(ScatterEntry_142713940));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142713940

// @f4 0x142713aa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:527
namespace f4m_142713ab0 {
struct FixedStr_142713ab0;
extern "C" void BSFixedString_ctor_3(FixedStr_142713ab0* dst, const FixedStr_142713ab0* src);
struct FixedStr_142713ab0 {
    void* pData;
    __forceinline FixedStr_142713ab0(const FixedStr_142713ab0& o) { BSFixedString_ctor_3(this, &o); }
};
struct RefObj_142713ab0 {
    uint64_t unk00;
    volatile long refCount;
};
struct ValT_142713ab0 {
    RefObj_142713ab0* ptr;
    __forceinline ValT_142713ab0(const ValT_142713ab0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142713ab0;
extern "C" void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry_142713ab0* dst, ScatterEntry_142713ab0* next, const FixedStr_142713ab0* key, const ValT_142713ab0* value);

struct ScatterEntry_142713ab0 {
    FixedStr_142713ab0 key;
    ValT_142713ab0 value;
    ScatterEntry_142713ab0* next;
    __forceinline ScatterEntry_142713ab0(ScatterEntry_142713ab0* nextEntry, const FixedStr_142713ab0& newKey, const ValT_142713ab0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142713ab0;
extern ScatterEntry_142713ab0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_142713ab0* table, ScatterEntry_142713ab0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142713ab0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142713ab0* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142713ab0* entries, uint32_t hash, const FixedStr_142713ab0* key, const ValT_142713ab0* value);
};

// src: PC_PDB_2019 0x142713ab0
int ScatterTable_142713ab0::SetAtIfNotPresent(ScatterEntry_142713ab0* entries, uint32_t hash, const FixedStr_142713ab0* key, const ValT_142713ab0* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142713ab0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142713ab0(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142713ab0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142713ab0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142713ab0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142713ab0), entry, sizeof(ScatterEntry_142713ab0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_3(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142713ab0

// @f4 0x142713c10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1098
namespace f4m_142713c20 {
void BSCRC32_GenerateCRC(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_142713c20
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_142713c20::BSTScatterTableBase_SetAtIfNotPresentImpl_2(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash();
        result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_142713c20

// @f4 0x142713cb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1098
namespace f4m_142713cc0 {
struct HashEntry;
struct HashValue;
struct InternedName
{
    const char* text;
};

struct NameTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_3(const InternedName& key, const HashValue& value, HashEntry** result);
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
int32_t BSTScatterTableKernel_SetAtIfNotPresent_2(NameTable* table, HashEntry* entries, uint32_t hash, const InternedName& key, const HashValue& value, HashEntry** result);
void BSTScatterTableBase_Rehash_2(NameTable* table);

bool NameTable::BSTScatterTableBase_SetAtIfNotPresentImpl_3(const InternedName& key, const HashValue& value, HashEntry** result)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC(&hashOutput, key.text, 0);
    const uint32_t hash = hashOutput;
    int32_t status = BSTScatterTableKernel_SetAtIfNotPresent_2(this, entries, hash, key, value, result);
    while (!status)
    {
        BSTScatterTableBase_Rehash_2(this);
        status = BSTScatterTableKernel_SetAtIfNotPresent_2(this, entries, hash, key, value, result);
    }
    return status == 1;
}
}   // namespace f4m_142713cc0

// @f4 0x142713d50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1058
namespace f4m_142713d60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_142713d60

// @f4 0x1427144b0
// BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>   bsscraparray.inl:23
namespace f4m_1427144c0 {
struct InitializedOwner1427144c0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1427144c0* BSScrapArray_ctor(InitializedOwner1427144c0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1427144c0

// @f4 0x1427144e0
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1427144f0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1427144f0

// @f4 0x142714510
// BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeIn   bstscraphashmap.h:61
namespace f4m_142714520 {
extern const char DAT_1438bda70[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_1438bda70;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142714520

// @f4 0x142714570
// BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPoi   bstscraphashmap.h:61
namespace f4m_142714580 {
extern const char DAT_1438bda78[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1438bda78;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142714580

// @f4 0x1427145d0
// BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::StructTypeIn   bstscraphashmap.h:61
namespace f4m_1427145e0 {
extern const char DAT_1438bda74[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_3(Entry* entry)
{
    entry->field_10 = DAT_1438bda74;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427145e0

// @f4 0x142714630
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeI   bsthashmap.h:151
namespace f4m_142714640 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda70;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_1438bda70;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714640

// @f4 0x142714690
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPo   bsthashmap.h:151
namespace f4m_1427146a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427146a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427146a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427146a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda78;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427146a0* BSTHashMapBase_ctor_2(InitObject_1427146a0* self)
{
    self->vtable = &DAT_1438bda78;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427146a0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427146a0

// @f4 0x1427146f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::StructTypeI   bsthashmap.h:151
namespace f4m_142714700 {
// The two handles the object takes from the database.
struct DatabaseHandles_142714700
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142714700
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142714700 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda74;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_142714700* BSTHashMapBase_ctor_3(InitObject_142714700* self)
{
    self->vtable = &DAT_1438bda74;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142714700 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714700

// @f4 0x142714750
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScr   bstobjectarena.h:145
namespace f4m_142714760 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_142714760

// @f4 0x142714790
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1004
namespace f4m_1427147a0 {
// The object this initializer builds holds a pointer to a shared table, a few
// cleared counters and a cached reference to a lazily constructed singleton.
extern "C" {
extern char DAT_1438bda70[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void* MemoryManager_UpdateInitState(void* object, void* guard);
void* MemoryManager_GetThreadScrapHeap(void* object);
}

struct InitObject {
    int field00;
    int field04;
    int field08;
    int field0c;
    void* table;
    void* singleton;
    void* volatile field20;
};

// Constructs an InitObject, ensuring the shared singleton is initialized.
extern "C" InitObject* BSTScatterTableBase_ctor(InitObject* self) {
    int zero = 0;

    self->table = DAT_1438bda70;
    self->field04 = zero;
    self->field08 = zero;
    self->field0c = zero;

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    self->singleton = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    self->field20 = (void*)zero;
    return self;
}
}   // namespace f4m_1427147a0

// @f4 0x1427147f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1004
namespace f4m_142714800 {
extern const char DAT_1438bda78[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1438bda78;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142714800

// @f4 0x142714850
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1004
namespace f4m_142714860 {
struct MemoryManager;
struct TableAllocator;
struct TableEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const TableEntry DAT_1438bda74;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
TableAllocator* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* volatile entries;
};

ScatterTable* BSTScatterTableBase_ctor_3(ScatterTable* table)
{
    table->chainEnd = &DAT_1438bda74;
    table->capacity = 0;
    table->freeCount = 0;
    table->freeHint = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    table->allocator = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    table->entries = 0;
    return table;
}
}   // namespace f4m_142714860

// @f4 0x1427148b0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Obje   bstscattertable.h:1611
namespace f4m_1427148c0 {
struct Ref_1427148c0 {
    char pad00[8];
    volatile long refCount;  // 08
};
struct Object_1427148c0 {
    char head[8];
    Ref_1427148c0* ref;  // 08
};
void BSFixedString_ctor_3(Object_1427148c0* object);

// Constructs the object: its head through BSFixedString_ctor_3, then a new reference to ref.
Object_1427148c0* BSTScatterTableDefaultKVStorage_ctor(Object_1427148c0* object, void* unused, Ref_1427148c0** ref)
{
    BSFixedString_ctor_3(object);
    object->ref = *ref;
    if (*ref) {
        _InterlockedIncrement(&(*ref)->refCount);
    }
    return object;
}
}   // namespace f4m_1427148c0

// @f4 0x1427148f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BST   bstscattertable.h:1611
namespace f4m_142714900 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_2(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_142714900

// @f4 0x142714930
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Stru   bstscattertable.h:1611
namespace f4m_142714940 {
extern "C" void BSFixedString_ctor_3(void* self);

struct Cls_1416ed5f0 {
    void* vtable;
    void* ref;
};

struct RefCounted_1416ed5f0 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1416ed5f0* BSTScatterTableDefaultKVStorage_ctor_3(Cls_1416ed5f0* self, void* a2, void** src)
{
    BSFixedString_ctor_3(self);
    self->ref = *src;
    void* p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1416ed5f0*>(p)->refCount);
    }
    return self;
}
}   // namespace f4m_142714940

// @f4 0x142714970
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScr   bstscattertable.h:70
namespace f4m_142714980 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_140de1590 {
    void* data;
};

struct RefCounted_140de1590 {
    void** vtable;
    volatile long refCount;
};

struct Target_140de1590 {
    BSFixedString_140de1590 str;
    RefCounted_140de1590* ptr;
    void* unk10;
};

extern "C" Target_140de1590* BSTScatterTableEntry_ctor(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
{
    BSFixedString_ctor_3(&self->str, param_r8);
    RefCounted_140de1590* obj = *param_r9;
    self->ptr = obj;
    RefCounted_140de1590* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_142714980

// @f4 0x1427149c0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedS   bstscattertable.h:70
namespace f4m_1427149d0 {
extern "C" void BSFixedString_ctor_3(void* dest, void* src);
extern "C" long _InterlockedIncrement(long volatile* addend);

struct CountedRef {
    long volatile refCount;
};

struct RefHolder {
    CountedRef* ref;
};

struct TargetObject {
    void* slot0;
    CountedRef* ref;
    void* slot10;
};

TargetObject* BSTScatterTableEntry_ctor_2(TargetObject* self, void* source, RefHolder* oldRef, RefHolder* newRef)
{
    BSFixedString_ctor_3(self, oldRef);
    self->ref = newRef->ref;
    if (newRef->ref)
        _InterlockedIncrement(&newRef->ref->refCount);
    self->slot10 = source;
    return self;
}
}   // namespace f4m_1427149d0

// @f4 0x142714a10
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScr   bstscattertable.h:70
namespace f4m_142714a20 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_140de1590 {
    void* data;
};

struct RefCounted_140de1590 {
    void** vtable;
    volatile long refCount;
};

struct Target_140de1590 {
    BSFixedString_140de1590 str;
    RefCounted_140de1590* ptr;
    void* unk10;
};

extern "C" Target_140de1590* BSTScatterTableEntry_ctor_3(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
{
    BSFixedString_ctor_3(&self->str, param_r8);
    RefCounted_140de1590* obj = *param_r9;
    self->ptr = obj;
    RefCounted_140de1590* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_142714a20

// @f4 0x142714ac0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllo   bstscraphashmap.h:32
namespace f4m_142714ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142714ad0

// @f4 0x142714b00
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>    bstscraphashmap.h:32
namespace f4m_142714b10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_2(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142714b10

// @f4 0x142714b40
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllo   bstscraphashmap.h:32
namespace f4m_142714b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_3(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142714b50

// @f4 0x142714b80
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrus   bstscraphashmap.h:81
namespace f4m_142714b90 {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry DAT_1438bda70;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    void** dispatch;
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScrapHashMap_ctor_2();
};

ScratchScatterTable* ScratchScatterTable::BSTScrapHashMap_ctor_2()
{
    chainEnd = &DAT_1438bda70;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_142714b90

// @f4 0x142714be0
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::Internal:   bstscraphashmap.h:81
namespace f4m_142714bf0 {
// The two handles the object takes from the database.
struct DatabaseHandles_142714bf0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142714bf0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142714bf0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda78;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_142714bf0* BSTScrapHashMap_ctor(InitObject_142714bf0* self)
{
    self->vtable = &DAT_1438bda78;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142714bf0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714bf0

// @f4 0x142714c40
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrus   bstscraphashmap.h:81
namespace f4m_142714c50 {
// The two handles the object takes from the database.
struct DatabaseHandles_142714c50
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142714c50
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142714c50 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bda74;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_142714c50* BSTScrapHashMap_ctor_3(InitObject_142714c50* self)
{
    self->vtable = &DAT_1438bda74;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142714c50 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142714c50

// @f4 0x142714d00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03f6be1707c4dadc1e6a4f21830461d0> >::CachedErrorMessageImpl<<lambda_03f6be1707c4dadc1e6a4f21830461d0> >   bsscripterrorlogger.h:159
namespace f4m_142714d10 {
extern void* DAT_14307bc28[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bc28;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714d10

// @f4 0x142714d40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_50d9a6d427b61527c6e9ac9590e6235d> >::CachedErrorMessageImpl<<lambda_50d9a6d427b61527c6e9ac9590e6235d> >   bsscripterrorlogger.h:159
namespace f4m_142714d50 {
extern void* DAT_14307bdc8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_2(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bdc8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714d50

// @f4 0x142714d80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_63002ed5d3307afd072cc64e8bdbfd3e> >::CachedErrorMessageImpl<<lambda_63002ed5d3307afd072cc64e8bdbfd3e> >   bsscripterrorlogger.h:159
namespace f4m_142714d90 {
extern void* DAT_14307be10[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_3(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307be10;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714d90

// @f4 0x142714dc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9a47f5ff7c66bf2cb93e09073acc8348> >::CachedErrorMessageImpl<<lambda_9a47f5ff7c66bf2cb93e09073acc8348> >   bsscripterrorlogger.h:159
namespace f4m_142714dd0 {
extern void* DAT_14307bdf8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_4(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bdf8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714dd0

// @f4 0x142714e00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a37fb42c2da9174967d3aa76047bd6c6> >::CachedErrorMessageImpl<<lambda_a37fb42c2da9174967d3aa76047bd6c6> >   bsscripterrorlogger.h:159
namespace f4m_142714e10 {
extern void* DAT_14307bde0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_5(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bde0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714e10

// @f4 0x142714e40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a3f8a9556727149a929f3e584d5f20f1> >::CachedErrorMessageImpl<<lambda_a3f8a9556727149a929f3e584d5f20f1> >   bsscripterrorlogger.h:159
namespace f4m_142714e50 {
extern void* DAT_14307bd98[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_6(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bd98;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714e50

// @f4 0x142714e80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ade2ac68c4df15c8b4fa64ac167fc9aa> >::CachedErrorMessageImpl<<lambda_ade2ac68c4df15c8b4fa64ac167fc9aa> >   bsscripterrorlogger.h:159
namespace f4m_142714e90 {
extern void* DAT_14307bc10[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_7(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bc10;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714e90

// @f4 0x142714ec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b9d7b298c6aca4ae4b8b5eb206b97e8c> >::CachedErrorMessageImpl<<lambda_b9d7b298c6aca4ae4b8b5eb206b97e8c> >   bsscripterrorlogger.h:159
namespace f4m_142714ed0 {
extern void* DAT_14307bdb0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_8(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bdb0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142714ed0

// @f4 0x142715010
// BSScript::Internal::ReadableTypeTable::SaveTypeInfo::SaveTypeInfo   bsscriptutilities.cpp:544
namespace f4m_142715020 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
};

void BSFixedString_ctor_2(void*);
void BSTArrayBase_ctor(void*);

Object* ReadableTypeTable_SaveTypeInfo_ctor(Object* apThis)
{
	apThis->u0 = 0;
	BSFixedString_ctor_2(&apThis->k8);
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	BSTArrayBase_ctor(&apThis->k28);
	return apThis;
}
}   // namespace f4m_142715020

// @f4 0x1427150c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1024
namespace f4m_1427150d0 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427150d0
{
    virtual ~SharedObject_1427150d0();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427150d0
{
    uint64_t unk00;                  // 0x00
    SharedObject_1427150d0* value;   // 0x08
    MapEntry_1427150d0* next;        // 0x10
};

// src: reasoned name
struct HashMap_1427150d0
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_1427150d0* buckets;     // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry_1427150d0* entry);
void BSTScatterTableKernel_NoOpFunctor_2(MapEntry_1427150d0* entry, SharedObject_1427150d0** value);

void BSTScatterTableBase_dtor_3(HashMap_1427150d0* map)
{
    MapEntry_1427150d0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                    SharedObject_1427150d0* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1427150d0

// @f4 0x142715190
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1024
namespace f4m_1427151a0 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427151a0
{
    virtual ~SharedObject_1427151a0();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427151a0
{
    uint64_t unk00;                  // 0x00
    SharedObject_1427151a0* value;   // 0x08
    MapEntry_1427151a0* next;        // 0x10
};

// src: reasoned name
struct HashMap_1427151a0
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_1427151a0* buckets;     // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
struct MapEntry_1427150d0;
void BSFixedString_dtor(MapEntry_1427150d0* entry);
void BSTScatterTableKernel_NoOpFunctor_3(MapEntry_1427151a0* entry, SharedObject_1427151a0** value);

void BSTScatterTableBase_dtor_2(HashMap_1427151a0* map)
{
    MapEntry_1427151a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                    SharedObject_1427151a0* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    BSFixedString_dtor((MapEntry_1427150d0*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1427151a0

// @f4 0x142715250
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Obj
namespace f4m_142715260 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace f4m_142715260

// @f4 0x1427152f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Str
namespace f4m_142715300 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor_2();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor_2()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace f4m_142715300

// @f4 0x142715320
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSSc   bstscattertable.h:73
namespace f4m_142715330 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

// NiRefObject-style: virtual destructor first, count at +8.
class RefCounted_142715330
{
public:
    virtual ~RefCounted_142715330();

    uint32_t refCount;          // 0x08
};

template <class T>
class NiPointer_142715330
{
public:
    ~NiPointer_142715330() throw()
    {
        T* pointer = object;
        if (pointer && _InterlockedDecrement((long*)&pointer->refCount) == 0)
            delete pointer;
    }

    T* object;
};

class Entry_FUN_142715330
{
public:
    ~Entry_FUN_142715330() throw();

    BSFixedString_FUN_141b41e60 name;               // 0x00
    NiPointer_142715330<RefCounted_142715330> object;   // 0x08
    void* owner;                                    // 0x10
};

Entry_FUN_142715330::~Entry_FUN_142715330() throw()
{
    owner = 0;
}
}   // namespace f4m_142715330

// @f4 0x142715370
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSSc   bstscattertable.h:73
namespace f4m_142715380 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableEntry_dtor(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_142715380

// @f4 0x1427154b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03f6be1707c4dadc1e6a4f21830461d0> >::~CachedErrorMessageImpl<<lambda_03f6be1707c4dadc1e6a4f21830461d0> >
namespace f4m_1427154c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427154c0

// @f4 0x1427154d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_50d9a6d427b61527c6e9ac9590e6235d> >::~CachedErrorMessageImpl<<lambda_50d9a6d427b61527c6e9ac9590e6235d> >
namespace f4m_1427154e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427154e0

// @f4 0x1427154f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_63002ed5d3307afd072cc64e8bdbfd3e> >::~CachedErrorMessageImpl<<lambda_63002ed5d3307afd072cc64e8bdbfd3e> >
namespace f4m_142715500 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142715500

// @f4 0x142715510
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9a47f5ff7c66bf2cb93e09073acc8348> >::~CachedErrorMessageImpl<<lambda_9a47f5ff7c66bf2cb93e09073acc8348> >
namespace f4m_142715520 {
// The object begins with the BSScript::ICachedErrorMessage vtable. The
// subobject at +0x10 holds a reference that is released before the vtable
// pointer is (re)installed by the base constructor.
struct CachedMessage {
    void* vtable;     // 0x00
    uint64_t unk08;   // 0x08
    BSSpinLock refs;  // 0x10
};

void BSFixedString_dtor(void* p);
void BSScript_ICachedErrorMessage_dtor(CachedMessage* p);

void Internal_CachedErrorMessageImpl_dtor_4(CachedMessage* p) {
    BSFixedString_dtor(&p->refs);
    BSScript_ICachedErrorMessage_dtor(p);
}
}   // namespace f4m_142715520

// @f4 0x142715530
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a37fb42c2da9174967d3aa76047bd6c6> >::~CachedErrorMessageImpl<<lambda_a37fb42c2da9174967d3aa76047bd6c6> >
namespace f4m_142715540 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142715540

// @f4 0x142715550
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a3f8a9556727149a929f3e584d5f20f1> >::~CachedErrorMessageImpl<<lambda_a3f8a9556727149a929f3e584d5f20f1> >
namespace f4m_142715560 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142715560

// @f4 0x142715570
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ade2ac68c4df15c8b4fa64ac167fc9aa> >::~CachedErrorMessageImpl<<lambda_ade2ac68c4df15c8b4fa64ac167fc9aa> >
namespace f4m_142715580 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142715580

// @f4 0x142715590
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b9d7b298c6aca4ae4b8b5eb206b97e8c> >::~CachedErrorMessageImpl<<lambda_b9d7b298c6aca4ae4b8b5eb206b97e8c> >
namespace f4m_1427155a0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427155a0

// @f4 0x1427155b0
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::~unique_ptr<BSTObjectArena<BSFixedString,BS   memory:1398
namespace f4m_1427155c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTObjectArena_dtor_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_2(arg1);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_1427155c0

// @f4 0x142715600
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::~unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_de   memory:1398
namespace f4m_142715610 {
extern "C" {
    void ScrapHeap_Deallocate(void* param1, void* param2);
    void BSTScatterTableBase_dtor(void* param);
}

void std_unique_ptr_dtor_2(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) + 8);
        BSTScatterTableBase_dtor(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) - 8);
        ScrapHeap_Deallocate(param1, param2);
    }
}
}   // namespace f4m_142715610

// @f4 0x1427156a0
// BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::operator new   bsscraparray.h:93
namespace f4m_1427156b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* BSScrapArray_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_1427156b0

// @f4 0x142715710
// BSTScrapHashMap<BSFixedString,unsigned int>::operator new   bstscraphashmap.h:75
namespace f4m_142715720 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* BSTScrapHashMap_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_142715720

// @f4 0x142715780
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::operator new   bstscraphashmap.h:75
namespace f4m_142715790 {
struct MemoryManager;
struct Heap;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
Heap* MemoryManager_GetThreadScrapHeap(MemoryManager*);
void* ScrapHeap_Allocate(Heap*, size_t bytes, uint32_t alignment);

struct AllocationHeader {
    Heap* heap;
};

void* BSTScrapHashMap_op_new_2(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Heap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    AllocationHeader* allocation = static_cast<AllocationHeader*>(
        ScrapHeap_Allocate(heap, bytes + sizeof(AllocationHeader), 8));
    if (allocation) {
        allocation->heap = heap;
        ++allocation;
    }
    return allocation;
}
}   // namespace f4m_142715790

// @f4 0x1427157f0
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::operator new   bstscraphashmap.h:75
namespace f4m_142715800 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

// Allocates size bytes from the thread's scrap heap behind an 8-byte header holding the heap.
void* BSTScrapHashMap_op_new_3(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
    ScrapHeap** block = (ScrapHeap**)ScrapHeap_Allocate(heap, size + 8, 8);
    if (block)
    {
        *block = heap;
        ++block;
    }
    return block;
}
}   // namespace f4m_142715800

// @f4 0x142715860
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::operator new   bstscraphashmap.h:75
namespace f4m_142715870 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* BSTScrapHashMap_op_new_4(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_142715870

// @f4 0x1427158d0
// BSScript::Internal::ReadableTypeTable::SaveTypeInfo::operator new   bsscriptutilities.cpp:542
namespace f4m_1427158e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* ReadableTypeTable_SaveTypeInfo_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_1427158e0

// @f4 0x142715a70
// std::unique_ptr<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>,std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> > >::operator=   memory:1310
namespace f4m_142715a80 {
uint64_t std_default_delete_op_call(uint64_t, uint64_t);

uint64_t std_unique_ptr_op_assign(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return arg1;
    }
    std_default_delete_op_call(arg1, value1);
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142715a80

// @f4 0x142715aa0
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::operator=   memory:1310
namespace f4m_142715ab0 {
extern "C" void BSTObjectArena_dtor_2(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* std_unique_ptr_op_assign_2(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSTObjectArena_dtor_2(ptr);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_142715ab0

// @f4 0x142715b00
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1310
namespace f4m_142715b10 {
extern "C" void BSTObjectArena_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* std_unique_ptr_op_assign_3(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSTObjectArena_dtor(ptr);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_142715b10

// @f4 0x142715b60
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::operator=   memory:1310
namespace f4m_142715b70 {
struct Heap;
struct TableStorage;

struct OwnedTable
{
    uint64_t tableMetadata;

    TableStorage* Storage()
    {
        return reinterpret_cast<TableStorage*>(this + 1);
    }

    Heap*& AllocationHeap()
    {
        return *(reinterpret_cast<Heap**>(this) - 1);
    }
};

void BSTScatterTableBase_dtor(TableStorage* storage);
void ScrapHeap_Deallocate(Heap* heap, void* allocation);

struct TableOwner
{
    OwnedTable* table;

    TableOwner* std_unique_ptr_op_assign_4();
};

TableOwner* TableOwner::std_unique_ptr_op_assign_4()
{
    OwnedTable* owned = table;
    if (owned)
    {
        BSTScatterTableBase_dtor(owned->Storage());
        Heap*& heap = owned->AllocationHeap();
        ScrapHeap_Deallocate(heap, &heap);
        table = 0;
    }
    return this;
}
}   // namespace f4m_142715b70

// @f4 0x142715db0
// std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> >::operator()   memory:1149
namespace f4m_142715dc0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTObjectArena_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_op_call_2(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSTObjectArena_dtor_2(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_142715dc0

// @f4 0x142715e00
// std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> >::operator()   memory:1149
namespace f4m_142715e10 {
struct Block_142715e10 {
    void* owner;     // -8
};
void BSTScatterTableBase_dtor(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object (its member at +8) and frees its block, which starts 8 bytes before it.
void std_default_delete_op_call_3(void* context, char* object)
{
    if (object) {
        BSTScatterTableBase_dtor(object + 8);
        void** block = reinterpret_cast<void**>(object - 8);
        ScrapHeap_Deallocate(*block, block);
    }
}
}   // namespace f4m_142715e10

// @f4 0x142715e30
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142715e40 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_142715e40_RefCounted {
    void** vtable;
    volatile long refCount;
};

struct FUN_142715e40_Struct {
    void* unk00;
    FUN_142715e40_RefCounted* refCounted;
    uint64_t unk10;
};

extern "C" FUN_142715e40_Struct* BSTScatterTableEntry_scalar_deleting_destructor(FUN_142715e40_Struct* self, int flags)
{
    self->unk10 = 0;
    FUN_142715e40_RefCounted* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    BSFixedString_dtor(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142715e40

// @f4 0x142715eb0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142715ec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_3(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_142715ec0

// @f4 0x142715f10
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142715f20 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_142715e40_RefCounted {
    void** vtable;
    volatile long refCount;
};

struct FUN_142715e40_Struct {
    void* unk00;
    FUN_142715e40_RefCounted* refCounted;
    uint64_t unk10;
};

extern "C" FUN_142715e40_Struct* BSTScatterTableEntry_scalar_deleting_destructor_3(FUN_142715e40_Struct* self, int flags)
{
    self->unk10 = 0;
    FUN_142715e40_RefCounted* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    BSFixedString_dtor(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142715f20

// @f4 0x142715f90
// BSTScrapHashMap<BSFixedString,unsigned int>::`scalar deleting destructor'
namespace f4m_142715fa0 {
void BSTScatterTableBase_dtor(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142715fa0

// @f4 0x142715fd0
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_142715fe0 {
void BSTScatterTableBase_dtor_3(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_3((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142715fe0

// @f4 0x142716010
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_142716020 {
extern "C" void BSTScatterTableKernel_NoOpFunctor();
extern "C" void BSTScatterTableBase_KillTable(void* self, void* fn, uint8_t flag);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);

extern "C" void* BSTScrapHashMap_scalar_deleting_destructor_3(void* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor), 1);
    if ((flags & 1) != 0 && self != nullptr) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 8), reinterpret_cast<uint8_t*>(self) - 8);
    }
    return self;
}
}   // namespace f4m_142716020

// @f4 0x142716060
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_142716070 {
void BSTScatterTableBase_dtor_2(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_2((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142716070

// @f4 0x1427160a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_03f6be1707c4dadc1e6a4f21830461d0> >::`scalar deleting destructor'
namespace f4m_1427160b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_03f6be17 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_03f6be17* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_03f6be17* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_03f6be17* CachedErrorMessageImpl_03f6be17::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427160b0

// @f4 0x142716110
// BSScript::Internal::CachedErrorMessageImpl<<lambda_50d9a6d427b61527c6e9ac9590e6235d> >::`scalar deleting destructor'
namespace f4m_142716120 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_15e19293 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_15e19293* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_15e19293* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_15e19293* CachedErrorMessageImpl_15e19293::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142716120

// @f4 0x142716180
// BSScript::Internal::CachedErrorMessageImpl<<lambda_63002ed5d3307afd072cc64e8bdbfd3e> >::`scalar deleting destructor'
namespace f4m_142716190 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_1af8c5e2 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_1af8c5e2* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_1af8c5e2* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_1af8c5e2* CachedErrorMessageImpl_1af8c5e2::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142716190

// @f4 0x1427161f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9a47f5ff7c66bf2cb93e09073acc8348> >::`scalar deleting destructor'
namespace f4m_142716200 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_35d81f77 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_35d81f77* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_35d81f77* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_35d81f77* CachedErrorMessageImpl_35d81f77::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142716200

// @f4 0x142716260
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a37fb42c2da9174967d3aa76047bd6c6> >::`scalar deleting destructor'
namespace f4m_142716270 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6c92b5e9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6c92b5e9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6c92b5e9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6c92b5e9* CachedErrorMessageImpl_6c92b5e9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142716270

// @f4 0x1427162d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a3f8a9556727149a929f3e584d5f20f1> >::`scalar deleting destructor'
namespace f4m_1427162e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9dc072ec {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9dc072ec* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9dc072ec* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9dc072ec* CachedErrorMessageImpl_9dc072ec::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427162e0

// @f4 0x142716340
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ade2ac68c4df15c8b4fa64ac167fc9aa> >::`scalar deleting destructor'
namespace f4m_142716350 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b9d7b298 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b9d7b298* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b9d7b298* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b9d7b298* CachedErrorMessageImpl_b9d7b298::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142716350

// @f4 0x1427163b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b9d7b298c6aca4ae4b8b5eb206b97e8c> >::`scalar deleting destructor'
namespace f4m_1427163c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c03fb01d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c03fb01d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c03fb01d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c03fb01d* CachedErrorMessageImpl_c03fb01d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427163c0

// @f4 0x1427164a0
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::Allocate   bstobjectarena.h:160
namespace f4m_1427164b0 {
struct Page_1427164b0
{
    char data[0x1000];
    Page_1427164b0* head;       // 0x1000
    Page_1427164b0* tail;       // 0x1008
    Page_1427164b0() throw() { tail = (Page_1427164b0*)&head; head = this; }
};

Page_1427164b0* BSTObjectArena_Reserve(void* self);

Page_1427164b0* BSTObjectArena_Allocate(void* self)
{
    Page_1427164b0* page = BSTObjectArena_Reserve(self);
    return page ? new (page) Page_1427164b0() : 0;
}
}   // namespace f4m_1427164b0

// @f4 0x1427165f0
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142716600 {
void BSFixedString_ctor_2(void* member);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotOwner
{
    void* unk00;
    Slot* slots;
};

void BSTArray_ConstructDefaultItems(SlotOwner* owner, uint32_t index, uint32_t count)
{
    Slot* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != nullptr)
        {
            slot->unk00 = nullptr;
            BSFixedString_ctor_2(&slot->unk08);
        }
        ++slot;
    }
}
}   // namespace f4m_142716600

// @f4 0x142716640
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:209
namespace f4m_142716650 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_2(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_142716650

// @f4 0x142716690
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:209
namespace f4m_1427166a0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_1427166a0

// @f4 0x1427166e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:209
namespace f4m_1427166f0 {
// A reference-counted engine object: its vtable comes first, its count second.
struct RefObject {
    virtual void Delete(char) = 0;   // +0x00  vtable slot 0 removes the object
    long refCount;                   // +0x08
};

// The 24-byte record this function fills in.
struct Holder {
    void* first;        // +0x00  reference-counted pointer, set through BSFixedString_ctor_3
    RefObject* second;  // +0x08  reference-counted pointer, set here
    void* value;        // +0x10
};

extern "C" long _InterlockedIncrement(long volatile* value);

// Takes a reference to the caller's slot at `src` and stores it in `dest`.
extern "C" void BSFixedString_ctor_3(void* dest, const void* src);

void BSTScatterTableKernel_ConstructEntry_3(Holder* holder, void* value, const void* first, RefObject** second)
{
    if (!holder) return;
    BSFixedString_ctor_3(holder, first);
    holder->second = *second;
    if (*second) _InterlockedIncrement(&(*second)->refCount);
    holder->value = value;
}
}   // namespace f4m_1427166f0

// @f4 0x142716760
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:211
namespace f4m_142716770 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_142716770

// @f4 0x1427167b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:211
namespace f4m_1427167c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_2(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_1427167c0

// @f4 0x142716890
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:301
namespace f4m_1427168a0 {
struct HashEntry
{
    uintptr_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* freeEntry;
    HashEntry* end;
};

HashEntry* BSTScatterTableKernel_GetAt_2(const HashTable* table, HashEntry* entries, uint32_t hash, const uintptr_t& key)
{
    HashEntry* found = 0;
    if (entries)
    {
        size_t index = size_t(table->capacity - 1) & size_t(hash);
        HashEntry* entry = entries + index;
        if (entry && entry->next)
        {
            uintptr_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1427168a0

// @f4 0x1427168f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1133
namespace f4m_142716900 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_142716900

// @f4 0x142716a40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_50d9a6d427b61527c6e9ac9590e6235d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142716a50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_a37fb42c_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_a37fb42c_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142716a50

// @f4 0x142716ac0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_63002ed5d3307afd072cc64e8bdbfd3e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142716ad0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_50d9a6d4_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_50d9a6d4_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142716ad0

// @f4 0x142716b40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9a47f5ff7c66bf2cb93e09073acc8348> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142716b50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ade2ac68_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ade2ac68_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142716b50

// @f4 0x142716bc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a37fb42c2da9174967d3aa76047bd6c6> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142716bd0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_a3f8a955_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_4(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_a3f8a955_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142716bd0

// @f4 0x142716c40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a3f8a9556727149a929f3e584d5f20f1> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142716c50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_63002ed5_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_5(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_63002ed5_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142716c50

// @f4 0x142716e00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:236
namespace f4m_142716e10 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_ObjectTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142716e10

// @f4 0x142716e60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:236
namespace f4m_142716e70 {
// Hash-map bucket entry: a 0x10-byte value followed by the chain link (null marks a free bucket).
struct HashEntry
{
    uint8_t value[0x10];
    HashEntry* next;  // 0x10
};

// Hash-map bookkeeping: bucket count (power of two), free bucket count and the free-search cursor.
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeCursor;  // 0x0c

    HashEntry* BSTScatterTableKernel_GetNewEntry(HashEntry* entries);
};

// Walks the cursor backwards to the next free bucket and takes it; returns null when none are left.
HashEntry* HashTable::BSTScatterTableKernel_GetNewEntry(HashEntry* entries)
{
    HashEntry* result = nullptr;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeCursor = (freeCursor - 1) & mask;
            HashEntry* entry = entries + freeCursor;
            if (!entry->next)
                result = entry;
        } while (!result);
        --freeCount;
    }
    return result;
}
}   // namespace f4m_142716e70

// @f4 0x142716ec0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:236
namespace f4m_142716ed0 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142716ed0

// @f4 0x142717090
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:148
namespace f4m_1427170a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1427170a0

// @f4 0x1427170a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:148
namespace f4m_1427170b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1427170b0

// @f4 0x1427170b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:148
namespace f4m_1427170c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1427170c0

// @f4 0x1427170c0
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::PageEnd   bstobjectarena.h:66
namespace f4m_1427170d0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x1010); }
}   // namespace f4m_1427170d0

// @f4 0x1427170d0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1427170e0 {
struct Holder;

Holder* BSTScatterTableDefaultKVStorage_QKey(Holder* self)
{
    return self;
}
}   // namespace f4m_1427170e0

// @f4 0x1427170e0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1427170f0 {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1427170f0

// @f4 0x1427170f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_142717100 {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_142717100

// @f4 0x142717100
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142717110 {
// Returns the pointer it is given (identity).
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_142717110

// @f4 0x142717110
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142717120 {
// Returns the pointer it is given (identity).
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_142717120

// @f4 0x142717120
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142717130 {
// Returns the pointer it is given (identity).
void* BSTScatterTableEntry_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_142717130

// @f4 0x142717130
// BSScript::Internal::VDescTable::QParamCount   bsscriptinternalvdesctable.h:53
namespace f4m_142717140 {
// The object this accessor reads from: a 64-bit field followed by the 16-bit value it returns.
struct Rec142717140 {
    uint64_t unk00;   // 0x00
    uint16_t unk08;   // 0x08
};

uint16_t Internal_VDescTable_QParamCount(Rec142717140* self)
{
    return self->unk08;
}
}   // namespace f4m_142717140

// @f4 0x142717140
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned int,BSTDefaultScrapScatterTable<BSFixedString,unsigned int> > >::QSize   bsthashmap.h:309
namespace f4m_142717150 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717150

// @f4 0x142717150
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeI   bsthashmap.h:309
namespace f4m_142717160 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_2(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717160

// @f4 0x142717160
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<BSFixedString,BSTSmartPointer<BSScript::StructTypeI   bsthashmap.h:309
namespace f4m_142717170 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_3(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717170

// @f4 0x142717170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1243
namespace f4m_142717180 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142717180(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142717180

// @f4 0x142717180
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1243
namespace f4m_142717190 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142717190(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142717190

// @f4 0x142717190
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1243
namespace f4m_1427171a0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1427171a0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1427171a0

// @f4 0x1427171a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:163
namespace f4m_1427171b0 {
extern char DAT_1438bda70;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1438bda70;
}
}   // namespace f4m_1427171b0

// @f4 0x1427171b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:163
namespace f4m_1427171c0 {
extern char DAT_1438bda78;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_1438bda78;
}
}   // namespace f4m_1427171c0

// @f4 0x1427171c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:163
namespace f4m_1427171d0 {
extern char DAT_1438bda74;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_3() const
{
    return &DAT_1438bda74;
}
}   // namespace f4m_1427171d0

// @f4 0x1427171d0
// BSScript::StructTypeInfo::QValid   bsscriptstructtypeinfo.h:78
namespace f4m_1427171e0 {
bool BSScript_StructTypeInfo_QValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x68) == 0x3u;
}
}   // namespace f4m_1427171e0

// @f4 0x1427171e0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1427171f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427171f0

// @f4 0x1427171f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_142717200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717200

// @f4 0x142717200
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_142717210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717210

// @f4 0x142717210
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142717220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717220

// @f4 0x142717220
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142717230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717230

// @f4 0x142717230
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142717240 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717240

// @f4 0x142717240
// BSScript::StructTypeInfo::QVariableCount   bsscriptstructtypeinfo.h:99
namespace f4m_142717250 {
struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    int field30;
};

int BSScript_StructTypeInfo_QVariableCount(const Item* self)
{
    return self->field30;
}
}   // namespace f4m_142717250

// @f4 0x142717250
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:916
namespace f4m_142717260 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_2(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717260

// @f4 0x142717320
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:916
namespace f4m_142717330 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_3(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_3(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717330

// @f4 0x1427173f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:916
namespace f4m_142717400 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_4(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_2(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717400

// @f4 0x142717530
// BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>::Reserve   bstobjectarena.h:72
namespace f4m_142717540 {
struct Pool_142717540;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_142717540* pool, unsigned int size);

struct Block_142717540
{
    unsigned char data[0x1010];
    Block_142717540* next;
};

struct Pool_142717540
{
    unsigned char pad_0[0x10];
    Block_142717540** tail;
    Block_142717540* current;
    Block_142717540* recycled;
    unsigned char* cursor;
    Block_142717540* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142717540(Pool_142717540* pool)
{
    Block_142717540* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x1010)
    {
        Block_142717540* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142717540*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x1018);
        }
        if (fresh != 0)
        {
            Block_142717540** link = &fresh->next;
            *link = 0;
            Block_142717540** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1010;
    return result;
}
}   // namespace f4m_142717540

// @f4 0x1427175c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1030
namespace f4m_1427175d0 {
// BSTScatterTableBase_ReserveImpl: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableBase_ReserveImpl(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ReserveImpl(uint32_t count)
{
    if (count && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < count && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(ScrapHeap_Allocate(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_1427175d0

// @f4 0x1427176a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:370
namespace f4m_1427176b0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1427176b0

// @f4 0x1427177f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:370
namespace f4m_142717800 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142717800

// @f4 0x142717940
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:370
namespace f4m_142717950 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142717950

// @f4 0x142717ab0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1120
namespace f4m_142717ac0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_142717ac0
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_142717ac0* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_142717ac0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_142717ac0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_142717ac0* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry_142717ac0* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_4(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_142717ac0::BSTScatterTableBase_SetAtIfNotPresentImpl_4(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash();
	return result == 1;
}
}   // namespace f4m_142717ac0

// @f4 0x142717b50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1120
namespace f4m_142717b60 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_142717b60
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_142717b60* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_142717b60
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_142717b60* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_142717b60* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_2(ScatterEntry_142717b60* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_2();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_142717b60::BSTScatterTableBase_SetAtIfNotPresentImpl(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_2(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_2();
	return result == 1;
}
}   // namespace f4m_142717b60

// @f4 0x142717bf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:1077
namespace f4m_142717c00 {
struct HashMap_142717c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_142717c00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_142717c00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_142717c00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_142717c00

// @f4 0x142717c80
// BSTArray<BSScript::Internal::ReadableStringTable::StringEntry,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_142717c90 {
// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    // src: PC_PDB_2019
    bool Allocate(uint32_t count, uint32_t itemSize);
    // src: PC_PDB_2019
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019
    ~BSFixedString();

    uint64_t unk00;
};

class BSScript
{
public:
    class Internal
    {
    public:
        class ReadableStringTable
        {
        public:
            // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
            class StringEntry
            {
            public:
                uint64_t unk00;
                BSFixedString unk08;
            };
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x142717c90
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = this->Allocate(newSize, sizeof(T));
        } else {
            result = this->Reallocate(newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSScript::Internal::ReadableStringTable::StringEntry, BSScrapArrayAllocator>::SetSize(uint32_t);
}   // namespace f4m_142717c90

// @f4 0x142717e10
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::_Delete   memory:1442
namespace f4m_142717e20 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Payload_FUN_1400390c0
{
public:
    ~Payload_FUN_1400390c0() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    char pad[8];
};

class Holder_142717e20
{
public:
    ~Holder_142717e20() throw()
    {
        if (object)
            delete object;
    }

    Payload_FUN_1400390c0* object;
};

void std_unique_ptr_Delete(Holder_142717e20* self)
{
    self->~Holder_142717e20();
}
}   // namespace f4m_142717e20

// @f4 0x142717e60
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::_Delete   memory:1442
namespace f4m_142717e70 {
extern "C" {
    void ScrapHeap_Deallocate(void* param1, void* param2);
    void BSTScatterTableBase_dtor(void* param);
}

void std_unique_ptr_Delete_2(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) + 8);
        BSTScatterTableBase_dtor(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) - 8);
        ScrapHeap_Deallocate(param1, param2);
    }
}
}   // namespace f4m_142717e70

// @f4 0x142717ee0
// std::unique_ptr<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>,std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> > >::reset   memory:1432
namespace f4m_142717ef0 {
struct Holder_142717ef0 {
    void* object;
};
void std_default_delete_op_call(Holder_142717ef0* holder, void* object);

// Replaces the held object, releasing the old one through std_default_delete_op_call.
void std_unique_ptr_reset_3(Holder_142717ef0* holder, void* object)
{
    void* old = holder->object;
    if (object != old) {
        if (old) {
            std_default_delete_op_call(holder, old);
        }
        holder->object = object;
    }
}
}   // namespace f4m_142717ef0

// @f4 0x142717f10
// std::unique_ptr<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>,std::default_delete<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> > >::reset   memory:1432
namespace f4m_142717f20 {
extern "C" void BSTObjectArena_dtor_2(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b09510_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset_2(FUN_140b09510_Struct* self, void* param_rdx)
{
    void* rbx = self->unk00;
    if (param_rdx == rbx) {
        return;
    }
    if (rbx != nullptr) {
        BSTObjectArena_dtor_2(rbx);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    self->unk00 = param_rdx;
}
}   // namespace f4m_142717f20

// @f4 0x142717f80
// std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage,BSTObjectArenaScrapAlloc,1>,std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::Str   memory:1432
namespace f4m_142717f90 {
extern "C" void BSTObjectArena_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b09510_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset(FUN_140b09510_Struct* self, void* param_rdx)
{
    void* rbx = self->unk00;
    if (param_rdx == rbx) {
        return;
    }
    if (rbx != nullptr) {
        BSTObjectArena_dtor(rbx);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    }
    self->unk00 = param_rdx;
}
}   // namespace f4m_142717f90

// @f4 0x142717ff0
// std::unique_ptr<BSTScrapHashMap<BSFixedString,unsigned int>,std::default_delete<BSTScrapHashMap<BSFixedString,unsigned int> > >::reset   memory:1432
namespace f4m_142718000 {
struct Object_142718000 {
    char pad00[8];
    char member[8];  // 08
};
void BSTScatterTableBase_dtor(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Replaces the held object, deleting the old one (BSTScatterTableBase_dtor, then its block 8 bytes before it).
void std_unique_ptr_reset_4(Object_142718000** holder, Object_142718000* object)
{
    Object_142718000* old = *holder;
    if (object != old) {
        if (old) {
            BSTScatterTableBase_dtor(old->member);
            char* block = reinterpret_cast<char*>(old) - 8;
            ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
        }
        *holder = object;
    }
}
}   // namespace f4m_142718000

// @f4 0x142b48250
// BSScript::`anonymous namespace'::`dynamic initializer for 'sBadTypeC''   bsscriptutilities.cpp:1096
namespace f4m_142b48260 {
class BSFixedString;

extern BSFixedString sBadTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sBadTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sBadTypeC()
{
    BSFixedString_ctor(&sBadTypeC_f, "<bad type>");
    atexit_f(BSScript_destroy_sBadTypeC);
}
}   // namespace f4m_142b48260

// @f4 0x142b48280
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b48290 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b48290

// @f4 0x142b482b0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sBoolArrayTypeC''   bsscriptutilities.cpp:1105
namespace f4m_142b482c0 {
extern unsigned char sBoolArrayTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sBoolArrayTypeC();

void BSScript_init_sBoolArrayTypeC()
{
    BSFixedString_ctor(sBoolArrayTypeC_f, "Bool[]");
    atexit_f(BSScript_destroy_sBoolArrayTypeC);
}
}   // namespace f4m_142b482c0

// @f4 0x142b482e0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sBoolTypeC''   bsscriptutilities.cpp:1104
namespace f4m_142b482f0 {
class BSFixedString;

extern BSFixedString sBoolTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sBoolTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sBoolTypeC()
{
    BSFixedString_ctor(&sBoolTypeC_f, "Bool");
    atexit_f(BSScript_destroy_sBoolTypeC);
}
}   // namespace f4m_142b482f0

// @f4 0x142b48310
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b48320 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b48320

// @f4 0x142b48340
// BSScript::`anonymous namespace'::`dynamic initializer for 'sFloatArrayTypeC''   bsscriptutilities.cpp:1103
namespace f4m_142b48350 {
extern unsigned char sFloatArrayTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sFloatArrayTypeC();

void BSScript_init_sFloatArrayTypeC()
{
    BSFixedString_ctor(sFloatArrayTypeC_f, "Float[]");
    atexit_f(BSScript_destroy_sFloatArrayTypeC);
}
}   // namespace f4m_142b48350

// @f4 0x142b48370
// BSScript::`anonymous namespace'::`dynamic initializer for 'sFloatTypeC''   bsscriptutilities.cpp:1102
namespace f4m_142b48380 {
class BSFixedString;

extern BSFixedString sFloatTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sFloatTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sFloatTypeC()
{
    BSFixedString_ctor(&sFloatTypeC_f, "Float");
    atexit_f(BSScript_destroy_sFloatTypeC);
}
}   // namespace f4m_142b48380

// @f4 0x142b483a0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sIntArrayTypeC''   bsscriptutilities.cpp:1101
namespace f4m_142b483b0 {
extern unsigned char sIntArrayTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sIntArrayTypeC();

void BSScript_init_sIntArrayTypeC()
{
    BSFixedString_ctor(sIntArrayTypeC_f, "Int[]");
    atexit_f(BSScript_destroy_sIntArrayTypeC);
}
}   // namespace f4m_142b483b0

// @f4 0x142b483d0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sIntTypeC''   bsscriptutilities.cpp:1100
namespace f4m_142b483e0 {
extern unsigned char sIntTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sIntTypeC();

void BSScript_init_sIntTypeC()
{
    BSFixedString_ctor(sIntTypeC_f, "Int");
    atexit_f(BSScript_destroy_sIntTypeC);
}
}   // namespace f4m_142b483e0

// @f4 0x142b48400
// BSScript::Internal::`anonymous namespace'::`dynamic initializer for 'sNativeFileNameC''   bsscriptutilities.cpp:1058
namespace f4m_142b48410 {
class BSFixedString;

extern BSFixedString sNativeFileNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Internal_destroy_sNativeFileNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Internal_init_sNativeFileNameC()
{
    BSFixedString_ctor(&sNativeFileNameC_f, "native");
    atexit_f(BSScript_Internal_destroy_sNativeFileNameC);
}
}   // namespace f4m_142b48410

// @f4 0x142b48430
// BSScript::`anonymous namespace'::`dynamic initializer for 'sNoneTypeC''   bsscriptutilities.cpp:1097
namespace f4m_142b48440 {
class BSFixedString;

extern BSFixedString sNoneTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sNoneTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sNoneTypeC()
{
    BSFixedString_ctor(&sNoneTypeC_f, "None");
    atexit_f(BSScript_destroy_sNoneTypeC);
}
}   // namespace f4m_142b48440

// @f4 0x142b48460
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b48470 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b48470

// @f4 0x142b48490
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b484a0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b484a0

// @f4 0x142b484c0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sStringArrayTypeC''   bsscriptutilities.cpp:1099
namespace f4m_142b484d0 {
extern unsigned char sStringArrayTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sStringArrayTypeC();

void BSScript_init_sStringArrayTypeC()
{
    BSFixedString_ctor(sStringArrayTypeC_f, "String[]");
    atexit_f(BSScript_destroy_sStringArrayTypeC);
}
}   // namespace f4m_142b484d0

// @f4 0x142b484f0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sStringTypeC''   bsscriptutilities.cpp:1098
namespace f4m_142b48500 {
class BSFixedString;

extern BSFixedString sStringTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sStringTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sStringTypeC()
{
    BSFixedString_ctor(&sStringTypeC_f, "String");
    atexit_f(BSScript_destroy_sStringTypeC);
}
}   // namespace f4m_142b48500

// @f4 0x142b48520
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b48530 {
// A pooled, shared string.  src: shared symbol map (class name and constructor)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();

    void* data;
};

extern BSFixedString sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();
int atexit_f(void (*function)());

// Start-up construction of a global string as the empty string, with its destructor scheduled for exit.
void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    new (&sUngroupedPropertyGroupNameC_f) BSFixedString("");
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b48530

// @f4 0x142b48550
// BSScript::`anonymous namespace'::`dynamic initializer for 'sVarArrayTypeC''   bsscriptutilities.cpp:1107
namespace f4m_142b48560 {
extern unsigned char sVarArrayTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sVarArrayTypeC();

void BSScript_init_sVarArrayTypeC()
{
    BSFixedString_ctor(sVarArrayTypeC_f, "Var[]");
    atexit_f(BSScript_destroy_sVarArrayTypeC);
}
}   // namespace f4m_142b48560

// @f4 0x142b48580
// BSScript::`anonymous namespace'::`dynamic initializer for 'sVarTypeC''   bsscriptutilities.cpp:1106
namespace f4m_142b48590 {
extern unsigned char sVarTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sVarTypeC();

void BSScript_init_sVarTypeC()
{
    BSFixedString_ctor(sVarTypeC_f, "Var");
    atexit_f(BSScript_destroy_sVarTypeC);
}
}   // namespace f4m_142b48590

// @f4 0x142c07710
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sBadTypeC''
namespace f4m_142c07720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBadTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sBadTypeC() { BSFixedString_dtor(&sBadTypeC_f); }
}   // namespace f4m_142c07720

// @f4 0x142c07720
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07730

// @f4 0x142c07730
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sBoolArrayTypeC''
namespace f4m_142c07740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBoolArrayTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sBoolArrayTypeC() { BSFixedString_dtor(&sBoolArrayTypeC_f); }
}   // namespace f4m_142c07740

// @f4 0x142c07740
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sBoolTypeC''
namespace f4m_142c07750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBoolTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sBoolTypeC() { BSFixedString_dtor(&sBoolTypeC_f); }
}   // namespace f4m_142c07750

// @f4 0x142c07750
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07760

// @f4 0x142c07760
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sFloatArrayTypeC''
namespace f4m_142c07770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFloatArrayTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sFloatArrayTypeC() { BSFixedString_dtor(&sFloatArrayTypeC_f); }
}   // namespace f4m_142c07770

// @f4 0x142c07770
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sFloatTypeC''
namespace f4m_142c07780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFloatTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sFloatTypeC() { BSFixedString_dtor(&sFloatTypeC_f); }
}   // namespace f4m_142c07780

// @f4 0x142c07780
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sIntArrayTypeC''
namespace f4m_142c07790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sIntArrayTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sIntArrayTypeC() { BSFixedString_dtor(&sIntArrayTypeC_f); }
}   // namespace f4m_142c07790

// @f4 0x142c07790
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sIntTypeC''
namespace f4m_142c077a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sIntTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sIntTypeC() { BSFixedString_dtor(&sIntTypeC_f); }
}   // namespace f4m_142c077a0

// @f4 0x142c077a0
// BSScript::Internal::`anonymous namespace'::`dynamic atexit destructor for 'sNativeFileNameC''
namespace f4m_142c077b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeFileNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Internal_destroy_sNativeFileNameC() { BSFixedString_dtor(&sNativeFileNameC_f); }
}   // namespace f4m_142c077b0

// @f4 0x142c077b0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sNoneTypeC''
namespace f4m_142c077c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNoneTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sNoneTypeC() { BSFixedString_dtor(&sNoneTypeC_f); }
}   // namespace f4m_142c077c0

// @f4 0x142c077c0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c077d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c077d0

// @f4 0x142c077d0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c077e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c077e0

// @f4 0x142c077e0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sStringArrayTypeC''
namespace f4m_142c077f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStringArrayTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sStringArrayTypeC() { BSFixedString_dtor(&sStringArrayTypeC_f); }
}   // namespace f4m_142c077f0

// @f4 0x142c077f0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sStringTypeC''
namespace f4m_142c07800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStringTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sStringTypeC() { BSFixedString_dtor(&sStringTypeC_f); }
}   // namespace f4m_142c07800

// @f4 0x142c07800
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07810

// @f4 0x142c07810
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sVarArrayTypeC''
namespace f4m_142c07820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sVarArrayTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sVarArrayTypeC() { BSFixedString_dtor(&sVarArrayTypeC_f); }
}   // namespace f4m_142c07820

// @f4 0x142c07820
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sVarTypeC''
namespace f4m_142c07830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sVarTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sVarTypeC() { BSFixedString_dtor(&sVarTypeC_f); }
}   // namespace f4m_142c07830
