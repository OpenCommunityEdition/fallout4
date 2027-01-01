#pragma once
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_rectpacker.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedNodeEntry; template <class T> class FixedSizeHash; }
namespace Scaleform { namespace GFx { class ImageCreator; class ImagePackParams; class ImagePacker; class ImageResource; class Resource; class ResourceId; struct ResourceDataNode; }}
namespace Scaleform { namespace Render { class ImageBase; class RawImage; struct ImagePlane; }}

namespace Scaleform {

namespace GFx {

class ImagePacker : public Scaleform::RefCountBaseNTS<Scaleform::GFx::ImagePacker, 2> {
public:
    virtual void SetBindData(Scaleform::GFx::MovieDefImpl::BindTaskData *) = 0;
    virtual void AddImageFromResource(Scaleform::GFx::ImageResource *, const char *) = 0;
    virtual void AddResource(Scaleform::GFx::ResourceDataNode *, Scaleform::GFx::ImageResource *) = 0;
    virtual Scaleform::GFx::ResourceDataNode * GetResourceDataNode(Scaleform::GFx::Resource *) = 0;
    virtual void Finish() = 0;
};

class ImagePackerImpl : public Scaleform::GFx::ImagePacker {
public:
    struct InputImage {
        Scaleform::GFx::ResourceDataNode * pResNode;  // 0x0
        Scaleform::Render::ImageBase * pImage;  // 0x8
        Scaleform::Ptr<Scaleform::Render::RawImage> pRawImage;  // 0x10
    };
private:
    void CopyImage(Scaleform::Render::ImageFormat, Scaleform::Render::ImagePlane *, const Scaleform::Render::ImagePlane *, Scaleform::Render::RectPacker::RectType);
public:
    ImagePackerImpl(const Scaleform::GFx::ImagePackParams *, Scaleform::GFx::ResourceId *, Scaleform::GFx::ImageCreator *, Scaleform::GFx::ImageCreateInfo *);
    virtual void SetBindData(Scaleform::GFx::MovieDefImpl::BindTaskData *);
    virtual void AddImageFromResource(Scaleform::GFx::ImageResource *, const char *);
    virtual void AddResource(Scaleform::GFx::ResourceDataNode *, Scaleform::GFx::ImageResource *);
    virtual Scaleform::GFx::ResourceDataNode * GetResourceDataNode(Scaleform::GFx::Resource *);
    virtual void Finish();
private:
    Scaleform::HashLH<Scaleform::GFx::Resource *, Scaleform::GFx::ResourceDataNode *, Scaleform::FixedSizeHash<Scaleform::GFx::Resource *>, 2, Scaleform::HashNode<Scaleform::GFx::Resource *, Scaleform::GFx::ResourceDataNode *, Scaleform::FixedSizeHash<Scaleform::GFx::Resource *> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::Resource *, Scaleform::GFx::ResourceDataNode *, Scaleform::FixedSizeHash<Scaleform::GFx::Resource *> >, Scaleform::HashNode<Scaleform::GFx::Resource *, Scaleform::GFx::ResourceDataNode *, Scaleform::FixedSizeHash<Scaleform::GFx::Resource *> >::NodeHashF> > InputResources;  // 0x10
    Scaleform::ArrayLH<Scaleform::GFx::ImagePackerImpl::InputImage, 2, Scaleform::ArrayDefaultPolicy> InputImages;  // 0x18
    const Scaleform::GFx::ImagePackParams * pImpl;  // 0x30
    Scaleform::GFx::ResourceId * pIdGen;  // 0x38
    Scaleform::Render::RectPacker Packer;  // 0x40
    Scaleform::GFx::ImageCreator * pImageCreator;  // 0x120
    Scaleform::GFx::ImageCreateInfo mImageCreateInfo;  // 0x128
    Scaleform::GFx::MovieDefImpl::BindTaskData * pBindData;  // 0x160
};

}  // namespace GFx

}  // namespace Scaleform
