#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06380
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::operator new   hknpgroupcollisionfilter.h:87
namespace f4m_141e06390 {
// src: PC_PDB_2019 0x141e06390
class hknpGroupCollisionFilter {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpGroupCollisionFilter::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06390

// @f4 0x141e06390
// hknpGroupCollisionFilter::operator new   hknpgroupcollisionfilter.h:162
namespace f4m_141e063a0 {
void* hknpGroupCollisionFilter_op_new(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e063a0
