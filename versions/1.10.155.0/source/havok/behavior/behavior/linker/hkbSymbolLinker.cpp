#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1418b1500
// hkbSymbolLinker::hkbSymbolLinker   hkbsymbollinker.cpp:15
namespace f4m_1418b1510 {
struct Object
{
    void* unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint8_t unknown010;
};

void hkCachedHashMap_ctor(uint8_t* field, uint8_t value, uint32_t count);
void hkbSymbolLinker_addSymbols(Object* object, void* source, uint32_t count);

Object* hkbSymbolLinker_ctor(Object* object, void* source, uint32_t count)
{
    object->unknown00c = 0x80000000;
    object->unknown000 = nullptr;
    object->unknown008 = 0;
    hkCachedHashMap_ctor(&object->unknown010, object->unknown008, count);
    hkbSymbolLinker_addSymbols(object, source, count);
    return object;
}
}   // namespace f4m_1418b1510

// @f4 0x1418b1560
// hkbSymbolLinker::hkbSymbolLinker   hkbsymbollinker.cpp:20
namespace f4m_1418b1570 {
struct Object
{
    void* unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint8_t unknown010;
};

void hkCachedHashMap_ctor(uint8_t* field, uint8_t value, uint32_t count);
void hkbSymbolLinker_addSymbols_2(Object* object, void* source, uint32_t count);

Object* hkbSymbolLinker_ctor_2(Object* object, void* source, uint32_t count)
{
    object->unknown00c = 0x80000000;
    object->unknown000 = nullptr;
    object->unknown008 = 0;
    hkCachedHashMap_ctor(&object->unknown010, object->unknown008, count);
    hkbSymbolLinker_addSymbols_2(object, source, count);
    return object;
}
}   // namespace f4m_1418b1570

// @f4 0x1418b1880
// hkbSymbolLinker::addSymbols   hkbsymbollinker.cpp:62
namespace f4m_1418b1890 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr_1418b1890
{
    const char* p;
};

void hkStringPtr_ctor(hkStringPtr_1418b1890* self, const char* s) throw();
void hkStringPtr_ctor_2(hkStringPtr_1418b1890* self, const hkStringPtr_1418b1890* o) throw();
void hkStringPtr_dtor(hkStringPtr_1418b1890* self) throw();

struct Index_1418b1890
{
    void hkCachedHashMap_insert(uint64_t value, int64_t index);
    char data[8];
};

struct hkArrayBase_1418b1890
{
    hkStringPtr_1418b1890* m_data;      // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    Index_1418b1890 index;              // 0x10

    void hkbSymbolLinker_addSymbols(const char** names, int count);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, void* array, int elemSize);

void hkArrayBase_1418b1890::hkbSymbolLinker_addSymbols(const char** names, int count)
{
    for (int i = 0; i < count; ++i)
    {
        int64_t old = m_size;
        hkStringPtr_1418b1890 tmp;
        hkStringPtr_ctor(&tmp, names[i]);
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 8);
        hkStringPtr_1418b1890* slot = &m_data[m_size];
        if (slot)
            hkStringPtr_ctor_2(slot, &tmp);
        ++m_size;
        hkStringPtr_dtor(&tmp);
        index.hkCachedHashMap_insert((uint64_t)m_data[old].p & ~1ULL, old);
    }
}
}   // namespace f4m_1418b1890

// @f4 0x1418b1950
// hkbSymbolLinker::addSymbols   hkbsymbollinker.cpp:70
namespace f4m_1418b1960 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr_1418b1960
{
    const char* p;
};

void hkStringPtr_ctor(hkStringPtr_1418b1960* self, const char* s) throw();
void hkStringPtr_ctor_2(hkStringPtr_1418b1960* self, const hkStringPtr_1418b1960* o) throw();
void hkStringPtr_dtor(hkStringPtr_1418b1960* self) throw();

struct Index_1418b1960
{
    void hkCachedHashMap_insert(uint64_t value, int64_t index);
    char data[8];
};

