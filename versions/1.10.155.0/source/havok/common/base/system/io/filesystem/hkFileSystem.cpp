#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x1416de470
// hkFileSystem::Entry::getName   hkfilesystem.cpp:51
namespace f4m_1416de480 {
struct PathHolder_1416de480
{
    uint64_t unk00;
    const char* path;
};

const char* hkString_strRchr(const char* text, int character);

const char* hkFileSystem_Entry_getName(PathHolder_1416de480* holder)
{
    const char* found = hkString_strRchr((const char*)((uintptr_t)holder->path & ~(uintptr_t)1), 0x2f);
    if (found != 0)
    {
        const char* p = found;
        do
        {
            ++p;
        } while (*p == '/');
        if (*p != 0)
            return p;
    }
    return (const char*)((uintptr_t)holder->path & ~(uintptr_t)1);
}
}   // namespace f4m_1416de480

// @f4 0x1416de4e0
// hkFileSystem::Entry::setAll   hkfilesystem.cpp:70
namespace f4m_1416de4f0 {
class hkStringPtr
{
public:
	hkStringPtr& operator=(const char* s);
	const char* m_stringAndFlag;
};

template <class BITS, class STORAGE>
class hkFlags
{
public:
	STORAGE m_storage;
};

class hkFileSystem
{
public:
	typedef __int64 TimeStamp;

	class Entry
	{
	public:
		enum FlagValues {};
		void setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz);

		hkFileSystem* m_fs;                          // 00
		hkStringPtr m_path;                          // 08
		TimeStamp m_mtime;                           // 10
		__int64 m_size;                              // 18
		hkFlags<FlagValues, unsigned int> m_flags;   // 20
	};
};

// src: PC_PDB_2019 0x1416de4f0
void hkFileSystem::Entry::setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz)
{
	m_fs = fs;
	m_path = fullPath;
	m_flags = flags;
	m_mtime = mt;
	m_size = sz;
}
}   // namespace f4m_1416de4f0

