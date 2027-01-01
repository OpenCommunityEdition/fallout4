#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxyinternals.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"

void hknpCharacterProxy::addListener(hknpCharacterProxyListener *apHknpCharacterProxyListener) {
    m_listeners.pushBack(apHknpCharacterProxyListener);
    apHknpCharacterProxyListener->addReference();
    apHknpCharacterProxyListener->shapeChangedCallback(this);
}

void hknpCharacterProxy::removeListener(hknpCharacterProxyListener *listener) {
    int i = m_listeners.indexOf(listener);
    m_listeners.removeAt(i);
    listener->removeReference();
}

void hknpCharacterProxyInternals::fireTriggerVolumeInteraction(hknpBodyId bodyId, unsigned int index,
    hknpTriggerEvent::Status status) const {
    int count = m_listeners.getSize();
    if (count) {
        for (int i = count - 1; i >= 0; --i)
            m_listeners[i]->triggerVolumeInteractionCallback(this, bodyId, index, status);
    }
}
