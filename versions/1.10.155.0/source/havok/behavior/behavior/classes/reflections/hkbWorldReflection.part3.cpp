#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea410
// hkbWorldEnums::operator new   hkbworld.h:34
namespace f4m_141dea420 {
// src: PC_PDB_2019 0x141dea420
class hkbWorldEnums {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbWorldEnums::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dea420
