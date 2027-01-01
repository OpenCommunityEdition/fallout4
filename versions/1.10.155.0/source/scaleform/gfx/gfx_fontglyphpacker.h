#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_rasterizer.h"
#include "scaleform/render/render_rectpacker.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class Log; class MemoryHeap; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V> class Array; }
namespace Scaleform { namespace GFx { class FontGlyphPacker; class FontResource; class ImageCreator; class ResourceId; }}
namespace Scaleform { namespace Render { class RawImage; class ShapeDataInterface; }}

namespace Scaleform {

namespace GFx {

bool IsEqualGeometry(const Render::ShapeDataInterface &a, const Render::ShapeDataInterface &b);

class FontGlyphPacker : public Scaleform::RefCountBaseNTS<Scaleform::GFx::FontGlyphPacker, 2> {
public:
    struct GlyphInfo {
        Scaleform::GFx::FontResource * pFont;  // 0x0
        unsigned int GlyphIndex;  // 0x8
        unsigned int GlyphReuse;  // 0xc
        unsigned int TextureIdx;  // 0x10
        Scaleform::Render::Rect<float> Bounds;  // 0x20
        Scaleform::Render::Point<float> Origin;  // 0x30
    };
    struct GlyphGeometryKey {
        GlyphGeometryKey(const Scaleform::GFx::FontResource *apFontResource, const Scaleform::Render::ShapeDataInterface *apShapeDataInterface, unsigned long aiValue) :
            pFont(apFontResource),
            pShape(apShapeDataInterface),
            Hash(aiValue) {
        }
        GlyphGeometryKey() : pFont(0), pShape(0), Hash(0) {}
        unsigned __int64 operator()(const Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey & key) const {
            return (reinterpret_cast<UPInt>(key.pFont) >> 6) ^ reinterpret_cast<UPInt>(key.pFont) ^ key.Hash;
        }

        bool operator==(const Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey & key) const {
            return pFont == key.pFont && GFx::IsEqualGeometry(*pShape, *key.pShape);
        }

        const Scaleform::GFx::FontResource * pFont;  // 0x0
        const Scaleform::Render::ShapeDataInterface * pShape;  // 0x8
        unsigned long Hash;  // 0x10
    };
    typedef Scaleform::HashLH<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, 2, Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>, Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>::NodeHashF> > GlyphGeometryHashType;
private:
    FontGlyphPacker(const Scaleform::GFx::FontGlyphPacker &);
public:
    FontGlyphPacker(Scaleform::GFx::FontPackParams *, Scaleform::GFx::ImageCreator *, Scaleform::Log *, Scaleform::GFx::ResourceId *, Scaleform::MemoryHeap *, bool);
    virtual ~FontGlyphPacker();
    void GenerateFontBitmaps(const Scaleform::Array<Scaleform::GFx::FontResource *, 2, Scaleform::ArrayDefaultPolicy> &);
private:
    const Scaleform::GFx::FontGlyphPacker & operator=(const Scaleform::GFx::FontGlyphPacker &);
    void generateGlyphInfo(Scaleform::Array<Scaleform::GFx::FontGlyphPacker::GlyphInfo, 2, Scaleform::ArrayDefaultPolicy> *, Scaleform::GFx::FontResource *);
    unsigned int packGlyphRects(Scaleform::Array<Scaleform::GFx::FontGlyphPacker::GlyphInfo, 2, Scaleform::ArrayDefaultPolicy> *);
    unsigned int packGlyphRects(Scaleform::Array<Scaleform::GFx::FontGlyphPacker::GlyphInfo, 2, Scaleform::ArrayDefaultPolicy> *, unsigned int, unsigned int, unsigned int);
    void rasterizeGlyph(Scaleform::Render::RawImage *, Scaleform::GFx::FontGlyphPacker::GlyphInfo *);
    void generateTextures(Scaleform::Array<Scaleform::GFx::FontGlyphPacker::GlyphInfo, 2, Scaleform::ArrayDefaultPolicy> *, unsigned int);
    Scaleform::GFx::FontPackParams * pFontPackParams;  // 0x10
    Scaleform::GFx::FontPackParams::TextureConfig PackTextureConfig;  // 0x18
    Scaleform::GFx::ResourceId * pTextureIdGen;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::ImageCreator> pImageCreator;  // 0x30
    Scaleform::Ptr<Scaleform::Log> pLog;  // 0x38
    Scaleform::MemoryHeap * pFontHeap;  // 0x40
    Scaleform::Render::RectPacker Packer;  // 0x48
    Scaleform::Render::Rasterizer Ras;  // 0x128
    Scaleform::HashLH<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, 2, Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>, Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey, unsigned int, Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>::NodeHashF> > GlyphGeometryHash;  // 0x3f8
    bool ThreadedLoading;  // 0x400
};

}  // namespace GFx

}  // namespace Scaleform
