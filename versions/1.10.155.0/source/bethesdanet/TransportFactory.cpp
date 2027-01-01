#include "f4_common.h"
#include <bitset>
#include <type_traits>
#include <vector>
#include <atomic>
#include <utility>
#include <stdexcept>
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x142647bd0
// ??$Create@VWinHttpTransport@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VWinHttpTransport@bnet@@@2@PEAVWinHttpTransport@2@@Z
namespace f4m_142647be0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_142647be0

// @f4 0x142647c10
// ??$Delete@VWinHttpTransport@bnet@@@Memory@_impl@bnet@@SAXPEAVWinHttpTransport@2@@Z
namespace f4m_142647c20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142647c20

// @f4 0x142647c40
// ??$Deleter@VWinHttpTransport@bnet@@@Memory@_impl@bnet@@SAXPEAVWinHttpTransport@2@@Z
namespace f4m_142647c50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142647c50

// @f4 0x142647c70
// ??$New@VWinHttpTransport@bnet@@V?$UniquePtr@VBaseHttpRequest@bnet@@@2@AEAVOnOperationCompleted@2@AEBV?$Optional@V?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono@std@@$00@2@@Memory@_impl@bnet@@SAPEAVWinHt
namespace f4m_142647c80 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_WinHttpTransport_ctor {
struct Obj {
    Obj(void* a1, void* a2, void* local);
};
}

namespace {
struct Stack {
    unsigned __int64 value;
    unsigned char flag;
};
}

// impl_Memory_New: allocate a 0x3030-byte object, build a conditional stack
// argument from the source, and construct the object in place.
// src: reasoned
void* impl_Memory_New(void* a1, void* a2, Stack* src)
{
    Stack s;
    return new (impl_Memory_s_allocator(0x3030)) bnet_WinHttpTransport_ctor::Obj(
        a1, a2, (s.flag = src->flag, s.flag ? (s.value = src->value, &s) : &s));
}
}   // namespace f4m_142647c80

// @f4 0x142647d30
// ??1?$UniquePtr@VWinHttpTransport@bnet@@@bnet@@QEAA@XZ
namespace f4m_142647d40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142647d40

// @f4 0x142647df0
// ?Create@TransportFactory@bnet@@SA?AV?$UniquePtr@VHttpTransport@bnet@@@2@$$QEAV?$UniquePtr@VBaseHttpRequest@bnet@@@2@VOnOperationCompleted@2@AEBV?$Optional@V?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono
namespace f4m_142647e00 {
extern void* (*impl_Memory_s_allocator)(size_t);   // allocation hook
extern void (*DAT_1465a34c0)(void*);     // matching free hook

template <class T>
struct Optional
{
    Optional(const Optional& o) { bHas = o.bHas; if (bHas) kValue = o.kValue; }
    T kValue;
    bool bHas;
};

template <class T>
class Handle
{
public:
    Handle(Handle&& o) { p = o.p; pfnDelete = o.pfnDelete; o.p = 0; o.pfnDelete = 0; }
    ~Handle() { if (pfnDelete) pfnDelete(p); }
    T* p;
    void (*pfnDelete)(void*);
};

class Base {};

// bnet::UniquePtr<bnet::HttpTransport>, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    template <class U>
    bnet_UniquePtr_dtor_2(Handle<U>&& arOther)
    {
        m_ptr = arOther.p;
        m_deleter = arOther.pfnDelete;
        arOther.p = 0;
        arOther.pfnDelete = 0;
    }
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};


class Obj_FUN_1426b69f0 : public Base
{
public:
    Obj_FUN_1426b69f0(void* apOwner, const uint64_t& arKey, Optional<uint64_t> aOpt);
    uint64_t aData[0x606];
};

Handle<Obj_FUN_1426b69f0> impl_UniquePtrFactory_Create(Obj_FUN_1426b69f0* p);

namespace bnet
{
class TransportFactory
{
public:
    // The request is taken over; the callback is one pointer-sized value; the timeout is optional.
    static bnet_UniquePtr_dtor_2 Create(void* apRequest, uint64_t aOnCompleted, const Optional<uint64_t>& arTimeout);
};
}

// src: PDB 1.10.155 0x142647e00
bnet_UniquePtr_dtor_2 bnet::TransportFactory::Create(void* apRequest, uint64_t aOnCompleted, const Optional<uint64_t>& arTimeout)
{
    return impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(sizeof(Obj_FUN_1426b69f0))) Obj_FUN_1426b69f0(apRequest, aOnCompleted, arTimeout));
}
}   // namespace f4m_142647e00

// @f4 0x142647ed0
// ?GetHttpRequestTimeout@Network@bnet@@QEBA?BV?$Optional@V?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono@std@@$00@2@XZ
namespace f4m_142647ee0 {
struct SettingValueResult
{
    unsigned __int64 value;
    unsigned char flag;
    unsigned char pad[7];
};

struct SettingValueSource
{
    unsigned char pad[0x440];
    unsigned __int64 value;
    unsigned char flag;
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

// src: bnet_Network_GetHttpRequestTimeout
SettingValueResult* bnet_Network_GetHttpRequestTimeout(SettingValueSource* source, SettingValueResult* result)
{
    ZeroCell cell;
    cell.value = 0;
    result->flag = source->flag;
    if (source->flag != 0)
        result->value = source->value;
    return result;
}
}   // namespace f4m_142647ee0

// @f4 0x142647f00
// ?reset@?$UniquePtr@VWinHttpTransport@bnet@@@bnet@@QEAAXXZ
namespace f4m_142647f10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142647f10
