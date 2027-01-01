#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkQsTransformf;
class hkaFootPlacementIkSolver;
class hkaPose;
class hkaSkeleton;
class hkbContext;
class hkbGeneratorOutput;
struct hkContainerHeapAllocator;
struct hkbFootIkGains;

class hkbFootIkDriver : public hkReferencedObject {
public:
    struct InternalLegData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        InternalLegData();
        hkVector4f m_groundPosition;  // 0x0
        hkVector4f m_groundNormal;  // 0x10
        hkaFootPlacementIkSolver * m_footIkSolver;  // 0x20
        float m_verticalError;  // 0x28
        hkBool m_hitSomething;  // 0x2c
        hkBool m_isPlantedMS;  // 0x2d
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbFootIkDriver();
    virtual ~hkbFootIkDriver();
    void doFootIk(hkbContext &, float, float, hkbGeneratorOutput &);
    float getWorldFromModelFeedback() const;
    void reset();
    const hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator> & getInternalLegData() const;
private:
    void disableFootIk();
    void setup(const hkbContext &, const hkaSkeleton &);
    void adjustHipOrientation(const hkbContext &, hkbGeneratorOutput &, hkaPose &, const hkVector4f &, hkbFootIkGains &);
    void alignWorldFromModelUpWithGroundNormal(const hkbContext &, const hkVector4f &, hkbGeneratorOutput &, hkbFootIkGains &);
    void computeGroundNormal(const hkbContext &, const hkQsTransformf &, const hkVector4f &, hkVector4f &);
    void computeGroundNormalForNarrowQuadrupeds(hkVector4f *, const int, const hkbContext &, const hkQsTransformf &, const hkVector4f &, hkVector4f &);
    void adjustGroundNormalUsingAlignFractions(const hkbContext &, const hkQsTransformf &, hkVector4f &);
    bool computePlaneNormal(const hkVector4f * const, const int, const hkVector4f &, hkVector4f &);
    bool computePlaneForward(const hkVector4f * const, const int, const hkVector4f &, const hkVector4f &, hkVector4f &);
    float computeError(float);
    static void computeAxis(const float, const hkVector4f &, hkVector4f &);
    hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator> m_internalLegData;  // 0x10
    float m_worldFromModelFeedback;  // 0x20
    float m_prevIsFootIkEnabled;  // 0x24
    hkBool m_isSetUp;  // 0x28
    hkBool m_isGroundPositionValid;  // 0x29
};
