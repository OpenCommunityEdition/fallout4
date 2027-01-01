#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/vehicle/hknpvehicleviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

extern hkClass hknpVehicleInstanceClass;

void hknpVehicleViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Vehicles", create);
}

hknpVehicleViewer::hknpVehicleViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) : hknpViewer(arArray) {}

void hknpVehicleViewer::onActionAddedEvent(hknpAction *apHknpAction) {
    hkBuiltinTypeRegistry *pS_instance = hkSingleton<hkBuiltinTypeRegistry>::s_instance;
    const hkClass *pClassFromVirtualInstance = pS_instance->getVtableClassRegistry()->getClassFromVirtualInstance(apHknpAction);
    if (pClassFromVirtualInstance) {
        const hkClass *pClassByName = pS_instance->getClassNameRegistry()->getClassByName(hknpVehicleInstanceClass.getName());
        if (pClassByName && pClassByName->isSuperClass(*pClassFromVirtualInstance)) {
            apHknpAction->addReference();
            m_vehicles.pushBack(static_cast<hknpVehicleInstance *>(apHknpAction));
        }
    }
}
