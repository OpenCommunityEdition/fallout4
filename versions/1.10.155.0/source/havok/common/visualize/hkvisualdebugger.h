#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/stopwatch/hkstopwatch.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkMemoryTrack;
class hkProcess;
class hkProcessContext;
class hkServerProcessHandler;
class hkSocket;
class hkStreamReader;
class hkStreamWriter;
class hkStringBuf;
class hkStringPtr;
class hkVtableClassRegistry;
struct hkContainerHeapAllocator;
struct hkVisualDebuggerClient;
struct hkVisualDebuggerTrackedObject;

struct hkVisualDebuggerClient {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVisualDebuggerClient);
    hkSocket *m_socket;
    hkServerProcessHandler *m_processHandler;
};

struct hkVisualDebuggerTrackedObject {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVisualDebuggerTrackedObject);
    void *m_ptr;
    const hkClass *m_class;
    unsigned __int64 m_tag;
};

struct hkVdbChunk {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVdbChunk);
private:
    hkVdbChunk();
    ~hkVdbChunk();
public:
    int m_size;
    signed char m_type;
    char m_data[1];
};

class hkVisualDebugger : public hkReferencedObject {
public:
    virtual void step(float);
    virtual void pollForNewClients();
    HK_DECLARE_CLASS_ALLOCATOR(hkVisualDebugger);
    hkVisualDebugger(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &, const hkVtableClassRegistry *);
    void serve(int);
    void capture(hkMemoryTrack *, hkMemoryTrack *);
    void capture(const char *);
    void endCapture();
    void shutdown();
    void clearDefaultAndRequiredProcesses();
    void addDefaultProcess(const char *);
    void removeDefaultProcess(const char *);
    void addRequiredProcess(const char *);
    void addTrackedObject(void *, const hkClass &, const char *, unsigned __int64);
    void removeTrackedObject(void *);
    void createRequiredAndDefaultProcessList(hkVisualDebuggerClient &, hkStringBuf &);
    virtual ~hkVisualDebugger();
    const hkArray<hkProcessContext *, hkContainerHeapAllocator> &getContexts();
    void getCurrentProcesses(hkArray<hkProcess *, hkContainerHeapAllocator> &) const;
    hkProcess *getCurrentProcessByName(const char *) const;
    void addContext(hkProcessContext *);
    void removeContext(hkProcessContext *);
    const hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> &getTrackedObjects() const { return m_trackedObjects; }
    void addTrackedObjectCallback(void (*)(void *, const hkClass *, hkBool, unsigned __int64, void *), void *);
    void removeTrackedObjectCallback(void (*)(void *, const hkClass *, hkBool, unsigned __int64, void *));
    const hkVtableClassRegistry *getClassReg() const { return m_classReg; }
    void disableOverrideFrameTimeIfZero();
    void SupressPollForNewClient(bool);
protected:
    void deleteClient(int);
    void createClient(hkSocket *, hkStreamReader *, hkStreamWriter *);
    void writeStep(int, float);
    hkSocket *m_server;
    bool s_SuppressPollForNewClients;
    hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator> m_clients;
    hkArray<hkProcessContext *, hkContainerHeapAllocator> m_contexts;
    hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> m_trackedObjects;
    hkArray<void (*)(void *, const hkClass *, hkBool, unsigned __int64, void *), hkContainerHeapAllocator> m_trackCallbacks;
    hkArray<void *, hkContainerHeapAllocator> m_trackCallbackHandles;
    const hkVtableClassRegistry *m_classReg;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_defaultProcesses;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_requiredProcesses;
    hkBool m_amTimingFrame;
    hkStopwatch m_frameTimer;
    hkBool m_overrideFrameTimeIfZero;
};
