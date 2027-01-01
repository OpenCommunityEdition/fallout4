#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { class MovieDefImpl; class ResourceBinding; class ShapeBaseCharacterDef; }}
namespace Scaleform { namespace Render { class ShapeDataInterface; class ShapeMeshProvider; class TreeNode; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

class PathAllocator : public Scaleform::NewOverrideBase<258> {
public:
    struct Page {
        const unsigned char * GetBufferPtr(unsigned int) const;
        const unsigned char * GetBufferPtr() const;
        unsigned char * GetBufferPtr(unsigned int);
        unsigned char * GetBufferPtr();
        Scaleform::GFx::PathAllocator::Page * pNext;  // 0x0
        unsigned long PageSize;  // 0x8
    };
    PathAllocator(unsigned int);
    ~PathAllocator();
    void Clear();
    unsigned char * AllocPath(unsigned int, unsigned int, unsigned int);
    unsigned char * AllocRawPath(unsigned long);
    unsigned char * AllocMemoryBlock(unsigned long, unsigned long);
    bool ReallocLastBlock(unsigned char *, unsigned long, unsigned long);
    void SetDefaultPageSize(unsigned int);
    static unsigned short GetPageOffset(const void *, const unsigned char *);
    unsigned short GetPageOffset(const unsigned char *) const;
    static const void * GetPagePtr(const unsigned char *, unsigned short);
    static bool IsInPage(const void *, const unsigned char *);
    static const void * GetNextPage(const void *, const unsigned char **);
private:
    Scaleform::GFx::PathAllocator::Page * pFirstPage;  // 0x0
    Scaleform::GFx::PathAllocator::Page * pLastPage;  // 0x8
    unsigned short FreeBytes;  // 0x10
    unsigned short DefaultPageSize;  // 0x12
};

class ShapeBaseCharacterDef : public Scaleform::GFx::CharacterDef {
public:
    virtual unsigned long ComputeGeometryHash() const = 0;
    virtual bool IsEqualGeometry(const Scaleform::GFx::ShapeBaseCharacterDef &) const = 0;
    virtual Scaleform::Render::ShapeDataInterface * GetShape() = 0;
    virtual Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider> BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &) const;
    virtual bool NeedsResolving() const { return false; }
    ShapeBaseCharacterDef();
    virtual ~ShapeBaseCharacterDef();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::Shape; }
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float) const = 0;
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal(float) const = 0;
    virtual unsigned int GetResourceTypeCode() const { return 0x8500; }
    Scaleform::Ptr<Scaleform::Render::TreeNode> CreateTreeShape(Scaleform::Render::ContextImpl::Context &, Scaleform::GFx::MovieDefImpl *) const;
protected:
    Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider> pShapeMeshProvider;  // 0x20
};

}  // namespace GFx

}  // namespace Scaleform
