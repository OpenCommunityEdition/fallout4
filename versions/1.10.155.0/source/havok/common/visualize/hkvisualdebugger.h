#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/stopwatch/hkstopwatch.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSocket * m_socket;  // 0x0
    hkServerProcessHandler * m_processHandler;  // 0x8
};

struct hkVisualDebuggerTrackedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void * m_ptr;  // 0x0
    const hkClass * m_class;  // 0x8
    unsigned __int64 m_tag;  // 0x10
};

struct hkVdbChunk {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hkVdbChunk();
    ~hkVdbChunk();
public:
    int m_size;  // 0x0
    signed char m_type;  // 0x4
    char m_data[1];  // 0x5
};

class hkVisualDebugger : public hkReferencedObject {
public:
    virtual void step(float);
    virtual void pollForNewClients();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    const hkArray<hkProcessContext *, hkContainerHeapAllocator> & getContexts();
    void getCurrentProcesses(hkArray<hkProcess *, hkContainerHeapAllocator> &) const;
    hkProcess * getCurrentProcessByName(const char *) const;
    void addContext(hkProcessContext *);
    void removeContext(hkProcessContext *);
    const hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> & getTrackedObjects() const;
    void addTrackedObjectCallback(void (*)(void *, const hkClass *, hkBool, unsigned __int64, void *), void *);
    void removeTrackedObjectCallback(void (*)(void *, const hkClass *, hkBool, unsigned __int64, void *));
    const hkVtableClassRegistry * getClassReg() const;
    void disableOverrideFrameTimeIfZero();
    void SupressPollForNewClient(bool);
protected:
    void deleteClient(int);
    void createClient(hkSocket *, hkStreamReader *, hkStreamWriter *);
    void writeStep(int, float);
    hkSocket * m_server;  // 0x10
    bool s_SuppressPollForNewClients;  // 0x18
    hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator> m_clients;  // 0x20
    hkArray<hkProcessContext *, hkContainerHeapAllocator> m_contexts;  // 0x30
    hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> m_trackedObjects;  // 0x40
    hkArray<void (*)(void *, const hkClass *, hkBool, unsigned __int64, void *), hkContainerHeapAllocator> m_trackCallbacks;  // 0x50
    hkArray<void *, hkContainerHeapAllocator> m_trackCallbackHandles;  // 0x60
    const hkVtableClassRegistry * m_classReg;  // 0x70
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_defaultProcesses;  // 0x78
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_requiredProcesses;  // 0x88
    hkBool m_amTimingFrame;  // 0x98
    hkStopwatch m_frameTimer;  // 0xa0
    hkBool m_overrideFrameTimeIfZero;  // 0xd0
};
