#pragma once
#include "scaleform/gfx/as3/as3_instance.h"

namespace Scaleform { namespace GFx { namespace AS3 { class VM; class VMAbcFile; class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class MethodBodyInfo; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace InstanceTraits {

class Activation : public Scaleform::GFx::AS3::InstanceTraits::RTraits {
    Activation(Scaleform::GFx::AS3::VM &);
public:
    Activation(Scaleform::GFx::AS3::VMAbcFile &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Abc::MethodBodyInfo &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual unsigned int GetFixedMemSize() const;
};

}  // namespace InstanceTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
