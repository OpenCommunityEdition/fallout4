#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hknpAction;
class hknpVehicleInstance;
class hknpWorld;
struct hkContainerHeapAllocator;

class hknpVehicleViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Vehicles"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleViewer);
    virtual ~hknpVehicleViewer();
    virtual int getProcessTag() { return s_tag; }
    virtual void worldAddedCallback(hknpWorld *);
    virtual void worldRemovedCallback(hknpWorld *);
    virtual void step(float);
    void onActionAddedEvent(hknpAction *);
    void onActionRemovedEvent(hknpAction *);
protected:
    hknpVehicleViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
    hkArray<hknpVehicleInstance *, hkContainerHeapAllocator> m_vehicles;
};
