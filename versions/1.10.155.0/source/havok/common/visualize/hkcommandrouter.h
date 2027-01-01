#pragma once
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkDisplaySerializeIStream;
class hkProcess;

class hkCommandRouter : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void registerProcess(hkProcess *);
    void unregisterProcess(hkProcess *);
    hkBool consumeCommands(hkDisplaySerializeIStream *);
protected:
    hkPointerMultiMap<unsigned char, hkProcess *> m_commandMap;  // 0x10
    bool m_haveClientVersion;  // 0x20
};
