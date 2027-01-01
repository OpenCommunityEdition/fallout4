#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14028c590
// TESRegionDataGrass::TESRegionDataGrass   tesregiondatagrass.cpp:31
namespace f4m_14028c5a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for TESRegionData (src: RTTI); its default constructor is TESRegionData_ctor.
class TESRegionData_FUN_14028c480
{
public:
    TESRegionData_FUN_14028c480() throw();
    virtual ~TESRegionData_FUN_14028c480();

    char pad08[0x10 - 0x8];
};

struct GrassList_14028c5a0;
GrassList_14028c5a0* TESRegionGrassObjectList_ctor(void* memory, bool flag) throw();

// src: RTTI (class name)
class TESRegionDataGrass : public TESRegionData_FUN_14028c480
{
public:
    TESRegionDataGrass() throw();
    virtual ~TESRegionDataGrass();

    GrassList_14028c5a0* grass;     // 0x10
};

TESRegionDataGrass::TESRegionDataGrass() throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    grass = memory ? TESRegionGrassObjectList_ctor(memory, true) : 0;
}
}   // namespace f4m_14028c5a0

// @f4 0x14028c660
// TESRegionDataGrass::TESRegionDataGrass   tesregiondatagrass.cpp:45
namespace f4m_14028c670 {
extern "C" void TESRegionData_ctor_2(void* self);
extern "C" void* TESRegionGrassObjectList_Copy(void* self, uint32_t flags);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* TESRegionGrassObjectList_ctor(void* self, bool flag);
extern "C" uint8_t DAT_142c6a0e8;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14028c670 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void* TESRegionDataGrass_ctor_2(Cls_14028c670* self, void* arg)
{
    TESRegionData_ctor_2(self);
    self->vtable = &DAT_142c6a0e8;
    void** vtbl = *reinterpret_cast<void***>(arg);
    uint32_t type = reinterpret_cast<uint32_t(*)(void*)>(vtbl[3])(arg);
    if (type == 6) {
        self->unk10 = TESRegionGrassObjectList_Copy(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x10), 0);
        return self;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    void* result;
    if (mem != nullptr) {
        result = TESRegionGrassObjectList_ctor(mem, true);
    } else {
        result = mem;
    }
    self->unk10 = result;
    return self;
}
}   // namespace f4m_14028c670

// @f4 0x14028c8e0
// TESRegionDataGrass::Copy   tesregiondatagrass.cpp:242
namespace f4m_14028c8f0 {
struct MemoryManager;
class TESRegionGrassObjectList;

struct TESRegionDataGrass
{
    const void* const* vtable;
    uint8_t flags;
    uint8_t priority;
    bool overrideData;
    TESRegionGrassObjectList* grassObjects;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c6a0e8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TESRegionDataGrass* TESRegionData_ctor_2(TESRegionDataGrass* data, const TESRegionDataGrass& source);
TESRegionGrassObjectList* TESRegionGrassObjectList_Copy(const TESRegionGrassObjectList* source, TESRegionGrassObjectList* destination);

inline TESRegionDataGrass* CopyGrassData(TESRegionDataGrass* data, const TESRegionDataGrass& source)
{
    TESRegionData_ctor_2(data, source);
    data->vtable = DAT_142c6a0e8;
    data->grassObjects = TESRegionGrassObjectList_Copy(source.grassObjects, 0);
    return data;
}

TESRegionDataGrass* TESRegionDataGrass_Copy(const TESRegionDataGrass& source)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    TESRegionDataGrass* data = static_cast<TESRegionDataGrass*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(TESRegionDataGrass), 0, false));
    return data ? CopyGrassData(data, source) : 0;
}
}   // namespace f4m_14028c8f0
