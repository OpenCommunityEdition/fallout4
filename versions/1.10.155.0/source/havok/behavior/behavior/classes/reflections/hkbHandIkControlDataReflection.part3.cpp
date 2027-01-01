#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9250
// hkbHandIkControlData::operator new   hkbhandikcontroldata.h:22
namespace f4m_141de9260 {
class hkbHandIkControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbHandIkControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de9260
