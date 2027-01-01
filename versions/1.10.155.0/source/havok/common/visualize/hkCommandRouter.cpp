#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a91750
// hkCommandRouter::registerProcess   hkcommandrouter.cpp:85
namespace f4m_141a91760 {
struct Source_141a91760
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(void** data, uint32_t* count);
};

struct Target_141a91760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkMultiMap_insert(Target_141a91760* target, uint8_t value, Source_141a91760* source);

void hkCommandRouter_registerProcess(Target_141a91760* target, Source_141a91760* source)
{
    void* data = 0;
    uint32_t count = 0;
    source->unk18(&data, &count);

    int i = 0;
    if ((int)count > 0)
    {
        do
        {
            uint8_t value = ((uint8_t*)data)[i];
            hkMultiMap_insert((Target_141a91760*)((char*)target + 0x10), value, source);
            ++i;
        } while (i < (int)count);
    }
}
}   // namespace f4m_141a91760

// @f4 0x141a917d0
// hkCommandRouter::unregisterProcess   hkcommandrouter.cpp:98
namespace f4m_141a917e0 {
// src: PC_PDB_2019 0x141a917e0
// Real name: hkCommandRouter::unregisterProcess(hkProcess* handler)

struct hkResult {
    hkResult() : m_value(0) {}
    int m_value;
};

struct hkContainerHeapAllocator {};

template <class T>
struct hkMultiMapOperations {};

template <class K, class V, class OPS, class ALLOC>
struct hkMultiMap {
    hkResult remove(K key, V value);
    unsigned char m_storage[16];
};

class hkProcess {
public:
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void getCommands(const unsigned char*& commands, int& numCommands) = 0;
};

class hkReferencedObject {
    void* m_vfptr;
    uint32_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkCommandRouter : public hkReferencedObject {
public:
    hkMultiMap<unsigned __int64, unsigned __int64,
               hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_commandMap;
    bool m_haveClientVersion;
};

void hkCommandRouter_unregisterProcess(hkCommandRouter* self, hkProcess* handler)
{
    const unsigned char* commands = 0;
    int numCommands = 0;
    handler->getCommands(commands, numCommands);
    for (int i = 0; i < numCommands; ++i) {
        self->m_commandMap.remove(commands[i], reinterpret_cast<unsigned __int64>(handler));
    }
}
}   // namespace f4m_141a917e0

// @f4 0x141a91c50
// hkReplayStreamReader::~hkReplayStreamReader   hkcommandrouter.cpp:31
namespace f4m_141a91c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e02b88[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkReplayStreamReader_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e02b88;
    HkRemoveReference(apArg1->m10);
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, value & 0x3fffffff);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a91c60

// @f4 0x141a91cf0
// hkReplayStreamReader::operator new   hkcommandrouter.cpp:20
namespace f4m_141a91d00 {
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

void hkReplayStreamReader_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a91d00

// @f4 0x141a91d20
// hkReplayStreamReader::operator delete   hkcommandrouter.cpp:20
namespace f4m_141a91d30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkReplayStreamReader_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a91d30

// @f4 0x141a91d70
// hkReplayStreamReader::`scalar deleting destructor'
namespace f4m_141a91d80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkReplayStreamReader_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a91d80(hkObj* self, uint32_t flags) {
    hkReplayStreamReader_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a91d80

// @f4 0x141a91e10
// hkPointerMultiMap<unsigned char,hkProcess *>::getNext   hkpointermultimap.h:234
namespace f4m_141a91e20 {
class Dummy;
class hkProcess;

template <class K, class V>
class hkPointerMultiMap
{
public:
    struct Pair
    {
        size_t key;                 // 0x00
        V value;                    // 0x08
    };

    Dummy* getNext(Dummy* i, K key) const;

    Pair* m_elem;                   // 0x00
    int m_numElems;                 // 0x08
    int m_hashMod;                  // 0x0c
};

// src: PC_PDB_2019 0x141a91e20
template <>
Dummy* hkPointerMultiMap<unsigned char, hkProcess*>::getNext(Dummy* i, unsigned char key) const
{
    int index = (int)(__int64)i + 1;
    for (;;)
    {
        for (; index <= m_hashMod; ++index)
        {
            size_t k = m_elem[index].key;
            if (k == (size_t)-1)
                return (Dummy*)(__int64)(m_hashMod + 1);
            if (k == key)
                return (Dummy*)(__int64)index;
        }
        index = 0;
    }
}
}   // namespace f4m_141a91e20

// @f4 0x141a91ea0
// hkPointerMultiMap<unsigned char,hkProcess *>::hasKey   hkpointermultimap.h:126
namespace f4m_141a91eb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMultiMap_findKey(void*, int, unsigned char);

void* hkPointerMultiMap_hasKey(Object* apArg1, Object2* apArg2, unsigned char apArg3)
{
    apArg2->m0 = (hkMultiMap_findKey(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_141a91eb0

// @f4 0x141a91ee0
// hkReplayStreamReader::isOk   hkcommandrouter.cpp:67
namespace f4m_141a91ef0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* hkReplayStreamReader_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_141a91ef0

// @f4 0x141a91f10
// hkReplayStreamReader::read   hkcommandrouter.cpp:36
namespace f4m_141a91f20 {
// hkReplayStreamReader::read
// src: PC_PDB_2019 0x141a91f20

void hkString_memCpy(void* dst, const void* src, int nbytes);

class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
};

class hkReplayStreamReader : public hkStreamReader {
public:
    virtual hkBool isOk() const;
    virtual int read(void* buf, int nbytes);

    hkStreamReader* m_stream;  // 10
    unsigned int m_current;    // 18
    hkArray<char> m_buf;       // 20
};

int hkReplayStreamReader::read(void* buf, int nbytes)
{
    int size = m_buf.getSize();
    int needed = m_current + nbytes - size;
    if (needed > 0) {
        char* dst = m_buf.expandBy(needed);
        int nread = m_stream->read(dst, needed);
        nbytes = nread - m_current + size;
        m_buf.setSize(m_current + nbytes);
    }
    hkString_memCpy(buf, m_buf.begin() + m_current, nbytes);
    m_current += nbytes;
    return nbytes;
}
}   // namespace f4m_141a91f20

// @f4 0x141a92020
// hkPointerMultiMap<unsigned char,hkProcess *>::remove   hkpointermultimap.h:168
namespace f4m_141a92030 {
void hkMultiMap_remove(void*, void*, int);

void* hkPointerMultiMap_remove(void* apArg1, void* apArg2, unsigned char apArg3)
{
    hkMultiMap_remove(apArg1, apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_141a92030
