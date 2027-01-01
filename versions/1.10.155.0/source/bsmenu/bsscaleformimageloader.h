#pragma once
#include "bscore/bsthashmap.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/kernel/sf_refcount.h"

class BSScaleformExternalTexture;
class NiTexture;
template <class T, class U> struct BSTDefaultScatterTable;
namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class ImageCreateInfo; }}
namespace Scaleform { namespace Render { class Image; class ImageSource; class Texture; class TextureManager; }}

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator {
public:
    class TextureEntry {
    public:
        TextureEntry();
        ~TextureEntry();
        Scaleform::Ptr<Scaleform::Render::Texture> spScaleformTexture;  // 0x0
        NiTexture * pGamebryoTexture;  // 0x8
        unsigned int uiUseCount;  // 0x10
    };
    typedef BSTHashMap<unsigned int, BSScaleformImageLoader::TextureEntry, BSTDefaultScatterTable> MapType;
    BSScaleformImageLoader(Scaleform::Render::TextureManager * apTextureManager);
    virtual ~BSScaleformImageLoader();
    virtual Scaleform::Render::Image * LoadProtocolImage(const Scaleform::GFx::ImageCreateInfo & info, const Scaleform::String & url);
    virtual Scaleform::Render::Image * CreateImage(const Scaleform::GFx::ImageCreateInfo & info, Scaleform::Render::ImageSource * source);
    bool AddTexture(BSScaleformExternalTexture & arTexture);
    void RemoveTexture(BSScaleformExternalTexture & arTexture);
private:
    BSTHashMap<unsigned int, BSScaleformImageLoader::TextureEntry, BSTDefaultScatterTable> TextureDataMap;  // 0x20
};
