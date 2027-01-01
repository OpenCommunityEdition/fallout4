#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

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
