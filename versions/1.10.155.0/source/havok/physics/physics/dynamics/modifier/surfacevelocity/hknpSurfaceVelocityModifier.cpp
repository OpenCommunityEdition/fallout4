#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x14177f8c0
// hknpSurfaceVelocityModifier::hknpSurfaceVelocityModifier   hknpsurfacevelocitymodifier.cpp:67
namespace f4m_14177f8d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc5928[];

Object* hknpSurfaceVelocityModifier_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc5928;
    return apArg1;
}
}   // namespace f4m_14177f8d0

// @f4 0x14177f8e0
// hknpSurfaceVelocityModifier::postContactJacobianSetup   hknpsurfacevelocitymodifier.cpp:113
namespace f4m_14177f8f0 {
extern void computeSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpContactJacobianUtil_setSurfaceVelocity(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpSurfaceVelocityModifier_postContactJacobianSetup(uint64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)
{
  uint8_t buffer28 [16];
  uint8_t buffer18 [16];

  computeSurfaceVelocity((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument7), (uint64_t)(buffer18), (uint64_t)(buffer28));
  hknpContactJacobianUtil_setSurfaceVelocity((uint32_t)(*(uint32_t *)(argument2 + 0x40)), (uint64_t)(argument8), (uint64_t)(argument3), (uint64_t)(buffer18), (uint64_t)(buffer28));
  return;
}
}   // namespace f4m_14177f8f0

// @f4 0x14177f960
// hknpSurfaceVelocityModifier::postContactJacobianReused   hknpsurfacevelocitymodifier.cpp:125
namespace f4m_14177f970 {
extern void hknpStreamContactJacobianUtil_setSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpStreamContactJacobianUtil_calculateContactPointsPosition(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void computeSurfaceVelocity(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpSurfaceVelocityModifier_postContactJacobianReused(uint64_t argument1,uint64_t argument2,uint64_t argument3,int64_t argument4, int64_t argument5,uint64_t argument6,uint64_t argument7)
{
  uint8_t buffer128 [16];
  uint8_t buffer118 [16];
  uint8_t buffer108 [256];

  hknpStreamContactJacobianUtil_calculateContactPointsPosition((uint64_t)(argument3), (uint64_t)(argument7), (uint64_t)(*(uint64_t *)(argument4 + 0x10)), (uint64_t)(*(uint64_t *)(argument5 + 0x10)), (uint64_t)(buffer108));
  computeSurfaceVelocity((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(buffer108), (uint64_t)(buffer128), (uint64_t)(buffer118));
  hknpStreamContactJacobianUtil_setSurfaceVelocity((uint64_t)(argument3), (uint64_t)(argument7), (uint64_t)(buffer128), (uint64_t)(buffer118));
  return;
}
}   // namespace f4m_14177f970

// @f4 0x14177fb50
// hknpSurfaceVelocityModifier::operator delete   hknpsurfacevelocitymodifier.h:20
namespace f4m_14177fb60 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSurfaceVelocityModifier_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_14177fb60

// @f4 0x14177fb90
// hknpSurfaceVelocityModifier::`scalar deleting destructor'
namespace f4m_14177fba0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpSurfaceVelocityModifier_scalar_deleting_destructor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace f4m_14177fba0

// @f4 0x14177fbd0
// hknpSurfaceVelocityModifier::getEnabledFunctions   hknpsurfacevelocitymodifier.h:29
namespace f4m_14177fbe0 {
struct Obj_14177fbe0
{
    int hknpSurfaceVelocityModifier_getEnabledFunctions();
};

int Obj_14177fbe0::hknpSurfaceVelocityModifier_getEnabledFunctions()
{
    return 0xc;
}
}   // namespace f4m_14177fbe0
