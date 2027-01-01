// The inline functions and templates of headers that the original's compiler wrote out for BGSPrimitive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMultiBoundSphere;
class __declspec(dllexport) BSPortal;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) BGSPrimitive;
class __declspec(dllexport) BGSPrimitiveSphere;
#ifdef BETAVERSION
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) BSEffectShaderProperty;
#endif

#include "bsmain/bsmultiboundsphere.h"
#include "bsmain/bsportal.h"
#include "bsshader/bsfadenode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsprimitive.h"
#ifdef BETAVERSION
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

template NiPointer<BSFadeNode>::NiPointer();
template NiPointer<BSPortalSharedNode>::NiPointer();
template NiPointer<BSPortalSharedNode>::~NiPointer();
template NiPointer<BSPortalSharedNode> & NiPointer<BSPortalSharedNode>::operator=(BSPortalSharedNode *);
template BSPortalSharedNode * NiPointer<BSPortalSharedNode>::Acquire(BSPortalSharedNode *);
template void NiPointer<BSPortalSharedNode>::Release(BSPortalSharedNode *);

#ifdef BETAVERSION
template NiPointer<BSGeometry>::NiPointer();
template NiPointer<BSGeometry>::~NiPointer();
template NiPointer<BSGeometry> & NiPointer<BSGeometry>::operator=(BSGeometry *);
template NiPointer<NiAlphaProperty> & NiPointer<NiAlphaProperty>::operator=(NiAlphaProperty *);
template BSGeometry * NiPointer<BSGeometry>::operator->() const;
template BSGeometry * NiPointer<BSGeometry>::Acquire(BSGeometry *);
template void NiPointer<BSGeometry>::Release(BSGeometry *);
#endif
