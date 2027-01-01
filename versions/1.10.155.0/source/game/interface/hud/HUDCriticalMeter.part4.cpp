#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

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
