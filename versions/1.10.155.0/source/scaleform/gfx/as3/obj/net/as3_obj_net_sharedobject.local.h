#pragma once
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_sharedobject.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class ASSharedObjectLoader : public Scaleform::GFx::SharedObjectVisitor {
public:
    ASSharedObjectLoader(Scaleform::GFx::AS3::VM *, Scaleform::GFx::AS3::Instances::fl::Object *);
    virtual void Begin();
    virtual void PushObject(const Scaleform::String &);
    virtual void PushArray(const Scaleform::String &);
    virtual void AddProperty(const Scaleform::String &, const Scaleform::String &, Scaleform::GFx::Value::ValueType);
    virtual void PopObject();
    virtual void PopArray();
    virtual void End();
private:
    Scaleform::GFx::AS3::VM * pVM;  // 0x10
    Scaleform::GFx::AS3::Instances::fl::Object * pData;  // 0x18
    Scaleform::Array<Scaleform::GFx::AS3::Instances::fl::Object *, 2, Scaleform::ArrayDefaultPolicy> ObjectStack;  // 0x20
    bool bArrayIsTop;  // 0x38
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
