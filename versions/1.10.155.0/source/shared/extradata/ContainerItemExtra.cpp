#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14007e920
// ContainerItemExtra::ContainerItemExtra   containeritemextra.cpp:38
namespace f4m_14007e920 {
struct SE920 { uint64_t z0, z8; float f10; };

SE920* ContainerItemExtra_ctor(SE920* s)
{
    s->z0 = 0;
    s->z8 = 0;
    s->f10 = 1.0f;
    return s;
}
}   // namespace f4m_14007e920

// @f4 0x14007e940
// ContainerItemExtra::~ContainerItemExtra   containeritemextra.cpp:43
namespace f4m_14007e940 {
// Does nothing (an empty override or callback).
void ContainerItemExtra_dtor()
{
}
}   // namespace f4m_14007e940

// @f4 0x14007e950
// ContainerItemExtra::Load   containeritemextra.cpp:85
namespace f4m_14007e950 {
extern "C" uint32_t TESFile_GetTESChunk(void*);
extern "C" void TESFile_GetChunkData(void*, void*, uint32_t);
struct Parsed { uint32_t a; uint32_t b; float c; };
struct Out { uint64_t a; uint32_t b; char pad[4]; float c; };
bool ContainerItemExtra_Load(Out* out, void* src)
{
    if (!src || TESFile_GetTESChunk(src) != 0x44454f43)
        return false;
    Parsed p;
    TESFile_GetChunkData(src, &p, 12);
    out->a = p.a;
    out->b = p.b;
    out->c = p.c;
    return true;
}
}   // namespace f4m_14007e950

// @f4 0x14007e9c0
// ContainerItemExtra::InitItem   containeritemextra.cpp:112
namespace f4m_14007e9c0 {
class TESFile;
class TESGlobal;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x1a - 0x8];
    uint8_t formType;           // 0x1a
};

class TESGlobal : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

struct FormPair_14007e9c0
{
    union
    {
        uint32_t firstId;
        TESForm* first;
    };
    union
    {
        uint32_t secondId;
        TESGlobal* second;
    };

    void ContainerItemExtra_InitItem(TESForm* owner);
};

void FormPair_14007e9c0::ContainerItemExtra_InitItem(TESForm* owner)
{
    if (first)
    {
        uint32_t id = firstId;
        TESForm::AddCompileIndex(id, owner->GetFile(-1));
        first = TESForm_GetFormByNumericID(id);
        if (first)
        {
            if (first->formType == 0x2d && second)
            {
                id = secondId;
                TESForm::AddCompileIndex(id, owner->GetFile(-1));
                second = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(id));
            }
            return;
        }
    }
    second = 0;
}
}   // namespace f4m_14007e9c0

// @f4 0x14007eac0
// ContainerItemExtra::Copy   containeritemextra.cpp:174
namespace f4m_14007eac0 {
struct SEAC0 { void* a; void* b; float c; };

void ContainerItemExtra_Copy(SEAC0* dst, SEAC0* src)
{
    if (!src) return;
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
}
}   // namespace f4m_14007eac0

// @f4 0x14007eb30
// ContainerItemExtra::GetOwnerForm   containeritemextra.cpp:210
namespace f4m_14007eb30 {
void* ContainerItemExtra_GetOwnerForm(void** slot)
{
    return *slot;
}
}   // namespace f4m_14007eb30

// @f4 0x14007eb40
// ContainerItemExtra::GetOwnerNPC   containeritemextra.cpp:217
namespace f4m_14007eb40 {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
Sub* ContainerItemExtra_GetOwnerNPC(Obj* self)
{
    Sub* p = self->unk00;
    if (p && p->type == 0x2d)
        return p;
    return nullptr;
}
}   // namespace f4m_14007eb40

// @f4 0x14007eb60
// ContainerItemExtra::SetOwnerNPC   containeritemextra.cpp:227
namespace f4m_14007eb60 {
struct Sub {
    void* unk00; void* unk08; unsigned short unk10; unsigned short unk12;
    unsigned short unk14; unsigned short unk16; unsigned short unk18; unsigned char type;
};
struct Obj { Sub* unk00; void* unk08; float unk10; };
void ContainerItemExtra_SetOwnerNPC(Obj* self, void* value)
{
    Sub* old = self->unk00;
    if (old) {
        if (old->type == 0x2d)
            self->unk00 = (Sub*)value;
        else {
            self->unk08 = nullptr;
            self->unk00 = (Sub*)value;
        }
    } else {
        self->unk00 = (Sub*)value;
    }
}
}   // namespace f4m_14007eb60

// @f4 0x14007eb90
// ContainerItemExtra::GetOwnerGlobal   containeritemextra.cpp:237
namespace f4m_14007eb90 {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
void* ContainerItemExtra_GetOwnerGlobal(Obj* self)
{
    if (self->unk00 && self->unk00->type == 0x2d)
        return self->unk08;
    return nullptr;
}
}   // namespace f4m_14007eb90

