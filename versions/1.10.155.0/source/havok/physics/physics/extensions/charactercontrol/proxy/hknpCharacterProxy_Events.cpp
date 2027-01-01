#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"

void hknpCharacterProxy::addListener(hknpCharacterProxyListener *apHknpCharacterProxyListener) {
    m_listeners.pushBack(apHknpCharacterProxyListener);
    apHknpCharacterProxyListener->addReference();
    apHknpCharacterProxyListener->shapeChangedCallback(this);
}
