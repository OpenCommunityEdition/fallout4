#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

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

void hkRemoteObjectProcess::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_remoteObject_cmds[0];
    arValue2 = 1;
}

void hkRemoteObjectProcess::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("RemoteObject", create);
}
