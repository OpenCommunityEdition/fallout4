#pragma once
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace Render { class Texture; class TextureCache; }}

namespace Scaleform {

namespace Render {

class TextureCache : public Scaleform::RefCountBase<Scaleform::Render::TextureCache, 72> {
public:
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void TextureCreation(Scaleform::Render::Texture *) = 0;
    virtual void TextureDestroyed(Scaleform::Render::Texture *) = 0;
    virtual void TextureReference(Scaleform::Render::Texture *) = 0;
    virtual void TextureEvicted(Scaleform::Render::Texture *);
    virtual void PerformEvictionCheck() = 0;
    virtual ~TextureCache();
};

}  // namespace Render

}  // namespace Scaleform
