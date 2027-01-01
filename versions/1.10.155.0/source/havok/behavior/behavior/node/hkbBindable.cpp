#include "havok/source/behavior/behavior/node/hkbbindable.h"

hkbBindable::~hkbBindable() {}

void hkbBindable::collectBindables(hkbBindableCollector &arHkbBindableCollector) {
    arHkbBindableCollector.collectBindable(this);
}
