#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ab49f0
// hkxVertexDescription::staticClass   hkxvertexdescriptionreflection.cpp:154
namespace f4m_141ab4a00 {
extern unsigned char hkxVertexDescriptionClass_f[];

void* hkxVertexDescription_staticClass()
{
    return hkxVertexDescriptionClass_f;
}
}   // namespace f4m_141ab4a00

// @f4 0x141ab4a00
// hkxVertexDescription::ElementDecl::staticClass   hkxvertexdescriptionreflection.cpp:102
namespace f4m_141ab4a10 {
extern unsigned char hkxVertexDescriptionElementDeclClass_f[];

void* hkxVertexDescription_ElementDecl_staticClass()
{
    return hkxVertexDescriptionElementDeclClass_f;
}
}   // namespace f4m_141ab4a10

// @f4 0x141ab4a10
// finishLoadedObjecthkxVertexDescriptionElementDecl   hkxvertexdescriptionreflection.cpp:109
namespace f4m_141ab4a20 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkxVertexDescriptionElementDecl_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 0x10);
}
}   // namespace f4m_141ab4a20

// @f4 0x141ab4a30
// cleanupLoadedObjecthkxVertexDescriptionElementDecl   hkxvertexdescriptionreflection.cpp:115
namespace f4m_141ab4a40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkxVertexDescriptionElementDecl_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
}
}   // namespace f4m_141ab4a40

// @f4 0x141ab4a40
// finishLoadedObjecthkxVertexDescription   hkxvertexdescriptionreflection.cpp:161
namespace f4m_141ab4a50 {
void hkxVertexDescription_ctor(void* object);

void finishLoadedObjecthkxVertexDescription_f(void* object)
{
    if (object != 0)
        hkxVertexDescription_ctor(object);
}
}   // namespace f4m_141ab4a50

// @f4 0x141ab4a60
// cleanupLoadedObjecthkxVertexDescription   hkxvertexdescriptionreflection.cpp:167
namespace f4m_141ab4a70 {
void hkxVertexDescription_dtor();

void cleanupLoadedObjecthkxVertexDescription_f(void)
{
    hkxVertexDescription_dtor();
    return;
}
}   // namespace f4m_141ab4a70

// @f4 0x141ab4a70
// hkEnum<enum hkxVertexDescription::DataType,unsigned short>::hkEnum<enum hkxVertexDescription::DataType,unsigned short>   hkbasetypes.h:749
namespace f4m_141ab4a80 {
// src: PC_PDB_2019 0x141ab4a80  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141ab4a80

// @f4 0x141ab4a80
// hkEnum<enum hkxVertexDescription::DataUsage,unsigned short>::hkEnum<enum hkxVertexDescription::DataUsage,unsigned short>   hkbasetypes.h:749
namespace f4m_141ab4a90 {
// src: PC_PDB_2019 0x141ab4a90  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct hkEnum_ctor_2
{
    hkEnum_ctor_2();
};

hkEnum_ctor_2::hkEnum_ctor_2()
{
}
}   // namespace f4m_141ab4a90

// @f4 0x141ab4a90
// hkxVertexDescription::ElementDecl::ElementDecl   hkxvertexdescription.h:80
namespace f4m_141ab4aa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor(void*);

void* hkxVertexDescription_ElementDecl_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141ab4aa0

// @f4 0x141ab4ad0
// hkxVertexDescription::operator delete   hkxvertexdescription.h:23
namespace f4m_141ab4ae0 {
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

void hkxVertexDescription_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141ab4ae0

// @f4 0x141ab4b10
// hkxVertexDescription::`scalar deleting destructor'
namespace f4m_141ab4b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexDescription_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141ab4b20(void* self, uint32_t flags) {
    hkxVertexDescription_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141ab4b20

// @f4 0x142aea570
// `dynamic initializer for 'hkxVertexDescriptionClass''   hkxvertexdescriptionreflection.cpp:151
namespace f4m_142aea580 {
extern unsigned char hkxVertexDescriptionClass_Members[];
extern unsigned char hkxVertexDescriptionEnums[];
extern unsigned char hkxVertexDescriptionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexDescriptionClass()
{
    hkClass_ctor(hkxVertexDescriptionClass_f, "hkxVertexDescription", 0, 16, 0, 0, hkxVertexDescriptionEnums, 2, hkxVertexDescriptionClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea580

// @f4 0x142aea5e0
// `dynamic initializer for 'hkxVertexDescriptionElementDeclClass''   hkxvertexdescriptionreflection.cpp:99
namespace f4m_142aea5f0 {
extern unsigned char hkxVertexDescription_ElementDeclClass_Members_f[];
extern unsigned char hkxVertexDescriptionElementDeclClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexDescriptionElementDeclClass()
{
    hkClass_ctor(hkxVertexDescriptionElementDeclClass_f, "hkxVertexDescriptionElementDecl", 0, 24, 0, 0, 0, 0, hkxVertexDescription_ElementDeclClass_Members_f, 6, 0, 0, 0, 4);
}
}   // namespace f4m_142aea5f0

// @f4 0x142aea650
// `dynamic initializer for 'hkxVertexDescription_ElementDeclClass_Members''   hkxvertexdescriptionreflection.cpp:79
namespace f4m_142aea660 {
extern uint64_t hkxVertexDescriptionDataTypeEnum;
extern uint64_t DAT_143840c78;
extern uint64_t hkxVertexDescriptionDataUsageEnum;
extern uint64_t DAT_143840ca0;

// src: REASONED; Copies two static values in order.
void init_hkxVertexDescription_ElementDeclClass_Members() {
    DAT_143840c78 = hkxVertexDescriptionDataTypeEnum;
    DAT_143840ca0 = hkxVertexDescriptionDataUsageEnum;
}
}   // namespace f4m_142aea660
