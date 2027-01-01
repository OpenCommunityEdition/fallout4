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

// @f4 0x14028e730
// TESRegionDataMap::~TESRegionDataMap   tesregiondatamap.cpp:47
namespace f4m_14028e740 {
// TESRegionDataMap_dtor: TESRegionDataMap destructor body: releases the map name and runs the
// TESRegionData base teardown.

struct RegionMapName
{
    void BSFixedStringCS_dtor();

    void* data;
};

class TESRegionDataMap
{
public:
    virtual ~TESRegionDataMap() {}

    void TESRegionDataMap_dtor();
    void TESRegionData_dtor();

    unsigned char pad08[0x8];
    RegionMapName mapName;
};

void TESRegionDataMap::TESRegionDataMap_dtor()
{
    this->TESRegionDataMap::~TESRegionDataMap();
    mapName.BSFixedStringCS_dtor();
    TESRegionData_dtor();
}
}   // namespace f4m_14028e740

// @f4 0x14028e760
// TESRegionDataMap::LoadRegionDataMap   tesregiondatamap.cpp:69
namespace f4m_14028e770 {
extern "C" uint32_t TESFile_GetTESChunk(void* self);
extern "C" void BGSLocalizedString_LoadChunk(void* self, void* ptr);

struct Cls_14028e770 {
    uint8_t unk00[0x10];
    uint8_t unk10;
};

extern "C" bool TESRegionDataMap_LoadRegionDataMap(Cls_14028e770* self, void* ptr)
{
    if (ptr != nullptr) {
        if (TESFile_GetTESChunk(ptr) == 0x504D4452U) {
            BGSLocalizedString_LoadChunk(&self->unk10, ptr);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14028e770

// @f4 0x14028e7b0
// TESRegionDataMap::GetID   tesregiondatamap.cpp:82
namespace f4m_14028e7c0 {
class TESRegionDataMap;

unsigned int TESRegionDataMap_GetID(const TESRegionDataMap*)
{
    return 0x4u;
}
}   // namespace f4m_14028e7c0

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

// @f4 0x14028e850
// TESRegionDataMap::Blend   tesregiondatamap.cpp:100
namespace f4m_14028e860 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* TESRegionDataMap_Blend(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_14028e860

// @f4 0x14028e9f0
// TESRegionDataMap::Validate   tesregiondatamap.cpp:157
namespace f4m_14028ea00 {
class TESRegionDataMap;

bool TESRegionDataMap_Validate(const TESRegionDataMap*)
{
    return true;
}
}   // namespace f4m_14028ea00

// @f4 0x14028ea00
// TESRegionDataMap::`scalar deleting destructor'
namespace f4m_14028ea10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c6a228[];
void BSFixedStringCS_dtor(void* ptr);
void TESRegionData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* TESRegionDataMap_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142c6a228;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    TESRegionData_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14028ea10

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
