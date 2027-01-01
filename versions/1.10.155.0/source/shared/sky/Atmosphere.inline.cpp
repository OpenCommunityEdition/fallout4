// The inline functions and templates of headers that the original's compiler wrote out for Atmosphere.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFogProperty;
class __declspec(dllexport) NiFogProperty;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsfogproperty.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template NiPointer<BSFogProperty>::NiPointer();
template NiPointer<BSFogProperty>::~NiPointer();
template NiPointer<BSFogProperty> & NiPointer<BSFogProperty>::operator=(BSFogProperty *);
template BSFogProperty * NiPointer<BSFogProperty>::operator->() const;
template BSFogProperty * NiPointer<BSFogProperty>::Acquire(BSFogProperty *);
template void NiPointer<BSFogProperty>::Release(BSFogProperty *);
template void NiTFlags<unsigned short, NiFogProperty>::SetBit(bool, unsigned short);