// @f4 0x14007ebb0
// ContainerItemExtra::SetOwnerGlobal   containeritemextra.cpp:247
namespace f4m_14007ebb0 {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
void ContainerItemExtra_SetOwnerGlobal(Obj* self, void* value)
{
    if (self->unk00 && self->unk00->type == 0x2d)
        self->unk08 = value;
}
}   // namespace f4m_14007ebb0

// @f4 0x14007ebd0
// ContainerItemExtra::GetOwnerFaction   containeritemextra.cpp:255
namespace f4m_14007ebd0 {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
Sub* ContainerItemExtra_GetOwnerFaction(Obj* self)
{
    Sub* p = self->unk00;
    if (p && p->type == 0xe)
        return p;
    return nullptr;
}
}   // namespace f4m_14007ebd0

// @f4 0x14007ebf0
// ContainerItemExtra::SetOwnerFaction   containeritemextra.cpp:265
namespace f4m_14007ebf0 {
struct Sub {
    void* unk00; void* unk08; unsigned short unk10; unsigned short unk12;
    unsigned short unk14; unsigned short unk16; unsigned short unk18; unsigned char type;
};
struct Obj { Sub* unk00; void* unk08; float unk10; };
void ContainerItemExtra_SetOwnerFaction(Obj* self, void* value)
{
    Sub* old = self->unk00;
    if (old) {
        if (old->type == 0xe)
            self->unk00 = (Sub*)value;
        else {
            self->unk08 = nullptr;
            self->unk00 = (Sub*)value;
        }
    } else {
        self->unk00 = (Sub*)value;
    }
}
}   // namespace f4m_14007ebf0

// @f4 0x14007ec20
// ContainerItemExtra::GetOwnerFactionRank   containeritemextra.cpp:275
namespace f4m_14007ec20 {
struct TESForm
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
};

struct IndexedForm
{
    const TESForm* form;
    int32_t index;
};

int32_t ContainerItemExtra_GetOwnerFactionRank(const IndexedForm* entry)
{
    if (entry->form && entry->form->formType == 0x0e)
        return entry->index;
    return -1;
}
}   // namespace f4m_14007ec20

// @f4 0x14007ec40
// ContainerItemExtra::SetOwnerFactionRank   containeritemextra.cpp:285
namespace f4m_14007ec40 {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
void ContainerItemExtra_SetOwnerFactionRank(ObjInt* self, int value)
{
    if (self->unk00 && self->unk00->type == 0xe)
        self->value08 = value;
}
}   // namespace f4m_14007ec40

// @f4 0x14007ec60
// ContainerItemExtra::CanFormHaveHealthData   containeritemextra.cpp:292
namespace f4m_14007ec60 {
int TESHealthForm_GetFormHealth(void* object, void* filter);

// True when the object is non-null and TESHealthForm_GetFormHealth reports a non-zero count for it.
bool ContainerItemExtra_CanFormHaveHealthData(void* object)
{
    return object && TESHealthForm_GetFormHealth(object, 0) != 0;
}
}   // namespace f4m_14007ec60

// @f4 0x14007ee10
// <lambda_4f3eb6223171f23464d8e7fff1400390>::<lambda_4f3eb6223171f23464d8e7fff1400390>   bsqueuedresourcecollection.h:216
namespace f4m_14007ee10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_4f3eb622_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14007ee10

// @f4 0x14007ee20
// <lambda_4f3eb6223171f23464d8e7fff1400390>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007ee20 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4f3eb622_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007ee20

// @f4 0x14007eeb0
// <lambda_67506569774af6cedeecdd8aa2abba9f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007eeb0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_67506569_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14007eeb0

// @f4 0x14007eed0
// <lambda_67506569774af6cedeecdd8aa2abba9f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14007eed0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_67506569(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14007eed0

// @f4 0x14007ef00
// BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14007ef00 {
extern "C" void ExtraDataList_dtor(void*);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct RC { volatile long refs; };
struct S { void* field0; };
void BSTSmartPointer_dtor(S* self)
{
    void* p = self->field0;
    if (p && _InterlockedDecrement(&((RC*)p)->refs) == 0) {
        ExtraDataList_dtor(p);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, p, nullptr);
    }
}
}   // namespace f4m_14007ef00

// @f4 0x14007ef90
// ExtraDataList::`scalar deleting destructor'
namespace f4m_14007ef90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDataList_dtor(void* object);

void* ExtraDataList_scalar_deleting_destructor(void* object, unsigned int flags)
{
    ExtraDataList_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007ef90

// @f4 0x14007f020
// BSTSmartPointerIntrusiveRefCount<ExtraDataList>::Release   bstsmartpointer.h:428
namespace f4m_14007f020 {
class MemoryManager;

struct ReferencedResourceStorage14007f020 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void ExtraDataList_dtor(ReferencedResourceStorage14007f020* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14007f020(ReferencedResourceStorage14007f020* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        ExtraDataList_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14007f020

// @f4 0x1429a5e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a5e30 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a5e30

// @f4 0x142b54300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b54310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b54310
