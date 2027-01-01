#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"

class hkClass;
struct hkVariant;

class hkRefVariant : public hkRefPtr<hkReferencedObject> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRefVariant);
    hkRefVariant();
    hkRefVariant(const hkReferencedObject *o);
    hkRefVariant(const hkRefVariant &v);
    hkRefVariant(const hkVariant &v);
    hkRefVariant(void *o, const hkClass *k);
    hkRefVariant(hkFinishLoadedObjectFlag flag) : hkRefPtr<hkReferencedObject>(flag) {}
    void operator=(const hkRefVariant &v);
    void operator=(const hkReferencedObject *o);
    void set(void *o, const hkClass *k);
    operator hkVariant() const;
    const hkClass *getClass() const;
};

#include "havok/common/base/types/hkrefvariant.inl"