// @f4 0x1416de530
// hkFileSystem::Entry::openReader   hkfilesystem.cpp:34
namespace f4m_1416de540 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hkFileSystem_Entry_openReader(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  ((Callback4V)(*(uint64_t *)(*(int64_t *)*argument1 + 0x20)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument1[1] & 0xfffffffffffffffe), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1416de540

// @f4 0x1416de560
// hkFileSystem::Entry::openWriter   hkfilesystem.cpp:39
namespace f4m_1416de570 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hkFileSystem_Entry_openWriter(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  ((Callback4V)(*(uint64_t *)(*(int64_t *)*argument1 + 0x28)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument1[1] & 0xfffffffffffffffe), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1416de570

// @f4 0x1416de690
// hkFileSystem::Iterator::advance   hkfilesystem.cpp:97
namespace f4m_1416de6a0 {
// src: PC_PDB_2019 0x1416de6a0

class hkFileSystem
{
public:
    struct Entry
    {
        hkStringPtr m_name;
        unsigned char m_pad[0x28 - sizeof(hkStringPtr)];
    };

    struct Impl : public hkReferencedObject
    {
        virtual bool getNext(Entry& entry);
    };

    class Iterator
    {
    public:
        bool advance();

        hkRefPtr<hkFileSystem> m_fs;
        const char* m_wildcard;
        hkRefPtr<Impl> m_impl;
        Entry m_entry;
        hkArray<hkStringPtr, hkContainerHeapAllocator> m_todo;
    };

    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual hkRefNew<Impl> createIterator(const char* name, const char* wildcard);
};

// src: PC_PDB_2019 0x1416de6a0
bool hkFileSystem::Iterator::advance()
{
    for (;;)
    {
        if (m_impl.val())
        {
            if (m_impl->getNext(m_entry))
                return true;

            m_impl = (Impl*)0;
        }

        if (m_todo.getSize() == 0)
            return false;

        hkStringPtr& top = m_todo.back();
        m_impl = m_fs->createIterator(top.cString(), m_wildcard);

        m_todo.popBack(1);
    }
}
}   // namespace f4m_1416de6a0

// @f4 0x1416de7c0
// hkFileSystem::Iterator::nameAcceptable   hkfilesystem.cpp:123
namespace f4m_1416de7d0 {
extern "C" char* hkString_endsWith(char* result, const char* str, const char* suffix);

typedef struct
{
    typedef struct
    {
        static bool nameAcceptable(const char* name, const char* wildcard);
    } Iterator;
} hkFileSystem;

bool hkFileSystem::Iterator::nameAcceptable(const char* name, const char* wildcard) // src: PC_PDB_2019 0x1416de7d0
{
    const char first = name[0];
    if (first == 0)
        return false;
    if (first == '.')
    {
        const char second = name[1];
        if (second == 0 || (second == '.' && name[2] == 0))
            return false;
    }
    if (wildcard == nullptr)
        return true;
    char result;
    return hkString_endsWith(&result, name, wildcard + 1)[0] != 0;
}
}   // namespace f4m_1416de7d0

// @f4 0x1416deac0
// hkArrayUtil::constructWithCopy<hkStringPtr>   hkarrayutil.inl:33
namespace f4m_1416dead0 {
struct Item8_1416dead0 {
    void* unk00; 
};

void hkStringPtr_ctor(Item8_1416dead0* item, void* arg);

void hkArrayUtil_constructWithCopy(Item8_1416dead0* items, int count, void* arg)
{
    for (int i = 0; i < count; ++i) {
        if (items != 0) {
            hkStringPtr_ctor(items, arg);
        }
        ++items;
    }
}
}   // namespace f4m_1416dead0

// @f4 0x1416deb90
// hkFileSystem::Entry::Entry
namespace f4m_1416deba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void hkStringPtr_ctor(void*, void*);

void* hkFileSystem_Entry_ctor(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    hkStringPtr_ctor(&apArg1->m8, &apArg2->m8);
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace f4m_1416deba0

// @f4 0x1416debe0
// hkFileSystem::Entry::Entry   hkfilesystem.h:98
namespace f4m_1416debf0 {
struct Container_1416debf0
{
    void* unk00;                     
    uint64_t unk08;                  
    void* unk10;                     
    int64_t unk18;                   
    uint32_t unk20;                  
};

void hkStringPtr_ctor_2(void* self);

Container_1416debf0* hkFileSystem_Entry_ctor_2(Container_1416debf0* self)
{
    self->unk00 = 0;
    hkStringPtr_ctor_2(&self->unk08);
    self->unk10 = 0;
    self->unk18 = -1;
    self->unk20 = 0;
    return self;
}
}   // namespace f4m_1416debf0

// @f4 0x1416dec30
// hkRefPtr<hkFileSystem::Iterator::Impl>::~hkRefPtr<hkFileSystem::Iterator::Impl>   hkrefptr.inl:61
namespace f4m_1416dec40 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1416dec40 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1416dec40();
};

hkRefPtr_1416dec40::~hkRefPtr_1416dec40() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1416dec40

// @f4 0x1416dec90
// hkRefPtr<hkFileSystem>::~hkRefPtr<hkFileSystem>   hkrefptr.inl:61
namespace f4m_1416deca0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1416deca0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1416deca0();
};

hkRefPtr_1416deca0::~hkRefPtr_1416deca0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1416deca0

// @f4 0x1416ded00
// hkFileSystem::Iterator::~Iterator
namespace f4m_1416ded10 {
typedef volatile long LockedLong;
extern "C" void hkStringPtr_dtor(void* p);

union hkRefCountBits {
    uint32_t m_raw;
    struct { uint16_t m_lo; uint16_t m_hi; } m_words;
    struct { unsigned m_count : 16; unsigned m_flags : 16; } m_bits;
};

struct hkMemoryAllocator {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void deallocate(void* p, uint32_t bytes) = 0;
};
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[8];

struct hkStringPtr { const char* m_string; };

struct hkRefCounted {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void destroy() = 0;
    hkRefCountBits m_refCount;
};

__forceinline void removeRef(hkRefCounted* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    uint32_t newValue;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        --next.m_bits.m_count;
        newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange((LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            break;
    }
    if ((uint16_t)newValue == 0)
        obj->destroy();
}

__forceinline void clearRefPtr(hkRefCounted*& ptr)
{
    hkRefCounted* const obj = ptr;
    if (obj != nullptr && obj->m_refCount.m_words.m_hi != 0) {
        uint32_t newValue;
        for (;;) {
            const uint32_t oldValue = obj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            --next.m_bits.m_count;
            newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange((LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
        if ((uint16_t)newValue == 0)
            obj->destroy();
    }
    ptr = nullptr;
}

template <int MASK, int ITEM_SIZE>
__forceinline void deallocateBlock(void* block, int capacity)
{
    const uint32_t bytes = (uint32_t)((capacity & MASK) * ITEM_SIZE);
    reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->deallocate(block, bytes);
}

struct hkArray {
    hkStringPtr* m_data;
    int m_size;
    int m_capacity;
    int getSize() const { return m_size; }
};

namespace hkFileSystem {
class Iterator {
public:
    ~Iterator();
    void* m_fs;
    const char* m_wildcard;
    hkRefCounted* m_impl;
    unsigned char m_entry[40];
    hkArray m_todo;
};

// src: PC_PDB_2019 0x1416ded10
Iterator::~Iterator()
{
    hkStringPtr* const data = m_todo.m_data;
    for (int i = m_todo.getSize() - 1; i >= 0; --i) {
        hkStringPtr_dtor(&data[i]);
    }

    const int cap = m_todo.m_capacity;
    m_todo.m_size = 0;
    if (cap >= 0) {
        void* const block = m_todo.m_data;
        deallocateBlock<0x3fffffff, (int)sizeof(hkStringPtr)>(block, cap);
    }

    hkStringPtr* const entry = (hkStringPtr*)((unsigned char*)this + 0x20);
    m_todo.m_data = nullptr;
    m_todo.m_capacity = (int)0x80000000u;
    hkStringPtr_dtor(entry);

    clearRefPtr(m_impl);
    clearRefPtr((hkRefCounted*&)m_fs);
}
}
}   // namespace f4m_1416ded10

// @f4 0x1416dee10
// hkBufferedStreamReader::operator new   hkbufferedstreamreader.h:26
namespace f4m_1416dee20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkBufferedStreamReader_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1416dee20

// @f4 0x1416dee40
// hkBufferedStreamWriter::operator new   hkbufferedstreamwriter.h:25
namespace f4m_1416dee50 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkBufferedStreamWriter_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1416dee50

// @f4 0x1416dee70
// hkRefPtr<hkFileSystem::Iterator::Impl>::operator=   hkrefptr.inl:109
namespace f4m_1416dee80 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1416dee80 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1416dee80
template <>
void hkRefPtr<Obj_1416dee80>::operator=(Obj_1416dee80* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1416dee80

// @f4 0x1416def00
// hkRefPtr<hkFileSystem::Iterator::Impl>::operator=   hkrefptr.inl:97
namespace f4m_1416def10 {
// src: reasoned 0x1416def10
class hkRefObj {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct hkRefNew_x { hkRefObj* m_pntr; };
struct hkRefPtr_x { hkRefObj* m_pntr; };
void hkRefPtr_op_assign(hkRefPtr_x* self, hkRefNew_x e)
{
    hkRefObj* old = self->m_pntr;
    if (old) {
        old->removeReference();
    }
    self->m_pntr = e.m_pntr;
}
}   // namespace f4m_1416def10

// @f4 0x1416def90
// hkArrayBase<hkFileSystem::Entry>::_pushBack   hkarray.inl:274
namespace f4m_1416defa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void hkStringPtr_ctor(void*, void*);
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg3->m0;
        hkStringPtr_ctor(&sub->m8, &apArg3->m8);
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m20 = apArg3->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1416defa0

// @f4 0x1416df020
// hkArrayBase<hkStringPtr>::_pushBack   hkarray.inl:274
namespace f4m_1416df030 {
struct Item8_1416dead0;

struct Object_1416df030 {
    void* items;              
    int32_t size;             
    uint32_t sizeAndFlags;    
};

void hkArrayUtil_reserveMore(void* lock, Object_1416df030* array, int32_t itemSize);
void hkStringPtr_ctor(Item8_1416dead0*,void*);

void hkArrayBase_pushBack_2(Object_1416df030* array, void* lock, void* src)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        hkStringPtr_ctor((Item8_1416dead0*)slot, src);

    ++array->size;
}
}   // namespace f4m_1416df030

// @f4 0x1416df080
// hkFileSystem::DirectoryListing::addEntry   hkfilesystem.h:214
namespace f4m_1416df090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor(void*, void*);
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkFileSystem_DirectoryListing_addEntry(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        hkStringPtr_ctor(&sub->m8, &apArg2->m8);
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1416df090

// @f4 0x1416df140
// hkArrayBase<hkStringPtr>::popBack   hkarray.inl:266
namespace f4m_1416df150 {
class hkStringPtr
{
    char* m_string;

public:
    ~hkStringPtr();
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x1416df150
template <>
void hkArrayBase<hkStringPtr>::popBack(int numToRemove)
{
    __int64 newSize = static_cast<__int64>(m_size) - numToRemove;
    hkStringPtr* p = m_data + newSize;
    for (int i = numToRemove - 1; i >= 0; --i)
    {
        p[i].~hkStringPtr();
    }
    m_size -= numToRemove;
}
}   // namespace f4m_1416df150

// @f4 0x1416df1a0
// hkArray<hkFileSystem::Entry,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1416df1b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor(void*, void*);
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        hkStringPtr_ctor(&sub->m8, &apArg2->m8);
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1416df1b0

// @f4 0x1416df230
// hkArray<hkStringPtr,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1416df240 {
struct Item8_1416dead0;
struct Object_1416df030;

struct Object_1416df240 {
    void* items;              
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,Object_1416df030*,int32_t);
void hkStringPtr_ctor(Item8_1416dead0*,void*);

void hkArray_pushBack_2(Object_1416df240* array, const void* item)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (Object_1416df030*)array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        hkStringPtr_ctor((Item8_1416dead0*)slot, (void*)item);

    ++array->size;
}
}   // namespace f4m_1416df240

// @f4 0x142ae0c50
// `dynamic initializer for 'hkSingletonRegisterhkFileSystem''   hkfilesystem.cpp:168
namespace f4m_142ae0c60 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_14382c8b0;
    extern float hkSingletonRegisterhkFileSystem_f;
}

void init_hkSingletonRegisterhkFileSystem() {
    void* temp = hkSingletonInitList_f;
    DAT_14382c8b0 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkFileSystem_f;
}
}   // namespace f4m_142ae0c60
