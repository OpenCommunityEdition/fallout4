// The inline functions and templates of headers that the original's compiler wrote out for EyeTracking.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFaceGenAnimationData;
class __declspec(dllexport) NiMatrix3;

#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#ifdef BETAVERSION
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#endif

template void BSSwap<NiPointer<BSFaceGenAnimationData>>(NiPointer<BSFaceGenAnimationData> &, NiPointer<BSFaceGenAnimationData> &);
template void BSSwap<NiPointer<BSGeometry>>(NiPointer<BSGeometry> &, NiPointer<BSGeometry> &);
template void BSSwap<NiPointer<NiAVObject>>(NiPointer<NiAVObject> &, NiPointer<NiAVObject> &);
template void BSSwap<NiPointer<NiNode>>(NiPointer<NiNode> &, NiPointer<NiNode> &);
template void BSSwap<NiPoint2>(NiPoint2 &, NiPoint2 &);
template NiPointer<BSFaceGenAnimationData> && std::move<NiPointer<BSFaceGenAnimationData> &>(NiPointer<BSFaceGenAnimationData> &);
template NiPointer<BSGeometry> && std::move<NiPointer<BSGeometry> &>(NiPointer<BSGeometry> &);
template NiPointer<NiAVObject> && std::move<NiPointer<NiAVObject> &>(NiPointer<NiAVObject> &);
template NiPoint2 && std::move<NiPoint2 &>(NiPoint2 &);
template NiPointer<BSFaceGenAnimationData>::NiPointer(NiPointer<BSFaceGenAnimationData> const &);
template NiPointer<BSFaceGenAnimationData>::NiPointer();
template bool NiPointer<BSFaceGenAnimationData>::operator!=(BSFaceGenAnimationData *) const;
