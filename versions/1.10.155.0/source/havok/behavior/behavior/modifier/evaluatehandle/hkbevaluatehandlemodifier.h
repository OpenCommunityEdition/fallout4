#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbEvaluateHandleModifier;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbEvaluateHandleModifier : public hkbModifier {
public:
    enum HandleChangeMode {
        HANDLE_CHANGE_MODE_ABRUPT,
        HANDLE_CHANGE_MODE_CONSTANT_VELOCITY,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag);
protected:
    hkbEvaluateHandleModifier(const hkbEvaluateHandleModifier &);
public:
    hkbEvaluateHandleModifier();
    virtual ~hkbEvaluateHandleModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbHandle> m_handle;  // 0x58
    hkVector4f m_handlePositionOut;  // 0x60
    hkQuaternionf m_handleRotationOut;  // 0x70
    hkBool m_isValidOut;  // 0x80
    float m_extrapolationTimeStep;  // 0x84
    float m_handleChangeSpeed;  // 0x88
    hkEnum<hkbEvaluateHandleModifier::HandleChangeMode, signed char> m_handleChangeMode;  // 0x8c
private:
    hkbHandle m_oldHandle;  // 0x90
    hkVector4f m_oldHandlePosition;  // 0xc0
    hkQuaternionf m_oldHandleRotation;  // 0xd0
    float m_timeSinceLastModify;  // 0xe0
    hkBool m_smoothlyChangingHandles;  // 0xe4
};
