// The inline functions and templates of headers that the original's compiler wrote out for Render_VertexPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_tessdefs.h"

template Scaleform::Render::VertexBasic & Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::operator[](unsigned __int64);
template Scaleform::Render::VertexBasic & Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::Back();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::ClearAndRelease();
template void Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::CutAt(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4>::PushBack(Scaleform::Render::PathBasic const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::PushBack(Scaleform::Render::VertexBasic const &);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4>::allocPage(unsigned __int64);
template void Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::allocPage(unsigned __int64);
template Scaleform::Render::PathBasic * Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic, 2, 4>::dataPtr();
template Scaleform::Render::VertexBasic * Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic, 4, 16>::dataPtr();
