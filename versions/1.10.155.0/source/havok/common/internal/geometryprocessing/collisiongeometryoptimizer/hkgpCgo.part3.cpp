#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14197e310
// hkgpCgoInternal::hkgpCgoInternal   hkgpcgointernals.h:227
namespace f4m_14197e320 {
struct Config
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint16_t f30;
    uint8_t f32;
    uint8_t pad33;
    uint8_t pad34[0x4];
    uint64_t f38;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t f4c;
};

struct HkArrayS
{
    void* data;
    uint32_t size;
    uint32_t cap;
};

struct TreeS
{
    void* f0;
    uint32_t f8;
    uint32_t fc;
    uint8_t pad10[0xc];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint64_t f28;
};

struct Obj
{
    Config config;
    void* cstMetric;
    void* geometry;
    uint8_t topology[0x90];
    HkArrayS vertices;
    HkArrayS triangles;
    HkArrayS edgesStorage;
    TreeS edgesTree;
    HkArrayS invalidEdges;
    HkArrayS sets;
    uint8_t jobQueue[0xa8];
    uint8_t lock[0x28];
};

void hkCriticalSection_ctor(void*, int);
void hkgpIndexedMesh_ctor(void*);
void hkSortedTree_clear(void*, int);
void hkgpJobQueue_ctor(void*, int);

void* hkgpCgoInternal_ctor(void* p)
{
    Config* c = (Config*)p;

    int clearArg = 0;
    c->f08 = 0x7f7fffee;
    c->f10 = 0x7f7fffee;
    c->f18 = 0x40490fdb;
    ((uint64_t*)&c->f24)[0] = 0x33d6bf95;
    Obj* o = (Obj*)p;
    (&c->f00)[0] = 0;
    c->f20 = 0;
    c->f2c = 0x1000000;
    c->f30 = 0;
    c->f32 = 0;
    c->f38 = 0;
    c->f40 = 8;
    (&c->f44)[0] = 0xb8d1b717;
    (&c->f48)[0] = 0x3727c5ac;
    c->f4c = 0x101;
    (&o->cstMetric)[0] = 0;
    hkgpIndexedMesh_ctor(o->topology);
    o->vertices.data = 0;
    o->vertices.size = 0;
    o->vertices.cap = 0x80000000;
    TreeS* t = &o->edgesTree;
    o->triangles.data = 0;
    o->triangles.size = 0;
    (&o->triangles.cap)[0] = 0x80000000;
    o->edgesStorage.data = 0;
    o->edgesStorage.size = 0;
    o->edgesStorage.cap = 0x80000000;
    t->f0 = 0;
    (&t->f8)[0] = 0;
    (&t->fc)[0] = 0x80000000;

    t->f1c = 0x75bcd15;
    t->f20 = 0xdfb38d3;
    t->f24 = 0x149aa440;

    t->f28 = 0x1b3a0c83;
    hkSortedTree_clear(t, clearArg);
    o->invalidEdges.data = 0;
    o->invalidEdges.size = 0;
    (&o->invalidEdges.cap)[0] = 0x80000000;
    o->sets.data = 0;
    o->sets.size = 0;
    o->sets.cap = 0x80000000;
    hkgpJobQueue_ctor(o->jobQueue, -1);
    hkCriticalSection_ctor(o->lock, 0);
    return o;
}
}   // namespace f4m_14197e320

// @f4 0x14197e790
// hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>::~hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>
namespace f4m_14197e7a0 {
class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;
static hkContainerAllocator& getAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct EdgeInfo { char bytes[24]; };

struct hkSortedTree_EdgeInfo
{
    EdgeInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkSortedTree_EdgeInfo();
};

// src: PC_PDB_2019 0x14197e7a0
hkSortedTree_EdgeInfo::~hkSortedTree_EdgeInfo()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(EdgeInfo));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14197e7a0
