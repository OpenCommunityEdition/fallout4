#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkCriticalSection;
class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;

class hkProcessFactory : public hkReferencedObject, public hkSingleton<hkProcessFactory> {
public:
    struct ProcessIdPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkStringPtr m_name;  // 0x0
        hkProcess * (*m_processCreationFunction)(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);  // 0x8
        int m_tag;  // 0x10
    };
    typedef hkProcess * (*hkProcessCreationFunction)(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkProcessFactory();
    virtual ~hkProcessFactory();
    int registerProcess(const char *, hkProcess * (*)(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &));
    const char * getProcessName(int);
    int getProcessId(const char *);
    hkProcess * createProcess(int, hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    hkProcess * createProcess(const char *, hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    const hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator> & getName2CreationFunction() const;
protected:
    int m_freeTag;  // 0x10
    hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator> m_name2creationFunction;  // 0x18
    hkCriticalSection * m_criticalSection;  // 0x28
};
