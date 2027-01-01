#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1417f0dd0
// `anonymous namespace'::calcWrapMod   hkxmltagfilewriter.cpp:117
namespace f4m_1417f0de0 {
// src: PC_PDB_2019 0x1417f0de0

namespace
{
    // The member types the XML tagfile writer can be handed.
    enum TagfileType
    {
        TYPE_BOOL = 1,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_REAL
    };

    // How many values of a type fit on one line before the writer wraps.
    int calcWrapMod(const TagfileType& type)
    {
        switch (type)
        {
        case TYPE_BOOL:
            return 32;
        case TYPE_CHAR:
            return 16;
        case TYPE_INT8:
            return 8;
        case TYPE_INT16:
            return 8;
        case TYPE_INT32:
            return 1;
        case TYPE_INT64:
            return -1;
        case TYPE_REAL:
            return 1;
        }

        return 1;
    }
}
}   // namespace f4m_1417f0de0
