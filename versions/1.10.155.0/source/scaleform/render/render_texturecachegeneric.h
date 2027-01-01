#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_texturecache.h"

namespace Scaleform { template <class T, class U> class HashsetCachedNodeEntry; template <class T> class FixedSizeHash; }
namespace Scaleform { namespace Render { class Texture; }}

namespace Scaleform {

namespace Render {

class TextureCacheGeneric : public Scaleform::Render::TextureCache {
public:
    enum TrackingMethod {
        TrackingMethod_All,
        TrackingMethod_OnlyEvictable,
        TrackingMethod_Count,
    };
    enum DefaultLimitSizes {
        DefaultLimitSize = 0x800000,
    };
    struct TextureReferenceNode : public Scaleform::ListNode<Scaleform::Render::TextureCacheGeneric::TextureReferenceNode>, public Scaleform::NewOverrideBase<72> {
        TextureReferenceNode(Scaleform::Render::Texture *, unsigned __int64, bool);
        bool Evictable;  // 0x10
        Scaleform::Render::Texture * pTexture;  // 0x18
        unsigned __int64 LastFrameReference;  // 0x20
    };
    typedef Scaleform::List<Scaleform::Render::TextureCacheGeneric::TextureReferenceNode, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode> ReferenceListType;
    typedef Scaleform::HashLH<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *>, 2, Scaleform::HashNode<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *> >, Scaleform::HashNode<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *> >::NodeHashF> > UsageHashType;
    virtual void SetLimitSize(unsigned __int64);
    virtual unsigned __int64 GetLimitSize() const;
    virtual unsigned __int64 GetUsageSize() const;
    virtual unsigned __int64 GetCurrentFrame() const;
    virtual bool CanEvictTexture(Scaleform::Render::Texture *) const;
    TextureCacheGeneric(unsigned __int64, Scaleform::Render::TextureCacheGeneric::TrackingMethod);
    virtual ~TextureCacheGeneric();
    virtual void EndFrame();
    Scaleform::Render::TextureCacheGeneric::TrackingMethod GetTrackingMethod() const;
    virtual void TextureCreation(Scaleform::Render::Texture *);
    virtual void TextureDestroyed(Scaleform::Render::Texture *);
    virtual void TextureReference(Scaleform::Render::Texture *);
    virtual void TextureEvicted(Scaleform::Render::Texture *);
    virtual void PerformEvictionCheck();
    static const unsigned int Megabyte;
protected:
    unsigned __int64 CurrentFrame;  // 0x10
    unsigned __int64 EvictionMemoryLimit;  // 0x18
    unsigned __int64 CurrentMemoryUsage;  // 0x20
    Scaleform::HashLH<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *>, 2, Scaleform::HashNode<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *> >, Scaleform::HashNode<Scaleform::Render::Texture *, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode *, Scaleform::FixedSizeHash<Scaleform::Render::Texture *> >::NodeHashF> > TextureUsageHash;  // 0x28
    Scaleform::List<Scaleform::Render::TextureCacheGeneric::TextureReferenceNode, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode> TextureEvictionList;  // 0x30
    Scaleform::List<Scaleform::Render::TextureCacheGeneric::TextureReferenceNode, Scaleform::Render::TextureCacheGeneric::TextureReferenceNode> TextureTrackedList;  // 0x40
    Scaleform::Render::TextureCacheGeneric::TrackingMethod TextureTrackingMethod;  // 0x50
};

}  // namespace Render

}  // namespace Scaleform
