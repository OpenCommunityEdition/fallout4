#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3460
// finishLoadedObjecthkbAssetBundle   hkbassetloaderreflection.cpp:84
namespace f4m_1419b3470 {
// Same code as 0x141a97c80 (matched). Original name unknown.

extern void* DAT_142de4938;

void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkbAssetBundle_f(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142de4938;
        hkStringPtr_ctor((char*)self + 0x20);
    }
}
}   // namespace f4m_1419b3470

// @f4 0x1419b3490
// cleanupLoadedObjecthkbAssetBundle   hkbassetloaderreflection.cpp:90
namespace f4m_1419b34a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAssetBundle_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b34a0

// @f4 0x1419b34a0
// getVtablehkbAssetBundle   hkbassetloaderreflection.cpp:94
namespace f4m_1419b34b0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    __int64 m_pad1;
    __int64 m_pad2;
    unsigned __int64 m_base[1];
};

extern "C" char DAT_142de4938;
extern "C" void hkStringPtr_ctor(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1419b34b0
void* getVtablehkbAssetBundle()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &DAT_142de4938;
    hkStringPtr_ctor(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_1419b34b0

// @f4 0x1419b34d0
// finishLoadedObjecthkbAssetBundleStringData   hkbassetloaderreflection.cpp:152
namespace f4m_1419b34e0 {
extern void hkStringPtr_ctor(void* p, int finishing);

// src: PC_PDB_2019 0x1419b34e0
void finishLoadedObjecthkbAssetBundleStringData(void* p, int finishing) {
    if (p) {
        hkStringPtr_ctor(p, finishing);
    }
}
}   // namespace f4m_1419b34e0

// @f4 0x1419b34f0
// cleanupLoadedObjecthkbAssetBundleStringData   hkbassetloaderreflection.cpp:158
namespace f4m_1419b3500 {
void hkbAssetBundleStringData_dtor();

void cleanupLoadedObjecthkbAssetBundleStringData_f(void)
{
    hkbAssetBundleStringData_dtor();
    return;
}
}   // namespace f4m_1419b3500

// @f4 0x1419b3500
// hkArray<hkRefVariant,hkContainerHeapAllocator>::hkArray<hkRefVariant,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_1419b3510 {
// src: PC_PDB_2019 0x1419b3510  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_1419b3510

// @f4 0x1419b3510
// hkArrayBase<hkRefVariant>::hkArrayBase<hkRefVariant>   hkarray.h:291
namespace f4m_1419b3520 {
// src: PC_PDB_2019 0x1419b3520  hkArrayBase<hkRefVariant>::hkArrayBase<hkRefVariant>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_1419b3520

// @f4 0x1419b3520
// hkEnum<enum hkbAssetBundle::BundleType,signed char>::hkEnum<enum hkbAssetBundle::BundleType,signed char>   hkbasetypes.h:749
namespace f4m_1419b3530 {
// src: PC_PDB_2019 0x1419b3530  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_1419b3530

// @f4 0x1419b3560
// hkbAssetBundleStringData::hkbAssetBundleStringData   hkbassetloader.h:40
namespace f4m_1419b3570 {
void hkStringPtr_ctor(void*);

void* hkbAssetBundleStringData_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_1419b3570

// @f4 0x1419b3670
// hkbAssetBundleStringData::~hkbAssetBundleStringData
namespace f4m_1419b3680 {
// src: PC_PDB_2019 0x1419b3680

extern "C" void hkStringPtr_dtor(void* str);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// src: Havok SDK
struct StringPtr { void* data; };
struct Bundle {
    uint8_t pad[8];
    StringPtr* strings;
    int32_t count;
    uint32_t capacity;
    ~Bundle();
};

Bundle::~Bundle() {

    StringPtr* arr = strings;
    for (int32_t i = count - 1; i >= 0; --i) hkStringPtr_dtor(&arr[i]);
    uint32_t cap = capacity;
    count = 0;
    if ((int32_t)cap >= 0) {
        void* mgr = hkContainerHeapAllocator_s_alloc;
        void** fn = *(void***)mgr;
        uint32_t bytes = (cap & 0x3fffffff) * 8;
        ((void (*)(void*, void*, uint32_t))fn[4])(mgr, strings, bytes);
    }
    strings = nullptr;
    capacity = 0x80000000;
    hkStringPtr_dtor(this);
}
}   // namespace f4m_1419b3680

// @f4 0x1419b3720
// hkbAssetBundle::operator delete   hkbassetloader.h:64
namespace f4m_1419b3730 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbAssetBundle_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b3730

// @f4 0x1419b3770
// hkbAssetBundleStringData::operator delete   hkbassetloader.h:24
namespace f4m_1419b3780 {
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

void hkbAssetBundleStringData_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419b3780

// @f4 0x1419b37b0
// hkbAssetBundle::`scalar deleting destructor'
namespace f4m_1419b37c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAssetBundle_dtor(void* self);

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

hkObj* target_1419b37c0(hkObj* self, uint32_t flags) {
    hkbAssetBundle_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b37c0

// @f4 0x1419b3810
// hkbAssetBundleStringData::`scalar deleting destructor'
namespace f4m_1419b3820 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAssetBundleStringData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419b3820(void* self, uint32_t flags) {
    hkbAssetBundleStringData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_1419b3820

// @f4 0x142ae4810
// `dynamic initializer for 'hkbAssetBundleClass''   hkbassetloaderreflection.cpp:74
namespace f4m_142ae4820 {
extern unsigned char hkbAssetBundleEnums[];
extern unsigned char hkbAssetBundleClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbAssetBundleClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAssetBundleClass()
{
    hkClass_ctor(hkbAssetBundleClass_f, "hkbAssetBundle", hkReferencedObjectClass_f, 48, 0, 0, hkbAssetBundleEnums, 1, hkbAssetBundleClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4820

// @f4 0x142ae4880
// `dynamic initializer for 'hkbAssetBundleClass_Members''   hkbassetloaderreflection.cpp:57
namespace f4m_142ae4890 {
extern uint64_t hkbAssetBundleBundleTypeEnum;
extern uint64_t DAT_143839560;

void init_hkbAssetBundleClass_Members()
{
    DAT_143839560 = hkbAssetBundleBundleTypeEnum;
}
}   // namespace f4m_142ae4890

// @f4 0x142ae4890
// `dynamic initializer for 'hkbAssetBundleStringDataClass''   hkbassetloaderreflection.cpp:142
namespace f4m_142ae48a0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbAssetBundleStringDataClass_f;
extern hkClassMember const hkbAssetBundleStringDataClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbAssetBundleStringData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbAssetBundleStringData()
{
    hkClass_ctor(&hkbAssetBundleStringDataClass_f, "hkbAssetBundleStringData", 0, 0x18, 0, 0, 0, 0, hkbAssetBundleStringDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae48a0

// @f4 0x142ae48f0
// `dynamic initializer for 'hkbAssetBundleTypeInfo''   hkbassetloaderreflection.cpp:116
namespace f4m_142ae4900 {
extern const char* hkbAssetBundleTypeInfo_f;
extern const char* DAT_145b08c78;
extern void* DAT_145b08c80;
extern void* DAT_145b08c88;
extern void* DAT_145b08c90;
extern unsigned __int64 DAT_145b08c98;
void* getVtablehkbAssetBundle_f();
void finishLoadedObjecthkbAssetBundle_f(void* apObject);
void cleanupLoadedObjecthkbAssetBundle_f(void* apObject);

void init_hkbAssetBundleTypeInfo()
{
	void* pType = getVtablehkbAssetBundle_f();
	hkbAssetBundleTypeInfo_f = "hkbAssetBundle";
	DAT_145b08c78 = "!hkbAssetBundle";
	DAT_145b08c80 = finishLoadedObjecthkbAssetBundle_f;
	DAT_145b08c88 = cleanupLoadedObjecthkbAssetBundle_f;
	DAT_145b08c90 = pType;
	DAT_145b08c98 = 0x30;
}
}   // namespace f4m_142ae4900
