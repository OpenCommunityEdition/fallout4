#pragma once
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"

namespace Scaleform { namespace GFx { namespace AS3 { class Traits; class VM; class Value; struct ClassInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class ClassClass; class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { class ClassClass; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace InstanceTraits {

class ClassClass : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    ClassClass(Scaleform::GFx::AS3::VM &arVM, const Scaleform::GFx::AS3::ClassInfo &arClassInfo) :
        Scaleform::GFx::AS3::InstanceTraits::CTraits(arVM, arClassInfo) {
    }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace InstanceTraits

namespace Classes {

class ClassClass : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::ClassClass SelfType;
    ClassClass(Scaleform::GFx::AS3::ClassTraits::Traits &);
    virtual ~ClassClass();
private:
    Scaleform::GFx::AS3::Classes::ClassClass & GetSelf();
    void SetupPrototype();
};

}  // namespace Classes

namespace ClassTraits {

class ClassClass : public Scaleform::GFx::AS3::ClassTraits::Traits {
public:
    typedef Scaleform::GFx::AS3::ClassTraits::ClassClass Self;
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Traits *);
    ClassClass(Scaleform::GFx::AS3::VM &);
    Scaleform::GFx::AS3::ClassTraits::ClassClass & GetSelf();
    virtual bool Coerce(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
    void SetParentTraits(const Scaleform::GFx::AS3::ClassTraits::Traits * ptraits) { pParent = ptraits; }
    static Scaleform::GFx::AS3::ClassInfo Info;
};

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
