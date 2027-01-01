// The inline functions and templates of headers that the original's compiler wrote out for BSAlignBoneModifierInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkVector4f;
namespace BSConnectPoint { class __declspec(dllexport) Parent; }

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/bsalignbonemodifierinterface.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/misc/lipsynchanimdb.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkVector4f const & hkVector4f::getConstant<32>();
template BSTSingletonSDM<BSAlignBoneModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BSAlignBoneModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> &&);
template struct Emit<NiTransform & (*)(NiTransform &, const hkQsTransformf &), &HK2NINS>;
template struct Emit<hkQsTransformf & (*)(hkQsTransformf &, const NiTransform &), &NI2HKNS>;
template BSAlignBoneModifierInterface *& BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>::QInstancePtr();
