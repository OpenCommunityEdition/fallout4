#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external { class ExternalInterface; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_external { class ExternalInterface; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_external {

extern const Scaleform::GFx::AS3::TypeInfo ExternalInterfaceTI;
extern const Scaleform::GFx::AS3::ClassInfo ExternalInterfaceCI;

}  // namespace fl_external

namespace ClassTraits {

namespace fl_external {

class ExternalInterface : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    ExternalInterface(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[10];
};

}  // namespace fl_external

}  // namespace ClassTraits

namespace Classes {

namespace fl_external {

class ExternalInterface : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_availableGet,
        mid_marshallExceptionsGet,
        mid_marshallExceptionsSet,
        mid_objectIDGet,
        mid_addCallback,
        mid_call,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_external::ExternalInterfaceTI; }
    ExternalInterface(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface & GetSelf();
public:
    bool availableGet();
    void availableGet(bool &);
    bool marshallExceptionsGet();
    void marshallExceptionsGet(bool &);
    void marshallExceptionsSet(bool);
    void marshallExceptionsSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::ASString objectIDGet();
    void objectIDGet(Scaleform::GFx::ASString &);
    void addCallback(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    void addCallback(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    void call(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
};

}  // namespace fl_external

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
