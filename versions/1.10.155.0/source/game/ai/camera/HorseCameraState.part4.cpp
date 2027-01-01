#include "f4_common.h"
#include <cstdlib>
#include "NiRefObject.h"

// @f4 0x1412477f0
// HorseCameraState::HandleEvent   horsecamerastate.cpp:187
namespace f4m_141247800 {
extern "C" void BSFixedString_ctor(void* str, const char* text);
extern "C" void atexit_f(void* cleanup);
extern "C" void ThirdPersonState_HandleEvent(void* state, const void* event);

extern uint8_t DAT_145a59220[];
extern uint32_t DAT_145a59228;
extern uint8_t QTogglePOV_2_destroy_TogglePOVStr;
extern uint64_t NiPoint2_ZERO;
extern const char DAT_142d07bd0[];

struct IDEvent
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual uint64_t* GetName() = 0;
};

struct ButtonEvent : IDEvent
{
    uint8_t pad18[0x20];
    uint32_t type;
    uint8_t pad28[0x10];
    float value;
    float heldDownSecs;
};

struct ThirdPersonState
{
    virtual void HandleEvent(const ButtonEvent* event);
    uint8_t pad08[0xb8];
    uint64_t mountHandle;
    float lastHorseHeading;
    bool atMaxHorseAngle;
};

struct HorseCameraState : ThirdPersonState
{
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x141247800
void HorseCameraState::HandleEvent(const ButtonEvent* apEvent)
{
    if (*(uint8_t*)((uint8_t*)this + 0x12e) != 0)
    {
        uint32_t flags = DAT_145a59228;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a59228 = flags;
            BSFixedString_ctor(DAT_145a59220, DAT_142d07bd0);
            atexit_f(&QTogglePOV_2_destroy_TogglePOVStr);
        }

        uint64_t* eventName = ((IDEvent*)apEvent)->GetName();
        if (*eventName == *(uint64_t*)DAT_145a59220)
        {
            if (*(float*)((uint8_t*)apEvent + 0x38) == 0.0f &&
                *(float*)((uint8_t*)apEvent + 0x3c) >= 0.0f)
            {
                *(uint64_t*)((uint8_t*)this + 0xc0) = NiPoint2_ZERO;
                *(uint32_t*)((uint8_t*)apEvent + 0x24) = 2;
                return;
            }
        }
    }

    ThirdPersonState_HandleEvent(this, apEvent);
}
}   // namespace f4m_141247800

// @f4 0x141247c50
// HorseCameraState::HandleLookInput   horsecamerastate.cpp:165
namespace f4m_141247c60 {
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiPoint2, 8 bytes)
class NiPoint2
{
public:
    NiPoint2 operator*(const float& arScalar) const
    {
        const float afScalar = arScalar;
        NiPoint2 kResult;
        kResult.x = x * afScalar;
        kResult.y = y * afScalar;
        return kResult;
    }
    NiPoint2& operator+=(const NiPoint2& arOther)
    {
        x += arOther.x;
        y += arOther.y;
        return *this;
    }
    NiPoint2& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        return *this;
    }

    float x;
    float y;
};

// The form part of an actor (0x20 bytes) ahead of its reference count.
class TESFormBase
{
public:
    virtual ~TESFormBase();

    char cData08[0x20 - 0x08];
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESFormBase, public BSHandleRefObject
{
public:
    float GetLooking() const throw();
};

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    bool GetCameraTarget(NiPointer<Actor>& arspTarget) const throw();
};

extern float DAT_143805178;   // the look input scale
extern float DAT_145b5b6d4;   // the look sensitivity
extern float DAT_143804b30;   // the highest pitch, in degrees
extern float DEG_TO_RAD_f;   // DEG_TO_RAD

// src: PC_PDB_2019 (HorseCameraState, 328 bytes, over ThirdPersonState: the camera at 0x18, the free rotation at
// 0xc0 and the pitch zoom offset at 0x100 belong to the base states)
class HorseCameraState
{
public:
    virtual ~HorseCameraState();

protected:
    virtual void HandleLookInput(const NiPoint2& arInput);

public:
    char cData08[0x18 - 0x08];
    PlayerCamera* pCamera;        // 0x18
    char cData20[0xc0 - 0x20];
    NiPoint2 kFreeRotation;       // 0xc0
    char cDataC8[0x100 - 0xc8];
    float fPitchZoomOffset;       // 0x100
};

// Turns the look input into camera rotation; the pitch follows the rider's look angle, clamped, and looking down
// moves the camera back.
// src: PC_PDB_2019 0x141247c60
void HorseCameraState::HandleLookInput(const NiPoint2& arInput)
{
    NiPointer<Actor> spTarget;
    if (pCamera->GetCameraTarget(spTarget))
    {
        NiPoint2 kScaled = arInput;
        NiPoint2 kInput = kScaled *= DAT_143805178;
        kFreeRotation += kInput * DAT_145b5b6d4;
        kFreeRotation.y = -spTarget->GetLooking();
        const float fMaxPitch = DEG_TO_RAD_f * DAT_143804b30;
        if (kFreeRotation.y > fMaxPitch)
            kFreeRotation.y = fMaxPitch;
        else if (kFreeRotation.y < -1.5707964f)
            kFreeRotation.y = -1.5707964f;
        if (kFreeRotation.y < 0.0f)
            fPitchZoomOffset = kFreeRotation.y * -0.63661975f * 100.0f;
    }
}
}   // namespace f4m_141247c60
