#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x1419b4010
// hkRefPtr<hkbBehaviorGraphStringData>::hkRefPtr<hkbBehaviorGraphStringData>   hkrefptr.inl:15
namespace f4m_1419b4020 {
// src: PC_PDB_2019 0x1419b4020  
struct hkRefPtr_ctor
{
    hkRefPtr_ctor();
};

hkRefPtr_ctor::hkRefPtr_ctor()
{
}
}   // namespace f4m_1419b4020

// @f4 0x1419b4030
// hkbBehaviorGraphData::operator new   hkbbehaviorgraphdata.h:30
namespace f4m_1419b4040 {
// src: PC_PDB_2019 0x1419b4040  static void* hkbBehaviorGraphData::operator new(unsigned __int64, void* p)
void* hkbBehaviorGraphData_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b4040
