#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141759880
// hknpDeactivatedIsland::~hknpDeactivatedIsland
namespace f4m_141759890 {
struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Elem4 { uint8_t d[4]; };
struct Elem16 { uint8_t d[16]; };
struct Elem8 { uint8_t d[8]; };

struct Object {
    uint8_t pad0[0x20];
    hkArray<Elem4> a20;
    hkArray<Elem16> a30;
    hkArray<Elem8> a40;

    void hknpDeactivatedIsland_dtor();
};

void Object::hknpDeactivatedIsland_dtor()
{
    a40.clearAndDeallocate();
    a30.clearAndDeallocate();
    a20.clearAndDeallocate();
}
}   // namespace f4m_141759890

// @f4 0x1417599d0
// hkUnionFind::operator new   hkunionfind.h:27
namespace f4m_1417599e0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkUnionFind_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_1417599e0

// @f4 0x141759a00
// hknpDeactivatedIsland::operator new   hknpdeactivationmanager.h:40
namespace f4m_141759a10 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpDeactivatedIsland_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  return;
}
}   // namespace f4m_141759a10

// @f4 0x141759a70
// hkUnionFind::operator delete   hkunionfind.h:27
namespace f4m_141759a80 {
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

void hkUnionFind_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141759a80

// @f4 0x141759ab0
// hknpDeactivatedIsland::operator delete   hknpdeactivationmanager.h:40
namespace f4m_141759ac0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpDeactivatedIsland_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_141759ac0
