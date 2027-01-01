#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class hknpCharacterStateManager;
struct hknpCharacterInput;
struct hknpCharacterOutput;

struct hknpCharacterInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCharacterInput);
    hkBool isValid() const;
    float m_inputLR;
    float m_inputUD;
    hkBool m_wantJump;
    hkVector4f m_up;
    hkVector4f m_forward;
    hkBool m_atLadder;
    hknpCharacterSurfaceInfo m_surfaceInfo;
    hkStepInfo m_stepInfo;
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_characterGravity;
    unsigned __int64 m_userData;
};

struct hknpCharacterOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCharacterOutput);
    hkVector4f m_velocity;
    hkVector4f m_inputVelocity;
};

class hknpCharacterContext : public hkReferencedObject {
public:
    enum CharacterType {
        HK_CHARACTER_PROXY,
        HK_CHARACTER_RIGIDBODY,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpCharacterContext);
    hknpCharacterContext(const hknpCharacterStateManager *, hknpCharacterState::hknpCharacterStateType);
    virtual ~hknpCharacterContext();
    hknpCharacterState::hknpCharacterStateType getState() const;
    void setState(hknpCharacterState::hknpCharacterStateType state) { m_currentState = state; }
    void setState(hknpCharacterState::hknpCharacterStateType, const hknpCharacterInput &, hknpCharacterOutput &);
    void update(const hknpCharacterInput &, hknpCharacterOutput &);
    void setCharacterType(const CharacterType);
    void setFilterEnable(const hkBool);
    void setFilterParameters(const float, const float, const float);
    const hkVector4f &getPreviousSurfaceVelocity() const;
    int getNumUpdatesInCurrentState() const;
    const hknpCharacterStateManager *getCharacterStateManager() const { return m_stateManager; }
    hknpCharacterState::hknpCharacterStateType getPreviousState() const { return m_previousState; }
protected:
    CharacterType m_characterType;
    const hknpCharacterStateManager *m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    float m_maxLinearAcceleration;
    float m_maxLinearSpeed;
    float m_gain;
    hkVector4f m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};
