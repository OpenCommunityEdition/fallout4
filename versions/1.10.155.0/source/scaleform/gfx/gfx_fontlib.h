#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class String; template <class T, class U, class V, class W, class X> class HashSet; template <class T, class U> class HashsetCachedEntry; template <class T, class U> class StringHash; template <class T, int U> struct AllocatorGH; template <class T> class FixedSizeHash; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class FontLibImpl; class FontResource; class MovieDef; class ResourceWeakLib; class StateBag; }}
namespace Scaleform { namespace Render { class Font; }}

namespace Scaleform {

namespace GFx {

class FontLib : public Scaleform::GFx::State {
public:
    class FontResult {
        void SetResult(Scaleform::GFx::MovieDef *, Scaleform::GFx::FontResource *);
    public:
        FontResult() : pMovieDef(0), pFontResource(0) {}
        ~FontResult();
        Scaleform::GFx::MovieDef * GetMovieDef() const { return pMovieDef; }
        Scaleform::GFx::FontResource * GetFontResource() const { return pFontResource; }
    private:
        Scaleform::GFx::MovieDef * pMovieDef;  // 0x0
        Scaleform::GFx::FontResource * pFontResource;  // 0x8
    };
    virtual bool FindFont(Scaleform::GFx::FontLib::FontResult *, const char *, unsigned int, Scaleform::GFx::MovieDef *, Scaleform::GFx::StateBag *, Scaleform::GFx::ResourceWeakLib *);
    FontLib();
    virtual ~FontLib();
    void AddFontsFrom(Scaleform::GFx::MovieDef *, bool);
    bool AreAllMoviesLoaded() const;
    void LoadFontNames(Scaleform::StringHash<Scaleform::String, Scaleform::AllocatorGH<Scaleform::String, 2> > &);
    void LoadFonts(Scaleform::HashSet<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font> >, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font> >, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font> > > > &);
private:
    Scaleform::GFx::FontLibImpl * pImpl;  // 0x18
};

class DefaultFontLibNameState : public Scaleform::GFx::State {
public:
    DefaultFontLibNameState() : Scaleform::GFx::State(Scaleform::GFx::State::State_DefaultFontLibName) {}
    virtual ~DefaultFontLibNameState() {}
    void SetName(const char * pname) { Name = pname; }
    const Scaleform::StringLH & GetName() const { return Name; }
private:
    Scaleform::StringLH Name;  // 0x18
};

}  // namespace GFx

}  // namespace Scaleform
