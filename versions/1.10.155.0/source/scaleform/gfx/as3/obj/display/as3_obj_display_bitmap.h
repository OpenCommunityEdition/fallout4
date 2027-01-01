#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_avmbitmap.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObject; class ImageResource; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AvmBitmap; class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class Bitmap; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class Bitmap; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class Bitmap; class BitmapData; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class Bitmap; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo BitmapTI;
extern const Scaleform::GFx::AS3::ClassInfo BitmapCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class Bitmap : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObject {
public:
    enum PixelSnappingType {
        Never,
        Always,
        Auto,
    };
    enum MethodID {
        mid_bitmapDataGet,
        mid_bitmapDataSet,
        mid_pixelSnappingGet,
        mid_pixelSnappingSet,
        mid_smoothingGet,
        mid_smoothingSet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::Bitmap SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::Bitmap ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::BitmapTI; }
protected:
    Bitmap(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void InitInstance(bool);
    virtual Scaleform::GFx::DisplayObject * CreateStageObject();
    Scaleform::GFx::AS3::Instances::fl_display::Bitmap::PixelSnappingType String2PixelSnapping(const char *);
public:
    Scaleform::GFx::AS3::Instances::fl_display::BitmapData * GetBitmapData() const { return pBitmapData; }
    void SetBitmapData(Scaleform::GFx::AS3::Instances::fl_display::BitmapData * pbitmapData) { bitmapDataSet(Value(), pbitmapData); }
    void NotifyBitmapDataChanged();
    Scaleform::GFx::ImageResource * GetImageResource() const;
    bool IsSmoothed() const;
    Scaleform::GFx::AS3::AvmBitmap * GetAvmBitmap() const { return static_cast<AvmBitmap *>(pDispObj.GetPtr()); }
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> bitmapDataGet();
    void bitmapDataGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> &);
    void bitmapDataSet(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    void bitmapDataSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    Scaleform::GFx::ASString pixelSnappingGet();
    void pixelSnappingGet(Scaleform::GFx::ASString &);
    void pixelSnappingSet(const Scaleform::GFx::ASString &);
    void pixelSnappingSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool smoothingGet();
    void smoothingGet(bool &);
    void smoothingSet(bool);
    void smoothingSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> pBitmapData;  // 0x70
    Scaleform::GFx::AS3::Instances::fl_display::Bitmap::PixelSnappingType PixelSnapping;  // 0x78
    bool Smoothing;  // 0x7c
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class Bitmap : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::Bitmap InstanceType;
    Bitmap(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Bitmap> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Bitmap> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[9];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class Bitmap : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::Bitmap InstanceType;
    Bitmap(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
