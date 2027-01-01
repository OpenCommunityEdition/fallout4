#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefVariant;
class hkReferencedObject;
struct hkVariant;

class hkRefVariant : public hkRefPtr<hkReferencedObject> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRefVariant);
    hkRefVariant(hkFinishLoadedObjectFlag);
    hkRefVariant(void *, const hkClass *);
    hkRefVariant(const hkVariant &);
    hkRefVariant(const hkRefVariant &);
    hkRefVariant(const hkReferencedObject *);
    hkRefVariant();
    void operator=(const hkReferencedObject *);
    void operator=(const hkRefVariant &);
    void set(void *, const hkClass *);
    operator hkVariant() const;
    const hkClass *getClass() const;
};
