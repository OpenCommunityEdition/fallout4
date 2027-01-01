// The inline functions and templates of headers that the original's compiler wrote out for GFx_StaticText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace Scaleform { namespace GFx { class __declspec(dllexport) StaticTextRecordList; } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) HighlighterRangeIterator; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StaticTextCharacter; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StaticTextDef; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Font; } }
namespace Scaleform { namespace Render { namespace Text { class __declspec(dllexport) LineBuffer; } } }
namespace Scaleform { namespace Render { namespace Text { struct __declspec(dllexport) LineBufferGeometry; } } }
#endif

#ifdef BETAVERSION
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_statictext.h"
#include "scaleform/gfx/gfx_textfielddef.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_math2d.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_twips.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template int Scaleform::Render::RoundTwips<float>(float);
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord *, 258, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::Ptr(Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter> const &);
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::Ptr(Scaleform::GFx::StaticTextDef &);
template Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::Ptr(Scaleform::GFx::StaticTextDef *);
template Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord *, 258, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::~ArrayStaticBuffPOD();
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter> const & Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter>::operator=(Scaleform::GFx::StaticTextCharacter *);
template Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource> & Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource>::operator=(Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource> const &);
template Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::operator Scaleform::GFx::StaticTextDef *() const;
template Scaleform::GFx::StaticTextDef * Scaleform::Ptr<Scaleform::GFx::StaticTextDef>::operator->() const;
template Scaleform::Render::Point<float> const & Scaleform::Render::Point<float>::operator-=(Scaleform::Render::Point<float> const &);
template void Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::Clear();
template void Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::Clear();
template struct Emit<Scaleform::Render::Text::Highlighter & (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)(), &Scaleform::GFx::StaticTextCharacter::HighlightDesc::GetManager>;
template float Scaleform::Render::Matrix2x4<float>::GetRotation() const;
template struct Emit<bool (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)() const, &Scaleform::GFx::StaticTextCharacter::HighlightDesc::IsValid>;
template struct Emit<void (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)(const Scaleform::Render::Color &), &Scaleform::GFx::StaticTextCharacter::HighlightDesc::SetSelectColor>;
template struct Emit<void (Scaleform::GFx::StaticTextCharacter::HighlightDesc::*)(), &Scaleform::GFx::StaticTextCharacter::HighlightDesc::Validate>;
template float Scaleform::Render::Matrix2x4<float>::_atan2(float, float);
#endif
