#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141de8f90
// hkResourceBase::staticClass   hkresourcehandlereflection.cpp:268
namespace f4m_141de8fa0 {
extern unsigned char hkResourceBaseClass_f[];

void* hkResourceBase_staticClass()
{
    return hkResourceBaseClass_f;
}
}   // namespace f4m_141de8fa0

// @f4 0x141de8fa0
// hkResourceHandle::staticClass   hkresourcehandlereflection.cpp:320
namespace f4m_141de8fb0 {
extern unsigned char hkResourceHandleClass_f[];

void* hkResourceHandle_staticClass()
{
    return hkResourceHandleClass_f;
}
}   // namespace f4m_141de8fb0

// @f4 0x141de8fb0
// hkResourceContainer::staticClass   hkresourcehandlereflection.cpp:294
namespace f4m_141de8fc0 {
extern unsigned char hkResourceContainerClass_f[];

void* hkResourceContainer_staticClass()
{
    return hkResourceContainerClass_f;
}
}   // namespace f4m_141de8fc0

// @f4 0x141de8fc0
// hkMemoryResourceHandle::staticClass   hkresourcehandlereflection.cpp:191
namespace f4m_141de8fd0 {
extern unsigned char hkMemoryResourceHandleClass_f[];

void* hkMemoryResourceHandle_staticClass()
{
    return hkMemoryResourceHandleClass_f;
}
}   // namespace f4m_141de8fd0

// @f4 0x141de8fd0
// hkMemoryResourceHandle::ExternalLink::staticClass   hkresourcehandlereflection.cpp:136
namespace f4m_141de8fe0 {
extern unsigned char hkMemoryResourceHandleExternalLinkClass_f[];

void* hkMemoryResourceHandle_ExternalLink_staticClass()
{
    return hkMemoryResourceHandleExternalLinkClass_f;
}
}   // namespace f4m_141de8fe0

// @f4 0x141de8fe0
// hkMemoryResourceContainer::staticClass   hkresourcehandlereflection.cpp:69
namespace f4m_141de8ff0 {
extern unsigned char hkMemoryResourceContainerClass_f[];

void* hkMemoryResourceContainer_staticClass()
{
    return hkMemoryResourceContainerClass_f;
}
}   // namespace f4m_141de8ff0

// @f4 0x141de8ff0
// finishLoadedObjecthkMemoryResourceContainer   hkresourcehandlereflection.cpp:76
namespace f4m_141de9000 {
// The finishing flag passed to Havok's finishLoadedObject hooks.
typedef int hkFinishLoadedObjectFlag;

// Constructor of the memory-resource container, rebuilt in place by the hook.
void hkMemoryResourceContainer_ctor(void* p, hkFinishLoadedObjectFlag finishing);

// src: PC_PDB_2019 0x141de9000
void finishLoadedObjecthkMemoryResourceContainer(void* p, hkFinishLoadedObjectFlag finishing)
{
    if (!p)
        return;
    hkMemoryResourceContainer_ctor(p, finishing);
}
}   // namespace f4m_141de9000

// @f4 0x141de9010
// cleanupLoadedObjecthkMemoryResourceContainer   hkresourcehandlereflection.cpp:82
namespace f4m_141de9020 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryResourceContainer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9020

// @f4 0x141de9020
// getVtablehkMemoryResourceContainer   hkresourcehandlereflection.cpp:86
namespace f4m_141de9030 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hkMemoryResourceContainer_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* getVtablehkMemoryResourceContainer_f()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hkMemoryResourceContainer_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de9030

// @f4 0x141de9040
// finishLoadedObjecthkMemoryResourceHandleExternalLink   hkresourcehandlereflection.cpp:143
namespace f4m_141de9050 {
// src: PC_PDB_2019 0x141de9050

// The finish-loaded constructor of hkStringPtr. It receives the address to initialise and
// the finishing flag; an empty string pointer needs no other state.
extern "C" void hkStringPtr_ctor(void* self, int finishing);

struct Link {
    void* a;
    void* b;
};

// The reflection finisher for hkMemoryResourceHandleExternalLink: both string pointers in
// the object are finish-constructed, with the null object skipped.
void finishLoadedObjecthkMemoryResourceHandleExternalLink(Link* p, int finishing)
{
    if (!p) return;
    hkStringPtr_ctor(p, finishing);
    hkStringPtr_ctor(&p->b, finishing);
}
}   // namespace f4m_141de9050

// @f4 0x141de9080
// cleanupLoadedObjecthkMemoryResourceHandleExternalLink   hkresourcehandlereflection.cpp:149
namespace f4m_141de9090 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkMemoryResourceHandleExternalLink_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_141de9090

