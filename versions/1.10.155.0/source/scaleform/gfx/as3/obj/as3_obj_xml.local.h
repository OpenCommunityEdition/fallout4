#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class XML; class XMLList; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Instances {

namespace fl {

class EmptyCallBack : public Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack {
public:
    virtual ~EmptyCallBack();
    EmptyCallBack(Scaleform::GFx::AS3::Instances::fl::XMLElement &);
    virtual bool Call(unsigned __int64);
};

class AttrGetFirst : public Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack {
public:
    virtual ~AttrGetFirst();
    AttrGetFirst(Scaleform::GFx::AS3::Instances::fl::XMLElement &);
    virtual bool Call(unsigned __int64);
    const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> & GetFirst() const;
protected:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> First;  // 0x10
};

class ChildGetFirst : public Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack {
public:
    virtual ~ChildGetFirst();
    ChildGetFirst(Scaleform::GFx::AS3::Instances::fl::XMLElement &);
    virtual bool Call(unsigned __int64);
    const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> & GetFirst() const;
protected:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> First;  // 0x10
};

class ChildGet : public Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack {
public:
    virtual ~ChildGet();
    ChildGet(Scaleform::GFx::AS3::Instances::fl::XMLElement &, Scaleform::GFx::AS3::Instances::fl::XMLList &);
    virtual bool Call(unsigned __int64);
protected:
    Scaleform::GFx::AS3::Instances::fl::XMLList & List;  // 0x10
};

class AttrGet : public Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack {
public:
    virtual ~AttrGet();
    AttrGet(Scaleform::GFx::AS3::Instances::fl::XMLElement &, Scaleform::GFx::AS3::Instances::fl::XMLList &);
    virtual bool Call(unsigned __int64);
protected:
    Scaleform::GFx::AS3::Instances::fl::XMLList & List;  // 0x10
};

}  // namespace fl

}  // namespace Instances

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
