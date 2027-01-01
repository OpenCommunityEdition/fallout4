#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/resource/hkresource.h"

class hkClassNameRegistry;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkObjectResource : public hkResource {
public:
    virtual void * stealContentsPointer(const char *, const hkTypeInfoRegistry *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkObjectResource(const hkVariant &);
    virtual const char * getName() const;
    virtual ~hkObjectResource();
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    virtual void * getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual const char * getContentsTypeName() const;
    void setClassNameRegistry(const hkClassNameRegistry *);
    void setTypeInfoRegistry(const hkTypeInfoRegistry *);
private:
    hkVariant m_topLevelObject;  // 0x10
    hkRefPtr<const hkClassNameRegistry> m_classRegistry;  // 0x20
    hkRefPtr<const hkTypeInfoRegistry> m_typeRegistry;  // 0x28
};
