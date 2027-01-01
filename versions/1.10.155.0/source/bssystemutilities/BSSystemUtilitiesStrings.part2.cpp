#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d4b0
// BSSystemUtilitiesStrings::QInstance   bssystemutilitiesstrings.cpp:33
namespace f4m_14292d4c0 {
// src: PC_PDB_2019 0x14292d4c0
// Original source file: BSSystemUtilities/BSSystemUtilitiesStrings.cpp
class BSSystemUtilitiesStrings
{
public:
    BSSystemUtilitiesStrings() throw()
    {
        for (int i = 0; i < 16; ++i)
            pcStrings[i] = 0;
    }

    static BSSystemUtilitiesStrings& QInstance();

    virtual void Initialize();

    const char* pcStrings[16];
};

extern unsigned int DAT_146734568;
extern BSSystemUtilitiesStrings ststringsUtility_f;

extern "C" void QInstance_2_destroy_ststringsUtility();
extern "C" void __cdecl atexit_f(void (__cdecl*)());

BSSystemUtilitiesStrings& BSSystemUtilitiesStrings::QInstance()
{
    if ((DAT_146734568 & 1) == 0)
    {
        DAT_146734568 |= 1;
        ststringsUtility_f.BSSystemUtilitiesStrings::BSSystemUtilitiesStrings();
        atexit_f(QInstance_2_destroy_ststringsUtility);
    }
    return ststringsUtility_f;
}
}   // namespace f4m_14292d4c0

// @f4 0x14292d6a0
// BSSystemUtilitiesStrings::BSSystemUtilitiesStrings   bssystemutilitiesstrings.cpp:16
namespace f4m_14292d6b0 {
extern unsigned char DAT_1430a21e0[];

uint64_t BSSystemUtilitiesStrings_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430a21e0);
    __stosq(reinterpret_cast<unsigned __int64*>(arg1 + 0x8), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(16));
    return arg1;
}
}   // namespace f4m_14292d6b0

// @f4 0x142c0be30
// `BSSystemUtilitiesStrings::QInstance'::`2'::`dynamic atexit destructor for 'ststringsUtility''
namespace f4m_142c0be40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_1430a21e0;
extern void* ststringsUtility_f;

void QInstance_2_destroy_ststringsUtility()
{
    ststringsUtility_f = &DAT_1430a21e0;
}
}   // namespace f4m_142c0be40
