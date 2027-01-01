#pragma once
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
    virtual ~hkProcess();
    virtual int getProcessTag() = 0;
    virtual hkProcess::ProcessType getType() const;
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual bool isOk();
    virtual void init();
    virtual void step(float);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkProcess(hkBool);
    bool isLocalViewer() const;
    hkBool m_selectable;  // 0x8
    hkDisplaySerializeIStream * m_inStream;  // 0x10
    hkDisplaySerializeOStream * m_outStream;  // 0x18
    hkDebugDisplayHandler * m_displayHandler;  // 0x20
    hkProcessHandler * m_processHandler;  // 0x28
};
