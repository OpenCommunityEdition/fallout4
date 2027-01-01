// The inline functions and templates of headers that the original's compiler wrote out for VATS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IValidateGoalFunctor;
class __declspec(dllexport) Setting;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) BGSCameraPath;

#include "bsmain/setting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/vats.local.h"
#include "shared/ai/bgsdeferredpathhelper.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/tesglobal.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestClosePoint *);
template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor *);
template BGSSoundCategorySnapshot * BGSDefaultObject::QFormT<BGSSoundCategorySnapshot>() const;
template TESGlobal * BGSDefaultObject::QFormT<TESGlobal>() const;
template VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor * BSTSmartPointerIntrusiveRefCount<VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor>::Acquire(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor *);
template PathingRequestClosePoint * BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & (BGSDeferredPathHelper::*)(), &BGSDeferredPathHelper::QRequest>;
