#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141b41a50
// BSStringPool::InitSDM   bsfixedstring.cpp:888
namespace f4m_141b41a60 {
// Does nothing (an empty override or callback).
void BSStringPool_InitSDM()
{
}
}   // namespace f4m_141b41a60

// @f4 0x141b41a60
// BSStringPool::IterationCallback::~IterationCallback   bsfixedstring.cpp:955
namespace f4m_141b41a70 {
// The destructor of BSStringPool::IterationCallback: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSStringPool {
// src: RTTI
class IterationCallback {
public:
    virtual ~IterationCallback();
};
}

BSStringPool::IterationCallback::~IterationCallback()
{
}
}   // namespace f4m_141b41a70

// @f4 0x141b41a80
// BSStringPool::Iterate   bsfixedstring.cpp:933
namespace f4m_141b41a90 {
// Walks every string in the pool, bucket by bucket under each bucket's shared lock, handing each entry's text to the
// callback (wide strings to the first slot, narrow ones to the second).

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSStringPool
{
    class IterationCallback
    {
    public:
        virtual void VisitWide_(uint16_t ausBucket, void* apString) = 0;
        virtual void Visit_(uint16_t ausBucket, void* apString) = 0;
    };

    struct BucketLock_
    {
        long iState;
        uint32_t uiUnk04;
        uint64_t uiUnk08;
    };

    struct Entry
    {
        enum
        {
            FLAG_EXTERNAL_SHIFT = 14,
            FLAG_WIDE_SHIFT = 15
        };

        Entry* pNext;
        volatile uint32_t uiFlags;   // 0x08
        uint32_t uiUnk0C;
        Entry* pProxy;               // 0x10
        uint8_t ucData;              // 0x18
    };

    struct BucketTable_
    {
        Entry* pBuckets[0x10000];
        BucketLock_ Locks[0x80];
    };

    void Iterate(IterationCallback& aCallback);
}

BSStringPool::BucketTable_* GetBucketTable_f();             // `anonymous namespace'::GetBucketTable
void* BSStringPool_Entry_GetStringC(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (narrow)
void* BSStringPool_Entry_GetStringW(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (wide)

// src: PC_PDB_2019 0x141b41a90
void BSStringPool::Iterate(BSStringPool::IterationCallback& aCallback)
{
    BucketTable_* pTable = GetBucketTable_f();
    Entry** ppBucket = pTable->pBuckets;

    for (uint32_t i = 0; i < 0x10000; ++i, ++ppBucket)
    {
        uint16_t usBucket = static_cast<uint16_t>(i);
        uint32_t uiSpinCount = 0;
        BucketLock_* pLock = &pTable->Locks[usBucket & 0x7f];

        // Take the bucket's lock shared: bump the reader count while no writer holds the top bit.
        long iObserved = pLock->iState;
        long iExpected = iObserved & 0x7fffffffL;
        long iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
        if (iResult != iExpected)
        {
            for (;;)
            {
                if (iResult < 0)
                {
                    unsigned long uiMilliseconds;
                    if (uiSpinCount < 10000)
                    {
                        ++uiSpinCount;
                        uiMilliseconds = 0;
                    }
                    else
                    {
                        uiMilliseconds = 1;
                    }
                    Sleep(uiMilliseconds);
                    iResult = pLock->iState;
                }
                iExpected = iResult & 0x7fffffffL;
                iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
                if (iResult != iExpected)
                    continue;
                break;
            }
        }

        for (Entry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            void* pString;
            if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_WIDE_SHIFT) & 1)
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = BSStringPool_Entry_GetStringW(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.VisitWide_(usBucket, pString);
            }
            else
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = BSStringPool_Entry_GetStringC(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.Visit_(usBucket, pString);
            }
        }

        _InterlockedDecrement(&pLock->iState);
    }
}
}   // namespace f4m_141b41a90

// @f4 0x141b41bd0
// BSStringPool::KillSDM   bsfixedstring.cpp:901
namespace f4m_141b41be0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
uint64_t GetBucketTable_f();
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSStringPool_KillSDM(void)

{
  char *destination1;
  uint64_t *value2;
  uint64_t *value3;
  uint64_t *destination4;
  int64_t value5;
  
  destination4 = (uint64_t *)GetBucketTable_f();
  destination1 = (char *)(destination4 + 0x10100);
  if (*destination1 != '\0') {
    value5 = 0x10000;
    do {
      value3 = (uint64_t *)*destination4;
      while (value3 != (uint64_t *)0x0) {
        value2 = (uint64_t *)*value3;
        if (DAT_1438cce00 != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value3),(uint64_t)(0));
        value3 = value2;
      }
      *destination4 = 0;
      destination4 = destination4 + 1;
      value5 = value5 + -1;
    } while (value5 != 0);
    *destination1 = '\0';
  }
  return;
}
}   // namespace f4m_141b41be0

// @f4 0x141b41c90
// BSFixedString::BSFixedString   bsfixedstring.cpp:963
namespace f4m_141b41ca0 {
struct RefCountedNode_141b41ca0 {
    uint64_t unk00;                  
    uint32_t refCount;               
    uint32_t unk0c;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
};

extern RefCountedNode_141b41ca0* DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint8_t QEmptyString_2_destroy_empty;

void GetEntry(RefCountedNode_141b41ca0** global, void* data, int zero);
void atexit_f(void* data);

RefCountedNode_141b41ca0** BSFixedString_ctor(RefCountedNode_141b41ca0** handle)
{
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4170 = 0;
        DAT_1458d4178 = flags | 1;
        GetEntry(&DAT_1458d4170, reinterpret_cast<uint8_t*>(&DAT_142c4bb83), 0);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    RefCountedNode_141b41ca0* singleton = DAT_1458d4170;
    if (singleton != 0) {
        uint32_t observed = singleton->refCount;
        uint32_t expected;
        do {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&singleton->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = singleton;
    return handle;
}
}   // namespace f4m_141b41ca0

// @f4 0x141b41d30
// BSFixedString::BSFixedString   bsfixedstring.cpp:977
namespace f4m_141b41d40 {
namespace BSStringPool {
struct Entry;
}

void GetEntry(BSStringPool::Entry*& result, const char* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const char* string);

    BSStringPool::Entry* data;
};

// Looks the text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor)
BSFixedString::BSFixedString(const char* string)
    : data(0)
{
    if (string) {
        GetEntry(data, string, false);
    }
}
}   // namespace f4m_141b41d40

// @f4 0x141b41d60
// BSFixedString::BSFixedString   bsfixedstring.cpp:987
namespace f4m_141b41d70 {
struct Object_141b41d70 {
    uint64_t unk00;
    long refCountAndFlags;
};

struct RefPtr_141b41d70 {
    Object_141b41d70* object;
};

RefPtr_141b41d70* BSFixedString_ctor_2(RefPtr_141b41d70* self, Object_141b41d70** source)
{
    Object_141b41d70* incoming = *source;

    if (incoming != 0) {
        long current = incoming->refCountAndFlags;
        long expected;
        long incremented;
        do {
            expected = current;
            if ((unsigned int)(expected & 0x3fff) >= 0x3fffu) {
                break;
            }

            incremented = expected + 1;
            current = _InterlockedCompareExchange(&incoming->refCountAndFlags, incremented, expected);
        } while (current != expected);
    }

    self->object = incoming;
    return self;
}
}   // namespace f4m_141b41d70

// @f4 0x141b41db0
// BSFixedString::BSFixedString   bsfixedstring.cpp:993
namespace f4m_141b41dc0 {
struct ChainedEntry_141b45330;
char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* entry);

namespace BSStringPool {
class Entry {
public:
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry_141b45330* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData_141b45330(chained);
        return data;
    }

    static void Release(Entry*& arEntry);
};
}

class BSFixedStringCS {
public:
    const char* c_str() const { return pData ? pData->GetData() : 0; }

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedStringCS& aRhs);

    BSStringPool::Entry* pData;
};

void GetEntry(BSFixedString* result, const char* str, bool abCS);

// src: PC_PDB_2019 0x141b41dc0
BSFixedString::BSFixedString(const BSFixedStringCS& aRhs)
{
    pData = 0;
    const char* str = aRhs.c_str();
    BSStringPool::Entry* old = pData;
    if (str)
        GetEntry(this, str, false);
    else
        pData = 0;
    BSStringPool::Entry::Release(old);
}
}   // namespace f4m_141b41dc0

// @f4 0x141b41e30
// BSFixedString::BSFixedString   bsfixedstring.cpp:1002
namespace f4m_141b41e40 {
void* BSFixedString_ctor_3(void* rcx, void* rdx)
{
    void* temp = *static_cast<void**>(rdx);
    *static_cast<void**>(rcx) = temp;
    *static_cast<void**>(rdx) = nullptr;
    return rcx;
}
}   // namespace f4m_141b41e40

