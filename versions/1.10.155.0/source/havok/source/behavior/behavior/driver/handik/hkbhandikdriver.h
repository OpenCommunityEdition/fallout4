#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hkaPose;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbHandIkDriverInfo;
struct hkContainerHeapAllocator;
struct hkbHandIkControlData;
template <class T, class U, class V> class hkPointerMap;

class hkbHandIkDriver : public hkReferencedObject {
public:
    struct InternalHandData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkbHandle m_localFrameHandle;  // 0x0
        hkbHandle m_targetHandle;  // 0x30
        hkTransformf m_handleTransformWS;  // 0x60
        hkVector4f m_targetPositionMS;  // 0xa0
        hkQuaternionf m_targetRotationMS;  // 0xb0
        hkVector4f m_targetHandNormalMS;  // 0xc0
        float m_transformOnFraction;  // 0xd0
        float m_normalOnFraction;  // 0xd4
        float m_fadeInDuration;  // 0xd8
        float m_fadeOutDuration;  // 0xdc
        float m_previousTrackOnFraction;  // 0xe0
        hkBool m_smoothlyChangingHandles;  // 0xe4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbHandIkDriver();
    void doHandIk(const hkbContext &, hkbGeneratorOutput &, const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &, float, bool);
    void reset();
private:
    void resetInternal(const hkbContext &, const hkbHandIkDriverInfo &);
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, const hkbHandIkDriverInfo &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, const hkQsTransformf &, const hkbHandIkDriverInfo &, hkaPose &);
    void orientHand(int, float, const hkVector4f &, const hkQsTransformf &, const hkbHandIkDriverInfo &, hkaPose &);
    void computeTargetFromHandle(const hkbContext &, const hkbGeneratorOutput &, const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &, const hkbHandIkDriverInfo &, const hkbHandIkControlData &, hkbHandIkDriver::InternalHandData &, float);
    hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator> m_internalHandData;  // 0x10
    hkBool m_isSetUp;  // 0x20
};
