#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkaFootstepAnalysisInfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkArrayBase;
template <class T> class hkRefPtr;

class hkaFootstepAnalysisInfo : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkaFootstepAnalysisInfo);

    hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_name(flag), m_nameStrike(flag), m_nameLift(flag), m_nameLock(flag), m_nameUnlock(flag),
          m_minPos(flag), m_maxPos(flag), m_minVel(flag), m_maxVel(flag), m_allBonesDown(flag), m_anyBonesDown(flag) {}

    hkaFootstepAnalysisInfo(int, float, float, float, const char *, const char *, const char *, const char *, const char *);
    virtual ~hkaFootstepAnalysisInfo();
    void updatePosition(int, float);
    void updateVelocity(int, float);
    void updateBones(int, hkBool);
    static float getMax(const hkArrayBase<float> &);
    static float getMin(const hkArrayBase<float> &);
    static const hkInternalClassMember Members[0];
    hkArray<char, hkContainerHeapAllocator> m_name;  // 0x10
    hkArray<char, hkContainerHeapAllocator> m_nameStrike;  // 0x20
    hkArray<char, hkContainerHeapAllocator> m_nameLift;  // 0x30
    hkArray<char, hkContainerHeapAllocator> m_nameLock;  // 0x40
    hkArray<char, hkContainerHeapAllocator> m_nameUnlock;  // 0x50
    hkArray<float, hkContainerHeapAllocator> m_minPos;  // 0x60
    hkArray<float, hkContainerHeapAllocator> m_maxPos;  // 0x70
    hkArray<float, hkContainerHeapAllocator> m_minVel;  // 0x80
    hkArray<float, hkContainerHeapAllocator> m_maxVel;  // 0x90
    hkArray<float, hkContainerHeapAllocator> m_allBonesDown;  // 0xa0
    hkArray<float, hkContainerHeapAllocator> m_anyBonesDown;  // 0xb0
    float m_posTol;  // 0xc0
    float m_velTol;  // 0xc4
    float m_duration;  // 0xc8
};

class hkaFootstepAnalysisInfoContainer : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkaFootstepAnalysisInfoContainer);
    hkaFootstepAnalysisInfoContainer(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_previewInfo(flag) {}
    hkaFootstepAnalysisInfoContainer() {}
    virtual ~hkaFootstepAnalysisInfoContainer();
    hkaFootstepAnalysisInfo * newPreviewInfo(int, float, float, float, const char *, const char *, const char *, const char *, const char *);
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator> m_previewInfo;  // 0x10
};
