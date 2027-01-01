#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140a231e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a231f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a231f0

// @f4 0x140a23230
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a23240 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a23240 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a23240 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a23240* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a23240* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140a23240** item)
{
    EntryManager140a23240* manager = DAT_1458cd0a0;
    Entry140a23240* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a23240

// @f4 0x140a233a0
// HUDCriticalMeter::SetForceVisible   hudcriticalmeter.cpp:76
namespace f4m_140a233b0 {
// src: reasoned name. An object with a shown flag at +0x32c.
struct ShownFlagOwner {
    char unk000[0x32c];
    bool shown;  // 32C
};

void HUDComponentBase_DisableWidgetDisplay(ShownFlagOwner* owner);  // handles being hidden

// src: reasoned name. Stores the shown flag; when it is cleared, handles being hidden.
void HUDCriticalMeter_SetForceVisible(ShownFlagOwner* owner, bool shown)
{
    owner->shown = shown;
    if (!shown) {
        HUDComponentBase_DisableWidgetDisplay(owner);
    }
}
}   // namespace f4m_140a233b0

// @f4 0x140a233c0
// HUDCriticalMeter::CalculatePercent   hudcriticalmeter.cpp:49
namespace f4m_140a233d0 {
// src: reasoned name. The fields this function touches.
struct Record_140a233d0 {
    char unk0[0xd48];
    float value;  // d48
};

extern Record_140a233d0* pPlayer;  // the object that holds the value

// src: reasoned name. Returns the float at +0xd48 of the global object.
float HUDCriticalMeter_CalculatePercent()
{
    return pPlayer->value;
}
}   // namespace f4m_140a233d0

// @f4 0x140a23510
// <lambda_6bb32b48a5ff54e2d2dbbe70f5ef6947>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a23520 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_6bb32b48_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a23520

// @f4 0x140a23590
// <lambda_cdab13826f0b47e1209e9ae2efe57b70>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a235a0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_cdab1382_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a235a0

// @f4 0x140a23620
// <lambda_194182d8b652c93834fb0b9762c798f7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a23630 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a23630 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a23630 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a23630* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a23630* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_194182d8_op_call(void* context, Entry140a23630** item)
{
    EntryManager140a23630* manager = DAT_1438ccfd0;
    Entry140a23630* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a23630

// @f4 0x140a23670
// <lambda_194182d8b652c93834fb0b9762c798f7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a23680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_194182d8(ManagedObject* const& object)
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
}   // namespace f4m_140a23680

// @f4 0x140a236f0
// <lambda_2fb4387f02df86b28d087f3bfe9e67e5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a23700 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2fb4387f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a23700

// @f4 0x140a23710
// <lambda_2fb4387f02df86b28d087f3bfe9e67e5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a23720 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2fb4387f(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a23720

// @f4 0x140a237f0
// HUDCriticalMeter::~HUDCriticalMeter
namespace f4m_140a23800 {
// src: reasoned name. A part embedded at +0x330 that is handled first.
class EmbeddedPart330 {
public:
    void BSGFxShaderFXTarget_dtor();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwner330 {
public:
    void HUDMeterBase_dtor();  // handles the object itself
    void HUDCriticalMeter_dtor();

    char unk000[0x330];
    EmbeddedPart330 part;  // 330
};

// Handles the part at +0x330, then the object.
void PartOwner330::HUDCriticalMeter_dtor()
{
    part.BSGFxShaderFXTarget_dtor();
    HUDMeterBase_dtor();
}
}   // namespace f4m_140a23800

// @f4 0x140a23814
// ??_EHUDCriticalMeter@@WFA@EAAPEAXI@Z
namespace f4m_140a23824 {
// src: RTTI for HUDCriticalMeter and its display object and event sink vtables.
struct ApplyColorUpdateEvent;

class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

private:
    // src: reasoned display state from child management and bounds queries.
    Scaleform::GFx::Value displayObject;
    BSGFxDisplayObject* parent;
    BSTArray<BSGFxDisplayObject*, BSTArrayHeapAllocator> children;
    float width;
    float height;
};

static_assert(sizeof(BSGFxDisplayObject) == 0x50, "Event sink offset");

class HUDCriticalMeter : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~HUDCriticalMeter();
};

// Instantiate construction so the virtual tables include the event sink destructor thunk.
template class std::allocator<HUDCriticalMeter>;
}   // namespace f4m_140a23824

// @f4 0x140a23820
// HUDCriticalMeter::`scalar deleting destructor'
namespace f4m_140a23830 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDCriticalMeter), seen only as the member destroyed at +0x330.
struct HUDCriticalMeterView {
    char unk000[0x330];
    char member[8];  // 330
};

void BSGFxShaderFXTarget_dtor(void* member);  // the member's destructor
void HUDMeterBase_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDCriticalMeter's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0x330 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDCriticalMeter_scalar_deleting_destructor(HUDCriticalMeterView* object, unsigned int flags)
{
    BSGFxShaderFXTarget_dtor(object->member);
    HUDMeterBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a23830

// @f4 0x142a794e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a794f0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a794f0

// @f4 0x142a79500
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a79510 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a79510

// @f4 0x142a79520
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79530 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79530

// @f4 0x142a79530
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a79540 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a79540

// @f4 0x142a79550
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a79560 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a79560

// @f4 0x142a79570
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a79580 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a79580

// @f4 0x142a79590
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a795a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a795a0

// @f4 0x142a795b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a795c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60c94;
extern float DAT_145a60c98;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60c94 = fBS2HkScaleSC_f;
	DAT_145a60c98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a795c0

// @f4 0x142a795e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a795f0 {
extern const float fHk2BSScaleSC;

extern NiPoint3 vHk2BSScaleSC_f;

// src: reasoned name (static initializer: sets all three components of a global point to one constant)
void InitUniformPointGlobal()
{
    vHk2BSScaleSC_f.x = fHk2BSScaleSC;
    vHk2BSScaleSC_f.y = fHk2BSScaleSC;
    vHk2BSScaleSC_f.z = fHk2BSScaleSC;
}
}   // namespace f4m_142a795f0

// @f4 0x142bc85d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc85e0 {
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
void DestroyNiPtrArray_142bc85e0() {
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
}   // namespace f4m_142bc85e0
