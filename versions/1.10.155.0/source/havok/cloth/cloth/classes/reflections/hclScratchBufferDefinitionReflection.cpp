#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dffb20
// hclScratchBufferDefinition::staticClass   hclscratchbufferdefinitionreflection.cpp:82
namespace f4m_141dffb30 {
extern char hclScratchBufferDefinitionClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclScratchBufferDefinition_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclScratchBufferDefinition_staticClass() const
{
    return &hclScratchBufferDefinitionClass_f;
}
}   // namespace f4m_141dffb30

// @f4 0x141dffb30
// finishLoadedObjecthclScratchBufferDefinition   hclscratchbufferdefinitionreflection.cpp:89
namespace f4m_141dffb40 {
extern "C" void* DAT_142e868c8;
extern "C" void* DAT_142e8a830;
extern "C" void hkStringPtr_ctor(void* self);

extern "C" void finishLoadedObjecthclScratchBufferDefinition_f(void* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e868c8;
    hkStringPtr_ctor(p + 0x10);
    *reinterpret_cast<void**>(p) = &DAT_142e8a830;
}
}   // namespace f4m_141dffb40

// @f4 0x141dffb70
// cleanupLoadedObjecthclScratchBufferDefinition   hclscratchbufferdefinitionreflection.cpp:95
namespace f4m_141dffb80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclScratchBufferDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dffb80

// @f4 0x141dffb80
// getVtablehclScratchBufferDefinition   hclscratchbufferdefinitionreflection.cpp:99
namespace f4m_141dffb90 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e868c8[];
extern const void* const DAT_142e8a830[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dffb90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x50];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclScratchBufferDefinition_f()
{
    ConstraintSet141dffb90 object;
    object.vftable = DAT_142e868c8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e8a830;
}
}   // namespace f4m_141dffb90

// @f4 0x141dffbb0
// hclScratchBufferDefinition::hclScratchBufferDefinition   hclscratchbufferdefinition.h:61
namespace f4m_141dffbc0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e868c8[];
void hkStringPtr_ctor(void* apThis);
extern void* DAT_142e8a830[];

Object* hclScratchBufferDefinition_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e868c8;
	hkStringPtr_ctor(&apThis->k10);
	apThis->pVtable = DAT_142e8a830;
	return apThis;
}
}   // namespace f4m_141dffbc0

// @f4 0x141dffbe0
// hclScratchBufferDefinition::~hclScratchBufferDefinition
namespace f4m_141dffbf0 {
// vftable of hkBaseObject.  src: RTTI
extern const void* const DAT_142c4a7c0[];

// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dffbf0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A Havok object with a member at +0x10 and an hkArray<hkUint16> at +0x48.
struct HavokObject141dffbf0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char member[0x38];           // 10
    uint16_t* indices;           // 48
    int32_t indexCount;          // 50
    int32_t indexCapacity;       // 54

    void hclScratchBufferDefinition_dtor();
};
// Destructor of the member at +0x10.
void hkStringPtr_dtor(void* member);

// Destructor: free the index array, destroy the member, then become an hkBaseObject.
void HavokObject141dffbf0::hclScratchBufferDefinition_dtor()
{
    indexCount = 0;
    if (indexCapacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dffbf0*>(hkContainerHeapAllocator_s_alloc)->BufFree(indices, (indexCapacity & 0x3fffffff) * static_cast<int32_t>(sizeof(uint16_t)));
    }
    indices = NULL;
    indexCapacity = static_cast<int32_t>(0x80000000);
    hkStringPtr_dtor(member);
    vftable = DAT_142c4a7c0;
}
}   // namespace f4m_141dffbf0

// @f4 0x141dffc50
// hclScratchBufferDefinition::operator delete   hclscratchbufferdefinition.h:22
namespace f4m_141dffc60 {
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
void hclScratchBufferDefinition_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dffc60

// @f4 0x141dffca0
// hclScratchBufferDefinition::`scalar deleting destructor'
namespace f4m_141dffcb0 {
// Reference: saved FNV hkxmaterialeffectclass.cpp ClearAndNotify; local task-0851 allocator/TLS helpers. Target final vtable is RTTI hkBaseObject.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {unsigned short* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*2);data=0;capacity=0x80000000;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void slot1();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
struct Member {void* field0;void hkStringPtr_dtor();};
extern const unsigned char DAT_142c4a7c0[];
struct Owner {const void* vtable;unsigned short field8,size;unsigned fieldc;Member member;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
Array array;Owner* hclScratchBufferDefinition_scalar_deleting_destructor(unsigned);};
Owner* Owner::hclScratchBufferDefinition_scalar_deleting_destructor(unsigned flags){array.Clear(&hkContainerHeapAllocator_s_alloc);member.hkStringPtr_dtor();vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x60:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141dffcb0

// @f4 0x142b0d9c0
// `dynamic initializer for 'hclScratchBufferDefinitionClass''   hclscratchbufferdefinitionreflection.cpp:79
namespace f4m_142b0d9d0 {
extern unsigned char hclScratchBufferDefinitionClass_Members[];
extern unsigned char hclScratchBufferDefinition_Default[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclScratchBufferDefinitionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hclScratchBufferDefinitionClass()
{
    hkClass_ctor(hclScratchBufferDefinitionClass_f, "hclScratchBufferDefinition", hclBufferDefinitionClass, 96, 0, 0, 0, 0, hclScratchBufferDefinitionClass_Members, 3, hclScratchBufferDefinition_Default, 0, 0, 0);
}
}   // namespace f4m_142b0d9d0

// @f4 0x142b0da30
// `dynamic initializer for 'hclScratchBufferDefinitionTypeInfo''   hclscratchbufferdefinitionreflection.cpp:121
namespace f4m_142b0da40 {
extern const char* hclScratchBufferDefinitionTypeInfo_f;
extern const char* DAT_1465728d8;
extern void* DAT_1465728e0;
extern void* DAT_1465728e8;
extern void* DAT_1465728f0;
extern unsigned __int64 DAT_1465728f8;
void* getVtablehclScratchBufferDefinition_f();
void finishLoadedObjecthclScratchBufferDefinition_f(void* apObject);
void cleanupLoadedObjecthclScratchBufferDefinition_f(void* apObject);

void init_hclScratchBufferDefinitionTypeInfo()
{
	void* pType = getVtablehclScratchBufferDefinition_f();
	hclScratchBufferDefinitionTypeInfo_f = "hclScratchBufferDefinition";
	DAT_1465728d8 = "!hclScratchBufferDefinition";
	DAT_1465728e0 = finishLoadedObjecthclScratchBufferDefinition_f;
	DAT_1465728e8 = cleanupLoadedObjecthclScratchBufferDefinition_f;
	DAT_1465728f0 = pType;
	DAT_1465728f8 = 0x60;
}
}   // namespace f4m_142b0da40
