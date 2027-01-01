#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkProcessContext;
class hkVisualDebugger;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hkPointerMap;

class hkInspectProcess : public hkReferencedObject, public hkProcess {
public:
    struct ObjectPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const void * obj;  // 0x0
        const hkClass * klass;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual int getProcessTag();
    static const char * getName();
    virtual void step(float);
    virtual void init();
    int writeObject(const void *, const hkClass &, hkBool, hkPointerMap<const void *, const hkClass *, hkContainerHeapAllocator> &);
    int addTopLevelObject(void *, const hkClass &, unsigned __int64);
    int removeTopLevelObject(void *);
    hkInspectProcess(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkInspectProcess();
    static const hkClass * s_specialClassClasses[0];
    static const int s_numSpecialClassClasses;
protected:
    static int m_tag;
public:
    hkArray<hkInspectProcess::ObjectPair, hkContainerHeapAllocator> m_autoUpdateList;  // 0x40
    hkVisualDebugger * m_vdb;  // 0x50
protected:
    hkPlatformObjectWriter::Cache * m_cache;  // 0x58
};
