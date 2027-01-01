// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) DocView; } } }
#ifdef BETAVERSION
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) TextFormat; } } }
#endif

#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/text/text_docview.h"
#ifdef BETAVERSION
#include "scaleform/render/text/text_core.h"
#endif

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
