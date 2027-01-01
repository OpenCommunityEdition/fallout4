// The inline functions and templates of headers that the original's compiler wrote out for GFx_DrawText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) MemoryHeap; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBag; } }
#ifndef SF_BUILD_SHIPPING
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) ParagraphFormat; } } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) DocView; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeNode; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoaderImpl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieDefImpl; } }
namespace Scaleform { class __declspec(dllexport) Log; }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) TextFormat; } } }
#endif

#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/src/gfx/gfx_drawtext.h"
#ifndef SF_BUILD_SHIPPING
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_fontmanager.h"
#include "scaleform/render/text/text_styledtext.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::Render::Text::DocView>::Ptr(Scaleform::Render::Text::DocView &);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::Ptr(Scaleform::GFx::DrawTextManager *);
template Scaleform::Ptr<Scaleform::GFx::ResourceLib>::Ptr(Scaleform::GFx::ResourceLib *);
template Scaleform::Ptr<Scaleform::Render::TreeText>::Ptr();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawTextManager, 2>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::RefCountBaseStatImpl();
template Scaleform::Ptr<Scaleform::GFx::ResourceLib>::~Ptr();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawTextManager, 2>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::~RefCountBaseStatImpl();
template void * Scaleform::NewOverrideBase<325>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 327>::operator new(unsigned __int64);
template void Scaleform::NewOverrideBase<325>::operator delete(void *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 325>::operator delete(void *);
template Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib> const & Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::operator=(Scaleform::GFx::ResourceWeakLib &);
template Scaleform::Ptr<Scaleform::Render::TreeText> const & Scaleform::Ptr<Scaleform::Render::TreeText>::operator=(Scaleform::Render::TreeText &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ResourceLib>, Scaleform::GFx::ResourceLib *>;
template Scaleform::GFx::ResourceLib * Scaleform::Ptr<Scaleform::GFx::ResourceLib>::operator->() const;
template Scaleform::Render::Size<float> & Scaleform::Render::Size<float>::Expand(float);
template Scaleform::Render::Size<float> & Scaleform::Render::Size<float>::Expand(float, float);
template struct Emit<Scaleform::Ptr<Scaleform::GFx::FontProvider> (Scaleform::GFx::StateBag::*)() const, &Scaleform::GFx::StateBag::GetFontProvider>;

#ifndef SF_BUILD_SHIPPING
template Scaleform::Render::TreeText::NodeData * Scaleform::Construct<Scaleform::Render::TreeText::NodeData>(void *);
template struct Emit<float (*)(float), &Scaleform::Render::Text::FixpToPixels<float>>;
template struct Emit<float (*)(float), &Scaleform::Render::Text::PixelsToFixp<float>>;
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::Ptr<Scaleform::Render::Text::Allocator>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImageCreator>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::Ptr();
template Scaleform::Render::Size<float>::Size(Scaleform::Render::Size<float> const &);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::Ptr<Scaleform::Render::Text::Allocator>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeText>::~Ptr();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 74>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void Scaleform::NewOverrideBase<74>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc> const & Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>::operator=(Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc> const &);
template Scaleform::Ptr<Scaleform::Render::Text::FontHandle> const & Scaleform::Ptr<Scaleform::Render::Text::FontHandle>::operator=(Scaleform::Ptr<Scaleform::Render::Text::FontHandle> const &);
template Scaleform::Ptr<Scaleform::GFx::FontManager> const & Scaleform::Ptr<Scaleform::GFx::FontManager>::operator=(Scaleform::GFx::FontManager &);
template Scaleform::Ptr<Scaleform::GFx::ImageCreator> const & Scaleform::Ptr<Scaleform::GFx::ImageCreator>::operator=(Scaleform::Ptr<Scaleform::GFx::ImageCreator> const &);
template Scaleform::Render::Text::StyledText::HTMLImageTagInfo & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>, Scaleform::Render::Text::HTMLImageTagDesc *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Text::DocView>, Scaleform::Render::Text::DocView *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontManagerStates>, Scaleform::GFx::FontManagerStates *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TreeText>, Scaleform::Render::TreeText *>;
template Scaleform::Render::Text::HTMLImageTagDesc * Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc>::operator->() const;
template Scaleform::Render::Text::FontHandle * Scaleform::Ptr<Scaleform::Render::Text::FontHandle>::operator->() const;
template Scaleform::Render::TreeText * Scaleform::Ptr<Scaleform::Render::TreeText>::operator->() const;
template void Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::DestructArray(Scaleform::Render::Text::StyledText::HTMLImageTagInfo *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, Scaleform::AllocatorDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template struct Emit<Scaleform::Ptr<Scaleform::GFx::Translator> (Scaleform::GFx::StateBag::*)() const, &Scaleform::GFx::StateBag::GetTranslator>;
template struct Emit<bool (Scaleform::Render::TreeNode::NodeData::*)() const, &Scaleform::Render::TreeNode::NodeData::IsVisible>;
template Scaleform::Render::Matrix2x4<float> & Scaleform::Render::Matrix2x4<float>::PrependScaling(float);
#endif
