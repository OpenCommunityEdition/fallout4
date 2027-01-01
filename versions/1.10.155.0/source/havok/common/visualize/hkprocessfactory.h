#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

class hkCriticalSection;
class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;

class hkProcessFactory : public hkReferencedObject, public hkSingleton<hkProcessFactory> {
public:
    struct ProcessIdPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ProcessIdPair);
        hkStringPtr m_name;
        hkProcess *(*m_processCreationFunction)(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
        int m_tag;
    };
    typedef hkProcess *(*hkProcessCreationFunction)(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hkProcessFactory);
    hkProcessFactory();
    virtual ~hkProcessFactory();
    int registerProcess(const char *, hkProcess *(*)(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &));
    const char *getProcessName(int);
    int getProcessId(const char *);
    hkProcess *createProcess(int, hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    hkProcess *createProcess(const char *, hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    const hkArray<ProcessIdPair, hkContainerHeapAllocator> &getName2CreationFunction() const { return m_name2creationFunction; }
protected:
    int m_freeTag;
    hkArray<ProcessIdPair, hkContainerHeapAllocator> m_name2creationFunction;
    hkCriticalSection *m_criticalSection;
};
