#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14028c470
// TESRegionData::TESRegionData   tesregiondata.cpp:24
namespace f4m_14028c480 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct TESRegionData { virtual ~TESRegionData(); unsigned char m8; unsigned char m9; unsigned char ma; TESRegionData(); };
// src: RTTI
TESRegionData::TESRegionData() : m8(0), m9(0), ma(50) {}
}   // namespace f4m_14028c480

// @f4 0x14028c490
// TESRegionData::TESRegionData   tesregiondata.cpp:33
namespace f4m_14028c4a0 {
extern void* DAT_142c6a098[];struct Object{void* vtable;bool overrideValue,hasRegion;unsigned char priority;Object* TESRegionData_ctor(const Object&);};Object* Object::TESRegionData_ctor(const Object& other){vtable=DAT_142c6a098;overrideValue=other.overrideValue;priority=other.priority;hasRegion=other.hasRegion;return this;}
}   // namespace f4m_14028c4a0

// @f4 0x14028c4c0
// TESRegionData::~TESRegionData   tesregiondata.cpp:42
namespace f4m_14028c4d0 {
// Object whose vtable is installed here (src: RTTI TESRegionData).
struct TESRegionData {
    const void* const* vtable;
};

// vtable of TESRegionData (src: RTTI .?AVTESRegionData@@)
extern const void* const DAT_142c6a098[];

// src: RTTI (constructor of TESRegionData with nothing to do but install its vtable)
void ConstructTESRegionData(TESRegionData* object)
{
    object->vtable = DAT_142c6a098;
}
}   // namespace f4m_14028c4d0

// @f4 0x14028c4e0
// TESRegionData::LoadRegionData   tesregiondata.cpp:65
namespace f4m_14028c4f0 {
// Takes a region data entry's header from a plugin record: its flags, and its priority when that is at most 100;
// fails without a header.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// The region data header (RDAT) as the modding community documents the REGN record (UESP, xEdit).
struct RDAT
{
    uint32_t type;
    uint8_t flags;
    uint8_t priority;
};

// Private stand-in until include/ has the type.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    bool TESRegionData_LoadRegionData(const RDAT* header);

    uint8_t flags;
    unsigned char unknown009[0x1];
    uint8_t priority;
};

bool TESRegionData::TESRegionData_LoadRegionData(const RDAT* header)
{
    if (!header)
        return false;
    flags = header->flags;
    if (header->priority <= 100)
        priority = header->priority;
    return true;
}
}   // namespace f4m_14028c4f0

// @f4 0x14028c510
// TESRegionData::SetPriority   tesregiondata.cpp:81
namespace f4m_14028c520 {
struct Record_14028c520
{
    unsigned __int64 field00;
    unsigned short field08;
    unsigned char value;
};

// src: reasoned - stores a percentage up to one hundred and returns whether it was accepted.
bool SetPercentageIfValid(Record_14028c520* record, unsigned char value)
{
    bool accepted = value <= 100;
    if (accepted)
        record->value = value;
    return accepted;
}
}   // namespace f4m_14028c520

// @f4 0x14028c520
// TESRegionData::`scalar deleting destructor'
namespace f4m_14028c530 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a098;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionData_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a098;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14028c530

// @f4 0x14028c570
// TESRegionData::Initialize   tesregiondata.h:89
namespace f4m_14028c580 {
// Does nothing (an empty override or callback).
void TESRegionData_Initialize()
{
}
}   // namespace f4m_14028c580

// @f4 0x14028c580
// TESRegionData::SetOverride   tesregiondata.h:93
namespace f4m_14028c590 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14028c590 {
    uint8_t unknown0[8];
    bool value;
};

// Stores the incoming value into the object's field.
void TESRegionData_SetOverride(Owner_14028c590* p, bool value) { p->value = value; }
}   // namespace f4m_14028c590
