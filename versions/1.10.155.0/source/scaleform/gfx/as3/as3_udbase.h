#pragma once
#include "scaleform/gfx/as3/as3_object.h"

namespace Scaleform { namespace GFx { namespace AS3 { class CheckResult; class Object; class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { class UDBase; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Classes {

class UDBase : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::UDBase Self;
    UDBase(Scaleform::GFx::AS3::ClassTraits::Traits &);
    virtual ~UDBase();
    virtual Scaleform::GFx::AS3::CheckResult PreInit(const Scaleform::GFx::AS3::Value &) const;
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
};

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
