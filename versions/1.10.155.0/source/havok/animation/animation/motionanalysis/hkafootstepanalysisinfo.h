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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag);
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaFootstepAnalysisInfoContainer(hkFinishLoadedObjectFlag);
    hkaFootstepAnalysisInfoContainer();
    virtual ~hkaFootstepAnalysisInfoContainer();
    hkaFootstepAnalysisInfo * newPreviewInfo(int, float, float, float, const char *, const char *, const char *, const char *, const char *);
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator> m_previewInfo;  // 0x10
};
