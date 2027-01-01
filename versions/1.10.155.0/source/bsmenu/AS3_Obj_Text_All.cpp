#include "scaleform/gfx/as3/obj/text/as3_obj_text_textformat.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void TextFormat::underlineGet(Value &arValue) {
    arValue.Assign(mUnderline);
}

void TextFormat::underlineSet(const Value &arValue, const Value &arValue2) {
    mUnderline.Assign(arValue2);
}

void TextFormat::urlSet(const Value &arValue, const ASString &arASString) {
    mUrl.Assign(arASString);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text
