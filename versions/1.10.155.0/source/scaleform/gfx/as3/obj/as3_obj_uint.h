#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class uint; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class uint; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class uint; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo uintTI;
extern const Scaleform::GFx::AS3::ClassInfo uintCI;

}  // namespace fl

namespace InstanceTraits {

namespace fl {

class uint : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    uint(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static void AS3toExponential(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3toFixed(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3toPrecision(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3toString(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3valueOf(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toLocaleStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void valueOfProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toExponentialProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toFixedProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toPrecisionProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const Scaleform::GFx::AS3::ThunkInfo ti[5];
    static const Scaleform::GFx::AS3::TypeInfo * tit[9];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[1];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class uint : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::uint ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::uint InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    uint(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    virtual bool Coerce(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
    bool CoerceValue(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class uint : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::uint SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::uint ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::uint;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::uintTI; }
    uint(Scaleform::GFx::AS3::ClassTraits::Traits &);
public:
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
private:
    Scaleform::GFx::AS3::Classes::fl::uint & GetSelf();
public:
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[11];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[2];
    const unsigned long MIN_VALUE;  // 0x50
    const unsigned long MAX_VALUE;  // 0x54
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
