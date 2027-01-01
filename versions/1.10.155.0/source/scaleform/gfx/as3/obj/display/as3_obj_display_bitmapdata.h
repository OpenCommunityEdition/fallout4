#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class ImageResource; class MovieDefImpl; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class BitmapData; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class BitmapData; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class BitmapData; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class BitmapFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class ColorTransform; class Matrix; class Point; class Rectangle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec { class Vector_uint; }}}}}
namespace Scaleform { namespace Render { class DrawableImage; class ImageBase; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class BitmapData; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo BitmapDataTI;
extern const Scaleform::GFx::AS3::ClassInfo BitmapDataCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class BitmapData : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_heightGet,
        mid_rectGet,
        mid_transparentGet,
        mid_widthGet,
        mid_applyFilter,
        mid_clone,
        mid_colorTransform,
        mid_compare,
        mid_copyChannel,
        mid_copyPixels,
        mid_dispose,
        mid_draw,
        mid_fillRect,
        mid_floodFill,
        mid_generateFilterRect,
        mid_getColorBoundsRect,
        mid_getPixel,
        mid_getPixel32,
        mid_getPixels,
        mid_getVector,
        mid_hitTest,
        mid_histogram,
        mid_lock,
        mid_merge,
        mid_noise,
        mid_paletteMap,
        mid_perlinNoise,
        mid_pixelDissolve,
        mid_scroll,
        mid_setPixel,
        mid_setPixel32,
        mid_setPixels,
        mid_setVector,
        mid_threshold,
        mid_unlock,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::BitmapData SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::BitmapData ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::BitmapDataTI; }
protected:
    BitmapData(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~BitmapData();
    virtual void InitInstance(bool);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::Render::Rect<long> RectangleToRect(const Scaleform::GFx::AS3::Instances::fl_geom::Rectangle &);
    Scaleform::Render::Point<long> PointToPoint(const Scaleform::GFx::AS3::Instances::fl_geom::Point &);
public:
    Scaleform::Render::DrawableImage * getDrawableImageFromBitmapData(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    Scaleform::GFx::ImageResource * GetImageResource();
    bool CreateLibraryObject(Scaleform::GFx::ImageResource *, Scaleform::GFx::MovieDefImpl *);
    long heightGet();
    void heightGet(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> rectGet();
    void rectGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &);
    bool transparentGet();
    void transparentGet(bool &);
    long widthGet();
    void widthGet(long &);
    void applyFilter(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *);
    void applyFilter(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> clone() {
        SPtr<Instances::fl_display::BitmapData> result;
        clone(result);
        return result;
    }

    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> &);
    void colorTransform(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *);
    void colorTransform(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *);
    Scaleform::GFx::AS3::Value compare(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    void compare(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    void copyChannel(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, unsigned long, unsigned long);
    void copyChannel(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, unsigned long, unsigned long);
    void copyPixels(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, bool);
    void copyPixels(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, bool);
    void dispose();
    void dispose(const Scaleform::GFx::AS3::Value &);
    void draw(Scaleform::GFx::AS3::Instances::fl::Object *, Scaleform::GFx::AS3::Instances::fl_geom::Matrix *, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, bool);
    void draw(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl::Object *, Scaleform::GFx::AS3::Instances::fl_geom::Matrix *, Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, bool);
    void fillRect(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, unsigned long);
    void fillRect(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, unsigned long);
    void floodFill(long, long, unsigned long);
    void floodFill(const Scaleform::GFx::AS3::Value &, long, long, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> generateFilterRect(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *);
    void generateFilterRect(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> getColorBoundsRect(unsigned long, unsigned long, bool);
    void getColorBoundsRect(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &, unsigned long, unsigned long, bool);
    unsigned long getPixel(long, long);
    void getPixel(unsigned long &, long, long);
    unsigned long getPixel32(long, long);
    void getPixel32(unsigned long &, long, long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> getPixels(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void getPixels(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint> getVector(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void getVector(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint> &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    bool hitTest(Scaleform::GFx::AS3::Instances::fl_geom::Point *, unsigned long, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *, unsigned long);
    void hitTest(bool &, Scaleform::GFx::AS3::Instances::fl_geom::Point *, unsigned long, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> histogram(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void histogram(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void lock();
    void lock(const Scaleform::GFx::AS3::Value &);
    void merge(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void noise(long, unsigned long, unsigned long, unsigned long, bool);
    void noise(const Scaleform::GFx::AS3::Value &, long, unsigned long, unsigned long, unsigned long, bool);
    void paletteMap(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void perlinNoise(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    long pixelDissolve(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, long, long, unsigned long);
    void pixelDissolve(long &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_geom::Point *, long, long, unsigned long);
    void scroll(long, long);
    void scroll(const Scaleform::GFx::AS3::Value &, long, long);
    void setPixel(long, long, unsigned long);
    void setPixel(const Scaleform::GFx::AS3::Value &, long, long, unsigned long);
    void setPixel32(long, long, unsigned long);
    void setPixel32(const Scaleform::GFx::AS3::Value &, long, long, unsigned long);
    void setPixels(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *);
    void setPixels(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *);
    void setVector(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint *);
    void setVector(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *, Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint *);
    void threshold(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void unlock(Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void unlock(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    Scaleform::Ptr<Scaleform::GFx::ImageResource> pImageResource;  // 0x40
    Scaleform::Ptr<Scaleform::Render::ImageBase> pImage;  // 0x48
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pDefImpl;  // 0x50
    unsigned int Width;  // 0x58
    unsigned int Height;  // 0x5c
    bool Transparent;  // 0x60
    Scaleform::Render::Color ClearColor;  // 0x64
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class BitmapData : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::BitmapData InstanceType;
    BitmapData(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[35];
    static const Scaleform::GFx::AS3::TypeInfo * tit[136];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[15];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class BitmapData : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::BitmapData InstanceType;
    BitmapData(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
