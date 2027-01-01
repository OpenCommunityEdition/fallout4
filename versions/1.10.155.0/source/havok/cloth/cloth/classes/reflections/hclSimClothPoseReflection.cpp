#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e00b20
// finishLoadedObjecthclSimClothPose   hclsimclothposereflection.cpp:71
namespace f4m_141e00b30 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e8bc48[];

void finishLoadedObjecthclSimClothPose_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e8bc48);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141e00b30

// @f4 0x141e00b50
// cleanupLoadedObjecthclSimClothPose   hclsimclothposereflection.cpp:77
namespace f4m_141e00b60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimClothPose_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00b60

// @f4 0x141e00b60
// getVtablehclSimClothPose   hclsimclothposereflection.cpp:81
namespace f4m_141e00b70 {
extern "C" void hkStringPtr_ctor(void* self, void* a);
extern "C" uint8_t DAT_142e8bc48[];

struct Cls_141e00b70 {
    void* vftable;
    uint8_t unk08[0x28];
};

extern "C" void* getVtablehclSimClothPose_f()
{
    Cls_141e00b70 obj;
    obj.vftable = DAT_142e8bc48;
    hkStringPtr_ctor(&obj.unk08[8], nullptr);
    return obj.vftable;
}
}   // namespace f4m_141e00b70

// @f4 0x141e00b90
// hclSimClothPose::hclSimClothPose   hclsimclothpose.h:46
namespace f4m_141e00ba0 {
extern void* DAT_142e8bc48[];
void hkStringPtr_ctor(void* apThis);

void** hclSimClothPose_ctor(void** apThis)
{
	*apThis = DAT_142e8bc48;
	hkStringPtr_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_141e00ba0

// @f4 0x141e00bc0
// hclSimClothPose::~hclSimClothPose   hclsimclothpose.h:29
namespace f4m_141e00bd0 {
extern const unsigned char DAT_142e8bc48[];
extern const unsigned char DAT_142c4a7c0[];
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;
extern "C" void hkStringPtr_dtor(void* name);

// Havok memory allocator: bufFree is the fifth virtual, at offset 0x20.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hclSimClothPose  // src: PDB 1.10.155
struct hclSimClothPose
{
    const unsigned char* __vftable;   // 0x00
    unsigned __int64 reserved;        // 0x08
    char* m_name;                     // 0x10
    void* m_positionsData;            // 0x18
    int m_positionsSize;              // 0x20
    int m_capacityAndFlags;           // 0x24
};

// hclSimClothPose::~hclSimClothPose  // src: PDB 1.10.155
void hclSimClothPose_dtor(hclSimClothPose* self)
{
    self->__vftable = DAT_142e8bc48;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    int capacity = self->m_capacityAndFlags;
    self->m_positionsSize = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator& allocator = *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(self->m_positionsData, (capacity & 0x3FFFFFFF) * 16);
    }
    self->m_positionsData = nullptr;
    self->m_capacityAndFlags = 0x80000000;
    hkStringPtr_dtor(&self->m_name);
    self->__vftable = DAT_142c4a7c0;
}
}   // namespace f4m_141e00bd0

// @f4 0x141e00c40
// hclSimClothPose::operator delete   hclsimclothpose.h:22
namespace f4m_141e00c50 {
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
void hclSimClothPose_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e00c50

// @f4 0x141e00c90
// hclSimClothPose::`scalar deleting destructor'
namespace f4m_141e00ca0 {
void hclSimClothPose_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimClothPose; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimClothPose(void* object, uint32_t flags) {
    hclSimClothPose_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 40 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e00ca0

// @f4 0x142b0e1f0
// `dynamic initializer for 'hclSimClothPoseClass''   hclsimclothposereflection.cpp:61
namespace f4m_142b0e200 {
extern unsigned char hclSimClothPoseClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclSimClothPoseClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothPoseClass()
{
    hkClass_ctor(hclSimClothPoseClass_f, "hclSimClothPose", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hclSimClothPoseClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e200

// @f4 0x142b0e260
// `dynamic initializer for 'hclSimClothPoseTypeInfo''   hclsimclothposereflection.cpp:103
namespace f4m_142b0e270 {
void finishLoadedObjecthclSimClothPose_f(void* object);
void cleanupLoadedObjecthclSimClothPose_f(void* object);
void* getVtablehclSimClothPose_f();

struct TypeInfo_142b0e270
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b0e270 hclSimClothPoseTypeInfo_f;

// Registers the Havok type info for hclSimClothPose (src: STRING "hclSimClothPose").
void init_hclSimClothPoseTypeInfo()
{
    void* classInfo = getVtablehclSimClothPose_f();
    hclSimClothPoseTypeInfo_f.name = "hclSimClothPose";
    hclSimClothPoseTypeInfo_f.scopedName = "!hclSimClothPose";
    hclSimClothPoseTypeInfo_f.finishLoaded = finishLoadedObjecthclSimClothPose_f;
    hclSimClothPoseTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthclSimClothPose_f;
    hclSimClothPoseTypeInfo_f.classInfo = classInfo;
    hclSimClothPoseTypeInfo_f.size = 0x28;
}
}   // namespace f4m_142b0e270
