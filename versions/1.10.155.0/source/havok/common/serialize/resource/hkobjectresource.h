#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/resource/hkresource.h"

class hkClassNameRegistry;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkObjectResource : public hkResource {
public:
    virtual void *stealContentsPointer(const char *, const hkTypeInfoRegistry *);
    HK_DECLARE_CLASS_ALLOCATOR(hkObjectResource);
    hkObjectResource(const hkVariant &);
    virtual const char *getName() const;
    virtual ~hkObjectResource();
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    virtual void *getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual const char *getContentsTypeName() const;
    void setClassNameRegistry(const hkClassNameRegistry *);
    void setTypeInfoRegistry(const hkTypeInfoRegistry *);
private:
    hkVariant m_topLevelObject;
    hkRefPtr<const hkClassNameRegistry> m_classRegistry;
    hkRefPtr<const hkTypeInfoRegistry> m_typeRegistry;
};
