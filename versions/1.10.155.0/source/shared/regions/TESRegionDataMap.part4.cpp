#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14028e640
// TESRegionDataMap::TESRegionDataMap   tesregiondatamap.cpp:25
namespace f4m_14028e650 {
// TESRegionDataMap derives from TESRegionData.  Its constructor replaces the
// base vftable with its own and builds a name-indexed map.
// src: RTTI (vftable ??_7TESRegionDataMap@@6B@)

// Base constructor TESRegionData::TESRegionData().  src: RTTI (??_7TESRegionData@@6B@)
extern "C" void TESRegionData_ctor(void* self);

// Returns the printable name for a region map description.  src: modding community
extern "C" const char* BSFixedString_QString(void* description);

// Registers the map under a name (a null name selects the default).  src: modding community
extern "C" void BGSLocalizedString_ctor(void* map, const char* name);

// vftable of TESRegionDataMap.  src: RTTI
extern char DAT_142c6a228[];

// Region map description used to obtain the name.  src: data in the executable
extern char strDefaultRegionName_f[];

struct TESRegionDataMapMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

struct TESRegionDataMap {
    void* vftable;              // 0x00
    char pad08[8];              // 0x08
    TESRegionDataMapMap map;    // 0x10
    TESRegionDataMap();
};

TESRegionDataMap::TESRegionDataMap()
{
    TESRegionData_ctor(this);
    this->vftable = DAT_142c6a228;
    const char* name = BSFixedString_QString(strDefaultRegionName_f);
    BGSLocalizedString_ctor(&this->map, name);
}
}   // namespace f4m_14028e650
