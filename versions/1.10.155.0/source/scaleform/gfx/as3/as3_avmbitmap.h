#pragma once
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; class String; struct MemAddressStub; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class CharacterDef; class ImageResource; class InteractiveObject; class MovieDefImpl; class ResourceId; struct CharacterCreateInfo; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AvmBitmap; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class Bitmap; class BitmapData; }}}}}
namespace Scaleform { namespace Render { class TreeNode; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmBitmap : public Scaleform::GFx::DisplayObject, public Scaleform::GFx::AS3::AvmDisplayObj {
    Scaleform::GFx::AS3::AvmBitmap * GetThis() { return this; }
public:
    AvmBitmap(Scaleform::GFx::ASMovieRootBase *, const Scaleform::GFx::CharacterCreateInfo &, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~AvmBitmap();
    virtual unsigned int CreateASInstance(bool);
    virtual const char * GetDefaultASClassName() const { return "flash.display.Bitmap"; }
    virtual Scaleform::String & GetASClassName(Scaleform::String *) const;
    virtual Scaleform::GFx::MovieDefImpl * GetResourceMovieDef() const;
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return 0; }
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const;
    virtual void ForceShutdown();
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> &, Scaleform::GFx::DisplayObjectBase::TopMostDescr *);
    void SetResourceMovieDef(Scaleform::GFx::MovieDefImpl *);
    Scaleform::GFx::AS3::Instances::fl_display::Bitmap * GetAS3Bitmap() const;
    Scaleform::GFx::AS3::Instances::fl_display::BitmapData * GetBitmapData() const;
    void SetImage(Scaleform::GFx::ImageResource *);
    Scaleform::Render::TreeNode * RecreateRenderNode() const;
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
protected:
    virtual Scaleform::Ptr<Scaleform::Render::TreeNode> CreateRenderNode(Scaleform::Render::ContextImpl::Context &) const;
    bool CreateBitmapShape() const;
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pDefImpl;  // 0xc8
    Scaleform::Ptr<Scaleform::GFx::ImageResource> pImage;  // 0xd0
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
