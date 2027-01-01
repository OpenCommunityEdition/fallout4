#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/hkstepinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class hknpCharacterStateManager;
struct hknpCharacterInput;
struct hknpCharacterOutput;

struct hknpCharacterInput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBool isValid() const;
    float m_inputLR;  // 0x0
    float m_inputUD;  // 0x4
    hkBool m_wantJump;  // 0x8
    hkVector4f m_up;  // 0x10
    hkVector4f m_forward;  // 0x20
    hkBool m_atLadder;  // 0x30
    hknpCharacterSurfaceInfo m_surfaceInfo;  // 0x40
    hkStepInfo m_stepInfo;  // 0x70
    hkVector4f m_position;  // 0x80
    hkVector4f m_velocity;  // 0x90
    hkVector4f m_characterGravity;  // 0xa0
    unsigned __int64 m_userData;  // 0xb0
};

struct hknpCharacterOutput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_velocity;  // 0x0
    hkVector4f m_inputVelocity;  // 0x10
};

class hknpCharacterContext : public hkReferencedObject {
public:
    enum CharacterType {
        HK_CHARACTER_PROXY,
        HK_CHARACTER_RIGIDBODY,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCharacterContext(const hknpCharacterStateManager *, hknpCharacterState::hknpCharacterStateType);
    virtual ~hknpCharacterContext();
    hknpCharacterState::hknpCharacterStateType getState() const;
    void setState(hknpCharacterState::hknpCharacterStateType state);
    void setState(hknpCharacterState::hknpCharacterStateType, const hknpCharacterInput &, hknpCharacterOutput &);
    void update(const hknpCharacterInput &, hknpCharacterOutput &);
    void setCharacterType(const hknpCharacterContext::CharacterType);
    void setFilterEnable(const hkBool);
    void setFilterParameters(const float, const float, const float);
    const hkVector4f & getPreviousSurfaceVelocity() const;
    int getNumUpdatesInCurrentState() const;
    const hknpCharacterStateManager * getCharacterStateManager() const;
    hknpCharacterState::hknpCharacterStateType getPreviousState() const;
protected:
    hknpCharacterContext::CharacterType m_characterType;  // 0x10
    const hknpCharacterStateManager * m_stateManager;  // 0x18
    hknpCharacterState::hknpCharacterStateType m_currentState;  // 0x20
    hknpCharacterState::hknpCharacterStateType m_previousState;  // 0x24
    hkBool m_filterEnable;  // 0x28
    float m_maxLinearAcceleration;  // 0x2c
    float m_maxLinearSpeed;  // 0x30
    float m_gain;  // 0x34
    hkVector4f m_previousSurfaceVelocity;  // 0x40
    int m_numUpdatesInCurrentState;  // 0x50
};
