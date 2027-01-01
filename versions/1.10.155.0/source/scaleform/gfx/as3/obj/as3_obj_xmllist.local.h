#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_xmllist.h"

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Instances {

namespace fl {

class ListGet : public Scaleform::GFx::AS3::Instances::fl::XMLList::CallBack {
public:
    virtual ~ListGet();
    ListGet(Scaleform::GFx::AS3::Instances::fl::XMLList &, Scaleform::GFx::AS3::Instances::fl::XMLList &);
    virtual void Call(unsigned __int64, unsigned __int64);
protected:
    Scaleform::GFx::AS3::Instances::fl::XMLList & NewList;  // 0x10
};

}  // namespace fl

}  // namespace Instances

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
