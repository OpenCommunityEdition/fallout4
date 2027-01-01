// The inline functions and templates of headers that the original's compiler wrote out for BSMultiIndexTriShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMultiIndexTriShape;

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<BSShaderProperty>::NiPointer();
template NiPointer<BSShaderProperty>::~NiPointer();
template NiPointer<BSShaderProperty> & NiPointer<BSShaderProperty>::operator=(BSShaderProperty *);
template BSShaderProperty * NiPointer<BSShaderProperty>::Acquire(BSShaderProperty *);
template void NiPointer<BSShaderProperty>::Release(BSShaderProperty *);

#ifdef BETAVERSION
template bool NiPointer<BSShaderProperty>::operator==(BSShaderProperty *) const;
#endif
