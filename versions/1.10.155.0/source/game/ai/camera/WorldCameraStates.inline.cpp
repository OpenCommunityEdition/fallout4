// The inline functions and templates of headers that the original's compiler wrote out for WorldCameraStates.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSTerrainChunk;
class __declspec(dllexport) WorldCamera;
class __declspec(dllexport) NiPick;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "shared/camera/tescamera.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template BSTPoint2<float, BSTPointDefaultOps<float>>::BSTPoint2();
template BSTPoint2Base<float>::BSTPoint2Base();
template BSTPoint2<float, BSTPointDefaultOps<float>> BSTPoint2<float, BSTPointDefaultOps<float>>::operator*(float) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> BSTPoint2<float, BSTPointDefaultOps<float>>::operator-(BSTPoint2<float, BSTPointDefaultOps<float>> const &) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> BSTPoint2<float, BSTPointDefaultOps<float>>::operator+(BSTPoint2<float, BSTPointDefaultOps<float>> const &) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTPoint2<float, BSTPointDefaultOps<float>>::operator*=(float);
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTPoint2<float, BSTPointDefaultOps<float>>::operator+=(BSTPoint2<float, BSTPointDefaultOps<float>> const &);
template BSTPoint2<float, BSTPointDefaultOps<float>> & BSTPoint2<float, BSTPointDefaultOps<float>>::operator/=(float);
template struct Emit<float (*)(float), &BSASin>;
template void BSTPointDefaultOps<float>::ComponentAdd(BSTPoint2Base<float> &, BSTPoint2Base<float> const &, BSTPoint2Base<float> const &);
template void BSTPointDefaultOps<float>::ComponentDiv(BSTPoint2Base<float> &, BSTPoint2Base<float> const &, float);
template void BSTPointDefaultOps<float>::ComponentMultiply(BSTPoint2Base<float> &, BSTPoint2Base<float> const &, float);
template void BSTPointDefaultOps<float>::ComponentSub(BSTPoint2Base<float> &, BSTPoint2Base<float> const &, BSTPoint2Base<float> const &);
template float BSTPoint2<float, BSTPointDefaultOps<float>>::Dot(BSTPoint2<float, BSTPointDefaultOps<float>> const &) const;
template float BSTPointDefaultOps<float>::Dot(BSTPoint2Base<float> const &, BSTPoint2Base<float> const &);
template struct Emit<float (NiPick::Record::*)() const, &NiPick::Record::GetDistance>;
template float BSTPoint2<float, BSTPointDefaultOps<float>>::Length() const;
template struct Emit<const BSTPoint2<float, BSTPointDefaultOps<float> > & (TESCamera::*)(), &TESCamera::QRotationInput>;
template float BSTPoint2<float, BSTPointDefaultOps<float>>::SqrLength() const;
template float BSTPointDefaultOps<float>::SquareRoot(float);
#endif
