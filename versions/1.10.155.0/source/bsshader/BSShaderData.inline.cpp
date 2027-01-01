// The inline functions and templates of headers that the original's compiler wrote out for BSShaderData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;

#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bseffectshaderpropertycolorcontroller.h"
#include "bsshader/bseffectshaderpropertyfloatcontroller.h"
#include "bsshader/bslightingshaderpropertycolorcontroller.h"
#include "bsshader/bslightingshaderpropertyfloatcontroller.h"
#include "bsshader/bslightingshaderpropertyushortcontroller.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsbasicstreamer.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><NiAlphaProperty::AlphaFunction>(NiAlphaProperty::AlphaFunction &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><BSGraphics::TextureAddressMode>(BSGraphics::TextureAddressMode &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<char>(char);
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<NiAlphaProperty::AlphaFunction>(NiAlphaProperty::AlphaFunction);
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<BSGraphics::TextureAddressMode>(BSGraphics::TextureAddressMode);
template BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>::BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>();
template BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>::BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>();
template BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>::BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>();
template BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>::BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>();
template BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>::BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>();
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>>(BSFixedString &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<(BSFixedString const &);
template bool NiPointer<BSShaderTextureSet>::operator!=(BSShaderTextureSet *) const;
template BSEffectShaderPropertyColorController *& BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSEffectShaderPropertyFloatController *& BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLightingShaderPropertyColorController *& BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLightingShaderPropertyFloatController *& BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLightingShaderPropertyUShortController *& BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSShaderTextureSet & NiPointer<BSShaderTextureSet>::operator*() const;
