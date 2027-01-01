#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <math.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14147b400
// GameScript::Internal::DistanceEventData::Update   bgsgamescriptdistanceeventhandler.cpp:130
namespace f4m_14147b410 {
namespace BSScript {
class Object;
struct IObjectHandlePolicy;
}

template <>
class BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSScript::Object* pPtr;
};

template <class Sig>
class BSTThreadScrapFunction;

namespace GameScript {
namespace Internal {

class DistanceEventData : public BSIntrusiveRefCounted {
public:
    enum EventType {
        kEventType_LessThan = 0,
        kEventType_GreaterThan = 1
    };

    BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> pObject;
    unsigned __int64 hObj1;
    unsigned __int64 hObj2;
    float fDistanceSq;
    EventType eEventType;

    bool Update(BSScript::IObjectHandlePolicy const& aHandlePolicy, BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, EventType)> const& aSendEventFunctor) const;

private:
    // Q14: GetObjectA only writes through its out-parameter; marking it noalias preserves the game's single load of pobj2Refr across GetDistanceSqFromReference.
    __declspec(noalias) static bool GetObjectA(unsigned __int64 aHandle, BSScript::IObjectHandlePolicy const& aHandlePolicy, TESObjectREFR*& aOutObject);
};

}
}

extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const* aSelf, TESObjectREFR const* aRef, bool aAllowDisabled, bool aIgnoreSpace, bool aUse3D);
extern void std_Func_class_op_call(BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, GameScript::Internal::DistanceEventData::EventType)> const* aFunctor, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const& aObject, TESObjectREFR* aObj1, TESObjectREFR* aObj2, float aDistance, GameScript::Internal::DistanceEventData::EventType aEventType);

// src: PC_PDB_2019 0x14147b410
bool GameScript::Internal::DistanceEventData::Update(BSScript::IObjectHandlePolicy const& aHandlePolicy, BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, EventType)> const& aSendEventFunctor) const
{
    TESObjectREFR* pobj1Refr = nullptr;
    TESObjectREFR* pobj2Refr = nullptr;

    if (!GetObjectA(hObj1, aHandlePolicy, pobj1Refr))
        return false;
    if (!GetObjectA(hObj2, aHandlePolicy, pobj2Refr))
        return false;

    float fCurDistanceSq = FLT_MAX;
    if (pobj1Refr && pobj2Refr) {
        fCurDistanceSq = TESObjectREFR_GetDistanceSqFromReference(pobj1Refr, pobj2Refr, true, false, true);
    } else if (!pobj1Refr && !pobj2Refr) {
        return false;
    }

    if ((eEventType == kEventType_LessThan && fCurDistanceSq != FLT_MAX && fCurDistanceSq <= fDistanceSq) ||
        (eEventType == kEventType_GreaterThan && (fCurDistanceSq == FLT_MAX || fCurDistanceSq >= fDistanceSq))) {
        std_Func_class_op_call(&aSendEventFunctor, pObject, pobj1Refr, pobj2Refr, sqrtf(fCurDistanceSq), eEventType);
        return true;
    }
    return false;
}
}   // namespace f4m_14147b410
