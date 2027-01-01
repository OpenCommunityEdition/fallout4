#pragma once
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Object; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo ObjectTI;
extern const Scaleform::GFx::AS3::ClassInfo ObjectCI;

}  // namespace fl

namespace Instances {

namespace fl {

class Object : public Scaleform::GFx::AS3::Instance {
public:
    enum MethodID {
        mid_AS3isPrototypeOf,
        mid_AS3hasOwnProperty,
        mid_AS3propertyIsEnumerable,
        mid_hasOwnPropertyProto,
        mid_propertyIsEnumerableProto,
        mid_setPropertyIsEnumerableProto,
        mid_isPrototypeOfProto,
        mid_toStringProto,
        mid_toLocaleStringProto,
        mid_valueOfProto,
    };
    typedef Scaleform::GFx::AS3::Instances::fl::Object SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Object ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Object;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::ObjectTI; }
private:
    Object(Scaleform::GFx::AS3::VM &);
protected:
    Object(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    static void AS3isPrototypeOf(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3hasOwnProperty(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3propertyIsEnumerable(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void hasOwnPropertyProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void propertyIsEnumerableProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void setPropertyIsEnumerableProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void isPrototypeOfProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toLocaleStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void valueOfProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class Object : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Object(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Object> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::Object &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::Object &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class Object : public Scaleform::GFx::AS3::ClassTraits::Traits {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Object ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Object(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Object : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Object SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Object ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Object;
private:
    virtual void SetupSlotValues(Scaleform::GFx::AS3::Classes::fl::Object &) const;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::ObjectTI; }
    Object(Scaleform::GFx::AS3::ClassTraits::Traits &);
public:
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
private:
    Scaleform::GFx::AS3::Classes::fl::Object & GetSelf();
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    void toStringProto(Scaleform::GFx::ASString &);
public:
    static const Scaleform::GFx::AS3::ThunkInfo ti[7];
    static const Scaleform::GFx::AS3::TypeInfo * tit[11];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[1];
};

}  // namespace fl

}  // namespace Classes

namespace InstanceTraits {

class Interface : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Interface(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Object> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace InstanceTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
