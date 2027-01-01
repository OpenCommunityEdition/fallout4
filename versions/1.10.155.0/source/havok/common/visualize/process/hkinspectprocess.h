#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"
#include "havok/common/visualize/hkprocess.h"

class hkBool;
class hkClass;
class hkProcessContext;
class hkVisualDebugger;
struct hkContainerHeapAllocator;
template <class KEY, class VAL, class Allocator> class hkPointerMap;

class hkInspectProcess : public hkReferencedObject, public hkProcess {
public:
    struct ObjectPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ObjectPair);
        const void *obj;
        const hkClass *klass;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkInspectProcess);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual int getProcessTag() { return m_tag; }
    static const char *getName() { return "ObjectInspection"; }
    virtual void step(float);
    virtual void init();
    int writeObject(const void *, const hkClass &, hkBool, hkPointerMap<const void *, const hkClass *, hkContainerHeapAllocator> &);
    int addTopLevelObject(void *, const hkClass &, unsigned __int64);
    int removeTopLevelObject(void *);
    hkInspectProcess(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkInspectProcess();
    static const hkClass *s_specialClassClasses[0];
    static const int s_numSpecialClassClasses;
protected:
    static int m_tag;
public:
    hkArray<ObjectPair, hkContainerHeapAllocator> m_autoUpdateList;
    hkVisualDebugger *m_vdb;
protected:
    hkPlatformObjectWriter::Cache *m_cache;
};
