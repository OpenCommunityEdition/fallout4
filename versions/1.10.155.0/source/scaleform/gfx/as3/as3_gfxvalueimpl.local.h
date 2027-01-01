#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { class FunctionHandler; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class UserDefinedFunction : public Scaleform::GFx::AS3::Instances::FunctionBase {
public:
    UserDefinedFunction(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::FunctionHandler *, void *);
    virtual void ExecuteUnsafe(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void Execute(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual unsigned long GetMaxParamNum() const;
private:
    void ExecuteImpl(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *) const;
protected:
    Scaleform::Ptr<Scaleform::GFx::FunctionHandler> pContext;  // 0x48
    void * pUserData;  // 0x50
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
