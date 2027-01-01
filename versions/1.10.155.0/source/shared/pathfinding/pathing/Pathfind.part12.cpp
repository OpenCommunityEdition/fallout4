#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include <float.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include <stddef.h>
#include "BSPathingLocation.h"
#include <windows.h>
#include <cstdint>

// @f4 0x14076bfb0
// Pathing::GetExteriorCellWidth   pathfind.cpp:1875
namespace f4m_14076bfc0 {
extern float CELL_WIDTH_FLOAT;

float Pathing_GetExteriorCellWidth()
{
    return CELL_WIDTH_FLOAT;
}
}   // namespace f4m_14076bfc0
