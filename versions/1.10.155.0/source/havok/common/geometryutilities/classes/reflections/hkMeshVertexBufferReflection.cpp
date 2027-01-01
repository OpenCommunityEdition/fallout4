#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x141ac1b00
// cleanupLoadedObjecthkVertexFormatElement   hkmeshvertexbufferreflection.cpp:203
namespace f4m_141ac1b10 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkVertexFormatElement_f() {
}
}   // namespace f4m_141ac1b10

// @f4 0x141ac1b10
// finishLoadedObjecthkVertexFormat   hkmeshvertexbufferreflection.cpp:250
namespace f4m_141ac1b20 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkVertexFormat_f() {
}
}   // namespace f4m_141ac1b20

// @f4 0x141ac1b20
// cleanupLoadedObjecthkVertexFormat   hkmeshvertexbufferreflection.cpp:256
namespace f4m_141ac1b30 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkVertexFormat_f() {
}
}   // namespace f4m_141ac1b30

// @f4 0x141ac1b30
// hkEnum<enum hkVertexFormat::ComponentType,unsigned char>::hkEnum<enum hkVertexFormat::ComponentType,unsigned char>   hkbasetypes.h:749
namespace f4m_141ac1b40 {
// src: PC_PDB_2019 0x141ac1b40  hkFlags<hkVertexFormat::HintFlags,unsigned char>::hkFlags<hkVertexFormat::HintFlags,unsigned char>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141ac1b40

// @f4 0x141ac1b40
// hkEnum<enum hkVertexFormat::ComponentUsage,unsigned char>::hkEnum<enum hkVertexFormat::ComponentUsage,unsigned char>   hkbasetypes.h:749
namespace f4m_141ac1b50 {
// src: PC_PDB_2019 0x141ac1b50  hkEnum<hkVertexFormat::ComponentUsage,unsigned char>::hkEnum<hkVertexFormat::ComponentUsage,unsigned char>()
struct hkEnum_ctor_2
{
    hkEnum_ctor_2();
};

hkEnum_ctor_2::hkEnum_ctor_2()
{
}
}   // namespace f4m_141ac1b50

// @f4 0x141ac1b50
// hkFlags<enum hkVertexFormat::HintFlags,unsigned char>::hkFlags<enum hkVertexFormat::HintFlags,unsigned char>   hkbasetypes.h:792
namespace f4m_141ac1b60 {
// src: PC_PDB_2019 0x141ac1b60  hkVertexFormat::hkVertexFormat(hkFinishLoadedObjectFlag flag)
struct hkFlags_ctor
{
    hkFlags_ctor();
};

hkFlags_ctor::hkFlags_ctor()
{
}
}   // namespace f4m_141ac1b60

// @f4 0x141ac1b60
// hkVertexFormat::Element::Element
namespace f4m_141ac1b70 {
// src: PC_PDB_2019 0x141ac1b70  hkVertexFormat::Element::Element()
struct hkVertexFormat_Element_ctor
{
    hkVertexFormat_Element_ctor();
};

hkVertexFormat_Element_ctor::hkVertexFormat_Element_ctor()
{
}
}   // namespace f4m_141ac1b70

// @f4 0x141ac1b70
// hkVertexFormat::hkVertexFormat   hkmeshvertexbuffer.h:49
namespace f4m_141ac1b80 {
// src: PC_PDB_2019 0x141ac1b80  
struct hkVertexFormat_ctor
{
    hkVertexFormat_ctor();
};

hkVertexFormat_ctor::hkVertexFormat_ctor()
{
}
}   // namespace f4m_141ac1b80

// @f4 0x141ac1b80
// hkVertexFormat::~hkVertexFormat   hkmeshvertexbuffer.h:150
namespace f4m_141ac1b90 {
// Empty stub: returns immediately without touching any state.
void hkVertexFormat_dtor() {
}
}   // namespace f4m_141ac1b90

// @f4 0x141ac1b90
// hkVertexFormat::operator new   hkmeshvertexbuffer.h:47
namespace f4m_141ac1ba0 {
// src: PC_PDB_2019 0x141ac1ba0  static void* hkVertexFormat::operator new(unsigned __int64, void* p)
void* hkVertexFormat_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ac1ba0

// @f4 0x141ac1ba0
// hkVertexFormat::operator delete   hkmeshvertexbuffer.h:47
namespace f4m_141ac1bb0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TaskContext_141ac1bb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* task, uint32_t size);
    void* unk08Data;
    void* field10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* taskQueue;
};

void hkVertexFormat_op_delete(void* task)
{
    if (task)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TaskContext_141ac1bb0* context = *(TaskContext_141ac1bb0**)((uint8_t*)tls + 0x58);
        context->unk10(task, 0x104);
    }
}
}   // namespace f4m_141ac1bb0

// @f4 0x141ac1be0
// hkVertexFormat::`scalar deleting destructor'
namespace f4m_141ac1bf0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkVertexFormat_scalar_deleting_destructor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x104));
  }
  return argument1;
}
}   // namespace f4m_141ac1bf0

// @f4 0x142aeb110
// `dynamic initializer for 'hkMeshVertexBufferClass''   hkmeshvertexbufferreflection.cpp:88
namespace f4m_142aeb120 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkMeshVertexBufferClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern hkClassEnum const hkMeshVertexBufferEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshVertexBuffer"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshVertexBuffer()
{
    hkClass_ctor(&hkMeshVertexBufferClass_f, "hkMeshVertexBuffer", &hkReferencedObjectClass_f, 0x10, 0, 0,
                  hkMeshVertexBufferEnums, 2, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb120

// @f4 0x142aeb170
// `dynamic initializer for 'hkVertexFormatClass''   hkmeshvertexbufferreflection.cpp:240
namespace f4m_142aeb180 {
extern unsigned char hkVertexFormatEnums[];
extern unsigned char hkVertexFormatClass_Members[];
extern unsigned char hkVertexFormatClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVertexFormatClass()
{
    hkClass_ctor(hkVertexFormatClass_f, "hkVertexFormat", 0, 260, 0, 0, hkVertexFormatEnums, 4, hkVertexFormatClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb180

// @f4 0x142aeb1e0
// `dynamic initializer for 'hkVertexFormatElementClass''   hkmeshvertexbufferreflection.cpp:193
namespace f4m_142aeb1f0 {
extern unsigned char hkVertexFormat_ElementClass_Members_f[];
extern unsigned char hkVertexFormatElementClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVertexFormatElementClass()
{
    hkClass_ctor(hkVertexFormatElementClass_f, "hkVertexFormatElement", 0, 8, 0, 0, 0, 0, hkVertexFormat_ElementClass_Members_f, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb1f0

// @f4 0x142aeb240
// `dynamic initializer for 'hkVertexFormat_ElementClass_Members''   hkmeshvertexbufferreflection.cpp:172
namespace f4m_142aeb250 {
extern void* hkVertexFormatComponentTypeEnum;
extern void* hkVertexFormatComponentUsageEnum;
extern void* hkVertexFormatHintFlagsEnum;
extern void* DAT_143841890;
extern void* DAT_1438418e0;
extern void* DAT_143841930;

void init_hkVertexFormat_ElementClass_Members()
{
    DAT_143841890 = hkVertexFormatComponentTypeEnum;
    DAT_1438418e0 = hkVertexFormatComponentUsageEnum;
    DAT_143841930 = hkVertexFormatHintFlagsEnum;
}
}   // namespace f4m_142aeb250
