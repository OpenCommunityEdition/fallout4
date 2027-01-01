#include "havok/physics2012/dynamics/phantom/hkpphantom.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomoverlaplistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics2012/dynamics/phantom/hkpphantomlistener.h"

void hkpPhantom::addPhantomListener(hkpPhantomListener *apPhantomListener) {
    m_phantomListeners.pushBack(apPhantomListener);
}

void hkpPhantom::addPhantomOverlapListener(hkpPhantomOverlapListener *apPhantomOverlapListener) {
    m_overlapListeners.pushBack(apPhantomOverlapListener);
}
