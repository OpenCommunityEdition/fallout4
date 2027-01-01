#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141720fc0
// hknpCharacterStateManager::hknpCharacterStateManager   hknpcharacterstatemanager.cpp:14
namespace f4m_141720fd0 {
extern unsigned char DAT_142dc2708[];

uint64_t hknpCharacterStateManager_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc2708);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    __stosq(reinterpret_cast<unsigned __int64*>(arg1 + 0x10), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(11));
    return arg1;
}
}   // namespace f4m_141720fd0

// @f4 0x1417210b0
// hknpCharacterStateManager::registerState   hknpcharacterstatemanager.cpp:34
namespace f4m_1417210c0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1417210c0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1417210c0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object with a table of reference-counted Havok objects at +0x10.  src: reasoned
struct HavokReferenceSlots_1417210c0 {
    uint8_t unk00[0x10];
    hkRefPtr_1417210c0 slots[1];
};

// src: reasoned name (stores a reference to object in slot index)
void SetHavokReferenceSlot_1417210c0(HavokReferenceSlots_1417210c0* owner, hkReferencedObject& object, int index)
{
    object.addReference();
    hkRefPtr_1417210c0& slot = owner->slots[index];
    if (slot.object)
        slot.object->removeReference();
    slot.object = &object;
}
}   // namespace f4m_1417210c0

// @f4 0x141721150
// hknpCharacterStateManager::getState   hknpcharacterstatemanager.cpp:48
namespace f4m_141721160 {
unsigned __int64 hknpCharacterStateManager_getState(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 2];
}
}   // namespace f4m_141721160

// @f4 0x141721160
// hknpCharacterStateManager::operator delete   hknpcharacterstatemanager.h:25
namespace f4m_141721170 {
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
void hknpCharacterStateManager_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141721170

// @f4 0x1417211b0
// hknpCharacterStateManager::`scalar deleting destructor'
namespace f4m_1417211c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    hkMemoryAllocator& heap() { return *m_heap; }
};

class hknpCharacterState;

class hknpCharacterStateManager {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
    uint32_t unk0C;
    hknpCharacterState* m_states[11];

    virtual ~hknpCharacterStateManager();
    void* hknpCharacterStateManager_scalar_deleting_destructor(unsigned int flags);
};

// Scalar deleting destructor: runs the destructor, then returns the block to the thread's heap.
void* hknpCharacterStateManager::hknpCharacterStateManager_scalar_deleting_destructor(unsigned int flags)
{
    this->hknpCharacterStateManager::~hknpCharacterStateManager();
    if (flags & 1) {
        int size = sizeof(hknpCharacterStateManager);
        if (m_memSizeAndFlags != static_cast<uint16_t>(0xffff))
            size = m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap().blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_1417211c0
