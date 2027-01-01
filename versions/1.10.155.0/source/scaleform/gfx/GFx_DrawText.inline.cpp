// The inline functions and templates of headers that the original's compiler wrote out for GFx_DrawText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace Scaleform { class __declspec(dllexport) MemoryHeap; }
#endif

#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_types2d.h"
#ifdef BETAVERSION
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_fontmanager.h"
#include "scaleform/render/text/text_styledtext.h"
#include "scaleform/src/gfx/gfx_drawtext.h"
#endif

template void * Scaleform::NewOverrideBase<325>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void Scaleform::NewOverrideBase<325>::operator delete(void *);
template Scaleform::Render::Size<float> & Scaleform::Render::Size<float>::Expand(float);
template Scaleform::Render::Size<float> & Scaleform::Render::Size<float>::Expand(float, float);

#ifdef BETAVERSION
template Scaleform::Render::TreeText::NodeData * Scaleform::Construct<Scaleform::Render::TreeText::NodeData>(void *);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::Render::Text::Allocator>::Ptr<Scaleform::Render::Text::Allocator>();
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::Ptr(Scaleform::Render::Text::DocView &);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::Ptr(Scaleform::GFx::DrawTextManager *);
template Scaleform::Ptr<Scaleform::GFx::ImageCreator>::Ptr<Scaleform::GFx::ImageCreator>();
template Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::Ptr<Scaleform::GFx::LoaderImpl>();
template Scaleform::Ptr<Scaleform::GFx::ResourceLib>::Ptr(Scaleform::GFx::ResourceLib *);
template Scaleform::Ptr<Scaleform::Render::TreeText>::Ptr<Scaleform::Render::TreeText>();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawTextManager, 2>::RefCountBaseNTS<Scaleform::GFx::DrawTextManager, 2>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>();
template Scaleform::Render::Size<float>::Size(Scaleform::Render::Size<float> const &);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::Ptr<Scaleform::Render::Text::Allocator>::~Ptr<Scaleform::Render::Text::Allocator>();
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::~Ptr<Scaleform::Render::Text::DocView>();
template Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::~Ptr<Scaleform::GFx::LoaderImpl>();
template Scaleform::Ptr<Scaleform::GFx::ResourceLib>::~Ptr<Scaleform::GFx::ResourceLib>();
template Scaleform::Ptr<Scaleform::Render::TreeText>::~Ptr<Scaleform::Render::TreeText>();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawTextManager, 2>::~RefCountBaseNTS<Scaleform::GFx::DrawTextManager, 2>();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::~RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 327>::operator new(unsigned __int64);
template void Scaleform::NewOverrideBase<74>::operator delete(void *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc> const & Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>::operator=(Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc> const &);
template Scaleform::Ptr<Scaleform::Render::Text::FontHandle> const & Scaleform::Ptr<Scaleform::Render::Text::FontHandle>::operator=(Scaleform::Ptr<Scaleform::Render::Text::FontHandle> const &);
template Scaleform::Ptr<Scaleform::GFx::FontManager> const & Scaleform::Ptr<Scaleform::GFx::FontManager>::operator=(Scaleform::GFx::FontManager &);
template Scaleform::Ptr<Scaleform::GFx::ImageCreator> const & Scaleform::Ptr<Scaleform::GFx::ImageCreator>::operator=(Scaleform::Ptr<Scaleform::GFx::ImageCreator> const &);
template Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const & Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::operator=(Scaleform::GFx::ResourceWeakLib &);
template Scaleform::Ptr<Scaleform::Render::TreeText> const & Scaleform::Ptr<Scaleform::Render::TreeText>::operator=(Scaleform::Render::TreeText &);
template Scaleform::Render::Text::StyledText::HTMLImageTagInfo & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>::operator Scaleform::Render::Text::HTMLImageTagDesc *() const;
template Scaleform::Render::Text::HTMLImageTagDesc * Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>::operator->() const;
template Scaleform::Render::Text::FontHandle * Scaleform::Ptr<Scaleform::Render::Text::FontHandle>::operator->() const;
template Scaleform::GFx::ResourceLib * Scaleform::Ptr<Scaleform::GFx::ResourceLib>::operator->() const;
template Scaleform::Render::TreeText * Scaleform::Ptr<Scaleform::Render::TreeText>::operator->() const;
template void Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::DestructArray(Scaleform::Render::Text::StyledText::HTMLImageTagInfo *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::PrependScaling(float);
#endif
