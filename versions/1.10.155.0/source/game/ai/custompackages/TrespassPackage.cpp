#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f5bb40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5bb50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5bb50

// @f4 0x140f5bb90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5bba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f5bba0

// @f4 0x140f5bbe0
// Trespass::RegisterSink   trespasspackage.cpp:36
namespace f4m_140f5bbf0 {
struct Object;
struct Owner;
Owner* Trespass_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Trespass_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(Trespass_QEventSource(object), object);
}
}   // namespace f4m_140f5bbf0

// @f4 0x140f5bc10
// Trespass::UnregisterSink   trespasspackage.cpp:41
namespace f4m_140f5bc20 {
struct Object;
struct Owner;
Owner* Trespass_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Trespass_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(Trespass_QEventSource(object), object);
}
}   // namespace f4m_140f5bc20

// @f4 0x140f5bc40
// Trespass::NotifyOfTrespass   trespasspackage.cpp:46
namespace f4m_140f5bc50 {
void* Trespass_QEventSource();
void BSTEventSource_Notify(void* apThis, void** apValue);

void Trespass_NotifyOfTrespass(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify(Trespass_QEventSource(), &pValue);
}
}   // namespace f4m_140f5bc50

// @f4 0x140f5bc70
// TrespassPackage::TrespassPackage   trespasspackage.cpp:52
namespace f4m_140f5bc80 {
extern "C" void TESPackage_ctor(void* self);
extern "C" void* DAT_142d4b2b8;

struct TrespassPackage_140f5bc80 {
    void* vtable;
    uint64_t unk08[0x18];
    uint64_t unkC8;
    uint64_t unkD0;
    uint32_t unkD8;
    uint32_t unkDC;
};

extern "C" TrespassPackage_140f5bc80* TrespassPackage_ctor(TrespassPackage_140f5bc80* self)
{
    TESPackage_ctor(self);
    self->vtable = &DAT_142d4b2b8;
    self->unkD8 = 0xFFFFFFFF;
    self->unkC8 = 0;
    self->unkD0 = 0;
    self->unkDC = 3;
    return self;
}
}   // namespace f4m_140f5bc80

// @f4 0x140f5bcc0
// TrespassPackage::TrespassPackage   trespasspackage.cpp:60
namespace f4m_140f5bcd0 {
extern uint8_t DAT_142d4b2b8[];
void TESPackage_ctor();
void TESPackage_SetPackType(uint64_t, uint64_t);
void PackageLocation_ctor(uint64_t);
void PackageLocation_SetLocReference(uint64_t, uint64_t);
void TESPackage_SetPackageLocation(uint64_t, uint64_t);
void PackageTarget_ctor(uint64_t);
void TESPackage_SetPackageTarget(uint64_t, uint64_t);
void PackageTarget_SetTargType(uint64_t, uint64_t);
void PackageTarget_SetTargReference(uint64_t, uint64_t);
void PackageTarget_SetTargValue(uint64_t, uint32_t);
void PackageTarget_dtor(uint64_t);
void PackageLocation_dtor(uint64_t);

uint64_t *
TrespassPackage_ctor_2(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)

{
  uint8_t value1 [24];
  uint8_t value2 [40];
  
  TESPackage_ctor();
  argument1[0x19] = 0;
  *argument1 = (uint64_t)DAT_142d4b2b8;
  argument1[0x1a] = argument3;
  TESPackage_SetPackType((uint64_t)(argument1),(uint64_t)(0x17));
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument1 + 4) | 6;
  PackageLocation_ctor((uint64_t)(value2));
  PackageLocation_SetLocReference((uint64_t)(value2),(uint64_t)(argument2));
  TESPackage_SetPackageLocation((uint64_t)(argument1),(uint64_t)(value2));
  PackageTarget_ctor((uint64_t)(value1));
  TESPackage_SetPackageTarget((uint64_t)(argument1),(uint64_t)(value1));
  *(uint32_t *)(argument1 + 0x18) = 0x12;
  PackageTarget_SetTargType((uint64_t)(argument1[8]),(uint64_t)(0));
  PackageTarget_SetTargReference((uint64_t)(argument1[8]),(uint64_t)(argument2));
  PackageTarget_SetTargValue((uint64_t)(argument1[8]),(uint32_t)(400));
  *(uint32_t *)(argument1 + 0x1b) = 0xffffffff;
  *(uint32_t *)((int64_t)argument1 + 0xdc) = argument4;
  *(uint32_t *)(argument1 + 0x1c) = 0;
  PackageTarget_dtor((uint64_t)(value1));
  PackageLocation_dtor((uint64_t)(value2));
  return argument1;
}
}   // namespace f4m_140f5bcd0

