// The inline functions and templates of headers that the original's compiler wrote out for BSLightingShaderProperty.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) BSShaderPropertyLightData;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) BSLightingShaderMaterialEnvmap;
class __declspec(dllexport) BSShadowLight;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void BSTArray<NiColor, BSTArrayHeapAllocator>::ConstructItems<NiColor const &>(unsigned int, unsigned int, NiColor const &);
template unsigned int Find<NiColor, ArrayEqualFunctor<NiColor, NiColor>, BSTArrayHeapAllocator, NiColor>(BSTArray<NiColor, BSTArrayHeapAllocator> const &, NiColor const &, unsigned int, ArrayEqualFunctor<NiColor, NiColor> const &);
template unsigned int Find<NiColor, BSTArrayHeapAllocator, NiColor>(BSTArray<NiColor, BSTArrayHeapAllocator> const &, NiColor const &);
template BSTArray<NiColor, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiColor, BSTArrayHeapAllocator>::~BSTArray();
template NiColor const & BSTArray<NiColor, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<BSTextureSet>, BSTextureSet *>;
template bool ArrayEqualFunctor<NiColor, NiColor>::operator()(NiColor const &, NiColor const &) const;
template unsigned int BSTArray<NiColor, BSTArrayHeapAllocator>::Add(NiColor const &);
template unsigned int BSTArray<NiColor, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiColor, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiColor, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

#ifdef BETAVERSION
template NiColor const & BSTArray<NiColor, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
#endif
