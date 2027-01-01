#pragma once
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace GFx { class FileOpener; class GFxMovieDataDefFileKeyData; class GFxMovieDefImplKey; class ImageCreator; class MovieDataDef; class MovieDefBindStates; }}

namespace Scaleform {

namespace GFx {

class GFxMovieDataDefFileKeyData : public Scaleform::RefCountBase<Scaleform::GFx::GFxMovieDataDefFileKeyData, 2> {
public:
    GFxMovieDataDefFileKeyData(const char *, __int64, Scaleform::GFx::FileOpener *, Scaleform::GFx::ImageCreator *);
    bool operator==(Scaleform::GFx::GFxMovieDataDefFileKeyData &) const;
    bool operator!=(Scaleform::GFx::GFxMovieDataDefFileKeyData &) const;
    unsigned __int64 GetHashCode() const;
private:
    Scaleform::String FileName;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::FileOpener> pFileOpener;  // 0x18
    __int64 ModifyTime;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::ImageCreator> pImageCreator;  // 0x28
};

class GFxMovieDataDefFileKeyInterface : public Scaleform::GFx::ResourceKey::KeyInterface {
public:
    typedef void * KeyHandle;
    virtual void AddRef(void *);
    virtual void Release(void *);
    virtual Scaleform::GFx::ResourceKey::KeyType GetKeyType(void *) const;
    virtual unsigned __int64 GetHashCode(void *) const;
    virtual bool KeyEquals(void *, const Scaleform::GFx::ResourceKey &);
    virtual const char * GetFileURL(void *) const;
};

class GFxMovieDefImplKey : public Scaleform::RefCountBase<Scaleform::GFx::GFxMovieDefImplKey, 2> {
public:
    GFxMovieDefImplKey(Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefBindStates *);
    unsigned __int64 GetHashCode() const;
    bool operator==(Scaleform::GFx::GFxMovieDefImplKey &) const;
    bool operator!=(Scaleform::GFx::GFxMovieDefImplKey &) const;
private:
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef> pDataDef;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates> pBindStates;  // 0x18
};

class GFxMovieDefImplKeyInterface : public Scaleform::GFx::ResourceKey::KeyInterface {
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
