// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treetext.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_fontmanager.h"

template Scaleform::Render::TreeText::NodeData * Scaleform::ConstructAlt<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeText::NodeData>(void *, Scaleform::Render::TreeText::NodeData const &);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Ptr<Scaleform::Render::Text::DocView>::Ptr(Scaleform::Ptr<Scaleform::Render::Text::DocView> const &);
template Scaleform::Ptr<Scaleform::Render::TextLayout>::Ptr(Scaleform::Ptr<Scaleform::Render::TextLayout> const &);
template Scaleform::Ptr<Scaleform::Render::TextLayout>::Ptr();
template Scaleform::Ptr<Scaleform::Render::TextLayout>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Text::DocView> const & Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=(Scaleform::Ptr<Scaleform::Render::Text::DocView> const &);
template Scaleform::Ptr<Scaleform::Render::Text::DocView> const & Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=(Scaleform::Render::Text::DocView *);
template Scaleform::Ptr<Scaleform::Render::TextLayout> const & Scaleform::Ptr<Scaleform::Render::TextLayout>::operator=(Scaleform::Render::TextLayout &);
template Scaleform::Ptr<Scaleform::Render::TextLayout> const & Scaleform::Ptr<Scaleform::Render::TextLayout>::operator=(Scaleform::Ptr<Scaleform::Render::TextLayout> const &);
template Scaleform::Ptr<Scaleform::Render::TextLayout>::operator Scaleform::Render::TextLayout *() const;
template Scaleform::Render::TextLayout * Scaleform::Ptr<Scaleform::Render::TextLayout>::operator->() const;
