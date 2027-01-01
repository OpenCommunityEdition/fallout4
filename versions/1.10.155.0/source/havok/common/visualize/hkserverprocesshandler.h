#pragma once
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkcommandrouter.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesshandler.h"

class hkProcessContext;
class hkStreamReader;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkResult;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkServerProcessHandler);
    hkServerProcessHandler(hkArray<hkProcessContext *, hkContainerHeapAllocator> &, hkStreamReader *, hkStreamWriter *);
    virtual ~hkServerProcessHandler();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual hkResult registerProcess(const char *, int);
    virtual hkResult selectProcess(int);
    virtual hkResult createProcess(int);
    virtual hkResult deleteProcess(int);
    virtual int getProcessId(const char *name) { return hkProcessFactory::getInstance().getProcessId(name); }
    virtual const char *getProcessName(int id) { return hkProcessFactory::getInstance().getProcessName(id); }
    virtual hkProcess *getProcessByName(const char *);
    virtual void getProcessesByType(int, hkArray<hkProcess *, hkContainerHeapAllocator> &);
    virtual void step(float);
    virtual int getProcessTag() { return m_tag; }
    hkResult registerAllAvailableProcesss();
    const hkArray<hkProcess *, hkContainerHeapAllocator> &getProcessList() const { return m_processList; }
protected:
    int findProcessByTag(int);
    static int m_tag;
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess *, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext *, hkContainerHeapAllocator> m_contexts;
};
