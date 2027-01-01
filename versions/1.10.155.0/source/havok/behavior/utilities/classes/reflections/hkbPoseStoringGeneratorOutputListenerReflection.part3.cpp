#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141deeaf0
// finishLoadedObjecthkbPoseStoringGeneratorOutputListener   hkbposestoringgeneratoroutputlistenerreflection.cpp:146
namespace f4m_141deeb00 {
void hkbPoseStoringGeneratorOutputListener_ctor(void* object);

void finishLoadedObjecthkbPoseStoringGeneratorOutputListener_f(void* object)
{
    if (object != 0)
        hkbPoseStoringGeneratorOutputListener_ctor(object);
}
}   // namespace f4m_141deeb00

// @f4 0x141deeb20
// getVtablehkbPoseStoringGeneratorOutputListener   hkbposestoringgeneratoroutputlistenerreflection.cpp:156
namespace f4m_141deeb30 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkbPoseStoringGeneratorOutputListener {
public:
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();
    uint8_t pad[0x30];
};

// src: PC_PDB_2019 0x141deeb30
const void* getVtablehkbPoseStoringGeneratorOutputListener() {
    union {
        void* ptr;
        char buf[sizeof(hkbPoseStoringGeneratorOutputListener)];
    } u;
    hkFinishLoadedObjectFlag flag;
    new (u.buf) hkbPoseStoringGeneratorOutputListener(flag);
    return u.ptr;
}
}   // namespace f4m_141deeb30

// @f4 0x141deeb90
// hkbPoseStoringGeneratorOutputListener::hkbPoseStoringGeneratorOutputListener   hkbposestoringgeneratoroutputlistener.h:102
namespace f4m_141deeba0 {
// src: PC_PDB_2019 0x141deeba0

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void* allocateFromNewSlab(int size);
    virtual void* allocate(int size);
};

struct hkThreadTls
{
    char m_padding[0x58];
    hkMemoryAllocator* m_heapAllocator;
};

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbGeneratorOutputListener
{
public:
    virtual ~hkbGeneratorOutputListener();
    hkbGeneratorOutputListener(hkFinishLoadedObjectFlag flag) {}
    char m_padBase[8];
};

class hkbNode;
class hkContainerHeapAllocator;

template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    static void* operator new(size_t size)
    {
        hkThreadTls* tls = (hkThreadTls*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        return tls->m_heapAllocator->allocate((int)size);
    }
};

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw();

    char m_pad10[0x18];
    hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>* m_nodeToIndexMap;
};

hkbPoseStoringGeneratorOutputListener::hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag flag) throw()
    : hkbGeneratorOutputListener(flag)
{
    if (flag.m_finishing)
    {
        m_nodeToIndexMap = new hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>();
    }
}
}   // namespace f4m_141deeba0
