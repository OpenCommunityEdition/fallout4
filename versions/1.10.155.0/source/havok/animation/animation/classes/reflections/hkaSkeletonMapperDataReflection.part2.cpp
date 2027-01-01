#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3e80
// cleanupLoadedObjecthkaSkeletonMapperDataSimpleMapping   hkaskeletonmapperdatareflection.cpp:85
namespace f4m_1419b3e90 {
// src: PC_PDB_2019 0x1419b3e90
// Cleanup callback for a loaded hkaSkeletonMapperData partition mapping range.
// The loaded object owns nothing that needs releasing here, so the body is empty.
void cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange(void*) {}
}   // namespace f4m_1419b3e90

// @f4 0x1419b3e90
// cleanupLoadedObjecthkaSkeletonMapperDataChainMapping   hkaskeletonmapperdatareflection.cpp:135
namespace f4m_1419b3ea0 {
void cleanupLoadedObjecthkaSkeletonMapperDataChainMapping_f()
{
}
}   // namespace f4m_1419b3ea0

// @f4 0x1419b3ea0
// cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange   hkaskeletonmapperdatareflection.cpp:181
namespace f4m_1419b3eb0 {
// Nothing to unload for a skeleton mapper partition mapping range.
// src: PC_PDB_2019 0x1419b3eb0
void cleanupLoadedObjecthkaSkeletonMapperDataPartitionMappingRange()
{
}
}   // namespace f4m_1419b3eb0

// @f4 0x1419b3eb0
// finishLoadedObjecthkaSkeletonMapperData   hkaskeletonmapperdatareflection.cpp:257
namespace f4m_1419b3ec0 {
void hkaSkeletonMapperData_ctor(void* object);

void finishLoadedObjecthkaSkeletonMapperData_f(void* object)
{
    if (object != 0)
        hkaSkeletonMapperData_ctor(object);
}
}   // namespace f4m_1419b3ec0

// @f4 0x1419b3ed0
// cleanupLoadedObjecthkaSkeletonMapperData   hkaskeletonmapperdatareflection.cpp:263
namespace f4m_1419b3ee0 {
void hkaSkeletonMapperData_dtor();

void cleanupLoadedObjecthkaSkeletonMapperData_f(void)
{
    hkaSkeletonMapperData_dtor();
    return;
}
}   // namespace f4m_1419b3ee0

// @f4 0x1419b3ee0
// hkaSkeletonMapperData::operator new   hkaskeletonmapperdata.h:27
namespace f4m_1419b3ef0 {
// src: PC_PDB_2019 0x1419b3ef0  static void* hkaSkeletonMapperData::operator new(unsigned __int64, void* p)
void* hkaSkeletonMapperData_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b3ef0

// @f4 0x1419b3ef0
// hkaSkeletonMapperData::operator delete   hkaskeletonmapperdata.h:27
namespace f4m_1419b3f00 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkaSkeletonMapperData_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xb0));
  }
  return;
}
}   // namespace f4m_1419b3f00

// @f4 0x1419b3f30
// hkaSkeletonMapperData::`scalar deleting destructor'
namespace f4m_1419b3f40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeletonMapperData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419b3f40(void* self, uint32_t flags) {
    hkaSkeletonMapperData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0xb0);
    }
    return self;
}
}   // namespace f4m_1419b3f40

// @f4 0x142ae4d70
// `dynamic initializer for 'hkaSkeletonMapperDataChainMappingClass''   hkaskeletonmapperdatareflection.cpp:125
namespace f4m_142ae4d80 {
extern unsigned char hkaSkeletonMapperData_ChainMappingClass_Members[];
extern unsigned char hkaSkeletonMapperDataChainMappingClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaSkeletonMapperDataChainMappingClass()
{
    hkClass_ctor(hkaSkeletonMapperDataChainMappingClass_f, "hkaSkeletonMapperDataChainMapping", 0, 112, 0, 0, 0, 0, hkaSkeletonMapperData_ChainMappingClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4d80

// @f4 0x142ae4dd0
// `dynamic initializer for 'hkaSkeletonMapperDataClass''   hkaskeletonmapperdatareflection.cpp:247
namespace f4m_142ae4de0 {
extern unsigned char hkaSkeletonMapperData_Default[];
extern unsigned char hkaSkeletonMapperDataEnums[];
extern unsigned char hkaSkeletonMapperDataClass_Members_f[];
extern unsigned char hkaSkeletonMapperDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkaSkeletonMapperDataClass()
{
    hkClass_ctor(hkaSkeletonMapperDataClass_f, "hkaSkeletonMapperData", 0, 176, 0, 0, hkaSkeletonMapperDataEnums, 1, hkaSkeletonMapperDataClass_Members_f, 11, hkaSkeletonMapperData_Default, 0, 0, 2);
}
}   // namespace f4m_142ae4de0

// @f4 0x142ae4e50
// `dynamic initializer for 'hkaSkeletonMapperDataClass_Members''   hkaskeletonmapperdatareflection.cpp:210
namespace f4m_142ae4e60 {
extern uint64_t hkaSkeletonMapperDataMappingTypeEnum;
extern uint64_t DAT_1438399a0;

void init_hkaSkeletonMapperDataClass_Members()
{
    DAT_1438399a0 = hkaSkeletonMapperDataMappingTypeEnum;
}
}   // namespace f4m_142ae4e60

// @f4 0x142ae4e60
// `dynamic initializer for 'hkaSkeletonMapperDataPartitionMappingRangeClass''   hkaskeletonmapperdatareflection.cpp:171
namespace f4m_142ae4e70 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkaSkeletonMapperData_PartitionMappingRangeClass_Members[];
extern unsigned char hkaSkeletonMapperDataPartitionMappingRangeClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkaSkeletonMapperDataPartitionMappingRangeClass()
{
    hkClass_ctor(hkaSkeletonMapperDataPartitionMappingRangeClass_f, "hkaSkeletonMapperDataPartitionMappingRange", 0, 8,
                  0, 0, 0, 0, hkaSkeletonMapperData_PartitionMappingRangeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4e70

// @f4 0x142ae4ec0
// `dynamic initializer for 'hkaSkeletonMapperDataSimpleMappingClass''   hkaskeletonmapperdatareflection.cpp:75
namespace f4m_142ae4ed0 {
extern unsigned char hkaSkeletonMapperData_SimpleMappingClass_Members[];
extern unsigned char hkaSkeletonMapperDataSimpleMappingClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaSkeletonMapperDataSimpleMappingClass()
{
    hkClass_ctor(hkaSkeletonMapperDataSimpleMappingClass_f, "hkaSkeletonMapperDataSimpleMapping", 0, 64, 0, 0, 0, 0, hkaSkeletonMapperData_SimpleMappingClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4ed0
