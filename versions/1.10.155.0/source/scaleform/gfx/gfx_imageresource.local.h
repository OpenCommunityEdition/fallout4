#pragma once
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace GFx { class FileOpener; class ImageCreator; class ImageFileInfoKeyData; struct ImageFileInfo; }}

namespace Scaleform {

namespace GFx {

class ImageFileInfoKeyData : public Scaleform::RefCountBase<Scaleform::GFx::ImageFileInfoKeyData, 2> {
public:
    ImageFileInfoKeyData(Scaleform::GFx::ImageFileInfo *, Scaleform::GFx::FileOpener *, Scaleform::GFx::ImageCreator *, Scaleform::MemoryHeap *);
    bool operator==(Scaleform::GFx::ImageFileInfoKeyData &) const;
    bool operator!=(Scaleform::GFx::ImageFileInfoKeyData &) const;
    unsigned __int64 GetHashCode() const;
private:
    Scaleform::Ptr<Scaleform::GFx::FileOpener> pFileOpener;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::ImageCreator> pImageCreator;  // 0x18
    Scaleform::MemoryHeap * pImageHeap;  // 0x20
public:
    Scaleform::Ptr<Scaleform::GFx::ImageFileInfo> pFileInfo;  // 0x28
};

class ImageFileKeyInterface : public Scaleform::GFx::ResourceKey::KeyInterface {
public:
    typedef void * KeyHandle;
    virtual void AddRef(void *);
    virtual void Release(void *);
    virtual Scaleform::GFx::ResourceKey::KeyType GetKeyType(void *) const;
    virtual unsigned __int64 GetHashCode(void *) const;
    virtual bool KeyEquals(void *, const Scaleform::GFx::ResourceKey &);
    virtual const char * GetFileURL(void *) const;
};

}  // namespace GFx

}  // namespace Scaleform
