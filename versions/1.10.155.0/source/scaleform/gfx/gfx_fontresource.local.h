#pragma once
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace GFx { class FontProvider; class GFxSystemFontResourceKey; class ResourceBinding; }}
namespace Scaleform { namespace Render { struct TextureGlyph; }}

namespace Scaleform {

namespace GFx {

namespace `anonymous-namespace' {

struct Range {
    unsigned short start;  // 0x0
    unsigned short end;  // 0x2
};

struct RangeLess {
    bool operator()(const Scaleform::GFx::`anonymous-namespace'::Range &, const Scaleform::GFx::`anonymous-namespace'::Range &) const;
};

}  // namespace `anonymous-namespace'

struct Normalizer {
    Normalizer(unsigned int);
    unsigned int NominalSize;  // 0x0
};

struct TextureGlyphBinder : public Scaleform::GFx::TextureGlyphData::TextureGlyphVisitor {
    TextureGlyphBinder(Scaleform::GFx::ResourceBinding *);
    virtual void Visit(unsigned int, Scaleform::Render::TextureGlyph *);
    Scaleform::GFx::ResourceBinding * ResBinding;  // 0x8
};

class GFxSystemFontResourceKey : public Scaleform::RefCountBase<Scaleform::GFx::GFxSystemFontResourceKey, 261> {
public:
    GFxSystemFontResourceKey(const char *, unsigned int, Scaleform::GFx::FontProvider *);
    bool operator==(Scaleform::GFx::GFxSystemFontResourceKey &) const;
    unsigned __int64 GetHashCode() const;
private:
    Scaleform::Ptr<Scaleform::GFx::FontProvider> pFontProvider;  // 0x10
    Scaleform::String FontName;  // 0x18
    unsigned int CreateFontFlags;  // 0x20
};

class GFxSystemFontResourceKeyInterface : public Scaleform::GFx::ResourceKey::KeyInterface {
public:
    typedef void * KeyHandle;
    virtual void AddRef(void *);
    virtual void Release(void *);
    virtual Scaleform::GFx::ResourceKey::KeyType GetKeyType(void *) const;
    virtual unsigned __int64 GetHashCode(void *) const;
    virtual bool KeyEquals(void *, const Scaleform::GFx::ResourceKey &);
};

}  // namespace GFx

}  // namespace Scaleform
