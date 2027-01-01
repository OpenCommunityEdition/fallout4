#pragma once
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkDebugDisplayHandler;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;

class hkProcess {
public:
    enum ProcessType {
        HK_PROCESS_TYPE_UNKNOWN = -1,
        HK_PROCESS_TYPE_BEHAVIOR = 1,
    };
    virtual ~hkProcess() {}
    virtual int getProcessTag() = 0;
    virtual ProcessType getType() const { return HK_PROCESS_TYPE_UNKNOWN; }
    virtual void getConsumableCommands(unsigned char *&commands, int &n) {
        commands = 0;
        n = 0;
    }

    virtual void consumeCommand(unsigned char) {}
    virtual bool isOk() { return m_outStream && m_outStream->isOk(); }
    virtual void init() {}
    virtual void step(float) {}
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkProcess);
    hkProcess(hkBool aBool) : m_selectable(aBool) {}
    bool isLocalViewer() const { return !m_outStream && !m_inStream; }
    hkBool m_selectable;
    hkDisplaySerializeIStream *m_inStream;
    hkDisplaySerializeOStream *m_outStream;
    hkDebugDisplayHandler *m_displayHandler;
    hkProcessHandler *m_processHandler;
};
