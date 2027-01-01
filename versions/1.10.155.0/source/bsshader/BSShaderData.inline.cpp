// The inline functions and templates of headers that the original's compiler wrote out for BSShaderData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSLightingShaderMaterialBase;
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) BSGrassShaderProperty;

#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bseffectshaderpropertycolorcontroller.h"
#include "bsshader/bseffectshaderpropertyfloatcontroller.h"
#include "bsshader/bslightingshaderpropertycolorcontroller.h"
#include "bsshader/bslightingshaderpropertyfloatcontroller.h"
#include "bsshader/bslightingshaderpropertyushortcontroller.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsbasicstreamer.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><NiColor>(NiColor &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><NiAlphaProperty::AlphaFunction>(NiAlphaProperty::AlphaFunction &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><BSGraphics::TextureAddressMode>(BSGraphics::TextureAddressMode &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<char>(char);
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<NiColor>(NiColor);
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<NiAlphaProperty::AlphaFunction>(NiAlphaProperty::AlphaFunction);
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<BSGraphics::TextureAddressMode>(BSGraphics::TextureAddressMode);
template BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>::BSTArray();
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>>(BSFixedString &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<(BSFixedString const &);
template bool NiPointer<BSShaderTextureSet>::operator!=(BSShaderTextureSet *) const;
template BSEffectShaderPropertyColorController *& BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSEffectShaderPropertyFloatController *& BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLightingShaderPropertyColorController *& BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLightingShaderPropertyFloatController *& BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLightingShaderPropertyUShortController *& BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSShaderTextureSet & NiPointer<BSShaderTextureSet>::operator*() const;
template struct Emit<const NiGeometryData::TPtrAllocation<NiColorA> & (NiGeometry::*)() const, &NiGeometry::GetColors>;
template struct Emit<const NiGeometryData::TPtrAllocation<NiColorA> & (NiGeometryData::*)(), &NiGeometryData::GetColors>;