// @f4 0x140f5bde0
// TrespassPackage::~TrespassPackage   trespasspackage.cpp:82
namespace f4m_140f5bdf0 {
extern "C" void* DAT_142d4b2b8;
extern "C" void* pPlayer;
extern "C" void ExtraDataList_ClearTrespassPackage(void* self, void* obj);
extern "C" void TESPackage_dtor(void* self);

extern "C" void TrespassPackage_dtor(void* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142d4b2b8;
    void* global = pPlayer;
    if (global != nullptr) {
        ExtraDataList_ClearTrespassPackage(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0x100), self);
    }
    TESPackage_dtor(self);
}
}   // namespace f4m_140f5bdf0

// @f4 0x140f5be30
// TrespassPackage::ModWarning   trespasspackage.cpp:87
namespace f4m_140f5be40 {
struct Record_140f5be40
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
};
void TrespassPackage_ModWarning(Record_140f5be40* record, int value)
{
    record->unkcc += value;
}
}   // namespace f4m_140f5be40

// @f4 0x140f5be40
// TrespassPackage::SaveGame   trespasspackage.cpp:96
namespace f4m_140f5be50 {
extern "C" void TESPackage_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, void* data, uint32_t a);

struct Src_140f5be50 {
    uint8_t unk00[0xc8];
    float f_c8;
    uint32_t u_cc;
    void* p_d0;
    uint32_t u_d8;
    uint32_t u_dc;
    uint32_t u_e0;
};

struct Dst_140f5be50 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void TrespassPackage_SaveGame(Src_140f5be50* src, Dst_140f5be50* dst)
{
    TESPackage_SaveGame(src);

    uint32_t idx = dst->size + 4;
    float f = src->f_c8;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v1 = src->u_cc;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v1;
    dst->size = idx;

    uint32_t v2 = src->u_d8;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v2;
    dst->size = idx;

    uint32_t v3 = src->u_dc;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v3;
    dst->size = idx;

    uint32_t v4 = src->u_e0;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v4;
    dst->size = idx;

    BGSSaveGameBuffer_SaveFormID(dst, src->p_d0, 0);
}
}   // namespace f4m_140f5be50

