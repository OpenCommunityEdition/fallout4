#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a350
// hclTransformSetUsage::staticClass   hcltransformsetusagereflection.cpp:144
namespace f4m_141e0a360 {
extern unsigned char hclTransformSetUsageClass_f[];

void* hclTransformSetUsage_staticClass()
{
    return hclTransformSetUsageClass_f;
}
}   // namespace f4m_141e0a360

// @f4 0x141e0a360
// hclTransformSetUsage::TransformTracker::staticClass   hcltransformsetusagereflection.cpp:91
namespace f4m_141e0a370 {
extern unsigned char hclTransformSetUsageTransformTrackerClass_f[];

void* hclTransformSetUsage_TransformTracker_staticClass()
{
    return hclTransformSetUsageTransformTrackerClass_f;
}
}   // namespace f4m_141e0a370

// @f4 0x141e0a370
// finishLoadedObjecthclTransformSetUsageTransformTracker   hcltransformsetusagereflection.cpp:98
namespace f4m_141e0a380 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclTransformSetUsageTransformTracker_f() {
}
}   // namespace f4m_141e0a380

// @f4 0x141e0a380
// cleanupLoadedObjecthclTransformSetUsageTransformTracker   hcltransformsetusagereflection.cpp:104
namespace f4m_141e0a390 {
void hclTransformSetUsage_TransformTracker_dtor();

void cleanupLoadedObjecthclTransformSetUsageTransformTracker_f(void)
{
    hclTransformSetUsage_TransformTracker_dtor();
    return;
}
}   // namespace f4m_141e0a390

// @f4 0x141e0a390
// finishLoadedObjecthclTransformSetUsage   hcltransformsetusagereflection.cpp:151
namespace f4m_141e0a3a0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclTransformSetUsage_f() {
}
}   // namespace f4m_141e0a3a0

// @f4 0x141e0a3a0
// cleanupLoadedObjecthclTransformSetUsage   hcltransformsetusagereflection.cpp:157
namespace f4m_141e0a3b0 {
void hclTransformSetUsage_dtor();

void cleanupLoadedObjecthclTransformSetUsage_f(void)
{
    hclTransformSetUsage_dtor();
    return;
}
}   // namespace f4m_141e0a3b0

// @f4 0x141e0a3b0
// hclTransformSetUsage::TransformTracker::TransformTracker   hcltransformsetusage.h:84
namespace f4m_141e0a3c0 {
struct Obj_141e0a3c0
{
    void* hclTransformSetUsage_TransformTracker_ctor();
};

void* Obj_141e0a3c0::hclTransformSetUsage_TransformTracker_ctor()
{
    return this;
}
}   // namespace f4m_141e0a3c0

// @f4 0x141e0a3c0
// hclTransformSetUsage::TransformTracker::operator new   hcltransformsetusage.h:80
namespace f4m_141e0a3d0 {
// src: PC_PDB_2019 0x141e0a3d0
namespace hclTransformSetUsage {
class TransformTracker {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hclTransformSetUsage::TransformTracker::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a3d0

// @f4 0x141e0a3d0
// hclTransformSetUsage::operator new   hcltransformsetusage.h:23
namespace f4m_141e0a3e0 {
// src: PC_PDB_2019 0x141e0a3e0
class hclTransformSetUsage {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclTransformSetUsage::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a3e0

// @f4 0x141e0a3e0
// hclTransformSetUsage::operator delete   hcltransformsetusage.h:23
namespace f4m_141e0a3f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hclTransformSetUsage_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141e0a3f0

// @f4 0x141e0a420
// hclTransformSetUsage::`scalar deleting destructor'
namespace f4m_141e0a430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclTransformSetUsage_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e0a430(void* self, uint32_t flags) {
    hclTransformSetUsage_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141e0a430

// @f4 0x142b13270
// `dynamic initializer for 'hclTransformSetUsageClass''   hcltransformsetusagereflection.cpp:141
namespace f4m_142b13280 {
extern unsigned char hclTransformSetUsageEnums[];
extern unsigned char hclTransformSetUsageClass_Members[];
extern unsigned char hclTransformSetUsageClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclTransformSetUsageClass()
{
    hkClass_ctor(hclTransformSetUsageClass_f, "hclTransformSetUsage", 0, 24, 0, 0, hclTransformSetUsageEnums, 2, hclTransformSetUsageClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b13280

// @f4 0x142b132e0
// `dynamic initializer for 'hclTransformSetUsageTransformTrackerClass''   hcltransformsetusagereflection.cpp:88
namespace f4m_142b132f0 {
extern unsigned char hclTransformSetUsage_TransformTrackerClass_Members[];
extern unsigned char hclTransformSetUsageTransformTrackerClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclTransformSetUsageTransformTrackerClass()
{
    hkClass_ctor(hclTransformSetUsageTransformTrackerClass_f, "hclTransformSetUsageTransformTracker", 0, 72, 0, 0, 0, 0, hclTransformSetUsage_TransformTrackerClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b132f0
