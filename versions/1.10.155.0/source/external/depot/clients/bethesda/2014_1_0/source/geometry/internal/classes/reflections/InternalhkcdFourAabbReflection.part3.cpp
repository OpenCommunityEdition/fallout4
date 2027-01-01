#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee320
// hkcdFourAabb::operator new   hkcdfouraabb.h:18
namespace f4m_141dee330 {
// src: PC_PDB_2019 0x141dee330
class hkcdFourAabb {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdFourAabb::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee330