// @f4 0x140f5bf60
// TrespassPackage::LoadGame   trespasspackage.cpp:111
namespace f4m_140f5bf70 {
class TrespassPackageLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(TrespassPackageLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes
void BGSLoadGameBuffer_LoadFormID(TrespassPackageLoadBuffer* buffer, uint32_t* formID);                                  // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                                     // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVTrespassPackage@@, a TESPackage); fields from this function
struct TrespassPackageLoadView {
    uint8_t unk00[0xc8];
    uint32_t unkC8;   // C8
    uint32_t unkCC;   // CC
    void* unkD0;      // D0 (a form, saved as its ID)
    uint32_t unkD8;   // D8
    uint32_t unkDC;   // DC
    uint32_t unkE0;   // E0
};

void TESPackage_LoadGame(TrespassPackageLoadView* package, TrespassPackageLoadBuffer* buffer);  // TESPackage's load

// src: RTTI (slot 18 of TrespassPackage's vtable); the function's name is not known. Loads the base package, the
// 4-byte fields at +0xC8, +0xCC, +0xD8, +0xDC and +0xE0, then the form at +0xD0 (read as a form ID).
void TrespassPackage_LoadGame(TrespassPackageLoadView* package, TrespassPackageLoadBuffer* buffer)
{
    TESPackage_LoadGame(package, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkC8, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkCC, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkD8, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkDC, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkE0, 4, 4);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    package->unkD0 = TESForm_GetFormByNumericID(formID);
}
}   // namespace f4m_140f5bf70

// @f4 0x140f5c040
// <lambda_54218c50b721fc5ae8c31f7af146c7b5>::operator()   aiprocess.h:1380
namespace f4m_140f5c050 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_54218c50_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f5c050

// @f4 0x140f5c070
// <lambda_a233c70fbc611dfcd571bf08d68974c4>::operator()   aiprocess.h:1395
namespace f4m_140f5c080 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a233c70f_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f5c080

// @f4 0x140f5c090
// Trespass::`anonymous namespace'::QEventSource   trespasspackage.cpp:29
namespace f4m_140f5c0a0 {
union U4860 {
    uint64_t q;
    struct { uint32_t lo; uint32_t hi; } d;
};

extern int DAT_145ad48b8;
extern volatile U4860 evtSource_f;
extern char DAT_145ad4868;
extern char DAT_145ad4878;
extern char DAT_145ad4880;
extern char DAT_145ad4890;
extern char DAT_145ad4898;
extern char DAT_145ad48a8;
extern char DAT_145ad48b0;

extern void BSTArrayHeapAllocator_ctor(void*);
extern void BSTArrayBase_ctor(void*);
extern void atexit_f(void*);
extern void QEventSource_2_destroy_evtSource();

void* Trespass_QEventSource()
{
    int guard = DAT_145ad48b8;
    if (!(guard & 1)) {
        DAT_145ad48b8 = guard | 1;
        evtSource_f.d.lo = 0;
        evtSource_f.d.hi = 0;
        (void)evtSource_f.q;
        BSTArrayHeapAllocator_ctor(&DAT_145ad4868);
        BSTArrayBase_ctor(&DAT_145ad4878);
        BSTArrayHeapAllocator_ctor(&DAT_145ad4880);
        BSTArrayBase_ctor(&DAT_145ad4890);
        BSTArrayHeapAllocator_ctor(&DAT_145ad4898);
        BSTArrayBase_ctor(&DAT_145ad48a8);
        DAT_145ad48b0 = 0;
        atexit_f((void*)&QEventSource_2_destroy_evtSource);
    }
    return (void*)&evtSource_f;
}
}   // namespace f4m_140f5c0a0

// @f4 0x140f5c140
// <lambda_e82d032ad0a86f77f914b33f58656e99>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5c150 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e82d032a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5c150

// @f4 0x140f5c1c0
// <lambda_dce50053848c9d042125fc1b7a9b4717>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f5c1d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dce50053_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5c1d0

// @f4 0x140f5c270
// <lambda_bb4fedf154c89c6ebdb97e43caa6fcdb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5c280 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bb4fedf1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f5c280

// @f4 0x140f5c290
// <lambda_bb4fedf154c89c6ebdb97e43caa6fcdb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f5c2a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_bb4fedf1(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f5c2a0

// @f4 0x140f5c2e0
// <lambda_7e657b3c2d68c24674723d467298bba0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f5c2f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7e657b3c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f5c2f0

// @f4 0x140f5c330
// <lambda_7e657b3c2d68c24674723d467298bba0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f5c340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7e657b3c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f5c340

// @f4 0x140f5c3b0
// <lambda_d5a5ca68951c3d5700e012c99a0e5e72>::operator()   aiprocess.h:1441
namespace f4m_140f5c3c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_d5a5ca68_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f5c3c0

// @f4 0x140f5c3f0
// <lambda_610e710a89c3ec63eee3127d20a30150>::operator()   aiprocess.h:1453
namespace f4m_140f5c400 {
void BSTArray_Add_2(void* apArg1);

int lambda_610e710a_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f5c400

// @f4 0x140f5c430
// <lambda_81c0d4cd8c6dbf7f8ff1cb0a67730bdc>::operator()   aiprocess.h:1441
namespace f4m_140f5c440 {
struct Form_140f5c440
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f5c440
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f5c440** form);

struct Functor_140f5c440
{
    const uint8_t* formType;
    Collector_140f5c440** collector;