// @f4 0x141de90b0
// finishLoadedObjecthkMemoryResourceHandle   hkresourcehandlereflection.cpp:198
namespace f4m_141de90c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkMemoryResourceHandle_ctor(void* apThis);

void finishLoadedObjecthkMemoryResourceHandle_f(void* apThis)
{
	if (apThis)
		hkMemoryResourceHandle_ctor(apThis);
}
}   // namespace f4m_141de90c0

// @f4 0x141de90d0
// cleanupLoadedObjecthkMemoryResourceHandle   hkresourcehandlereflection.cpp:204
namespace f4m_141de90e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryResourceHandle_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de90e0

// @f4 0x141de90e0
// getVtablehkMemoryResourceHandle   hkresourcehandlereflection.cpp:208
namespace f4m_141de90f0 {
// addr: 0x141de90f0
// src: reasoned from disassembly of hkMemoryResourceHandle construction

struct hkFinishLoadedObjectFlag_141de90f0
{
    int m_finishing;
};

struct hkMemoryResourceHandle_141de90f0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hkMemoryResourceHandle_ctor(hkMemoryResourceHandle_141de90f0* self, hkFinishLoadedObjectFlag_141de90f0 flag);
}

void* getVtablehkMemoryResourceHandle_f()
{
    hkFinishLoadedObjectFlag_141de90f0 flag = {0};
    hkMemoryResourceHandle_141de90f0 obj;
    hkMemoryResourceHandle_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de90f0

// @f4 0x141de9130
// hkMemoryResourceHandle::ExternalLink::~ExternalLink
namespace f4m_141de9140 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkMemoryResourceHandle_ExternalLink_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_141de9140

// @f4 0x141de9180
// hkMemoryResourceHandle::ExternalLink::operator delete   hkresourcehandle.h:259
namespace f4m_141de9190 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMemoryResourceHandle_ExternalLink_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141de9190

// @f4 0x141de91c0
// hkMemoryResourceHandle::ExternalLink::`scalar deleting destructor'
namespace f4m_141de91d0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadContext_141de91d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct AllocatorDispatch_141de91d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* hkMemoryResourceHandle_ExternalLink_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((char*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext_141de91d0* context = (ThreadContext_141de91d0*)tls;
        AllocatorDispatch_141de91d0* dispatch = (AllocatorDispatch_141de91d0*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace f4m_141de91d0

// @f4 0x142b00f20
// `dynamic initializer for 'hkMemoryResourceContainerClass''   hkresourcehandlereflection.cpp:66
namespace f4m_142b00f30 {
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

// Havok reflection class description.  src: STRING "hkMemoryResourceContainer" (Havok SDK naming)
class hkClass
{
};

extern hkClass             hkMemoryResourceContainerClass_f; // hkMemoryResourceContainerClass
extern hkClass             hkResourceContainerClass_f; // its parent class
extern const hkClassMember hkMemoryResourceContainer_Members; // its member table

// hkClass constructor.
void hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int32_t objectSize,
                   const hkClass** implementedInterfaces, int32_t numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int32_t numDeclaredEnums, const hkClassMember* declaredMembers,
                   int32_t numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

// Start-up initialiser of the reflection data for hkMemoryResourceContainer.
void init_hkMemoryResourceContainerClass()
{
    hkClass_ctor(&hkMemoryResourceContainerClass_f, "hkMemoryResourceContainer", &hkResourceContainerClass_f, 0x40, NULL, 0, NULL, 0, &hkMemoryResourceContainer_Members,
                  4, NULL, NULL, 0, 1);
}
}   // namespace f4m_142b00f30

// @f4 0x142b00f90
// `dynamic initializer for 'hkMemoryResourceContainerTypeInfo''   hkresourcehandlereflection.cpp:108
namespace f4m_142b00fa0 {
extern const char* hkMemoryResourceContainerTypeInfo_f;
extern const char* DAT_14656a548;
extern void* DAT_14656a550;
extern void* DAT_14656a558;
extern void* DAT_14656a560;
extern unsigned __int64 DAT_14656a568;
void* getVtablehkMemoryResourceContainer_f();
void finishLoadedObjecthkMemoryResourceContainer_f(void* apObject);
void cleanupLoadedObjecthkMemoryResourceContainer_f(void* apObject);

void init_hkMemoryResourceContainerTypeInfo()
{
	void* pType = getVtablehkMemoryResourceContainer_f();
	hkMemoryResourceContainerTypeInfo_f = "hkMemoryResourceContainer";
	DAT_14656a548 = "!hkMemoryResourceContainer";
	DAT_14656a550 = finishLoadedObjecthkMemoryResourceContainer_f;
	DAT_14656a558 = cleanupLoadedObjecthkMemoryResourceContainer_f;
	DAT_14656a560 = pType;
	DAT_14656a568 = 0x40;
}
}   // namespace f4m_142b00fa0

// @f4 0x142b00ff0
// `dynamic initializer for 'hkMemoryResourceHandleClass''   hkresourcehandlereflection.cpp:188
namespace f4m_142b01000 {
extern unsigned char hkMemoryResourceHandle_Members[];
extern unsigned char hkMemoryResourceHandleClass_f[];
extern unsigned char hkResourceHandleClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryResourceHandleClass()
{
    hkClass_ctor(hkMemoryResourceHandleClass_f, "hkMemoryResourceHandle", hkResourceHandleClass_f, 48, 0, 0, 0, 0, hkMemoryResourceHandle_Members, 3, 0, 0, 0, 3);
}
}   // namespace f4m_142b01000

// @f4 0x142b01060
// `dynamic initializer for 'hkMemoryResourceHandleExternalLinkClass''   hkresourcehandlereflection.cpp:133
namespace f4m_142b01070 {
// Registers a Havok memory-resource handle descriptor with the global link table.
extern char hkMemoryResourceHandleExternalLinkClass_f[];
extern char hkMemoryResourceHandle_ExternalLinkClass_Members[];

extern void* hkClass_ctor(void* dest, const char* name, void* flags, uint32_t tag,
                           void* slot0, uint32_t field14, void* field18, uint32_t field20,
                           void* record, uint32_t kind, void* field38, void* field40,
                           uint32_t field48, uint32_t field4c);

void init_hkMemoryResourceHandleExternalLinkClass()
{
    hkClass_ctor(&hkMemoryResourceHandleExternalLinkClass_f, "hkMemoryResourceHandleExternalLink", nullptr, 16,
                  nullptr, 0, nullptr, 0, &hkMemoryResourceHandle_ExternalLinkClass_Members, 2, nullptr, nullptr, 0, 1);
}
}   // namespace f4m_142b01070

// @f4 0x142b010d0
// `dynamic initializer for 'hkMemoryResourceHandleTypeInfo''   hkresourcehandlereflection.cpp:230
namespace f4m_142b010e0 {
extern const char* hkMemoryResourceHandleTypeInfo_f;
extern const char* DAT_14656a618;
extern void* DAT_14656a620;
extern void* DAT_14656a628;
extern void* DAT_14656a630;
extern unsigned __int64 DAT_14656a638;
void* getVtablehkMemoryResourceHandle_f();
void finishLoadedObjecthkMemoryResourceHandle_f(void* apObject);
void cleanupLoadedObjecthkMemoryResourceHandle_f(void* apObject);

void init_hkMemoryResourceHandleTypeInfo()
{
	void* pType = getVtablehkMemoryResourceHandle_f();
	hkMemoryResourceHandleTypeInfo_f = "hkMemoryResourceHandle";
	DAT_14656a618 = "!hkMemoryResourceHandle";
	DAT_14656a620 = finishLoadedObjecthkMemoryResourceHandle_f;
	DAT_14656a628 = cleanupLoadedObjecthkMemoryResourceHandle_f;
	DAT_14656a630 = pType;
	DAT_14656a638 = 0x30;
}
}   // namespace f4m_142b010e0

// @f4 0x142b01130
// `dynamic initializer for 'hkResourceBaseClass''   hkresourcehandlereflection.cpp:265
namespace f4m_142b01140 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkResourceBaseClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern hkClassEnum const hkResourceBaseEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkResourceBase"); named like the bound hkClassInit_ siblings
void hkClassInit_hkResourceBase()
{
    hkClass_ctor(&hkResourceBaseClass_f, "hkResourceBase", &hkReferencedObjectClass_f, 0x10, 0, 0, hkResourceBaseEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01140

// @f4 0x142b01190
// `dynamic initializer for 'hkResourceContainerClass''   hkresourcehandlereflection.cpp:291
namespace f4m_142b011a0 {
extern unsigned char hkResourceBaseClass_f[];
extern unsigned char hkResourceContainerClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkResourceContainerClass()
{
    hkClass_ctor(hkResourceContainerClass_f, "hkResourceContainer", hkResourceBaseClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b011a0

// @f4 0x142b011f0
// `dynamic initializer for 'hkResourceHandleClass''   hkresourcehandlereflection.cpp:317
namespace f4m_142b01200 {
extern unsigned char hkResourceBaseClass_f[];
extern unsigned char hkResourceHandleClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkResourceHandleClass()
{
    hkClass_ctor(hkResourceHandleClass_f, "hkResourceHandle", hkResourceBaseClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01200
