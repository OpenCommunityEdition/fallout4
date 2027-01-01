#pragma once
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class StaticTextCharacter; }}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmStaticText : public Scaleform::GFx::AS3::AvmDisplayObj {
public:
    AvmStaticText(Scaleform::GFx::StaticTextCharacter *);
    virtual ~AvmStaticText();
    virtual const char * GetDefaultASClassName() const { return "flash.text.StaticText"; }
    virtual Scaleform::String &GetASClassName(Scaleform::String *apString) const {
        *apString = "flash.text.StaticText";
        return *apString;
    }
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
