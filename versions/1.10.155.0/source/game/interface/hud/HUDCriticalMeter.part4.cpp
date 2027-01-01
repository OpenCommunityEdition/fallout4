#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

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
