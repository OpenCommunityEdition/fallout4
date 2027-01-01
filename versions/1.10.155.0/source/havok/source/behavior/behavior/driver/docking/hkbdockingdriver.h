#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkbContext;
class hkbDockingTarget;
class hkbGeneratorOutput;

class hkbDockingDriver : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbDockingDriver();
    void dock(const hkbContext &, hkbGeneratorOutput &);
    void clearWorldFromReference();
    void setWorldFromReference(const hkQsTransformf &);
    void updateWorldFromReference(const hkQsTransformf &);
    const hkQsTransformf & getWorldFromReference() const;
    const hkQsTransformf & getLastTarget() const;
    const hkQsTransformf & getFirstTarget() const;
    const hkQsTransformf & getLastDesiredTarget() const;
    float getLastBlendParam() const;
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
