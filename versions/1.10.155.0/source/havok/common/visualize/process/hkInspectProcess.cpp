#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/oarchive/hkoarchive.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/common/visualize/process/hkinspectprocess.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/common/visualize/serialize/hkobjectserialize.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void myTrackedObjectCallback(void *, const hkClass *, hkBool, unsigned __int64, void *);
extern hkClass hkClassClass;
extern unsigned char _inspectProcess_cmds[5];

void hkInspectProcess::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("ObjectInspection", create);
}

hkInspectProcess::~hkInspectProcess() {
    if (m_vdb) {
        const hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> &objects = m_vdb->getTrackedObjects();
        for (int i = 0; i < objects.getSize(); ++i)
            removeTopLevelObject(objects[i].m_ptr);
        m_vdb->removeTrackedObjectCallback(myTrackedObjectCallback);
        m_vdb->removeReference();
    }
    m_cache->removeReference();
}

void hkInspectProcess::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_inspectProcess_cmds[0];
    arValue2 = 5;
}

int hkInspectProcess::removeTopLevelObject(void *ptr) {
    m_outStream->write32u(9);
    m_outStream->write8u(34);
    m_outStream->write64u(reinterpret_cast<unsigned __int64>(ptr));
    for (int i = 0; i < m_autoUpdateList.getSize(); ++i) {
        if (m_autoUpdateList[i].obj == ptr) {
            m_autoUpdateList.removeAt(i);
            break;
        }
    }
    return 9;
}

int hkInspectProcess::writeObject(const void *ptr, const hkClass &klass, hkBool recur, hkPointerMap<const void *, const hkClass *,
    hkContainerHeapAllocator> &writtenObjects) {
    if (!hkString::strCmp(klass.getName(), "hkClass"))
        return hkObjectSerialize::writeObject(m_outStream, 36, ptr, hkClassClass, writtenObjects, true, recur, false,
            m_vdb->getClassReg(), m_cache, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>(2));
    return hkObjectSerialize::writeObject(m_outStream, 36, ptr, klass, writtenObjects, true, recur, false, m_vdb->getClassReg(),
        m_cache, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>(0));
}
