#pragma once
#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener {
public:
    class StoredPose : public hkReferencedObject {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        StoredPose(hkFinishLoadedObjectFlag);
        StoredPose();
        static const hkInternalClassMember Members[0];
        hkbNode * m_node;  // 0x10
        hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;  // 0x18
        hkQsTransformf m_worldFromModel;  // 0x30
        hkBool m_isPoseValid;  // 0x60
    };
    typedef hkPointerMap<const hkbNode *, int, hkContainerHeapAllocator> * NodeToIndexMapPtr;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbPoseStoringGeneratorOutputListener(hkFinishLoadedObjectFlag);
    hkbPoseStoringGeneratorOutputListener();
    virtual ~hkbPoseStoringGeneratorOutputListener();
    virtual void handleOutput(const hkbNode &, const hkbGeneratorOutput &);
private:
    void recomputeNodeToIndexMap();
public:
    static const hkInternalClassMember Members[0];
    hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *, hkContainerHeapAllocator> m_storedPoses;  // 0x10
    hkBool m_dirty;  // 0x20
private:
    hkPointerMap<const hkbNode *, int, hkContainerHeapAllocator> * m_nodeToIndexMap;  // 0x28
};
