#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBitField;
class hkMatrix4f;
struct hclTransformSetUsage;
struct hkContainerHeapAllocator;
struct hkResult;

class hclTransformSet : public hkReferencedObject {
public:
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage &);
    virtual hkResult notifyEndAccess();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void updateInverseTransposesOrthonormal(hkBitField &);
    void updateInverseTransposesOrthonormal();
    void updateInverseTransposesGeneric(hkBitField &);
    void updateInverseTransposesGeneric();
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;  // 0x10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;  // 0x20
};
