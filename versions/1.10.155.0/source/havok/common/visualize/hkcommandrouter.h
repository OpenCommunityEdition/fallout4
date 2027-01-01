#pragma once
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkDisplaySerializeIStream;
class hkProcess;

class hkCommandRouter : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkCommandRouter);
    void registerProcess(hkProcess *);
    void unregisterProcess(hkProcess *);
    hkBool consumeCommands(hkDisplaySerializeIStream *);
protected:
    hkPointerMultiMap<unsigned char, hkProcess *> m_commandMap;
    bool m_haveClientVersion;
};
