#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbStateListenerClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbStateListenerTypeInfo;

const hkClass hkbStateListenerClass(
    "hkbStateListener",
    &hkReferencedObjectClass,
    sizeof(hkbStateListener),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbStateListener::staticClass() {
    return hkbStateListenerClass;
}

static void finishLoadedObjecthkbStateListener(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStateListener(f);
}

static void cleanupLoadedObjecthkbStateListener(void *p) {
    static_cast<hkbStateListener *>(p)->~hkbStateListener();
}

static const void *getVtablehkbStateListener() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStateListener)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStateListener(f);
    return u.pointer;
}

const hkTypeInfo hkbStateListenerTypeInfo(
    "hkbStateListener",
    "!hkbStateListener",
    finishLoadedObjecthkbStateListener,
    cleanupLoadedObjecthkbStateListener,
    getVtablehkbStateListener(),
    sizeof(hkbStateListener));
