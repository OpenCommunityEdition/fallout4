#pragma once
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefVariant;
class hkReferencedObject;
struct hkVariant;

class hkRefVariant : public hkRefPtr<hkReferencedObject> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    const hkClass * getClass() const;
};
