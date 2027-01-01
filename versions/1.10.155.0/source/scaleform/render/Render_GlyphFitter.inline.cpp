// The inline functions and templates of headers that the original's compiler wrote out for Render_GlyphFitter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) GlyphFitter; } }

#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_glyphfitter.h"

template Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::ArrayPaged(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayUnsafe<unsigned char>::ArrayUnsafe(Scaleform::Render::LinearHeap *);
template Scaleform::Render::ArrayUnsafe<short>::ArrayUnsafe(Scaleform::Render::LinearHeap *);
template Scaleform::Render::GlyphFitter::ContourType & Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::operator[](unsigned __int64);
template Scaleform::Render::GlyphFitter::VertexType & Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::operator[](unsigned __int64);
template unsigned char & Scaleform::Render::ArrayUnsafe<unsigned char>::operator[](unsigned __int64);
template Scaleform::Render::GlyphFitter::ContourType & Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::Back();
template Scaleform::Render::GlyphFitter::VertexType & Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::Back();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::Clear();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayUnsafe<unsigned char>::ClearAndRelease();
template void Scaleform::Render::ArrayUnsafe<short>::ClearAndRelease();
template unsigned __int64 Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::GetSize() const;
template unsigned __int64 Scaleform::Render::ArrayUnsafe<unsigned char>::GetSize() const;
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::PopBack();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::PushBack(Scaleform::Render::GlyphFitter::ContourType const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::PushBack(Scaleform::Render::GlyphFitter::VertexType const &);
template void Scaleform::Render::ArrayUnsafe<unsigned char>::Resize(unsigned __int64);
template void Scaleform::Render::ArrayUnsafe<short>::Resize(unsigned __int64);
template void Scaleform::Render::ArrayUnsafe<unsigned char>::Zero();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::allocPage(unsigned __int64);
template Scaleform::Render::GlyphFitter::ContourType * Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::ContourType, 2, 4>::dataPtr();
template Scaleform::Render::GlyphFitter::VertexType * Scaleform::Render::ArrayPaged<Scaleform::Render::GlyphFitter::VertexType, 4, 16>::dataPtr();
