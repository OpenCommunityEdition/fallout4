#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkDisplaySerializeOStream;
class hkProcessContext;
class hkReferencedObject;
class hkRemoteObjectServerSideListener;
struct hkContainerHeapAllocator;

class hkRemoteObjectServerSideListener {
public:
    virtual ~hkRemoteObjectServerSideListener();
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkRemoteObjectClientSideListener {
public:
    typedef void (*SendObject)(hkReferencedObject *);
    virtual ~hkRemoteObjectClientSideListener();
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkRemoteObjectClientSideListener(void (*)(hkReferencedObject *));
    void sendObject(hkReferencedObject *);
private:
    void (*m_sendFunc)(hkReferencedObject *);  // 0x8
};

class hkRemoteObjectProcess : public hkReferencedObject, public hkProcess {
public:
    enum SendObjectType {
        SEND_OBJECT_PACKFILE,
        SEND_OBJECT_TAGFILE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkRemoteObjectProcess();
    virtual ~hkRemoteObjectProcess();
    void addListener(hkRemoteObjectServerSideListener *);
    void removeListener(hkRemoteObjectServerSideListener *);
    static void sendObject(hkDisplaySerializeOStream *, hkReferencedObject *, hkRemoteObjectProcess::SendObjectType);
    virtual void init();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual int getProcessTag();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    static const char * getName();
protected:
    static int m_tag;
    hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator> m_listeners;  // 0x40
};
