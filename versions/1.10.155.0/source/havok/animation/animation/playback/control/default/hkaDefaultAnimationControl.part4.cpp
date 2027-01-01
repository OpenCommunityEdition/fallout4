#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x1418e02e0
// hkaDefaultAnimationControlMapperData::hkaDefaultAnimationControlMapperData   hkadefaultanimationcontrol.cpp:320
namespace f4m_1418e02f0 {
extern "C" void* DAT_142dd1ed0;
extern "C" void hkaSkeletonMapper_initializeBindingMaps(const class hkaSkeletonMapper*, const class hkaAnimationBinding*,
                              struct hkArray&, struct hkArray&, struct hkArray&);

class hkaSkeletonMapper
{
public:
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

class hkaAnimationBinding
{
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacity;
};

class hkaDefaultAnimationControlMapperData
{
public:
    void* m_vtable;
    int m_flags;
    hkaSkeletonMapper* m_mapper;
    hkArray m_first;
    hkArray m_second;
    hkArray m_third;

    // src: PC_PDB_2019 0x1418e02f0
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);
};

hkaDefaultAnimationControlMapperData::hkaDefaultAnimationControlMapperData(
    const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding)
{
    hkArray* third = &m_third;
    hkArray* second = &m_second;
    hkArray* first = &m_first;
    m_flags = 0xffff0001;
    m_vtable = &DAT_142dd1ed0;
    first->m_capacity = 0x80000000;
    first->m_data = 0;
    first->m_size = 0;
    second->m_data = 0;
    second->m_size = 0;
    second->m_capacity = 0x80000000;
    third->m_data = 0;
    third->m_size = 0;
    third->m_capacity = 0x80000000;
    m_mapper = (hkaSkeletonMapper*)mapper;
    if (mapper->m_state != 0)
    {
        long* counter = (long*)&mapper->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    hkaSkeletonMapper_initializeBindingMaps(mapper, binding, *first, *second, *third);
}
}   // namespace f4m_1418e02f0
