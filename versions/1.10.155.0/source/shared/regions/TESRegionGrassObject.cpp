#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"

// @f4 0x140290d60
// TESRegionGrassObject::TESRegionGrassObject   tesregiongrassobject.cpp:53
namespace f4m_140290d70 {
struct SourceFile;

// Game form; only the type is read here.
struct Form
{
    void* vtable;
    void* unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// Loader of the file currently being read.
class FileLoader
{
public:
    virtual ~FileLoader();
    virtual SourceFile* GetCurrentFile();
};

// Owner of the loaded data; only the active loader is used here.
struct DataHandler
{
    char unk0000[0x1018];
    FileLoader* loader;
};

extern DataHandler* DAT_1458cf080;

void* TESForm_GetFile(SourceFile* file, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formID, void* fileInfo);
Form* TESForm_GetFormByNumericID(uint32_t formID);

// Saved form ids of a region grass object.
struct RegionGrassData
{
    uint32_t grassID;
    uint32_t modelID;
};

// Grass object of a region: the grass form and, when the grass is valid, its model form.
class TESRegionGrassObject
{
public:
    virtual ~TESRegionGrassObject();

    Form* grass;
    Form* model;

    TESRegionGrassObject() {}
    TESRegionGrassObject* TESRegionGrassObject_ctor(const RegionGrassData* data);

};

// Constructs the grass object in place from its saved form ids.
TESRegionGrassObject* TESRegionGrassObject::TESRegionGrassObject_ctor(const RegionGrassData* data)
{
    this->TESRegionGrassObject::TESRegionGrassObject(); // installs the vtable
    Form* grassForm;
    Form* modelForm;
    if (DAT_1458cf080 && DAT_1458cf080->loader && DAT_1458cf080->loader->GetCurrentFile())
    {
        SourceFile* file = DAT_1458cf080->loader->GetCurrentFile();
        uint32_t formID = data->grassID;
        void* fileInfo = TESForm_GetFile(file, -1);
        TESForm_AddCompileIndex(&formID, fileInfo);
        grassForm = TESForm_GetFormByNumericID(formID);
        formID = data->modelID;
        TESForm_AddCompileIndex(&formID, fileInfo);
        modelForm = TESForm_GetFormByNumericID(formID);
    }
    else
    {
        grassForm = TESForm_GetFormByNumericID(data->grassID);
        modelForm = TESForm_GetFormByNumericID(data->modelID);
    }
    grass = 0;
    if (grassForm && grassForm->formType == 0x27)
        grass = grassForm;
    else
        DAT_1458cf080->loader->GetCurrentFile(); // only the file lookup of the warning remains
    model = 0;
    if (grass && modelForm && modelForm->formType == 0x17)
        model = modelForm;
    return this;
}
}   // namespace f4m_140290d70

// @f4 0x140290ee0
// TESRegionGrassObject::Copy   tesregiongrassobject.cpp:118
namespace f4m_140290ef0 {
// addr: 0x140290ef0
// src: reasoned from disassembly of region grass object factory

class RegionSource_140290ef0 {
public:
    virtual void V00();
    virtual void V01();
    virtual void* GetFirst();
    virtual void* GetSecond();
};

struct GrassObject_140290ef0 {
    void* vtable;
    void* first;
    void* second;
};

extern "C" {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_142c6a3d8[];
void MemoryManager_UpdateInitState(char* name, uint32_t* state);
void* MemoryManager_Allocate(char* manager, uint64_t size, uint32_t alignment, bool aligned);
}

void* TESRegionGrassObject_Copy(RegionSource_140290ef0* source, void* existing)
{
    if (existing)
        return existing;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    GrassObject_140290ef0* obj = (GrassObject_140290ef0*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
    if (obj) {
        void* second = source->GetSecond();
        void* first = source->GetFirst();
        obj->vtable = DAT_142c6a3d8;
        obj->second = second;
        obj->first = first;
        return obj;
    }
    return 0;
}
}   // namespace f4m_140290ef0

// @f4 0x1402912a0
// TESRegionGrassObject::ValidObject   tesregiongrassobject.cpp:315
namespace f4m_1402912b0 {
uint64_t BSFixedString_QLength(uint64_t);

uint32_t TESRegionGrassObject_ValidObject(uint64_t arg1)
{
    if (!(arg1 != 0)) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value1 >> 5)) & 1) == 0)) {
        return 2;
    }
    const uint64_t callResult1 = BSFixedString_QLength((arg1 + 0x70));
    return (static_cast<uint32_t>(callResult1) == 0) ? 4 : 0;
}
}   // namespace f4m_1402912b0

// @f4 0x140291300
// <lambda_8042af940143a4ffd194252f8396ee2f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140291310 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8042af94_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140291310

// @f4 0x140291390
// <lambda_ce8513ff22de42ed326b9fb65dfc2beb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402913a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ce8513ff_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402913a0

// @f4 0x1402913b0
// <lambda_ce8513ff22de42ed326b9fb65dfc2beb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402913c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ce8513ff(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402913c0

// @f4 0x140291440
// TESRegionGrassObject::`scalar deleting destructor'
namespace f4m_140291450 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a3b0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionGrassObject_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a3b0;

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
}   // namespace f4m_140291450

// @f4 0x140291490
// TESRegionObjectBase::`scalar deleting destructor'
namespace f4m_1402914a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a3b0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionObjectBase_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a3b0;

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
}   // namespace f4m_1402914a0

// @f4 0x1402914e0
// TESRegionGrassObject::GetID   tesregiongrassobject.h:80
namespace f4m_1402914f0 {
class TESRegionGrassObject;

unsigned int TESRegionGrassObject_GetID(const TESRegionGrassObject*)
{
    return 0x1u;
}
}   // namespace f4m_1402914f0

// @f4 0x1402914f0
// TESRegionGrassObject::GetObjectA   tesregiongrassobject.h:86
namespace f4m_140291500 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* TESRegionGrassObject_GetObjectA(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140291500

// @f4 0x140291500
// TESRegionGrassObject::GetParentTexture   tesregiongrassobject.h:90
namespace f4m_140291510 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* TESRegionGrassObject_GetParentTexture(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140291510

// @f4 0x140291510
// TESRegionGrassObject::SetParentTexture   tesregiongrassobject.h:94
namespace f4m_140291520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void TESRegionGrassObject_SetParentTexture(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_140291520

// @f4 0x140291520
// TESRegionPoint::SetX   tesregionpoint.h:46
namespace f4m_140291530 {
void TESRegionPoint_SetX(float* value, float source)
{
    *value = source;
}
}   // namespace f4m_140291530

// @f4 0x140291530
// TESRegionPoint::SetY   tesregionpoint.h:47
namespace f4m_140291540 {
// The object this setter writes: a float at +0x04.
struct FloatValueAt04_140291540
{
    uint32_t unk00; // 00
    float value;    // 04
};

void TESRegionPoint_SetY(FloatValueAt04_140291540* object, float value)
{
    object->value = value;
}
}   // namespace f4m_140291540