struct hkArrayBase_1418b1960
{
    hkStringPtr_1418b1960* m_data;      // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    Index_1418b1960 index;              // 0x10

    void hkbSymbolLinker_addSymbols_2(const hkStringPtr_1418b1960* names, int count);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, void* array, int elemSize);

void hkArrayBase_1418b1960::hkbSymbolLinker_addSymbols_2(const hkStringPtr_1418b1960* names, int count)
{
    for (int i = 0; i < count; ++i)
    {
        int64_t old = m_size;
        hkStringPtr_1418b1960 tmp;
        hkStringPtr_ctor(&tmp, (const char*)((uint64_t)names[i].p & ~1ULL));
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 8);
        hkStringPtr_1418b1960* slot = &m_data[m_size];
        if (slot)
            hkStringPtr_ctor_2(slot, &tmp);
        ++m_size;
        hkStringPtr_dtor(&tmp);
        index.hkCachedHashMap_insert((uint64_t)m_data[old].p & ~1ULL, old);
    }
}
}   // namespace f4m_1418b1960

// @f4 0x1418b1a20
// hkAllocateStack<char const *>   hkmemoryrouter.h:372
namespace f4m_1418b1a30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScrapHeap_1418b1a30
{
    char pad00[0x10];
    int limit;                  // 0x10
    char* cursor;               // 0x18
    char* end;                  // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(ScrapHeap_1418b1a30* heap, int size);

void* hkAllocateStack_f(uint32_t count)
{
    ScrapHeap_1418b1a30* heap = (ScrapHeap_1418b1a30*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (count * 8 + 0x7f) & ~0x7f;
    char* cursor = heap->cursor;
    char* newCursor = cursor + bytes;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        heap->cursor = newCursor;
        return cursor;
    }
    return hkLifoAllocator_allocateFromNewSlab(heap, bytes);
}
}   // namespace f4m_1418b1a30

// @f4 0x1418b1a70
// hkDeallocateStack<char const *>   hkmemoryrouter.h:385
namespace f4m_1418b1a80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<char*>(char** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(char*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1418b1a80

// @f4 0x1418b1af0
// hkLocalBuffer<char const *>::hkLocalBuffer<char const *>   hklocalbuffer.h:69
namespace f4m_1418b1b00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char*>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<char*>(numElements);
    m_size = numElements;
}
}   // namespace f4m_1418b1b00

// @f4 0x1418b1b60
// hkLocalBuffer<char const *>::~hkLocalBuffer<char const *>   hklocalbuffer.h:76
namespace f4m_1418b1b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char*>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_1418b1b70

// @f4 0x1418b1c00
// hkbSymbolLinker::addSymbol   hkbsymbollinker.inl:14
namespace f4m_1418b1c10 {
struct Object;
struct Local8;
struct Type2_0;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	Type2_0* p0;
	int u8;
	unsigned int uc;
	Member10_Object k10;
};

struct Local8
{
	char pad00[0x8];
};

struct Type2_0
{
	unsigned __int64 a0[1];
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor(void*);
void hkArrayUtil_reserveMore(void*, Object*, unsigned int);
void hkStringPtr_ctor_2(Type2_0*, void*);
void hkStringPtr_dtor(void*);
void hkCachedHashMap_insert(void*, unsigned __int64, unsigned __int64);

unsigned int hkbSymbolLinker_addSymbol(Object* apThis)
{
	Local8 kLocal8;
	int v0 = apThis->u8;
	hkStringPtr_ctor(&kLocal8);
	if (apThis->u8 == (apThis->uc & 0x3fffffff))
	{
	hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apThis, 8);
	}
	Type2_0* v1 = &apThis->p0[apThis->u8];
	if (v1)
	{
	hkStringPtr_ctor_2(v1, &kLocal8);
	}
	++apThis->u8;
	hkStringPtr_dtor(&kLocal8);
	hkCachedHashMap_insert(&apThis->k10, apThis->p0->a0[v0] & 0xfffffffffffffffe, v0);
	return (unsigned int)v0;
}
}   // namespace f4m_1418b1c10
