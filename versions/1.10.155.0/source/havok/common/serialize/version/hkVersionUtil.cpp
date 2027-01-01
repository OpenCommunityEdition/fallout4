#include "f4_common.h"
#include <cstdint>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417f9e20
// hkVersionUtil::getCurrentVersion   hkversionutil.cpp:19
namespace f4m_1417f9e30 {
const char* hkVersionUtil_getCurrentVersion()
{
    return "hk_2014.1.0-r1";
}
}   // namespace f4m_1417f9e30

// @f4 0x1417f9e30
// hkVersionUtil::renameMember   hkversionutil.cpp:25
namespace f4m_1417f9e40 {
struct Range_1417f9e40 {
    uint8_t data[0x10];
};

void hkClassMemberAccessor_ctor(Range_1417f9e40* out, uint64_t first, uint64_t second);
uint8_t* hkClassMemberAccessor_isOk(Range_1417f9e40* range, uint8_t* out);
void* hkClassMemberAccessor_getClassMember(Range_1417f9e40* range);
int hkClassMember_getSizeInBytes(void* value);
void* hkClassMemberAccessor_asRaw(Range_1417f9e40* range);
void hkString_memCpy(void* second, void* first, int mode);

void hkVersionUtil_renameMember(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    Range_1417f9e40 rangeA;
    Range_1417f9e40 rangeB;
    uint8_t flag;

    hkClassMemberAccessor_ctor(&rangeA, a1, a2);
    hkClassMemberAccessor_ctor(&rangeB, a3, a4);

    if (!*hkClassMemberAccessor_isOk(&rangeA, &flag))
        return;
    if (!*hkClassMemberAccessor_isOk(&rangeB, &flag))
        return;

    int mode = hkClassMember_getSizeInBytes(hkClassMemberAccessor_getClassMember(&rangeB));
    void* first = hkClassMemberAccessor_asRaw(&rangeA);
    void* second = hkClassMemberAccessor_asRaw(&rangeB);
    hkString_memCpy(second, first, mode);
}
}   // namespace f4m_1417f9e40

// @f4 0x1417fa060
// hkPointerMap<hkClass const *,int,hkContainerHeapAllocator>::~hkPointerMap<hkClass const *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417fa070 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417fa070
