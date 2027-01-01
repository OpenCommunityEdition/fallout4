#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(InternalLegData);
        InternalLegData();
        hkVector4f m_groundPosition;  // 0x0
        hkVector4f m_groundNormal;  // 0x10
        hkaFootPlacementIkSolver * m_footIkSolver;  // 0x20
        float m_verticalError;  // 0x28
        hkBool m_hitSomething;  // 0x2c
        hkBool m_isPlantedMS;  // 0x2d
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbFootIkDriver);
    hkbFootIkDriver();
    virtual ~hkbFootIkDriver();
    void doFootIk(hkbContext &, float, float, hkbGeneratorOutput &);
    float getWorldFromModelFeedback() const;
    void reset();
    const hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator> & getInternalLegData() const;
    void getErrorOutTranslation(hkVector4f &) const;
    void getAlignWithGroundRotation(hkQuaternionf &) const;
    hkBool getHitSomething() const;
    void setDisabled(hkBool);
    void setTimestep(float);
    float getTimestep();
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
    void calcCentroid(const hkVector4f * const, const int, hkVector4f &);
    float computeError(float);
    static void computeAxis(const float, const hkVector4f &, hkVector4f &);
    hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator> m_internalLegData;  // 0x10
#if HK_SOURCE_STATE != 1  // not in the older sources
    hkVector4f m_errorOutTranslation;  // 0x20
    hkQuaternionf m_alignWithGroundRotation;  // 0x30
    hkArray<hkQuaternionf, hkContainerHeapAllocator> m_prevAnkleRotLSA;  // 0x40
    hkBitField m_prevSetup;  // 0x50
#endif
    float m_worldFromModelFeedback;  // 0x68
    float m_prevIsFootIkEnabled;  // 0x6c
    hkBool m_isSetUp;  // 0x70
    hkBool m_isGroundPositionValid;  // 0x71
#if HK_SOURCE_STATE != 1  // not in the older sources
    hkBool m_isDisabled;  // 0x72
    float m_timeStep;  // 0x74
    float m_worldFromModelFeedbackGainGain;  // 0x78
#endif
};
