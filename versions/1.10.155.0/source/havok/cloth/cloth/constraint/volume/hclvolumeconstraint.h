#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothInstance;
class hclSimClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkReferencedObject;
class hkSimdFloat32;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclVolumeConstraintInstanceData : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTransformf m_transform;  // 0x10
    hkMatrix3f m_cachedEigenVec;  // 0x50
};

class hclVolumeConstraint : public hclConstraintSet {
public:
    struct FrameData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_frameVector;  // 0x0
        unsigned short m_particleIndex;  // 0x10
        float m_weight;  // 0x14
    };
    struct ApplyData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_frameVector;  // 0x0
        unsigned short m_particleIndex;  // 0x10
        float m_stiffness;  // 0x14
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclVolumeConstraint(hkFinishLoadedObjectFlag);
    hclVolumeConstraint();
    virtual hkReferencedObject * createInstanceData(const hclSimClothInstance *) const;
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
protected:
    void _calculateFramePosition(hkTransformf &, const hkVector4f *) const;
    void _calculateFrameRotation(hkTransformf &, hkMatrix3f &, const hkVector4f *) const;
    void _calculateFrameRotation_deprecated(hkTransformf &, const hkVector4f *) const;
    void _applyForcesCpu(const hkTransformf &, hkVector4f *, const hkSimdFloat32 &) const;
public:
    static const hkInternalClassMember Members[0];
    hkArray<hclVolumeConstraint::FrameData, hkContainerHeapAllocator> m_frameDatas;  // 0x20
    hkArray<hclVolumeConstraint::ApplyData, hkContainerHeapAllocator> m_applyDatas;  // 0x30
};
