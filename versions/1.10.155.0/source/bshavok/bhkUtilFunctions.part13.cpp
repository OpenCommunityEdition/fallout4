#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <DirectXMath.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <string.h>
#include <type_traits>
#include <emmintrin.h>
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x141d93a50
// hknpCompressedMeshShape::operator new   hknpcompressedmeshshape.h:53
namespace f4m_141d93a60 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCompressedMeshShape_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d93a60

// @f4 0x141d93a80
// hknpMaskedShape::operator new   hknpmaskedshape.h:27
namespace f4m_141d93a90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpMaskedShape_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d93a90

// @f4 0x141d93ae0
// hknpBSMaterial::operator delete   hknpbsmaterial.h:20
namespace f4m_141d93af0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpBSMaterial_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141d93af0

// @f4 0x141d93b30
// hknpCompressedMeshShapeCinfo::operator delete   hknpcompressedmeshshapecinfo.h:24
namespace f4m_141d93b40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompressedMeshShapeCinfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x38);
    }
}
}   // namespace f4m_141d93b40

// @f4 0x141d93b70
// hknpDefaultCompressedMeshShapeCinfo::operator delete   hknpcompressedmeshshapecinfo.h:138
namespace f4m_141d93b80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpDefaultCompressedMeshShapeCinfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x50);
    }
}
}   // namespace f4m_141d93b80

// @f4 0x141d93d50
// hknpBSMaterial::`scalar deleting destructor'
namespace f4m_141d93d60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141d93d60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141d93d60

// @f4 0x141d93db0
// hknpCompressedMeshShapeCinfo::`scalar deleting destructor'
namespace f4m_141d93dc0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142e42508[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCompressedMeshShapeCinfo_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142e42508);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return argument1;
}
}   // namespace f4m_141d93dc0

// @f4 0x141d93df0
// hknpDefaultCompressedMeshShapeCinfo::`scalar deleting destructor'
namespace f4m_141d93e00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142e42508[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpDefaultCompressedMeshShapeCinfo_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142e42508);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x50));
  }
  return argument1;
}
}   // namespace f4m_141d93e00

// @f4 0x141d93e90
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_141d93ea0 {
extern uint64_t BSTObjectArena_Reserve(void);

int BSTObjectArena_Add(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141d93ea0

// @f4 0x141d95070
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::QSize   bsthashmap.h:309
namespace f4m_141d95080 {
// src: PC_PDB_2019 0x141d95080  
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTHashMapBase_QSize() const;
};

int hkArrayBase::BSTHashMapBase_QSize() const
{
    return size;
}
}   // namespace f4m_141d95080

// @f4 0x141d95090
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_141d950a0 {
// src: PC_PDB_2019 0x141d950a0  
struct BSTObjectArena_QSize
{
    uint8_t pad0[0x38];   // 0x00
    int value;                // 0x38
    int get() const;
};

int BSTObjectArena_QSize::get() const
{
    return value;
}
}   // namespace f4m_141d950a0

// @f4 0x141d950a0
// BSTScrapSet<unsigned int>::QSize   bstscrapset.h:78
namespace f4m_141d950b0 {
// src: PC_PDB_2019 0x141d950b0  unsigned int BSTScrapSet<unsigned int>::QSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTScrapSet_QSize() const;
};

int hkArrayBase::BSTScrapSet_QSize() const
{
    return size;
}
}   // namespace f4m_141d950b0

// @f4 0x141d950b0
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::QSizeImpl   bstbtree.h:406
namespace f4m_141d950c0 {
// src: PC_PDB_2019 0x141d950c0  unsigned int BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::QSizeImpl() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTBTreePolicy_QSizeImpl() const;
};

int hkArrayBase::BSTBTreePolicy_QSizeImpl() const
{
    return size;
}
}   // namespace f4m_141d950c0

// @f4 0x141d951e0
// BSTObjectArena<hknpBody const *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141d951f0 {
class hknpBody;

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141d951f0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_141d951f0

// @f4 0x141d957a0
// hknpCompressedMeshShapeCinfo::getConvexShapeTag   hknpcompressedmeshshapecinfo.h:61
namespace f4m_141d957b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpCompressedMeshShapeCinfo_getConvexShapeTag();
};

int BGSActionData::hknpCompressedMeshShapeCinfo_getConvexShapeTag() {
    return 0;
}
}   // namespace f4m_141d957b0

// @f4 0x141d957b0
// hkArrayBase<hknpBSMaterial>::getSize   hkarray.inl:41
namespace f4m_141d957c0 {
// src: PC_PDB_2019 0x141d957c0  int hkArrayBase<hknpBSMaterial>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_141d957c0

// @f4 0x141d957c0
// hknpCompressedMeshShapeCinfo::getTriangleShapeTag   hknpcompressedmeshshapecinfo.h:47
namespace f4m_141d957d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpCompressedMeshShapeCinfo_getTriangleShapeTag();
};

int BGSActionData::hknpCompressedMeshShapeCinfo_getTriangleShapeTag() {
    return 0;
}
}   // namespace f4m_141d957d0

// @f4 0x141d957d0
// hkArrayBase<hkGeometry::Triangle>::isEmpty   hkarray.inl:59
namespace f4m_141d957e0 {
// A one-byte yes/no result returned by value.
struct BoolResult_141d957e0
{
	bool m_value;  // 00
};

// An object holding a 32-bit count at +8.
struct CountedObject_141d957e0
{
	void* unk00;
	unsigned int m_count;  // 08

	BoolResult_141d957e0 hkArrayBase_isEmpty() const;
};

// Returns whether the count is zero.
BoolResult_141d957e0 CountedObject_141d957e0::hkArrayBase_isEmpty() const
{
	BoolResult_141d957e0 result;
	result.m_value = m_count == 0;
	return result;
}
}   // namespace f4m_141d957e0

// @f4 0x141d957e0
// hkcdRayCastResult::isInsideHit   hkcdray.h:136
namespace f4m_141d957f0 {
// Stand-in for the object whose first dword is a flags word.
class FlagObject_141d957f0 {
public:
    int flags;
    int hkcdRayCastResult_isInsideHit();
};

// Returns the flags word masked with bit 2 (value 4).
int FlagObject_141d957f0::hkcdRayCastResult_isInsideHit()
{
    return flags & 4;
}
}   // namespace f4m_141d957f0
