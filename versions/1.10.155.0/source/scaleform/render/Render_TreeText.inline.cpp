// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) DocView; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeText; } }
#ifndef SF_BUILD_SHIPPING
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) TextFormat; } } }
#endif

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/text/text_docview.h"
#ifndef SF_BUILD_SHIPPING
#include "scaleform/render/text/text_core.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Render::TreeText::NodeData * Scaleform::ConstructAlt<Scaleform::Render::TreeText::NodeData, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData>>(void *, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData> const &);
template Scaleform::Render::TreeText::NodeData * Scaleform::ConstructAlt<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeText::NodeData>(void *, Scaleform::Render::TreeText::NodeData const &);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>>);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::EntryData::EntryType);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>>::NonlocalCloneArg(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData>::NonlocalCloneArg(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData> const &);
template Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData>::NonlocalCloneArg(Scaleform::Render::TreeText::NodeData const &);
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::Ptr(Scaleform::Ptr<Scaleform::Render::Text::DocView> const &);
template Scaleform::Ptr<Scaleform::Render::TextLayout>::Ptr(Scaleform::Ptr<Scaleform::Render::TextLayout> const &);
template Scaleform::Ptr<Scaleform::Render::TextLayout>::Ptr();
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::~ContextData_ImplMixin();
template Scaleform::Ptr<Scaleform::Render::TextLayout>::~Ptr();
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData> & Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::operator=(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Ptr<Scaleform::Render::Text::DocView> const & Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=(Scaleform::Ptr<Scaleform::Render::Text::DocView> const &);
template Scaleform::Ptr<Scaleform::Render::Text::DocView> const & Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=(Scaleform::Render::Text::DocView *);
template Scaleform::Ptr<Scaleform::Render::TextLayout> const & Scaleform::Ptr<Scaleform::Render::TextLayout>::operator=(Scaleform::Render::TextLayout &);
template Scaleform::Ptr<Scaleform::Render::TextLayout> const & Scaleform::Ptr<Scaleform::Render::TextLayout>::operator=(Scaleform::Ptr<Scaleform::Render::TextLayout> const &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TextLayout>, Scaleform::Render::TextLayout *>;
template Scaleform::Render::TreeText::NodeData const * Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData>::operator->() const;
template Scaleform::Render::TextLayout * Scaleform::Ptr<Scaleform::Render::TextLayout>::operator->() const;
template Scaleform::Render::ContextImpl::EntryData * Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::ConstructCopy(Scaleform::Render::LinearHeap &) const;
template void Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::CopyTo(void *) const;
template void Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::Destroy();
