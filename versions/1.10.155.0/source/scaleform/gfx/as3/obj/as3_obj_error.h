#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; struct ASStringNode; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Error; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Error; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Error; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Error; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo ErrorTI;
extern const Scaleform::GFx::AS3::ClassInfo ErrorCI;

}  // namespace fl

namespace Instances {

namespace fl {

class Error : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_errorIDGet,
        mid_getStackTrace,
        mid_toStringProto,
    };
    typedef Scaleform::GFx::AS3::Instances::fl::Error SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Error ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Error TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Error;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::ErrorTI; }
    Error(Scaleform::GFx::AS3::InstanceTraits::Traits &, int);
protected:
    Error(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    const Scaleform::GFx::ASString & GetMessageA() const;
    const Scaleform::GFx::ASString & GetErrorName() const;
    int GetID() const;
private:
    void SetMessage(const Scaleform::GFx::ASString &);
    void SetMessage(Scaleform::GFx::ASStringNode *);
    void SetErrorName(const Scaleform::GFx::ASString &);
    void SetErrorName(Scaleform::GFx::ASStringNode *);
    void SetID(int);
public:
    long errorIDGet();
    void errorIDGet(long &);
    Scaleform::GFx::ASString getStackTrace();
    void getStackTrace(Scaleform::GFx::ASString &);
    void toStringProto(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString message;  // 0x40
    Scaleform::GFx::ASString name;  // 0x48
    int ID;  // 0x50
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class Error : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Error InstanceType;
    Error(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Error> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::Traits &, int);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Error> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::Error &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Error> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::Error &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[2];
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class Error : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Error ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Error InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Error InstanceType;
    Error(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Error : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_getErrorMessage,
        mid_throwError,
    };
    typedef Scaleform::GFx::AS3::Classes::fl::Error SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Error ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Error;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::ErrorTI; }
    Error(Scaleform::GFx::AS3::ClassTraits::Traits &);
public:
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
private:
    Scaleform::GFx::AS3::Classes::fl::Error & GetSelf();
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Object> MakePrototype() const;
public:
    Scaleform::GFx::ASString getErrorMessage(long);
    void getErrorMessage(Scaleform::GFx::ASString &, long);
    void throwError(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
