#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>


// 1.10.163: 0x140a22338
namespace f4m_140a22338 {
// src: RTTI, display state inferred from the event sink's position
struct ApplyColorUpdateEvent;
class BSGFxDisplayObject : public Scaleform::GFx::Value
{
public:
    virtual ~BSGFxDisplayObject();

    BSGFxDisplayObject* parent;
    Scaleform::GFx::Value displayInfo;
};

class HUDCompassDirectionMarker : public BSGFxDisplayObject,
                                  public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~HUDCompassDirectionMarker();
};

// src: RTTI, virtual destruction through either base
inline HUDCompassDirectionMarker::~HUDCompassDirectionMarker()
{
}

// Q14: Instantiate construction and destruction so both virtual tables are emitted.
template class std::allocator<HUDCompassDirectionMarker>;
}   // namespace f4m_140a22338

// 1.10.163: 0x140a22344
namespace f4m_140a22344 {
struct HUDCompassMarkerPrimaryBase_140a22344 {
    virtual ~HUDCompassMarkerPrimaryBase_140a22344();
    char pad[0x48];
};

struct HUDCompassMarkerSecondaryBase_140a22344 {
    virtual ~HUDCompassMarkerSecondaryBase_140a22344();
};

class HUDCompassMarker : public HUDCompassMarkerPrimaryBase_140a22344, public HUDCompassMarkerSecondaryBase_140a22344 {
public:
    // src: RTTI 0x140a22344
    virtual ~HUDCompassMarker();
};


template <class T>
void InstantiateVtable_140a22344() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140a22344<HUDCompassMarker>();
}   // namespace f4m_140a22344

// 1.10.163: 0x140a22350
namespace f4m_140a22350 {
struct HUDCompassMarkerBasePrimaryBase_140a22350 {
    virtual ~HUDCompassMarkerBasePrimaryBase_140a22350();
    char pad[0x48];
};

struct HUDCompassMarkerBaseSecondaryBase_140a22350 {
    virtual ~HUDCompassMarkerBaseSecondaryBase_140a22350();
};

class HUDCompassMarkerBase : public HUDCompassMarkerBasePrimaryBase_140a22350, public HUDCompassMarkerBaseSecondaryBase_140a22350 {
public:
    // src: RTTI 0x140a22350
    virtual ~HUDCompassMarkerBase();
};


template <class T>
void InstantiateVtable_140a22350() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140a22350<HUDCompassMarkerBase>();
}   // namespace f4m_140a22350
