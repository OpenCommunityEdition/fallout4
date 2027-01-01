#pragma once
#include "scaleform/gfx/gfx_statictext.h"

namespace Scaleform { namespace GFx { namespace AS3 { class VM; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class TextSnapshotGlyphVisitor : public Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor {
public:
    TextSnapshotGlyphVisitor(Scaleform::GFx::AS3::VM *, Scaleform::GFx::AS3::Instances::fl::Array *);
    virtual void OnVisit();
private:
    Scaleform::GFx::AS3::VM * pVM;  // 0x68
    Scaleform::GFx::AS3::Instances::fl::Array * pArray;  // 0x70
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
