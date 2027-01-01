#pragma once

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class TextFormat; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class CSSStringBuilder {
public:
    static void Process(Scaleform::String &, Scaleform::GFx::AS3::Object *);
protected:
    static void processSub(Scaleform::String &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
};

class CSSTextFormatLoader {
public:
    static void Process(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, Scaleform::GFx::AS3::Object *);
protected:
    static void processSub(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
