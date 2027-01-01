#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkcommandrouter.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesshandler.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkProcessContext;
class hkStreamReader;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkResult;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkServerProcessHandler(hkArray<hkProcessContext *, hkContainerHeapAllocator> &, hkStreamReader *, hkStreamWriter *);
    virtual ~hkServerProcessHandler();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual hkResult registerProcess(const char *, int);
    virtual hkResult selectProcess(int);
    virtual hkResult createProcess(int);
    virtual hkResult deleteProcess(int);
    virtual int getProcessId(const char *);
    virtual const char * getProcessName(int);
    virtual hkProcess * getProcessByName(const char *);
    virtual void getProcessesByType(int, hkArray<hkProcess *, hkContainerHeapAllocator> &);
    virtual void step(float);
    virtual int getProcessTag();
    hkResult registerAllAvailableProcesss();
    const hkArray<hkProcess *, hkContainerHeapAllocator> & getProcessList() const;
protected:
    int findProcessByTag(int);
    static int m_tag;
    hkCommandRouter m_commandRouter;  // 0x48
    hkArray<hkProcess *, hkContainerHeapAllocator> m_processList;  // 0x70
    hkArray<hkProcessContext *, hkContainerHeapAllocator> m_contexts;  // 0x80
};
