#include "f4_common.h"
#define NIPOINT2_SPECIAL_MEMBERS
#include "NiPoint2.h"
#include "Actor.h"

// @f4 0x140ea2700
// PlayerCharacter::UpdateDialogueRotation   playercharacter.cpp:11518
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace f4m_140ea2710 {
#define NIPOINT2_SPECIAL_MEMBERS

inline NiPoint2 operator-(const NiPoint2& l, const NiPoint2& r)
{
    NiPoint2 v(l);
    v -= r;
    return v;
}
inline NiPoint2 operator*(const NiPoint2& p, float scale)
{
    NiPoint2 v(p);
    v.x *= scale;
    v.y *= scale;
    return v;
}
inline NiPoint2 operator+(const NiPoint2& l, const NiPoint2& r)
{
    NiPoint2 v(l);
    v.x += r.x;
    v.y += r.y;
    return v;
}

class EaseOutInterpolator;
class GetCurrentPositionFunctor;
template <class T, class Ease, class Position>
class BSTInterpolator
{
    friend class PlayerCharacter;
protected:
    float GetInterpolationValue();
};

// DialogueRotationInterp: the instance, endpoints, and completion flag.
extern BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor> DAT_1437960b0;
extern NiPoint2 DAT_1437960b4;
extern NiPoint2 DAT_1437960bc;
extern bool DAT_1437960cc;

class TESCameraState
{
public:
    unsigned int QID() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20);
    }
};
class PlayerCamera
{
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned int state) const;
public:
    void ModFreeRotation(const NiPoint2& delta);
    void SetSittingRotation(float angle);
    float GetCameraHeading() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x194);
    }
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
    const TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};
class MenuTopicManager
{
public:
    void ResetInputLayer();
};
extern PlayerCamera* DAT_1458ceb28;
extern MenuTopicManager* DAT_1458ceb30;

// Shared Actor layout; the following members are not declared in it yet.
extern float Actor_GetLooking(const Actor* actor);  // Actor::GetLooking
extern void Actor_SetHeading(Actor* actor, float heading);  // Actor::SetHeading
extern void Actor_SetLooking(Actor* actor, float looking);  // Actor::SetLooking

class PlayerCharacter : public Actor
{
public:
    void UpdateDialogueRotation();
    unsigned GetSitSleepState() const
    {
        typedef unsigned (*QueryState)(const ActorState*);
        // The sit/sleep query belongs to the movement base, whose slot 36
        // is unresolved in the shared declaration.
        const ActorState& state = *reinterpret_cast<const ActorState*>(
            reinterpret_cast<const char*>(this) + 0x128);
        return (*reinterpret_cast<QueryState* const*>(&state))[36](&state);
    }
    float GetHeading() const
    {
        typedef float (*QueryAngle)(const Actor*);
        return (*reinterpret_cast<QueryAngle* const*>(this))[199](this);
    }
};

// src: PC_PDB_2019 0x140ea2710
void PlayerCharacter::UpdateDialogueRotation()
{
    if (!DAT_1437960cc)
    {
        float fHeading = DAT_1458ceb28->GetCameraHeading();
        Actor_GetLooking(this);

        float fInterpolation = DAT_1437960b0.GetInterpolationValue();
        NiPoint2 diff;
        NiPoint2 start;
        diff = DAT_1437960bc;
        start = DAT_1437960b4;
        diff = diff - start;
        diff = diff * fInterpolation;
        diff = diff + start;
        NiPoint2 newRotation = diff;

        if (GetSitSleepState() == 0)
        {
            Actor_SetHeading(this, diff.x);
            Actor_SetLooking(this, diff.y);
        }
        else if (DAT_1458ceb28->QCameraEquals(0))
        {
            PlayerCamera* camera = DAT_1458ceb28;
            camera->SetSittingRotation(diff.x - GetHeading());
            Actor_SetLooking(this, diff.y);
        }
        else
        {
            PlayerCamera* camera = DAT_1458ceb28;
            if (camera->IsFreeRotation())
            {
                diff = newRotation;
                diff.x -= fHeading;
                diff.y = 0.0f;
                camera->ModFreeRotation(diff);
            }
        }
    }
    else
    {
        DAT_1458ceb30->ResetInputLayer();
    }
}
}   // namespace f4m_140ea2710
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
