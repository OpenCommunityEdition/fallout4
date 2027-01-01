#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02b20
// finishLoadedObjecthclStaticShadowBufferDefinition   hclstaticshadowbufferdefinitionreflection.cpp:74
namespace f4m_141e02b30 {
extern "C" void* DAT_142e868c8;
extern "C" void* DAT_142e8da18;
extern "C" void hkStringPtr_ctor(void* self);

struct hclStaticShadowBufferDefinition_141e02b30 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void finishLoadedObjecthclStaticShadowBufferDefinition_f(hclStaticShadowBufferDefinition_141e02b30* self)
{
    if (self == nullptr) {
        return;
    }
    self->vtable = &DAT_142e868c8;
    hkStringPtr_ctor(&self->vtable10);
    self->vtable = &DAT_142e8da18;
}
}   // namespace f4m_141e02b30

// @f4 0x141e02b60
// cleanupLoadedObjecthclStaticShadowBufferDefinition   hclstaticshadowbufferdefinitionreflection.cpp:80
namespace f4m_141e02b70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStaticShadowBufferDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02b70

// @f4 0x141e02b70
// getVtablehclStaticShadowBufferDefinition   hclstaticshadowbufferdefinitionreflection.cpp:84
namespace f4m_141e02b80 {
// Constructs the buffer member in place and returns its address.  src: reasoned name
extern "C" void hkStringPtr_ctor(void* member, int value);

// The buffer definition's vtable.  src: RTTI (??_7hclBufferDefinition@@6B@)
extern "C" char DAT_142e868c8[];

// The static shadow buffer definition's vtable.
// src: RTTI (??_7hclStaticShadowBufferDefinition@@6B@)
extern "C" char DAT_142e8da18[];

// The generic buffer definition.  src: RTTI (class key hclBufferDefinition)
struct hclBufferDefinition {
    void* vtbl;         // +0x00
    char pad08[8];      // +0x08
    char member[0x88];  // +0x10

    hclBufferDefinition()
    {
        vtbl = DAT_142e868c8;
        hkStringPtr_ctor(member, 0);
    }
};

// Returns the static shadow buffer definition's vtable for the class registry.
void* getVtablehclStaticShadowBufferDefinition_f()
{
    hclBufferDefinition instance;
    return DAT_142e8da18;
}
}   // namespace f4m_141e02b80

// @f4 0x141e02ba0
// hclStaticShadowBufferDefinition::hclStaticShadowBufferDefinition   hclstaticshadowbufferdefinition.h:68
namespace f4m_141e02bb0 {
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
extern void* DAT_142e8da18[];

Object* hclStaticShadowBufferDefinition_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e868c8;
	hkStringPtr_ctor(&apThis->k10);
	apThis->pVtable = DAT_142e8da18;
	return apThis;
}
}   // namespace f4m_141e02bb0

// @f4 0x141e02bd0
// hclStaticShadowBufferDefinition::~hclStaticShadowBufferDefinition
namespace f4m_141e02be0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* DAT_142c4a7c0[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void hkStringPtr_dtor();};struct Object{void* vtable;void* field8;Part part;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Array a,b,c,d,e;void hclStaticShadowBufferDefinition_dtor();};void Object::hclStaticShadowBufferDefinition_dtor(){e.Clear(2);d.Clear(16);c.Clear(16);b.Clear(16);a.Clear(16);part.hkStringPtr_dtor();vtable=DAT_142c4a7c0;}
}   // namespace f4m_141e02be0

// @f4 0x141e02d40
// hclStaticShadowBufferDefinition::operator delete   hclstaticshadowbufferdefinition.h:22
namespace f4m_141e02d50 {
// Header Havok puts in front of every reference-counted allocation; the allocator remembers the
// block size there.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct Alloc_141e02d50
{
    virtual ~Alloc_141e02d50();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// The per-thread router; slot 11 is the heap allocator.
// src: PDB 1.10.155 hkMemoryRouter
struct Router_141e02d50
{
    Alloc_141e02d50* m_allocators[12];
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

// hclStaticShadowBufferDefinition::operator delete  // src: PDB 1.10.155
void hclStaticShadowBufferDefinition_op_delete(unsigned short* p, unsigned __int64 nbytes)
{
    unsigned short count = p[5];
    unsigned __int64 size = nbytes;
    if (count != 0xFFFF)
        size = count;

    Router_141e02d50* router = (Router_141e02d50*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_allocators[11]->blockFree(p, (unsigned int)size);
}
}   // namespace f4m_141e02d50

// @f4 0x141e02d90
// hclStaticShadowBufferDefinition::`scalar deleting destructor'
namespace f4m_141e02da0 {
void hclStaticShadowBufferDefinition_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStaticShadowBufferDefinition; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStaticShadowBufferDefinition(void* object, uint32_t flags) {
    hclStaticShadowBufferDefinition_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 152 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e02da0

// @f4 0x142b0f060
// `dynamic initializer for 'hclStaticShadowBufferDefinitionClass''   hclstaticshadowbufferdefinitionreflection.cpp:64
namespace f4m_142b0f070 {
extern unsigned char hclStaticShadowBufferDefinitionClass_Members[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclStaticShadowBufferDefinitionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStaticShadowBufferDefinitionClass()
{
    hkClass_ctor(hclStaticShadowBufferDefinitionClass_f, "hclStaticShadowBufferDefinition", hclBufferDefinitionClass, 152, 0, 0, 0, 0, hclStaticShadowBufferDefinitionClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f070

// @f4 0x142b0f0d0
// `dynamic initializer for 'hclStaticShadowBufferDefinitionTypeInfo''   hclstaticshadowbufferdefinitionreflection.cpp:106
namespace f4m_142b0f0e0 {
extern const void* hclStaticShadowBufferDefinitionTypeInfo_f;
extern const void* DAT_146573898;
extern void (*DAT_1465738a0)();
extern void (*DAT_1465738a8)();
extern void* DAT_1465738b0;
extern unsigned __int64 DAT_1465738b8;
extern char DAT_142e8da48[];
extern char DAT_142e8da68[];
void* getVtablehclStaticShadowBufferDefinition_f();
void finishLoadedObjecthclStaticShadowBufferDefinition_f();
void cleanupLoadedObjecthclStaticShadowBufferDefinition_f();

void init_hclStaticShadowBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclStaticShadowBufferDefinition_f();
	hclStaticShadowBufferDefinitionTypeInfo_f = DAT_142e8da48;
	DAT_146573898 = DAT_142e8da68;
	DAT_1465738a0 = finishLoadedObjecthclStaticShadowBufferDefinition_f;
	DAT_1465738a8 = cleanupLoadedObjecthclStaticShadowBufferDefinition_f;
	DAT_1465738b0 = pResult;
	DAT_1465738b8 = 0x98;
}
}   // namespace f4m_142b0f0e0