// @f4 0x141b41e50
// BSFixedString::~BSFixedString   bsfixedstring.cpp:970
namespace f4m_141b41e60 {
void BSStringPool_Entry_Release();

void BSFixedString_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace f4m_141b41e60

// @f4 0x141b41e60
// BSFixedString::operator<<   bsfixedstring.cpp:1010
namespace f4m_141b41e70 {
namespace BSStringPool {
struct Entry;
}

void GetEntry(BSStringPool::Entry*& result, const char* string, bool unk);
void BSStringPool_Entry_Release(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, Ref::Set)
BSFixedString& BSFixedString::operator=(const char* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        GetEntry(data, string, false);
    } else {
        data = 0;
    }
    BSStringPool_Entry_Release(&old);
    return *this;
}
}   // namespace f4m_141b41e70

// @f4 0x141b41ec0
// BSFixedString::operator=   bsfixedstring.cpp:1031
namespace f4m_141b41ed0 {
struct RefCountedNode_141b41ed0 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void BSStringPool_Entry_Release(RefCountedNode_141b41ed0** slot);

RefCountedNode_141b41ed0** BSFixedString_op_assign(RefCountedNode_141b41ed0** handle, RefCountedNode_141b41ed0** source)
{
    RefCountedNode_141b41ed0* incoming = *source;
    RefCountedNode_141b41ed0* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b41ed0* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release(&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b41ed0

// @f4 0x141b41f30
// BSFixedString::operator=   bsfixedstring.cpp:1045
namespace f4m_141b41f40 {
struct ChainedEntry_141b45330;

char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* a_entry);

struct PoolEntry
{
	bool IsShallow() const { return ((flags >> 14) & 1) != 0; }

	const char* GetData()
	{
		return IsShallow() ? ChainedEntry_GetData_141b45330(chained) : reinterpret_cast<const char*>(this + 1);
	}

	PoolEntry*              next;     // 00
	uint32_t                flags;    // 08
	uint32_t                length;   // 0C
	ChainedEntry_141b45330* chained;  // 10
};

void BSStringPool_Entry_Release(PoolEntry** a_entry);  // release entry

class FixedString
{
public:
	void GetEntry(const char* a_string, bool a_caseSensitive);  // set from string
	FixedString& BSFixedString_op_assign_2(const FixedString& a_rhs);

	const char* c_str() const { return data ? data->GetData() : 0; }

	PoolEntry* data;  // 00
};

FixedString& FixedString::BSFixedString_op_assign_2(const FixedString& a_rhs)
{
	const char* string = a_rhs.c_str();
	PoolEntry* old = data;
	if (string)
		GetEntry(string, false);
	else
		data = 0;
	BSStringPool_Entry_Release(&old);
	return *this;
}
}   // namespace f4m_141b41f40

// @f4 0x141b41fb0
// BSFixedString::operator=   bsfixedstring.cpp:1057
namespace f4m_141b41fc0 {
extern "C" void* BSFixedString_op_assign_3(void* dest, void* src)
{
    void* src_val = *static_cast<void**>(src);
    void* dest_val = *static_cast<void**>(dest);

    if (src_val != dest_val)
    {
        *static_cast<void**>(dest) = src_val;
        *static_cast<void**>(src) = dest_val;
    }

    return dest;
}
}   // namespace f4m_141b41fc0

// @f4 0x141b41fd0
// BSFixedString::QString   bsfixedstring.cpp:1068
namespace f4m_141b41fe0 {
uint64_t BSStringPool_Entry_GetStringC(uint64_t);

uint64_t BSFixedString_QString(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint32_t value81 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
        if (!((static_cast<uint8_t>((value81 >> 14)) & 1) == 0)) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
            return BSStringPool_Entry_GetStringC(value181);
        } else {
            return value1 + 0x18;
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_141b41fe0

// @f4 0x141b42000
// BSFixedString::operator!   bsfixedstring.cpp:1075
namespace f4m_141b42010 {
struct Object_141b42010
{
    bool BSFixedString_op_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42010::BSFixedString_op_not() const
{
    return value == NULL;
}
}   // namespace f4m_141b42010

// @f4 0x141b42010
// operator==   bsfixedstring.cpp:1090
namespace f4m_141b42020 {
struct ChainedEntry_141b45330;
char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* entry);

struct StringEntry_141b42020 {
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry_141b45330* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData_141b45330(chained);
        return data;
    }
};

struct FixedString_141b42020 {
    StringEntry_141b42020* entry;

    const char* c_str() const { return entry ? entry->GetData() : 0; }

    bool op_equals(const char* other) const;
};

bool FixedString_141b42020::op_equals(const char* other) const
{
    bool result = false;
    if (!c_str())
        result = other == 0;
    else if (other)
        result = _stricmp(c_str(), other) == 0;
    return result;
}
}   // namespace f4m_141b42020

// @f4 0x141b420f0
// operator!=   bsfixedstring.cpp:1108
namespace f4m_141b42100 {
unsigned char op_equals();

bool op_differs()
{
    unsigned char result = op_equals();
    return result == 0;
}
}   // namespace f4m_141b42100

// @f4 0x141b42110
// operator==   bsfixedstring.cpp:1117
namespace f4m_141b42120 {
// src: reasoned name

void* op_equals(void*, void*);

void* op_equals_2(char* rcx, char* rdx)
{
    return op_equals(rdx, rcx);
}
}   // namespace f4m_141b42120

// @f4 0x141b42130
// operator!=   bsfixedstring.cpp:1126
namespace f4m_141b42140 {
uint8_t op_equals(void*, void*);

bool op_differs_2(void* object, void* object2)
{
    return op_equals(object2, object) == 0;
}
}   // namespace f4m_141b42140

// @f4 0x141b42160
// BSFixedString::QLength   bsfixedstring.cpp:1081
namespace f4m_141b42170 {
struct FUN_141b42170_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t BSStringPool_Entry_GetLength(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct FUN_141b42170_Ref
{
    uint32_t BSFixedString_QLength() const;
    FUN_141b42170_Data* data;
};

uint32_t FUN_141b42170_Ref::BSFixedString_QLength() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetLength(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace f4m_141b42170

// @f4 0x141b42190
// BSFixedStringW::BSFixedStringW   bsfixedstring.cpp:1135
namespace f4m_141b421a0 {
struct RefCountedNode_141b421a0 {
    uint64_t unk00;            
    uint32_t refCount;         
    uint32_t unk0c;            
};

extern uint32_t DAT_145b67560;
extern RefCountedNode_141b421a0* DAT_145b67558;
extern uint8_t DAT_142e0f314;
extern uint8_t QEmptyString_2_destroy_empty_2;

void GetEntry_2(RefCountedNode_141b421a0** slot, const void* source, int arg);
void atexit_f(void* object);

RefCountedNode_141b421a0** BSFixedStringW_ctor(RefCountedNode_141b421a0** handle)
{
    uint32_t flags = DAT_145b67560;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145b67558 = 0;
        DAT_145b67560 = flags;
        GetEntry_2(&DAT_145b67558, &DAT_142e0f314, 0);
        atexit_f(&QEmptyString_2_destroy_empty_2);
    }

    RefCountedNode_141b421a0* ptr = DAT_145b67558;
    if (ptr != 0)
    {
        uint32_t observed = ptr->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&ptr->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = ptr;
    return handle;
}
}   // namespace f4m_141b421a0

// @f4 0x141b42230
// BSFixedStringW::BSFixedStringW   bsfixedstring.cpp:1149
namespace f4m_141b42240 {
void GetEntry_2(void* object, void* source, uint8_t flag);

void* BSFixedStringW_ctor_2(void* object, void* source)
{
    *static_cast<void**>(object) = nullptr;
    if (source)
        GetEntry_2(object, source, 0);
    return object;
}
}   // namespace f4m_141b42240

// @f4 0x141b422b0
// BSFixedStringW::BSFixedStringW   bsfixedstring.cpp:1165
namespace f4m_141b422c0 {
struct ChainedEntry_141b45350;
char* ChainedEntry_GetData_141b45350(ChainedEntry_141b45350* chained) throw();

struct StringEntry_141b422c0
{
    char pad00[8];
    uint32_t flags;                     // 0x08
    char pad0c[4];
    ChainedEntry_141b45350* chained;    // 0x10
    char chars[1];                      // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }
    const char* GetData() { return IsChained() ? ChainedEntry_GetData_141b45350(chained) : chars; }
};

// A BSFixedString held in a local; released by BSStringPool_Entry_Release.
class BSFixedString_FUN_141b42fd0
{
public:
    ~BSFixedString_FUN_141b42fd0() throw();

    StringEntry_141b422c0* data;
};

class BSFixedString_141b422c0
{
public:
    StringEntry_141b422c0* data;
};

void GetEntry_2(BSFixedString_141b422c0* self, const char* string, bool collapse) throw();

BSFixedString_141b422c0* BSFixedStringW_ctor_3(BSFixedString_141b422c0* self, const BSFixedString_141b422c0* source) throw()
{
    self->data = 0;
    const char* string = (const char*)source->data;
    if (string)
    {
        StringEntry_141b422c0* entry = (StringEntry_141b422c0*)string;
        if (entry->IsChained())
            string = ChainedEntry_GetData_141b45350(entry->chained);
        else
            string = entry->chars;
    }
    BSFixedString_FUN_141b42fd0 previous;
    previous.data = self->data;
    if (string)
        GetEntry_2(self, string, false);
    else
        self->data = 0;
    return self;
}
}   // namespace f4m_141b422c0

// @f4 0x141b42360
// BSFixedStringW::operator<<   bsfixedstring.cpp:1220
namespace f4m_141b42370 {
extern "C" void GetEntry_2(void* self, void* ptr, uint32_t flags);
extern "C" void BSStringPool_Entry_Release(void* self);

struct Cls_141b42370 {
    void* ptr;
};

extern "C" Cls_141b42370* BSFixedStringW_op_shift_left(Cls_141b42370* self, void* ptr)
{
    void* old = self->ptr;
    if (ptr != nullptr) {
        GetEntry_2(self, ptr, 0);
        BSStringPool_Entry_Release(&old);
    } else {
        self->ptr = nullptr;
        BSStringPool_Entry_Release(&old);
    }
    return self;
}
}   // namespace f4m_141b42370

// @f4 0x141b423c0
// BSFixedStringW::operator=   bsfixedstring.cpp:1182
namespace f4m_141b423d0 {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void BSStringPool_Entry_Release(RefCountedNode** slot);

RefCountedNode** BSFixedStringW_op_assign(RefCountedNode** handle, RefCountedNode** source)
{
    RefCountedNode* incoming = *source;
    RefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release(&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b423d0

// @f4 0x141b42430
// BSFixedStringW::operator=   bsfixedstring.cpp:1196
namespace f4m_141b42440 {
extern "C" const wchar_t* BSStringPool_Entry_GetStringW(void* entry);
extern "C" void GetEntry_2(void* self, const wchar_t* data, int flag);
extern "C" void BSStringPool_Entry_Release(void** entry);

struct Entry { uint8_t pad[8]; uint32_t flags; uint8_t pad2[4]; void* field10; };
struct Rhs { Entry* entry; };
struct BSFixedStringW { Entry* entry; BSFixedStringW& operator=(const Rhs& rhs); };

// src: PC_PDB_2019 0x141b42440
BSFixedStringW& BSFixedStringW::operator=(const Rhs& rhs)
{
    Entry* e = rhs.entry;
    const wchar_t* s = e ? (((unsigned char)((uint32_t)e->flags >> 14) & 1)
        ? BSStringPool_Entry_GetStringW(e->field10)
        : (const wchar_t*)((uint8_t*)e + 0x18)) : 0;
    Entry* old = this->entry;
    if (s)
    {
        GetEntry_2(this, s, 0);
        BSStringPool_Entry_Release((void**)&old);
    }
    else
    {
        this->entry = 0;
        BSStringPool_Entry_Release((void**)&old);
    }
    return *this;
}
}   // namespace f4m_141b42440

// @f4 0x141b42510
// operator==   bsfixedstring.cpp:1261
namespace f4m_141b42520 {
struct StringPoolEntry;
const wchar_t* BSStringPool_Entry_GetStringW(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? BSStringPool_Entry_GetStringW(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

bool op_equals_3(const FixedWideString& left, const wchar_t* other)
{
    return EqualsIgnoringCase(other, left);
}
}   // namespace f4m_141b42520

// @f4 0x141b425f0
// operator!=   bsfixedstring.cpp:1279
namespace f4m_141b42600 {
unsigned char op_equals_3();

bool op_differs_3()
{
    unsigned char result = op_equals_3();
    return result == 0;
}
}   // namespace f4m_141b42600

// @f4 0x141b42630
// operator!=   bsfixedstring.cpp:1297
namespace f4m_141b42640 {
uint8_t op_equals_3(void*, void*);

bool op_differs_4(void* object, void* object2)
{
    return op_equals_3(object2, object) == 0;
}
}   // namespace f4m_141b42640

// @f4 0x141b42690
// BSFixedStringCS::BSFixedStringCS   bsfixedstring.cpp:1306
namespace f4m_141b426a0 {
struct RefCountedGlobal_141b426a0 {
    uint64_t unk00;                      
    uint32_t refCount;                   
};

struct ResultSlot_141b426a0 {
    RefCountedGlobal_141b426a0* object;  
};

extern uint32_t DAT_1458d0688;
extern RefCountedGlobal_141b426a0* DAT_1458d0680;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty_3;

void GetEntry(RefCountedGlobal_141b426a0** target, const char* name, bool flag);
void atexit_f(void* object);

ResultSlot_141b426a0* BSFixedStringCS_ctor(ResultSlot_141b426a0* result)
{
    uint32_t flags = DAT_1458d0688;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_1458d0680 = 0;
        DAT_1458d0688 = flags;
        GetEntry(&DAT_1458d0680, &DAT_142c4bb83, true);
        atexit_f(&QEmptyString_2_destroy_empty_3);
    }

    RefCountedGlobal_141b426a0* object = DAT_1458d0680;
    if (object != 0)
    {
        uint32_t observed = object->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((expected & 0x3fff) >= 0x3fff)
                break;
            observed = (uint32_t)_InterlockedCompareExchange((long*)&object->refCount, (long)(expected + 1), (long)expected);
        } while (observed != expected);
    }

    result->object = object;
    return result;
}
}   // namespace f4m_141b426a0

// @f4 0x141b42730
// BSFixedStringCS::BSFixedStringCS   bsfixedstring.cpp:1320
namespace f4m_141b42740 {
struct Object
{
    void* unknown000;
};

void GetEntry(Object* object, void* source, bool flag);

Object* BSFixedStringCS_ctor_2(Object* object, void* source)
{
    object->unknown000 = NULL;
    if (source != NULL)
        GetEntry(object, source, true);
    return object;
}
}   // namespace f4m_141b42740

// @f4 0x141b42760
// BSFixedStringCS::BSFixedStringCS   bsfixedstring.cpp:1330
namespace f4m_141b42770 {
namespace BSStringPool {
struct Entry {
    Entry* next;
    volatile long flags;

    void Acquire()
    {
        long current = flags;
        long expected;
        do {
            expected = current;
            if (static_cast<unsigned long>(current & 0x3fff) >= 0x3fff)
                break;
            current = _InterlockedCompareExchange(&flags, current + 1, expected);
        } while (current != expected);
    }
};
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);

private:
    BSStringPool::Entry* entry;
};

// src: PC_PDB_2019 0x141b42770
BSFixedStringCS::BSFixedStringCS(const BSFixedStringCS& other)
{
    BSStringPool::Entry* value = other.entry;
    if (value)
        value->Acquire();
    entry = value;
}
}   // namespace f4m_141b42770

// @f4 0x141b427b0
// BSFixedStringCS::BSFixedStringCS   bsfixedstring.cpp:1335
namespace f4m_141b427c0 {
extern "C" void* BSFixedStringCS_ctor_3(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_141b427c0

// @f4 0x141b427d0
// BSFixedStringCS::~BSFixedStringCS   bsfixedstring.cpp:1313
namespace f4m_141b427e0 {
void BSStringPool_Entry_Release();

void BSFixedStringCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace f4m_141b427e0

// @f4 0x141b427e0
// BSFixedStringCS::operator<<   bsfixedstring.cpp:1343
namespace f4m_141b427f0 {
// src: reasoned name — interns text and stores the resulting handle in *self.
void** GetEntry(void** self, const char* text, bool caseSensitive);
// src: reasoned name — releases the handle stored at *slot.
void BSStringPool_Entry_Release(void** slot);

// src: reasoned name — BSFixedString::operator=(const char*): replaces a string
// handle with the interned form of text and releases the previous handle.
void** AssignStringHandle(void** self, const char* text)
{
    void* previous = *self;
    if (text)
        GetEntry(self, text, true);
    else
        *self = nullptr;
    BSStringPool_Entry_Release(&previous);
    return self;
}
}   // namespace f4m_141b427f0

// @f4 0x141b42840
// BSFixedStringCS::operator=   bsfixedstring.cpp:1364
namespace f4m_141b42850 {
struct RefCountedNode_141b41ed0;

struct RefCountedNode_141b42850 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void BSStringPool_Entry_Release(RefCountedNode_141b41ed0**);

RefCountedNode_141b42850** BSFixedStringCS_op_assign(RefCountedNode_141b42850** handle, RefCountedNode_141b42850** source)
{
    RefCountedNode_141b42850* incoming = *source;
    RefCountedNode_141b42850* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b42850* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release((RefCountedNode_141b41ed0**)&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b42850

// @f4 0x141b428b0
// BSFixedStringCS::operator=   bsfixedstring.cpp:1378
namespace f4m_141b428c0 {
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringCS_op_assign_2(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace f4m_141b428c0

// @f4 0x141b428f0
// BSFixedStringCS::QString   bsfixedstring.cpp:1391
namespace f4m_141b42900 {
// A block whose data is either held inline after its header or reached through another object
// (bit 14 of the flags word says which).
struct DataBlock_141b42900
{
	void*        m_header;    // 00
	unsigned int m_flags;     // 08
	unsigned int m_unk0C;     // 0C
	void*        m_external;  // 10
	char         m_inline;    // 18 (start of the inline data)

	bool IsExternal() const { return (m_flags >> 14) & 1; }
};

void* BSStringPool_Entry_GetStringC(void* a_external);

struct BlockHandle_141b42900
{
	DataBlock_141b42900* m_block;  // 00

	void* BSFixedStringCS_QString();
};

// Returns the block's data: the external object's data when the block is external, else the
// inline data after the header; none without a block.
void* BlockHandle_141b42900::BSFixedStringCS_QString()
{
	DataBlock_141b42900* block = m_block;
	if (block)
	{
		if (block->IsExternal())
			return BSStringPool_Entry_GetStringC(block->m_external);
		return &block->m_inline;
	}
	return 0;
}
}   // namespace f4m_141b42900

// @f4 0x141b42920
// BSFixedStringCS::operator!   bsfixedstring.cpp:1398
namespace f4m_141b42930 {
struct Object_141b42930
{
    bool BSFixedStringCS_op_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42930::BSFixedStringCS_op_not() const
{
    return value == NULL;
}
}   // namespace f4m_141b42930

// @f4 0x141b42930
// operator==   bsfixedstring.cpp:1413
namespace f4m_141b42940 {
struct StringEntry
{
    StringEntry* next;
    uint32_t flags;
    StringEntry* target;
    char text[1];

    bool IsIndirect() const
    {
        return (flags & 0x4000) ? true : false;
    }
};

const char* BSStringPool_Entry_GetStringC(const StringEntry* entry);

struct FixedString
{
    const StringEntry* entry;

    const char* Data() const
    {
        return entry ? (entry->IsIndirect() ? BSStringPool_Entry_GetStringC(entry->target) : entry->text) : 0;
    }
};

__forceinline bool EqualText(const char* text, const FixedString* string)
{
    if (string->Data())
    {
        if (text)
            return _stricmp(string->Data(), text) == 0;
        return false;
    }
    return text == 0;
}

bool op_equals_4(const FixedString* string, const char* text)
{
    return EqualText(text, string);
}
}   // namespace f4m_141b42940

// @f4 0x141b42a10
// operator!=   bsfixedstring.cpp:1431
namespace f4m_141b42a20 {
unsigned char op_equals_4();

bool op_differs_5()
{
    unsigned char result = op_equals_4();
    return result == 0;
}
}   // namespace f4m_141b42a20

// @f4 0x141b42a30
// operator==   bsfixedstring.cpp:1440
namespace f4m_141b42a40 {
// src: reasoned name

void* op_equals_4(void*, void*);

void* op_equals_5(char* rcx, char* rdx)
{
    return op_equals_4(rdx, rcx);
}
}   // namespace f4m_141b42a40

// @f4 0x141b42a50
// operator!=   bsfixedstring.cpp:1449
namespace f4m_141b42a60 {
uint8_t op_equals_4(void*, void*);

bool op_differs_6(void* object, void* object2)
{
    return op_equals_4(object2, object) == 0;
}
}   // namespace f4m_141b42a60

// @f4 0x141b42a80
// BSFixedStringCS::QLength   bsfixedstring.cpp:1404
namespace f4m_141b42a90 {
struct FUN_141b42a90_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t BSStringPool_Entry_GetLength(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct FUN_141b42a90_Ref
{
    uint32_t BSFixedStringCS_QLength() const;
    FUN_141b42a90_Data* data;
};

uint32_t FUN_141b42a90_Ref::BSFixedStringCS_QLength() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetLength(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace f4m_141b42a90

// @f4 0x141b42ab0
// BSFixedStringWCS::BSFixedStringWCS   bsfixedstring.cpp:1458
namespace f4m_141b42ac0 {
struct RefCountedNode_141b42ac0
{
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

extern uint32_t DAT_145b67570;
extern RefCountedNode_141b42ac0* DAT_145b67568;
extern uint8_t DAT_142e0f314;
extern uint8_t QEmptyString_2_destroy_empty_4;

void GetEntry_2(void* destination, void* source, uint8_t flag);
void atexit_f(void* arg);

RefCountedNode_141b42ac0** BSFixedStringWCS_ctor(RefCountedNode_141b42ac0** out)
{
    uint32_t flags = DAT_145b67570;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145b67568 = 0;
        DAT_145b67570 = flags;
        GetEntry_2(&DAT_145b67568, &DAT_142e0f314, 1);
        atexit_f(&QEmptyString_2_destroy_empty_4);
    }

    RefCountedNode_141b42ac0* node = DAT_145b67568;
    if (node != 0)
    {
        uint32_t observed = node->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&node->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *out = node;
    return out;
}
}   // namespace f4m_141b42ac0

// @f4 0x141b42b50
// BSFixedStringWCS::BSFixedStringWCS   bsfixedstring.cpp:1472
namespace f4m_141b42b60 {
namespace BSStringPool {
struct Entry;
}

void GetEntry_2(BSStringPool::Entry*& result, const wchar_t* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Looks the wide text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor_w)
BSFixedString::BSFixedString(const wchar_t* string)
    : data(0)
{
    if (string) {
        GetEntry_2(data, string, true);
    }
}
}   // namespace f4m_141b42b60

// @f4 0x141b42b80
// BSFixedStringWCS::BSFixedStringWCS   bsfixedstring.cpp:1482
namespace f4m_141b42b90 {
struct BSStringPoolEntry {
    uint8_t pad00[8];
    volatile long refCount;
};

class BSFixedStringWCS
{
public:
    BSStringPoolEntry* pData;
    BSFixedStringWCS(const BSFixedStringWCS& aRhs);
};

// src: PC_PDB_2019 0x141b42b90
BSFixedStringWCS::BSFixedStringWCS(const BSFixedStringWCS& aRhs)
{
    BSStringPoolEntry* entry = aRhs.pData;
    if (entry)
    {
        long count = entry->refCount;
        long originalCount;
        do
        {
            originalCount = count;
            if (((uint32_t)originalCount & 0x3fff) >= 0x3fff)
                break;
            count = _InterlockedCompareExchange(&entry->refCount, originalCount + 1, originalCount);
        } while (count != originalCount);
    }
    pData = entry;
}
}   // namespace f4m_141b42b90

// @f4 0x141b42bd0
// BSFixedStringWCS::BSFixedStringWCS   bsfixedstring.cpp:1487
namespace f4m_141b42be0 {
extern "C" void* BSFixedStringWCS_ctor_2(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_141b42be0

// @f4 0x141b42bf0
// BSFixedStringWCS::~BSFixedStringWCS   bsfixedstring.cpp:1465
namespace f4m_141b42c00 {
void BSStringPool_Entry_Release();

void BSFixedStringWCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace f4m_141b42c00

// @f4 0x141b42c00
// BSFixedStringWCS::operator<<   bsfixedstring.cpp:1523
namespace f4m_141b42c10 {
namespace BSStringPool {
struct Entry;
}

void GetEntry_2(BSStringPool::Entry*& result, const wchar_t* string, bool unk);
void BSStringPool_Entry_Release(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the wide text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, SetWideString)
BSFixedString& BSFixedString::operator=(const wchar_t* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        GetEntry_2(data, string, true);
    } else {
        data = 0;
    }
    BSStringPool_Entry_Release(&old);
    return *this;
}
}   // namespace f4m_141b42c10

// @f4 0x141b42c60
// BSFixedStringWCS::operator=   bsfixedstring.cpp:1495
namespace f4m_141b42c70 {
struct RefCountedNode_141b41ed0;

struct RefCountedNode_141b42c70 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void BSStringPool_Entry_Release(RefCountedNode_141b41ed0**);

RefCountedNode_141b42c70** BSFixedStringWCS_op_assign(RefCountedNode_141b42c70** handle, RefCountedNode_141b42c70** source)
{
    RefCountedNode_141b42c70* incoming = *source;
    RefCountedNode_141b42c70* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b42c70* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release((RefCountedNode_141b41ed0**)&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b42c70

// @f4 0x141b42cd0
// BSFixedStringWCS::operator=   bsfixedstring.cpp:1509
namespace f4m_141b42ce0 {
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringWCS_op_assign_2(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace f4m_141b42ce0

// @f4 0x141b42d10
// BSFixedStringWCS::QString   bsfixedstring.cpp:1542
namespace f4m_141b42d20 {
struct FUN_141b42d20_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* BSStringPool_Entry_GetStringW(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct FUN_141b42d20_Ref
{
    void* BSFixedStringWCS_QString() const;
    FUN_141b42d20_Data* data;
};

void* FUN_141b42d20_Ref::BSFixedStringWCS_QString() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetStringW(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace f4m_141b42d20

// @f4 0x141b42d40
// BSFixedStringWCS::operator!   bsfixedstring.cpp:1549
namespace f4m_141b42d50 {
struct Object_141b42d50
{
    bool BSFixedStringWCS_op_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42d50::BSFixedStringWCS_op_not() const
{
    return value == NULL;
}
}   // namespace f4m_141b42d50

// @f4 0x141b42d50
// operator==   bsfixedstring.cpp:1564
namespace f4m_141b42d60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StringPoolEntry;
const wchar_t* BSStringPool_Entry_GetStringW(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? BSStringPool_Entry_GetStringW(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

// operator== in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): operator==)
bool op_equals_6(const FixedWideString& left, const wchar_t* other)
{
    return EqualsIgnoringCase(other, left);
}
}   // namespace f4m_141b42d60

// @f4 0x141b42e30
// operator!=   bsfixedstring.cpp:1582
namespace f4m_141b42e40 {
unsigned char op_equals_6();

bool op_differs_7()
{
    unsigned char result = op_equals_6();
    return result == 0;
}
}   // namespace f4m_141b42e40

// @f4 0x141b42e70
// operator!=   bsfixedstring.cpp:1600
namespace f4m_141b42e80 {
uint8_t op_equals_6(void*, void*);

bool op_differs_8(void* object, void* object2)
{
    return op_equals_6(object2, object) == 0;
}
}   // namespace f4m_141b42e80

// @f4 0x141b42ea0
// BSFixedStringWCS::QLength   bsfixedstring.cpp:1555
namespace f4m_141b42eb0 {
struct Data_141b42eb0
{
    char pad00[8];
    uint32_t flags;         // 0x08
    uint32_t pad0c;
    union
    {
        void* ptr;
        uint32_t value;
    };                      // 0x10

    bool IsPtr() const { return (flags >> 14) & 1; }
};

uint32_t BSStringPool_Entry_GetLength(void* ptr);

struct Handle_141b42eb0
{
    Data_141b42eb0* data;   // 0x00

    uint32_t BSFixedStringWCS_QLength();
};

uint32_t Handle_141b42eb0::BSFixedStringWCS_QLength()
{
    Data_141b42eb0* d = data;
    if (d)
    {
        if (d->IsPtr())
            return BSStringPool_Entry_GetLength(d->ptr);
        return d->value;
    }
    return 0;
}
}   // namespace f4m_141b42eb0

// @f4 0x141b42ed0
// UnitTestBSFixedString   bsfixedstring.cpp:1606
namespace f4m_141b42ee0 {
// Does nothing (an empty override or callback).
void UnitTestBSFixedString()
{
}
}   // namespace f4m_141b42ee0

// @f4 0x141b42ee0
// `anonymous namespace'::GetBucketTable   bsfixedstring.cpp:202
namespace f4m_141b42ef0 {
extern uint32_t DAT_145be7d90;
extern uint8_t DAT_145be7d80;
extern uint8_t DAT_145be7580[128 * 16];
extern uint8_t instance_f[0x80000];
extern void GetBucketTable_2_destroy_instance();
extern "C" void* memset(void*, int, size_t);
extern "C" int atexit(void (*)());

namespace A0xa4725341 {
class BucketTable
{
public:
    uint8_t buckets[0x80000];
};
}

namespace {
A0xa4725341::BucketTable& GetBucketTable()
{
    if (!(DAT_145be7d90 & 1))
    {
        DAT_145be7d90 |= 1;
        int count = 0x7f;
        uint32_t value = 0;
        uint32_t* lock = (uint32_t*)DAT_145be7580;
        do
        {
            --count;
            *lock = value;
            lock = (uint32_t*)((uint8_t*)lock + 0x10);
        } while (count >= 0);

        DAT_145be7d80 = 1;
        memset(instance_f, 0, 0x80000);
        atexit(GetBucketTable_2_destroy_instance);
    }
    return *(A0xa4725341::BucketTable*)instance_f;
}
}
}   // namespace f4m_141b42ef0

// @f4 0x141b42fc0
// BSStringPool::Entry::Release   bsfixedstring.cpp:375
namespace f4m_141b42fd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSStringPool {
    class Entry {
    public:
        enum {
            kRefCountMask = 0x3FFF,
            kShallow = 1 << 14
        };

        static void Release(Entry*& arpEntry);
        bool IsShallow() const { return (uiFlags >> 14) & 1; }

    private:
        static void Free(Entry* apEntry);

    public:
        Entry* pLeft;
        volatile unsigned int uiFlags;
        unsigned __int64 uiLengthOrPtr;
    };
};

struct BSSafeSleep {
    BSSafeSleep() : uiAttempts(0) {}
    void Wait() {
        if (uiAttempts < 10000) {
            ++uiAttempts;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    unsigned int uiAttempts;
};

struct BucketLock {
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&lLock, (long)0x80000000, 0) != 0) {
            sleeper.Wait();
        }
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
    char pad[12];
};

struct BucketTable {
    BSStringPool::Entry* pBuckets[0x10000];
    BucketLock Locks[0x80];
    bool bInitialized;
};

extern BucketTable& GetBucketTable_f();

// src: PC_PDB_2019 0x141b42fd0
void BSStringPool::Entry::Release(Entry*& arpEntry) {
    if (arpEntry) {
        BucketTable& table = GetBucketTable_f();
        if (table.bInitialized) {
            bool bFreed = false;
            unsigned int uiFlags = arpEntry->uiFlags;
            bool bDone;
            do {
                unsigned int uiExpected = uiFlags;
                if ((uiExpected & kRefCountMask) == 1) {
                    unsigned __int64 uiIndex = (unsigned short)(uiFlags >> 16);
                    BSAutoLock<BucketLock> lock(table.Locks[uiIndex & 0x7F]);
                    uiExpected = arpEntry->uiFlags;
                    if ((uiExpected & kRefCountMask) == 1) {
                        Entry** ppEntry = &table.pBuckets[uiIndex];
                        while (!bFreed && *ppEntry) {
                            if (*ppEntry == arpEntry) {
                                *ppEntry = (*ppEntry)->pLeft;
                                bFreed = true;
                            } else {
                                ppEntry = &(*ppEntry)->pLeft;
                            }
                        }
                        bDone = true;
                    } else {
                        uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                        bDone = uiFlags == uiExpected;
                    }
                } else {
                    if ((uiExpected & kRefCountMask) >= kRefCountMask) {
                        break;
                    }
                    uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                    bDone = uiFlags == uiExpected;
                }
            } while (!bDone);

            if (bFreed) {
                if (arpEntry->IsShallow()) {
                    Entry* premoteEntry = (Entry*)arpEntry->uiLengthOrPtr;
                    Release(premoteEntry);
                }
                Free(arpEntry);
            }
        }
    }
    arpEntry = 0;
}
}   // namespace f4m_141b42fd0

// @f4 0x141b43180
// BSStringPool::Entry::Create   bsfixedstring.cpp:481
namespace f4m_141b43190 {
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

class BSStringPool
{
public:
    class Entry;
};

class BSStringPool::Entry
{
public:
    static void Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);

private:
    static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

public:
    Entry* pLeft;
    volatile unsigned int uiFlags;
    unsigned int pad;
    unsigned __int64 uiLengthOrPtr;
    char data[1];
};

BSStringPool::Entry** GetBucketTable_f();

// src: PC_PDB_2019 0x141b43190
void BSStringPool::Entry::Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* pEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength)
        memcpy_s(pEntry->data, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    pEntry->uiFlags = ((((unsigned int)ausCRC << 1) | (unsigned int)abIsWChar) << 15) | 1;
    Entry** ppBucket = GetBucketTable_f() + ausCRC;
    pEntry->pLeft = *ppBucket;
    *ppBucket = pEntry;
    apResult = pEntry;
}
}   // namespace f4m_141b43190

// @f4 0x141b43220
// BSStringPool::Entry::CreateAfter   bsfixedstring.cpp:500
namespace f4m_141b43230 {
class BSStringPool
{
public:
    class Entry
    {
    public:
        static void CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                unsigned int auiStringLength, unsigned int auiLenInBytesWithNull,
                                bool abIsWChar);
        static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

        Entry* pLeft;
        volatile unsigned int uiFlags;
        uint32_t pad0c;
        unsigned __int64 uiLengthOrPtr;
    };
};

// src: PC_PDB_2019 0x141b43230
void BSStringPool::Entry::CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                      unsigned int auiStringLength,
                                      unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* newEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(newEntry + 1, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    }

    // Keep the previous entry's high flag bits and start the new entry with a reference count of one.
    unsigned int uiFlags = ((apPrevEntry->uiFlags / 65536u) * 65536u) | 1u;
    if (apPrevEntry != nullptr) {
        uiFlags |= static_cast<unsigned int>(abIsWChar) << 15;
    }
    newEntry->uiFlags = uiFlags;
    newEntry->pLeft = apPrevEntry->pLeft;
    apResult = apPrevEntry->pLeft = newEntry;
}
}   // namespace f4m_141b43230

// @f4 0x141b432c0
// BSStringPool::Entry::CreateIndirect   bsfixedstring.cpp:515
namespace f4m_141b432d0 {
struct StringEntry_141b432d0
{
    StringEntry_141b432d0* next;    // 0x00
    volatile uint32_t flags;            // 0x08
    uint32_t pad0c;
    StringEntry_141b432d0* source;  // 0x10
};

StringEntry_141b432d0* BSStringPool_Entry_Allocate(void* a, uint32_t b);
StringEntry_141b432d0** GetBucketTable_f();

void BSStringPool_Entry_CreateIndirect(StringEntry_141b432d0** out, StringEntry_141b432d0* src, uint16_t length)
{
    StringEntry_141b432d0* entry = BSStringPool_Entry_Allocate(0, 0);
    uint32_t packed = ((src->flags >> 15) & 1) | (length * 2);
    entry->flags = (packed << 15) | 0x4001;
    entry->source = src;
    uint32_t old = src->flags;
    uint32_t seen;
    do
    {
        seen = old;
        if ((old & 0x3fff) >= 0x3fff)
            break;
        old = _InterlockedCompareExchange((long*)&src->flags, old + 1, old);
    } while (old != seen);

    StringEntry_141b432d0** table = GetBucketTable_f();
    if (length == (uint16_t)(src->flags >> 16))
    {
        entry->next = src->next;
        src->next = entry;
    }
    else
    {
        entry->next = table[length];
        table[length] = entry;
    }
    *out = entry;
}
}   // namespace f4m_141b432d0

// @f4 0x141b43450
// BSStringPool::Entry::CreateNoLink   bsfixedstring.cpp:560
namespace f4m_141b43460 {
// BSStringPool::Entry  // src: PDB 1.10.155
struct BSStringPoolEntry {
    BSStringPoolEntry* pLeft;
    unsigned int uiFlags;
    unsigned __int64 uiLengthOrPtr;
};

// BSStringPool::Entry::Allocate  // src: PDB 1.10.155
extern "C" BSStringPoolEntry* BSStringPool_Entry_Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

// BSStringPool::Entry::CreateNoLink  // src: PDB 1.10.155
void BSStringPool_Entry_CreateNoLink(BSStringPoolEntry** apResult, const void* apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull)
{
    BSStringPoolEntry* entry = BSStringPool_Entry_Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(&entry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
        *apResult = entry;
    } else {
        *apResult = entry;
    }
}
}   // namespace f4m_141b43460

// @f4 0x141b434d0
// BSStringPool::Entry::Free   bsfixedstring.cpp:576
namespace f4m_141b434e0 {
// BSStringPool::Entry  // src: PDB 1.10.155
struct BSStringPoolEntry
{
    BSStringPoolEntry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned __int64 uiLengthOrPtr;  // 0x10
};

extern unsigned char DAT_1438cc980[];  // MemoryManager cbuffer
extern unsigned DAT_1438cce00;         // MemoryManager initFence

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" unsigned int BSStringPool_Entry_GetLength(BSStringPoolEntry* entry);    // BSStringPool::Entry::GetLength  // src: PDB 1.10.155

// BSStringPool::Entry::Free  // src: PDB 1.10.155
void BSStringPool_Entry_Free(BSStringPoolEntry* apEntry)
{
    unsigned char flagByte = (unsigned char)(apEntry->uiFlags >> 14);
    if ((flagByte & 1u) == 0)
    {
        flagByte = (unsigned char)(apEntry->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            BSStringPool_Entry_GetLength((BSStringPoolEntry*)apEntry->uiLengthOrPtr);
        (void)apEntry->uiFlags;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, apEntry, false);
}
}   // namespace f4m_141b434e0

// @f4 0x141b43560
// `anonymous namespace'::GenerateCaseInsensitiveCRC   bsfixedstring.cpp:635
namespace f4m_141b43570 {
extern "C" __declspec(dllimport) uint64_t tolower(...);

extern uint8_t usCRCTable_f;

int GenerateCaseInsensitiveCRC_f(uint16_t *a1,char *a2)
{
    char v1;
    int v2;
    uint32_t v3;
    int v4;

    v1 = *a2;
    v3 = 0;
    v4 = 0;
    if (v1 != '\0') {
        do {
            a2 = a2 + 1;
            v2 = (int)(tolower((int)v1));
            v3 = (uint32_t)*(uint16_t *)(&usCRCTable_f + (uint64_t)(((int)(char)v2 ^ v3) & 0xff) * 2) ^ v3 >> 8;
            v4 = v4 + 1;
            v1 = *a2;
        } while (v1 != '\0');
        *a1 = (short)v3;
    }
    else {
        *a1 = 0;
    }
    return v4;
}
}   // namespace f4m_141b43570

// @f4 0x141b435f0
// `anonymous namespace'::GenerateCaseSensitiveCRC   bsfixedstring.cpp:659
namespace f4m_141b43600 {
extern const unsigned short usCRCTable_f[256];

// src: PC_PDB_2019 0x141b43600 (nonymous namespace'::GenerateCaseSensitiveCRC; ?A0x namespace hash cannot be reproduced)
unsigned int GenerateCaseSensitiveCRC_f(unsigned short& ausCRC, const char* apString)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    for (const char* p = apString; *p; ++p, ++i)
        crc = usCRCTable_f[(crc ^ *p) & 0xFF] ^ (crc >> 8);
    ausCRC = (unsigned short)crc;
    return i;
}
}   // namespace f4m_141b43600

// @f4 0x141b43660
// `anonymous namespace'::GenerateCaseInsensitiveCRC   bsfixedstring.cpp:681
namespace f4m_141b43670 {
extern "C" {
__declspec(dllimport) unsigned short towlower(unsigned short aChar); // msvcr110.dll!towlower
}

extern const unsigned short usCRCTable_f[256];

// anonymous namespace::GenerateCaseInsensitiveCRC  // src: PDB 1.10.155
unsigned int GenerateCaseInsensitiveCRC_2(unsigned short* ausCRC, const wchar_t* apString)
{
    unsigned short character = *apString;
    const wchar_t* cursor = apString;
    unsigned int crc = 0;
    unsigned int length = 0;

    if (*apString != 0)
    {
        do
        {
            ++cursor;
            unsigned short lowered = towlower(character);
            length++;
            unsigned int index = (crc ^ lowered) & 0xff;
            unsigned int mixed = (crc >> 8) ^ usCRCTable_f[index];
            unsigned int t0 = mixed;
            crc = (t0 >> 8) ^ usCRCTable_f[(mixed ^ lowered >> 8) & 0xff];
            character = *cursor;
        } while (*cursor != 0);

        *ausCRC = (unsigned short)crc;
    }
    else
    {
        *ausCRC = 0;
    }
    return length;
}
}   // namespace f4m_141b43670

// @f4 0x141b43710
// `anonymous namespace'::GenerateCaseSensitiveCRC   bsfixedstring.cpp:706
namespace f4m_141b43720 {
extern const unsigned short usCRCTable_f[256];   // usCRCTable

// `anonymous namespace'::GenerateCaseSensitiveCRC (BSSystem/BSFixedString.cpp); the anonymous namespace
// decoration is unit-specific, so the target keeps its placeholder name.
// src: PC_PDB_2019 0x141b43720
unsigned int GenerateCaseSensitiveCRC_2(unsigned short& ausCRC, const wchar_t* apString)
{
    unsigned int uiCRC = 0;
    unsigned int uiLength = 0;
    while (*apString) {
        wchar_t c = *apString++;
        uiCRC = usCRCTable_f[(uiCRC ^ c) & 0xff] ^ (uiCRC >> 8);
        uiCRC = usCRCTable_f[(uiCRC ^ (c >> 8)) & 0xff] ^ (uiCRC >> 8);
        ++uiLength;
    }
    ausCRC = (unsigned short)uiCRC;
    return uiLength;
}
}   // namespace f4m_141b43720

// @f4 0x141b437e0
// <lambda_bef22a035c12b07a77d7b98bc893f08b>::operator()   bsfixedstring.cpp:780
namespace f4m_141b437f0 {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b437f0 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create. Name unknown.
void lambda_bef22a03_op_call(Request_141b437f0* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace f4m_141b437f0

// @f4 0x141b43870
// <lambda_b0e97e04e22c3caf4bae00b67273ba06>::operator()   bsfixedstring.cpp:814
namespace f4m_141b43880 {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b43880 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create and marks it done. Name unknown.
void lambda_b0e97e04_op_call(Request_141b43880* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace f4m_141b43880

// @f4 0x141b43930
// <lambda_40be333a47a1abdde4f6d91d7071617c>::operator()   bsfixedstring.cpp:863
namespace f4m_141b43940 {
extern "C" {
    void BSStringPool_Entry_CreateAfter(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void lambda_40be333a_op_call(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    BSStringPool_Entry_CreateAfter(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}
}   // namespace f4m_141b43940

// @f4 0x141b439b0
// <lambda_8d6226470466e7e3d7759e92a3fd3d60>::operator()   bsfixedstring.cpp:780
namespace f4m_141b439c0 {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b439c0 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create. Name unknown.
void lambda_8d622647_op_call(Request_141b439c0* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace f4m_141b439c0

// @f4 0x141b43a40
// <lambda_dec0f2890a6bff79375611752fb866b9>::operator()   bsfixedstring.cpp:814
namespace f4m_141b43a50 {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request_141b43a50 {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create and marks it done. Name unknown.
void lambda_dec0f289_op_call(Request_141b43a50* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace f4m_141b43a50

// @f4 0x141b43b00
// <lambda_018133612f1021970b7fc7559982d2f1>::operator()   bsfixedstring.cpp:863
namespace f4m_141b43b10 {
extern "C" {
    void BSStringPool_Entry_CreateAfter(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void lambda_01813361_op_call(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    BSStringPool_Entry_CreateAfter(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}
}   // namespace f4m_141b43b10

// @f4 0x141b43b40
// `anonymous namespace'::FindEntry<char>   bsfixedstring.cpp:733
namespace f4m_141b43b50 {
struct ChainedEntry {
    ChainedEntry* next;
    volatile long flags;
    void* extData;
    char inlineStr[1];

    bool IsNarrow() const { return (~((uint32_t)flags >> 15)) & 1; }
    bool IsChained() const { return ((uint32_t)flags >> 14) & 1; }
};

extern "C" {
ChainedEntry** GetBucketTable_f();
char* BSStringPool_Entry_GetStringC(void*);
__declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
}

extern "C" bool FindEntry_f(ChainedEntry** outEntry, const char* str, uint16_t bucketIdx, bool caseSensitive) {
    ChainedEntry** table = GetBucketTable_f();
    ChainedEntry* e = table[bucketIdx];
    if (caseSensitive) {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? BSStringPool_Entry_GetStringC(e->extData) : e->inlineStr;
                if (strcmp(s, str) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    } else {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? BSStringPool_Entry_GetStringC(e->extData) : e->inlineStr;
                if (_stricmp(s, str) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    }
    *outEntry = e;
    if (e) {
        uint32_t cur = (uint32_t)e->flags;
        uint32_t prev;
        do {
            prev = cur;
            if ((prev & 0x3fff) >= 0x3fff) {
                break;
            }
            cur = (uint32_t)_InterlockedCompareExchange(&e->flags, (long)(prev + 1), (long)prev);
        } while (cur != prev);
    }
    return e != 0;
}
}   // namespace f4m_141b43b50

// @f4 0x141b43c70
// `anonymous namespace'::FindEntry<wchar_t>   bsfixedstring.cpp:733
namespace f4m_141b43c80 {
// src: PC_PDB_2019 0x141b43c80
// `anonymous namespace'::FindEntry<wchar_t>  (BSSystem/BSFixedString.cpp)

class BSStringPool
{
public:
    class Entry
    {
    public:
        Entry* pLeft;                   // +0x00
        volatile unsigned int uiFlags;  // +0x08
        unsigned __int64 uiLengthOrPtr; // +0x10
        wchar_t str[1];                 // +0x18

        bool HasString() const
        {
            unsigned int shifted = uiFlags >> 15;
            return (shifted & 1) != 0;
        }

        const wchar_t* GetData() const;
    };
};

extern "C" BSStringPool::Entry** GetBucketTable_f();
extern "C" const wchar_t* BSStringPool_Entry_GetStringW(const void* apEntry);

const wchar_t* BSStringPool::Entry::GetData() const
{
    unsigned int shifted = uiFlags >> 14;
    if ((shifted & 1) != 0)
        return BSStringPool_Entry_GetStringW((const void*)uiLengthOrPtr);
    return str;
}

namespace {
bool FindEntry(BSStringPool::Entry*& apResult, const wchar_t* apString,
               unsigned short ausCRC, bool abCaseSensitive)
{
    BSStringPool::Entry* pEntry = GetBucketTable_f()[ausCRC];

    if (abCaseSensitive)
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (wcscmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }
    else
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (_wcsicmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }

    apResult = pEntry;
    if (pEntry)
    {
        unsigned int uiFlags = pEntry->uiFlags;
        unsigned int uiOld;
        do
        {
            uiOld = uiFlags;
            if ((uiFlags & 0x3fff) >= 0x3fff)
                break;
            uiFlags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pEntry->uiFlags, (long)(uiOld + 1), (long)uiOld);
        } while (uiFlags != uiOld);
    }
    return pEntry != 0;
}
}
}   // namespace f4m_141b43c80

// @f4 0x141b44aa0
// `anonymous namespace'::BucketTable::AlignedLock::WithTryPromoteToWrite<<lambda_018133612f1021970b7fc7559982d2f1> >   bsfixedstring.cpp:171
namespace f4m_141b44ab0 {
// BucketTable_AlignedLock_WithTryPromoteToWrite: tries once to run a job under a state word. When the word goes from 1 to its busy bit (0x80000000) in
// one compare-exchange, the job's six values are handed to BSStringPool_Entry_CreateAfter between two memory fences and the word is
// cleared; otherwise the word is decremented and the caller's spin count decides the sleep (0 ms for the first 10000
// tries, then 1 ms). The answer is whether the job ran. The job is a private stand-in in own words.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Job
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    uint32_t unknown01c;
    bool unknown020;
};

void BSStringPool_Entry_CreateAfter(void* first, void* second, void* third, uint32_t fourth, uint32_t fifth, bool sixth);

bool BucketTable_AlignedLock_WithTryPromoteToWrite(long* state, uint32_t* spinCount, const Job* job)
{
    bool acquired = _InterlockedCompareExchange(state, static_cast<long>(0x80000000), 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_CreateAfter(job->unknown000, job->unknown008, job->unknown010, job->unknown018, job->unknown01c,
                      job->unknown020);
        _mm_mfence();
        _InterlockedExchange(state, 0);
    }
    else
    {
        _InterlockedDecrement(state);
        if (*spinCount < 10000)
        {
            ++*spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace f4m_141b44ab0

// @f4 0x141b44f90
// BSAutoLock<`anonymous namespace'::BucketTable::AlignedLock,BSAutoLockReadLockPolicy>::BSAutoLock<`anonymous namespace'::BucketTable::AlignedLock,BSAutoLockReadLockPolicy>   bsautolock.h:99
namespace f4m_141b44fa0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ReadGuard_141b44fa0
{
    volatile long* lock;        // 0x00
};

ReadGuard_141b44fa0* BSAutoLock_ctor(ReadGuard_141b44fa0* guard, volatile long* lock)
{
    guard->lock = lock;
    uint32_t spins = 0;
    long expected = *lock & 0x7fffffff;
    long seen = _InterlockedCompareExchange(lock, expected + 1, expected);
    while (seen != expected)
    {
        if (seen < 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            seen = *lock;
        }
        expected = seen & 0x7fffffff;
        seen = _InterlockedCompareExchange(lock, expected + 1, expected);
    }
    return guard;
}
}   // namespace f4m_141b44fa0

// @f4 0x141b45000
// BSAutoLock<`anonymous namespace'::BucketTable::AlignedLock,BSAutoLockWriteLockPolicy>::BSAutoLock<`anonymous namespace'::BucketTable::AlignedLock,BSAutoLockWriteLockPolicy>   bsautolock.h:99
namespace f4m_141b45010 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A lock word whose top bit is set while a writer holds it.
struct WriteLockWord {
    // Takes the lock for writing, giving up the processor between tries: without sleeping for the first 10000
    // tries, then one millisecond at a time.
    void LockForWrite()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 0x80000000, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    }

    long state;
};

// Holds a lock for writing for as long as it lives.
struct WriteLockGuard {
    WriteLockGuard(WriteLockWord* lock);

    WriteLockWord* lock;
};

WriteLockGuard::WriteLockGuard(WriteLockWord* lock) : lock(lock)
{
    lock->LockForWrite();
}
}   // namespace f4m_141b45010

// @f4 0x141b450a0
// `anonymous namespace'::BucketTable::BucketTable   bsfixedstring.cpp:65
namespace f4m_141b450b0 {
struct StringEntry;

struct PoolLock
{
    uint32_t owner;
    uint32_t count;
    void* waiters;
};

struct StringPool
{
    static const size_t BucketCount = 65536;
    static const int StripeCount = 128;

    StringEntry* buckets[BucketCount];
    PoolLock locks[StripeCount];
    bool initialized;

    StringPool* BucketTable_ctor();
};

StringPool* StringPool::BucketTable_ctor()
{
    PoolLock* lock = locks;
    for (int remaining = StripeCount - 1; remaining >= 0; --remaining)
    {
        lock->owner = 0;
        ++lock;
    }

    initialized = true;
    memset(buckets, 0, sizeof(buckets));
    return this;
}
}   // namespace f4m_141b450b0

// @f4 0x141b45150
// `anonymous namespace'::BucketTable::~BucketTable   bsfixedstring.cpp:66
namespace f4m_141b45160 {
// Does nothing (an empty override or callback).
void BucketTable_dtor()
{
}
}   // namespace f4m_141b45160

// @f4 0x141b45160
// BSFixedStringW::operator wchar_t const *   bsfixedstring.h:168
namespace f4m_141b45170 {
struct FUN_141b45170_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* BSStringPool_Entry_GetStringW(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct FUN_141b45170_Ref
{
    void* BSFixedStringW_op_convert() const;
    FUN_141b45170_Data* data;
};

void* FUN_141b45170_Ref::BSFixedStringW_op_convert() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetStringW(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace f4m_141b45170

// @f4 0x141b45190
// BSFixedStringWCS::operator wchar_t const *   bsfixedstring.h:311
namespace f4m_141b451a0 {
// BSStringPool::Entry                                       // src: PDB 1.10.155
struct BSStringPoolEntry
{
    BSStringPoolEntry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned int pad0C;              // 0x0C
    unsigned __int64 uiLengthOrPtr;  // 0x10
    wchar_t characters[1];           // 0x18
};

// BSFixedStringWCS                                          // src: PDB 1.10.155
struct BSFixedStringWCS
{
    BSStringPoolEntry* pData;  // 0x00
};

extern "C" wchar_t const* BSStringPool_Entry_GetStringW(unsigned __int64 lengthOrPtr);

// BSFixedStringWCS::operator wchar_t const *               // src: PDB 1.10.155
wchar_t const* BSFixedStringWCS_op_convert(BSFixedStringWCS* self)
{
    BSStringPoolEntry* pData = self->pData;
    if (pData != nullptr)
    {
        unsigned char flagByte = (unsigned char)(pData->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            return BSStringPool_Entry_GetStringW(pData->uiLengthOrPtr);
        return pData->characters;
    }
    return nullptr;
}
}   // namespace f4m_141b451a0

// @f4 0x141b451c0
// BSStringPool::IterationCallback::`scalar deleting destructor'
namespace f4m_141b451d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0f320[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSStringPool_IterationCallback_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e0f320;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b451d0

// @f4 0x141b45210
// `anonymous namespace'::BucketTable::AlignedLock::AcquireRead   bsfixedstring.cpp:93
namespace f4m_141b45220 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Acquires the lock word by atomically incrementing it while the busy bit is clear;
// backs off with Sleep when the lock is held. src: modding community (BSSpinLock)
void BucketTable_AlignedLock_AcquireRead(uint32_t* lock, uint32_t* spinCount) {
    long* p = (long*)lock;
    long old = *p;
    long cleared = old & 0x7FFFFFFF;
    old = _InterlockedCompareExchange(p, cleared + 1, cleared);
    if (old == cleared)
        return;
    for (;;) {
        if (old < 0) {
            uint32_t c = *spinCount;
            if (c < 10000) {
                *spinCount = c + 1;
                Sleep(0);
            } else {
                Sleep(1);
            }
            old = *p;
        }
        cleared = old & 0x7FFFFFFF;
        old = _InterlockedCompareExchange(p, cleared + 1, cleared);
        if (old == cleared)
            break;
    }
}
}   // namespace f4m_141b45220

// @f4 0x141b452a0
// BSStringPool::Entry::GetLength   bsfixedstring.cpp:268
namespace f4m_141b452b0 {
struct ChainedEntry_141b452b0
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry_141b452b0* next;

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

unsigned int BSStringPool_Entry_GetLength(ChainedEntry_141b452b0* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the dword at +0x10)
unsigned int ChainedEntry_GetValue_141b452b0(ChainedEntry_141b452b0* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetLength(entry->next);
    return *(unsigned int*)&entry->next;
}
}   // namespace f4m_141b452b0

// @f4 0x141b452c0
// `anonymous namespace'::BucketTable::GetLock   bsfixedstring.cpp:195
namespace f4m_141b452d0 {
// src: reasoned; a 16-byte entry
struct Entry_141b452d0 {
    void* unk[2];
};

// src: reasoned; address of entry 0x8000 + the low seven bits of the index. Name unknown.
Entry_141b452d0* BucketTable_GetLock(Entry_141b452d0* table, unsigned short index)
{
    return &table[(unsigned long long)(index & 0x7f) + 0x8000];
}
}   // namespace f4m_141b452d0

// @f4 0x141b452e0
// BSStringPool::Entry::GetSizeInBytes   bsfixedstring.cpp:311
namespace f4m_141b452f0 {
// The object holding the flags and the value/slot at +0x10.  src: reasoned name
struct Object
{
    uint8_t  pad8[8];
    uint32_t field8;    // +0x08
    uint8_t  pad0c[4];
    uint64_t field10;   // +0x10
};

// Resolves the value slot.  src: reasoned name
extern "C" uint32_t BSStringPool_Entry_GetLength(void* p);

// Computes the shifted value.  src: reasoned name
uint64_t BSStringPool_Entry_GetSizeInBytes(Object* self)
{
    uint32_t value;
    bool flag = ((self->field8 >> 14) & 1) != 0;
    if (flag)
        value = BSStringPool_Entry_GetLength((void*)self->field10);
    else
        value = (uint32_t)self->field10;

    uint8_t shift = (uint8_t)((self->field8 >> 15) & 1);
    return (uint64_t)(value + 1) << shift;
}
}   // namespace f4m_141b452f0

// @f4 0x141b45320
// BSStringPool::Entry::GetStringC   bsfixedstring.cpp:272
namespace f4m_141b45330 {
struct ChainedEntry_141b45330
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry_141b45330* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* BSStringPool_Entry_GetStringC(ChainedEntry_141b45330* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetStringC(entry->next);
    return entry->data;
}
}   // namespace f4m_141b45330

// @f4 0x141b45340
// BSStringPool::Entry::GetStringW   bsfixedstring.cpp:276
namespace f4m_141b45350 {
struct ChainedEntry_141b45350
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry_141b45350* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* BSStringPool_Entry_GetStringW(ChainedEntry_141b45350* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData_141b45350(ChainedEntry_141b45350* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetStringW(entry->next);
    return entry->data;
}
}   // namespace f4m_141b45350

// @f4 0x141b45360
// BSAutoLockReadLockPolicy<`anonymous namespace'::BucketTable::AlignedLock>::Lock   bsautolock.h:62
namespace f4m_141b45370 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Lock_141b45370 {
    volatile long raw;
};

void target_141b45370(Lock_141b45370* self) {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)self->raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = self->raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    }
}
}   // namespace f4m_141b45370

// @f4 0x141b453c0
// BSAutoLockWriteLockPolicy<`anonymous namespace'::BucketTable::AlignedLock>::Lock   bsautolock.h:79
namespace f4m_141b453d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct WriteLock
{
    long state;
    void BSAutoLockWriteLockPolicy_Lock();
};

void WriteLock::BSAutoLockWriteLockPolicy_Lock()
{
    const long writerHeld = static_cast<long>(0x80000000u);
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&state, writerHeld, 0) != 0)
    {
        unsigned long delay;
        if (attempts < 10000)
        {
            ++attempts;
            delay = 0;
        }
        else
        {
            delay = 1;
        }
        Sleep(delay);
    }
}
}   // namespace f4m_141b453d0

// @f4 0x141b45420
// `anonymous namespace'::BucketTable::AlignedLock::LockForRead   bsfixedstring.cpp:121
namespace f4m_141b45430 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Lock_141b45370 {
    volatile long raw;
};

void BucketTable_AlignedLock_LockForRead(Lock_141b45370* self) {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)self->raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = self->raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    }
}
}   // namespace f4m_141b45430

// @f4 0x141b45480
// `anonymous namespace'::BucketTable::AlignedLock::LockForWrite   bsfixedstring.cpp:145
namespace f4m_141b45490 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Read/write lock word: bit 31 is the writer, the low bits count readers.
struct ReadWriteLock
{
    long lockWord;

    void BucketTable_AlignedLock_LockForWrite();
};

// Takes the lock for writing, spinning (then sleeping) until no reader or writer holds it.
void ReadWriteLock::BucketTable_AlignedLock_LockForWrite()
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(&lockWord, (long)0x80000000, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
}
}   // namespace f4m_141b45490

// @f4 0x141b454f0
// BSFixedStringW::QEmptyString   bsfixedstring.h:187
namespace f4m_141b45500 {
extern int DAT_145b67560;
extern unsigned char DAT_142e0f314[];
extern void* DAT_145b67558;
void GetEntry_2(void*, void*, int);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_5();

void* BSFixedStringW_QEmptyString()
{
    if ((DAT_145b67560 & 1) == 0)
    {
        DAT_145b67558 = 0;
        DAT_145b67560 = DAT_145b67560 | 1;
        GetEntry_2(&DAT_145b67558, DAT_142e0f314, 0);
        atexit_f(QEmptyString_2_destroy_empty_5);
    }
    return &DAT_145b67558;
}
}   // namespace f4m_141b45500

// @f4 0x141b45550
// BSFixedStringWCS::QEmptyString   bsfixedstring.h:330
namespace f4m_141b45560 {
extern int DAT_145b67570;
extern unsigned char DAT_142e0f314[];
extern void* DAT_145b67568;
void GetEntry_2(void*, void*, unsigned char);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_6();

void* BSFixedStringWCS_QEmptyString()
{
    if ((DAT_145b67570 & 1) == 0)
    {
        DAT_145b67568 = 0;
        DAT_145b67570 = DAT_145b67570 | 1;
        GetEntry_2(&DAT_145b67568, DAT_142e0f314, 1);
        atexit_f(QEmptyString_2_destroy_empty_6);
    }
    return &DAT_145b67568;
}
}   // namespace f4m_141b45560

// @f4 0x142bfdd10
// `BSFixedStringW::QEmptyString'::`2'::`dynamic atexit destructor for 'empty''
namespace f4m_142bfdd20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b67558;
void BSStringPool_Entry_Release(void *object);

void QEmptyString_2_destroy_empty_5() { BSStringPool_Entry_Release(&DAT_145b67558); }
}   // namespace f4m_142bfdd20

// @f4 0x142bfdd20
// `BSFixedStringWCS::QEmptyString'::`2'::`dynamic atexit destructor for 'empty''
namespace f4m_142bfdd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b67568;
void BSStringPool_Entry_Release(void *object);

void QEmptyString_2_destroy_empty_6() { BSStringPool_Entry_Release(&DAT_145b67568); }
}   // namespace f4m_142bfdd30

// @f4 0x142bfdd30
// ``anonymous namespace'::GetBucketTable'::`2'::`dynamic atexit destructor for 'instance''
namespace f4m_142bfdd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_f;
void BucketTable_dtor(void *object);

void GetBucketTable_2_destroy_instance_2() { BucketTable_dtor(&instance_f); }
}   // namespace f4m_142bfdd40