    uint32_t operator()(Form_140f5c440** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_81c0d4cd_op_call(Functor_140f5c440* self, Form_140f5c440** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f5c440

// @f4 0x140f5c490
// Find<BSTEventSink<Trespass::Event> *,ArrayEqualFunctor<BSTEventSink<Trespass::Event> *,BSTEventSink<Trespass::Event> *>,BSTArrayHeapAllocator,BSTEventSink<Trespass::Event> *>   bstarrayalg.h:197
namespace f4m_140f5c4a0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_f(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f5c4a0

// @f4 0x140f5c4e0
// Find<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator,BSTEventSink<Trespass::Event> *>   bstarrayalg.h:220
namespace f4m_140f5c4f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f5c4f0

// @f4 0x140f5c530
// IsInArray<BSTEventSink<Trespass::Event> *,ArrayEqualFunctor<BSTEventSink<Trespass::Event> *,BSTEventSink<Trespass::Event> *>,BSTArrayHeapAllocator,BSTEventSink<Trespass::Event> *>   bstarrayalg.h:305
namespace f4m_140f5c540 {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Trespass::Event>*, BSTEventSink<Trespass::Event>*>: tells whether two items are the same.
struct BSTEventSinkTrespass_EventEqualFunctor {
    bool operator()(const BSTEventSinkTrespass_Event* a, const BSTEventSinkTrespass_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTrespass_EventPtrArray& array, BSTEventSinkTrespass_Event*& key, BSTEventSinkTrespass_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTrespass_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f5c540

// @f4 0x140f5c590
// IsInArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator,BSTEventSink<Trespass::Event> *>   bstarrayalg.h:310
namespace f4m_140f5c5a0 {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTrespass_EventPtrArray& array, BSTEventSinkTrespass_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTrespass_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f5c5a0

// @f4 0x140f5c5f0
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f5c600 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f5c600

// @f4 0x140f5c630
// BSTEventSource<Trespass::Event>::BSTEventSource<Trespass::Event>   bstevent.h:126
namespace f4m_140f5c640 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140F5C640 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140F5C640();
};

// Starts unlocked with empty lists.
LockedLists140F5C640::LockedLists140F5C640() : flag(false)
{
}
}   // namespace f4m_140f5c640

// @f4 0x140f5c6b0
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f5c6c0 {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTrespass_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f5c6c0

// @f4 0x140f5c710
// BSTEventSource<Trespass::Event>::~BSTEventSource<Trespass::Event>
namespace f4m_140f5c720 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140f5c720

// @f4 0x140f5c800
// TrespassPackage::`scalar deleting destructor'
namespace f4m_140f5c810 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

extern Object2* pPlayer;
extern int DAT_1438cce00;
extern unsigned char DAT_142d4b2b8[];
extern unsigned char DAT_1438cc980[];
void* ExtraDataList_ClearTrespassPackage(void*, void*);
void* TESPackage_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TrespassPackage_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d4b2b8;
    if (pPlayer != 0)
    {
        ExtraDataList_ClearTrespassPackage(pPlayer->m100, apArg1);
    }
    TESPackage_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140f5c810

// @f4 0x140f5c880
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f5c890 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_140f5c890

// @f4 0x140f5c8e0
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f5c8f0 {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTrespass_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTrespass_Event*));
}
}   // namespace f4m_140f5c8f0

// @f4 0x140f5c920
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f5c930 {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTrespass_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f5c930

// @f4 0x140f5c950
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f5c960 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140f5c960

// @f4 0x140f5c960
// TrespassPackage::IsPackageOwner   trespasspackage.h:70
namespace f4m_140f5c970 {
class TrespassPackage;

bool TrespassPackage_IsPackageOwner(const TrespassPackage*)
{
    return false;
}
}   // namespace f4m_140f5c970

// @f4 0x140f5c970
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f5c980 {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTrespass_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTrespass_Event*));
}
}   // namespace f4m_140f5c980

// @f4 0x140f5c9a0
// BSTEventSource<Trespass::Event>::Notify   bstevent.h:207
namespace f4m_140f5c9b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f5c9b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140f5c9b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140f5c9b0;
class Unknown140f5c9b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140f5c9b0 {
public:
    virtual ~UnknownSink140f5c9b0();
    virtual int ProcessEvent(const UnknownEvent140f5c9b0* event, Unknown140f5c9b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140f5c9b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140f5c9b0*> sinks;
    BSTArray<UnknownSink140f5c9b0*> pendingRegisters;
    BSTArray<UnknownSink140f5c9b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140f5c9b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140f5c9b0::BSTEventSource_Notify(const UnknownEvent140f5c9b0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140f5c9b0

// @f4 0x140f5cca0
// BSTEventSource<Trespass::Event>::RegisterSink   bstevent.h:131
namespace f4m_140f5ccb0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140f5ccb0

// @f4 0x140f5ce50
// BSTArray<BSTEventSink<Trespass::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f5ce60 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140f5ce60

// @f4 0x140f5ceb0
// BSTEventSource<Trespass::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140f5cec0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140f5cec0

// @f4 0x142ab24a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab24b0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab24b0

// @f4 0x142ab24d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab24e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab24e0

// @f4 0x142ab24e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab24f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab24f0

// @f4 0x142ab24f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab2500 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab2500

// @f4 0x142ab2500
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab2510 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab2510

// @f4 0x142ab2510
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab2520 {
extern char destroy_MaxKeyValue_4;
void atexit_f(void *object);

void init_MaxKeyValue_4() { atexit_f(&destroy_MaxKeyValue_4); }
}   // namespace f4m_142ab2520

// @f4 0x142ab2520
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab2530 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab2530

// @f4 0x142ab2540
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab2550 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab2550

// @f4 0x142ab2560
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab2570 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab2570

// @f4 0x142ab2570
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab2580 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab2580

// @f4 0x142ab2590
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab25a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab25a0

// @f4 0x142ab25b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab25c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab25c0

// @f4 0x142ab25d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab25e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab25e0

// @f4 0x142ab25f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab2600 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab2600

// @f4 0x142ab2610
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab2620 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad4854;
extern float DAT_145ad4858;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad4854 = fBS2HkScaleSC_f;
    DAT_145ad4858 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab2620

// @f4 0x142ab2640
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab2650 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad4844;
extern float DAT_145ad4848;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad4844 = fHk2BSScaleSC;
    DAT_145ad4848 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab2650

// @f4 0x142be6a80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6a90 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be6a90() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be6a90

// @f4 0x142be6ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be6af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be6af0

// @f4 0x142be6af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be6b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6b00

// @f4 0x142be6b00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be6b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be6b10

// @f4 0x142be6b10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be6b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be6b20

// @f4 0x142be6b20
// `Trespass::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142be6b30 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad4898;
extern ElementArray DAT_145ad4880;
extern ElementArray DAT_145ad4868;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145ad4898);
    DestroyArray(&DAT_145ad4880);
    DestroyArray(&DAT_145ad4868);
}
}   // namespace f4m_142be6b30
