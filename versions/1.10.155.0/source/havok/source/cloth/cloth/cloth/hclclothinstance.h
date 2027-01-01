#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclAction;
class hclBuffer;
class hclClothData;
class hclOperatorExecutionData;
class hclSimClothInstance;
class hclTransformSet;
class hclWorld;
class hkAabb;
class hkBool;
class hkTransformf;
struct hkContainerHeapAllocator;

class hclClothInstance : public hkReferencedObject {
public:
    enum AabbType {
        PARTICLES_AABB,
        COLLISION_PARTICLES_AABB,
        LANDSCAPE_COLLISION_PARTICLES_AABB,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclClothInstance(const hclClothData *, unsigned int, const hkTransformf &);
    virtual ~hclClothInstance();
    unsigned int getCurrentState() const;
    void setCurrentState(unsigned int);
    void setBuffer(unsigned int, hclBuffer *);
    void setTransformSet(unsigned int, hclTransformSet *);
    void addAction(const hclAction *);
    void removeAction(const hclAction *);
    void getActiveSimClothIndices(unsigned int, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    hkBool getAabb(hkAabb &, hclClothInstance::AabbType) const;
    hclBuffer * _getBufferOrShadow(unsigned int) const;
    hkBool _checkInstanceValidity() const;
    void _preExecuteCloth(hclOperatorExecutionData &);
    void _postExecuteCloth(hclOperatorExecutionData &);
    void * _prepareTempBuffers(const hclWorld *, void *) const;
    hkBool isLandscapeCollisionRequired() const;
    const hclClothData * m_clothData;  // 0x10
    unsigned int m_currentState;  // 0x18
    float m_stateTiming;  // 0x1c
    hkArray<hclSimClothInstance *, hkContainerHeapAllocator> m_simClothInstances;  // 0x20
    hkArray<hclBuffer *, hkContainerHeapAllocator> m_buffers;  // 0x30
    hkArray<hclTransformSet *, hkContainerHeapAllocator> m_transformSets;  // 0x40
    hkArray<const hclAction *, hkContainerHeapAllocator> m_actions;  // 0x50
};
