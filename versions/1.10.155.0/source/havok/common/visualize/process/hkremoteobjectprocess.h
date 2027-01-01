#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"

class hkClass;
class hkDisplaySerializeOStream;
class hkProcessContext;
class hkReferencedObject;
class hkRemoteObjectServerSideListener;
struct hkContainerHeapAllocator;

class hkRemoteObjectServerSideListener {
public:
    virtual ~hkRemoteObjectServerSideListener() {}
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRemoteObjectServerSideListener);
};

class hkRemoteObjectClientSideListener {
public:
    typedef void (*SendObject)(hkReferencedObject *);
    virtual ~hkRemoteObjectClientSideListener() {}
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRemoteObjectClientSideListener);
    hkRemoteObjectClientSideListener(void (*apValue)(hkReferencedObject *)) : m_sendFunc(apValue) {}
    void sendObject(hkReferencedObject *);
private:
    void (*m_sendFunc)(hkReferencedObject *);
};

class hkRemoteObjectProcess : public hkReferencedObject, public hkProcess {
public:
    enum SendObjectType {
        SEND_OBJECT_PACKFILE,
        SEND_OBJECT_TAGFILE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkRemoteObjectProcess);
    hkRemoteObjectProcess();
    virtual ~hkRemoteObjectProcess();
    void addListener(hkRemoteObjectServerSideListener *);
    void removeListener(hkRemoteObjectServerSideListener *);
    static void sendObject(hkDisplaySerializeOStream *, hkReferencedObject *, SendObjectType);
    virtual void init();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual int getProcessTag() { return m_tag; }
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    static const char *getName() { return "RemoteObject"; }
protected:
    static int m_tag;
    hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator> m_listeners;
};
