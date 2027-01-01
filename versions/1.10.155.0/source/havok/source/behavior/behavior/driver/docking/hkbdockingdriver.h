#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkbContext;
class hkbDockingTarget;
class hkbGeneratorOutput;

class hkbDockingDriver : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbDockingDriver);
    hkbDockingDriver();
    void dock(const hkbContext &, hkbGeneratorOutput &);
    void clearWorldFromReference();
    void setWorldFromReference(const hkQsTransformf &);
    void updateWorldFromReference(const hkQsTransformf &);
    const hkQsTransformf & getWorldFromReference() const { return m_worldFromNewReference; }
    const hkQsTransformf & getLastTarget() const { return m_lastTarget; }
    const hkQsTransformf & getFirstTarget() const { return m_firstTarget; }
    const hkQsTransformf & getLastDesiredTarget() const { return m_lastDesiredTarget; }
    float getLastBlendParam() const { return m_lastBlend; }
protected:
    void getError(const hkQsTransformf &, const hkQsTransformf &, float, float, hkQsTransformf &);
public:
    hkRefPtr<hkbDockingTarget> m_dockingTarget;  // 0x10
protected:
    hkQsTransformf m_worldFromNewReference;  // 0x20
    hkQsTransformf m_worldFromOldReference;  // 0x50
    hkQsTransformf m_lastTarget;  // 0x80
    hkQsTransformf m_firstTarget;  // 0xb0
    hkQsTransformf m_lastDesiredTarget;  // 0xe0
    float m_lastBlend;  // 0x110
};
