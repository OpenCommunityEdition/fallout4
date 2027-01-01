#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14028e680
// TESRegionDataMap::TESRegionDataMap   tesregiondatamap.cpp:31
namespace f4m_14028e690 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern void* DAT_142c6a228[];
void TESRegionData_ctor_2();
void BSFixedStringCS_ctor(void*, void*);

Object* TESRegionDataMap_ctor(Object* apThis, Arg1* apArg1)
{
	TESRegionData_ctor_2();
	apThis->pVtable = DAT_142c6a228;
	BSFixedStringCS_ctor(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_14028e690

// @f4 0x14028e6c0
// TESRegionDataMap::TESRegionDataMap   tesregiondatamap.cpp:37
namespace f4m_14028e6d0 {
// The base subobject lives at offset zero of the map and supplies its vtable.
namespace TESRegionData_ctor_2 {
struct Base {
    Base(const Base& other);
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int GetType() const;
    unsigned char byte8;
    unsigned char byte9;
    unsigned char byte10;
};
}

extern "C" {
void BGSLocalizedString_ctor_2(void* array);
void BSFixedStringCS_op_assign(void* dst, const void* src);
}

// src: RTTI (vtable of TESRegionDataMap) and the class name in that vtable's RTTI.
class TESRegionDataMap : public TESRegionData_ctor_2::Base {
public:
    TESRegionDataMap(const TESRegionDataMap& other);
    BSTArrayBase entries;
};

TESRegionDataMap::TESRegionDataMap(const TESRegionDataMap& other)
    : TESRegionData_ctor_2::Base(other)
{
    BGSLocalizedString_ctor_2(&entries);
    if (other.GetType() == 4)
        BSFixedStringCS_op_assign(&entries, &other.entries);
}
}   // namespace f4m_14028e6d0

// @f4 0x14028e7c0
// TESRegionDataMap::Copy   tesregiondatamap.cpp:90
namespace f4m_14028e7d0 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// The map's vtable.  src: RTTI (??_7TESRegionDataMap@@6B@)
extern "C" uint8_t DAT_142c6a228[];

extern "C" void* TESRegionData_ctor_2(void* object, void* source);
extern "C" void BSFixedStringCS_ctor(void* object, void* source);

// Copies a region data record into a fresh map object.  src: reasoned name
void* TESRegionDataMap_Copy(void* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(0x18, 0, false);
    if (memory != NULL) {
        TESRegionData_ctor_2(memory, source);
        *(void**)memory = DAT_142c6a228;
        BSFixedStringCS_ctor((char*)memory + 0x10, (char*)source + 0x10);
        return memory;
    }
    return memory;
}
}   // namespace f4m_14028e7d0

// @f4 0x1429bf6d0
// `anonymous namespace'::`dynamic initializer for 'strDefaultRegionName''   tesregiondatamap.cpp:20
namespace f4m_1429bf6e0 {
class BSFixedString;

extern BSFixedString strDefaultRegionName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strDefaultRegionName();
extern int atexit_f(void (*cleanup)());

void init_strDefaultRegionName()
{
    BSFixedString_ctor(&strDefaultRegionName_f, "Default Region Name");
    atexit_f(destroy_strDefaultRegionName);
}
}   // namespace f4m_1429bf6e0

// @f4 0x142b61d30
// `anonymous namespace'::`dynamic atexit destructor for 'strDefaultRegionName''
namespace f4m_142b61d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strDefaultRegionName_f;
void BSFixedString_dtor(void *object);

void destroy_strDefaultRegionName() { BSFixedString_dtor(&strDefaultRegionName_f); }
}   // namespace f4m_142b61d40
