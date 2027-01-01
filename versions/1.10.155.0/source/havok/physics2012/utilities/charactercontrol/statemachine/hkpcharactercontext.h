#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics2012/utilities/charactercontrol/hkpcharactercontrol.h"
#include "havok/physics2012/utilities/charactercontrol/statemachine/hkpcharacterstate.h"

class hkpCharacterStateManager;

struct hkpCharacterInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCharacterInput);
    hkBool isValid() const;
    float m_inputLR;
    float m_inputUD;
    hkBool m_wantJump;
    hkVector4f m_up;
    hkVector4f m_forward;
    hkBool m_atLadder;
    hkpSurfaceInfo m_surfaceInfo;
    hkStepInfo m_stepInfo;
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_characterGravity;
    unsigned __int64 m_userData;
};

struct hkpCharacterOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCharacterOutput);
    hkVector4f m_velocity;
    hkVector4f m_inputVelocity;
};

class hkpCharacterContext : public hkReferencedObject {
public:
    enum CharacterType {
        HK_CHARACTER_PROXY,
        HK_CHARACTER_RIGIDBODY,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterContext);
    hkpCharacterContext(const hkpCharacterStateManager *, hkpCharacterStateType);
    virtual ~hkpCharacterContext();
    hkpCharacterStateType getState() const;
    void setState(hkpCharacterStateType);
    void setState(hkpCharacterStateType, const hkpCharacterInput &, hkpCharacterOutput &);
    void update(const hkpCharacterInput &, hkpCharacterOutput &);
    void setCharacterType(const CharacterType);
    void setFilterEnable(const hkBool);
    void setFilterParameters(const float, const float, const float);
    const hkVector4f &getPreviousSurfaceVelocity() const;
    int getNumFramesInCurrentState() const;
    const hkpCharacterStateManager *getCharacterStateManager() const;
    hkpCharacterStateType getPreviousState() const;
protected:
    CharacterType m_characterType;
    const hkpCharacterStateManager *m_stateManager;
    hkpCharacterStateType m_currentState;
    hkpCharacterStateType m_previousState;
    hkVector4f m_previousSurfaceVelocity;
    int m_numFramesInCurrentState;
    hkBool m_filterEnable;
    float m_maxLinearAcceleration;
    float m_maxLinearVelocity;
    float m_gain;
};
