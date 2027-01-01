#include "f4_common.h"
#include <new>

// @f4 0x141dee1f0
// getVtablehkbCustomTestGeneratorSimpleTypes   hkbcustomtestgeneratorreflection.cpp:2439
namespace f4m_141dee200 {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing;
};

struct hkbCustomTestGeneratorSimpleTypes
{
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag);
    unsigned char m_data[256];
};

// src: PC_PDB_2019 0x141dee200
const void* getVtablehkbCustomTestGeneratorSimpleTypes()
{
    union
    {
        void* ptr;
        char buf[sizeof(hkbCustomTestGeneratorSimpleTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buf) hkbCustomTestGeneratorSimpleTypes(f);
    return u.ptr;
}
}   // namespace f4m_141dee200
