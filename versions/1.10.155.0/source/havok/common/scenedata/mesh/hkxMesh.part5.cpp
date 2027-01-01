#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a88030
// hkxMesh::hkxMesh   hkxmesh.cpp:14
namespace f4m_141a88040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e01cf8[];

Object* hkxMesh_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e01cf8;
    return apArg1;
}
}   // namespace f4m_141a88040

// @f4 0x141a881c0
// hkxMesh::collectVertexPositions   hkxmesh.cpp:23
namespace f4m_141a881d0 {
struct ItemList_141a881d0 {
    uint64_t unk00;
    uint64_t unk08;
    void** items;
    int count;
};

void hkxMeshSection_collectVertexPositions(void* item, void* arg);

void hkxMesh_collectVertexPositions(ItemList_141a881d0* list, void* arg)
{
    for (int i = 0; i < list->count; ++i) {
        hkxMeshSection_collectVertexPositions(list->items[i], arg);
    }
}
}   // namespace f4m_141a881d0

// @f4 0x141a88470
// hkxMesh::removeUserChannel   hkxmesh.cpp:71
namespace f4m_141a88480 {
class hkxMeshSection : public hkReferencedObject
{
public:
    uint8_t unk10[0x20];
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannels;
};

class hkxMesh : public hkReferencedObject
{
public:
    void removeUserChannel(int userChannelIndex);

    hkArray<hkRefPtr<hkxMeshSection>, hkContainerHeapAllocator> m_sections;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_userChannelInfos;
};

// src: PC_PDB_2019 0x141a88480
void hkxMesh::removeUserChannel(int userChannelIndex)
{
    if (userChannelIndex >= 0 && userChannelIndex < m_userChannelInfos.getSize())
    {
        m_userChannelInfos.removeAt(userChannelIndex);
        for (int i = m_sections.getSize() - 1; i >= 0; --i)
            m_sections[i]->m_userChannels.removeAt(userChannelIndex);
    }
}
}   // namespace f4m_141a88480

// @f4 0x141a88b50
// hkxMesh::`scalar deleting destructor'
namespace f4m_141a88b60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// Thread-local slot that holds the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    // Upper half: allocation size (0xffff = use the static size); lower half: reference count.
    uint32_t m_memSizeAndRefCount;  // 08

    int GetAllocatedSize(int staticSize) const {
        uint16_t memSize = static_cast<uint16_t>(m_memSizeAndRefCount >> 16);
        return memSize == 0xffff ? staticSize : memSize;
    }
};

// Array storage {data, size, capacityAndFlags}; the element types are not needed here.
struct hkArrayStorage {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxMesh : public hkReferencedObject {
public:
    virtual ~hkxMesh();
    void* hkxMesh_scalar_deleting_destructor(unsigned int flags);

    hkArrayStorage m_sections;          // 10
    hkArrayStorage m_userChannelInfos;  // 20
};

// hkxMesh::`scalar deleting destructor' (src: PC_PDB_2019 0x141a88b60)
void* hkxMesh::hkxMesh_scalar_deleting_destructor(unsigned int flags)
{
    this->hkxMesh::~hkxMesh();
    if (flags & 1) {
        int size = GetAllocatedSize(sizeof(hkxMesh));
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141a88b60
