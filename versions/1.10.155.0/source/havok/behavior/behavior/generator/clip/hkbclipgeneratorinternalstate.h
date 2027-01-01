#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbClipGeneratorInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbClipGeneratorInternalState(hkFinishLoadedObjectFlag);
    hkbClipGeneratorInternalState();
    static const hkInternalClassMember Members[0];
    hkQsTransformf m_extractedMotion;  // 0x10
    hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator> m_echos;  // 0x40
    float m_localTime;  // 0x50
    float m_time;  // 0x54
    float m_previousUserControlledTimeFraction;  // 0x58
    int m_bufferSize;  // 0x5c
    hkBool m_atEnd;  // 0x60
    hkBool m_ignoreStartTime;  // 0x61
    hkBool m_pingPongBackward;  // 0x62
};
