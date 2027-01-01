#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/common/visualize/serialize/hkobjectserialize.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

extern unsigned char _remoteObject_cmds[1];

void hkRemoteObjectClientSideListener::sendObject(hkReferencedObject *apReferencedObject) {
    if (m_sendFunc)
        m_sendFunc(apReferencedObject);
}

hkRemoteObjectProcess::~hkRemoteObjectProcess() {}

void hkRemoteObjectProcess::init() {}

void hkRemoteObjectProcess::addListener(hkRemoteObjectServerSideListener *apRemoteObjectServerSideListener) {
    m_listeners.pushBack(apRemoteObjectServerSideListener);
}

void hkRemoteObjectProcess::sendObject(hkDisplaySerializeOStream *stream, hkReferencedObject *object,
    hkRemoteObjectProcess::SendObjectType objType) {
    if (stream && object)
        hkObjectSerialize::writeObject(stream, object, true, !objType, hkStructureLayout(hkStructureLayout::MsvcWin32LayoutRules), 0,
            hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>(2));
}

void hkRemoteObjectProcess::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_remoteObject_cmds[0];
    arValue2 = 1;
}

void hkRemoteObjectProcess::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("RemoteObject", create);
}
