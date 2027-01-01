#pragma once
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace GFx { class FileOpener; class ImageCreator; class ImageResource; class ResourceId; struct ImageFileInfo; struct SubImageResourceInfo; }}
namespace Scaleform { namespace Render { class Image; class ImageBase; class ImageSource; }}

namespace Scaleform {

namespace GFx {

struct ImageFileInfo : public Scaleform::GFx::ResourceFileInfo {
    ImageFileInfo(const Scaleform::GFx::ImageFileInfo & src) : ResourceFileInfo(src) {
        TargetWidth = src.TargetWidth;
        TargetHeight = src.TargetHeight;
        Use = src.Use;
    }

    ImageFileInfo() {
        TargetWidth = 0;
        TargetHeight = 0;
        Use = Resource::Use_Bitmap;
    }

    unsigned short TargetWidth;  // 0x28
    unsigned short TargetHeight;  // 0x2a
    Scaleform::GFx::Resource::ResourceUse Use;  // 0x2c
    Scaleform::String ExportName;  // 0x30
};

class ImageResource : public Scaleform::GFx::Resource {
public:
    class ImageDelegate : public Scaleform::Render::ImageDelegate {
        Scaleform::GFx::ImageResource * GetImageResource();
    public:
        virtual void AddRef();
        virtual void Release();
    };
    virtual Scaleform::GFx::ResourceId GetBaseImageId() { return ResourceId(0); }
    virtual Scaleform::GFx::Resource::ResourceUse GetImageUse() { return UseType; }
    ImageResource(Scaleform::Render::Image * pimage, const Scaleform::GFx::ResourceKey & key, Scaleform::GFx::Resource::ResourceUse use) : pImage(NULL), UseType(use) {
        
            SetImage(pimage);
            Key = key;
        
    }

    ImageResource(Scaleform::Render::Image * pimage, Scaleform::GFx::Resource::ResourceUse use) : pImage(NULL), UseType(use) {
        SetImage(pimage);
    }

    ImageResource(Scaleform::Render::ImageSource * pimage, Scaleform::GFx::Resource::ResourceUse use) : pImage(NULL), UseType(use) {
        SetImageSource(pimage);
    }

    ImageResource(Scaleform::Render::ImageBase * pimage, Scaleform::GFx::Resource::ResourceUse use) : pImage(NULL), UseType(use) {
        
            if (pimage) {
                if (pimage->GetImageType() != Render::ImageBase::Type_ImageBase)
                    SetImageSource(static_cast<Render::ImageSource *>(pimage));
                else
                    SetImage(static_cast<Render::Image *>(pimage));
            }
        
    }

    virtual ~ImageResource() {
        if (pImage && pImage != &Delegate)
            pImage->Release();
    }

    Scaleform::Render::ImageBase * GetImage() { return pImage; }
    const Scaleform::Render::ImageBase * GetImage() const { return pImage; }
    void SetImageSource(Scaleform::Render::ImageSource * psource) {
        if (pImage && pImage != &Delegate)
            pImage->Release();
        pImage = psource;
        Delegate.pImage = NULL;
        if (pImage)
            pImage->AddRef();
    }

    void SetImage(Scaleform::Render::Image * pimage) {
        if (pImage && pImage != &Delegate)
            pImage->Release();
        Delegate.pImage = pimage;
        pImage = &Delegate;
    }

    unsigned int GetWidth() const;
    unsigned int GetHeight() const;
    const char * GetFileURL() const;
    virtual Scaleform::GFx::ResourceKey GetKey() { return Scaleform::GFx::ResourceKey(Key); }
    virtual unsigned int GetResourceTypeCode() const { return MakeTypeCode(RT_Image, UseType); }
    static Scaleform::GFx::ResourceKey CreateImageFileKey(Scaleform::GFx::ImageFileInfo *, Scaleform::GFx::FileOpener *, Scaleform::GFx::ImageCreator *, Scaleform::MemoryHeap *);
protected:
    Scaleform::Render::ImageBase * pImage;  // 0x18
    Scaleform::GFx::ImageResource::ImageDelegate Delegate;  // 0x20
    Scaleform::GFx::ResourceKey Key;  // 0x50
    Scaleform::GFx::Resource::ResourceUse UseType;  // 0x60
};

struct SubImageResourceInfo : public Scaleform::RefCountBaseNTS<Scaleform::GFx::SubImageResourceInfo, 2> {
    unsigned __int64 GetHashCode() const;
    Scaleform::GFx::ResourceId ImageId;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::ImageResource> Image;  // 0x18
    Scaleform::Render::Rect<unsigned long> Rect;  // 0x20
};

class SubImageResource : public Scaleform::GFx::ImageResource {
public:
    SubImageResource(Scaleform::GFx::ImageResource * pimageRes, Scaleform::GFx::ResourceId id, const Scaleform::Render::Rect<unsigned long> & rect, Scaleform::MemoryHeap * pheap) : ImageResource(Ptr<Render::SubImage>(*SF_HEAP_AUTO_NEW(pimageRes->GetImage()) Render::SubImage(static_cast<Render::Image *>(pimageRes->GetImage()), rect)), Use_Bitmap), Rect(rect), BaseImageId(id) {
    }

    virtual Scaleform::GFx::ResourceId GetBaseImageId() { return BaseImageId; }
private:
    Scaleform::Render::Rect<unsigned long> Rect;  // 0x68
    Scaleform::GFx::ResourceId BaseImageId;  // 0x78
};

}  // namespace GFx

}  // namespace Scaleform
