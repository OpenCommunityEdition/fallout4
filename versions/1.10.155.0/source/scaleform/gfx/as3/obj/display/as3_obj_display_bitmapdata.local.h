#pragma once
#include "scaleform/render/render_drawableimage.h"

namespace Scaleform { namespace GFx { namespace AS3 { class AS3ByteArray_DIPixelProvider; class AS3Vectoruint_DIPixelProvider; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec { class Vector_uint; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AS3ByteArray_DIPixelProvider : public Scaleform::Render::DIPixelProvider {
public:
    AS3ByteArray_DIPixelProvider(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray &);
    virtual unsigned long ReadNextPixel();
    virtual void WriteNextPixel(unsigned long);
    virtual unsigned __int64 GetLength() const;
private:
    void operator=(const Scaleform::GFx::AS3::AS3ByteArray_DIPixelProvider &);
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray & PixelArray;  // 0x8
};

class AS3Vectoruint_DIPixelProvider : public Scaleform::Render::DIPixelProvider {
public:
    AS3Vectoruint_DIPixelProvider(Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint &);
    virtual unsigned long ReadNextPixel();
    virtual void WriteNextPixel(unsigned long);
    virtual unsigned __int64 GetLength() const;
private:
    void operator=(const Scaleform::GFx::AS3::AS3Vectoruint_DIPixelProvider &);
    unsigned long Location;  // 0x8
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint & PixelVector;  // 0x10
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
