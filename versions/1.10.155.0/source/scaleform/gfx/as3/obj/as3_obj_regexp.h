#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_string.h"

struct real_pcre;
namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class RegExp; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class RegExp; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class RegExp; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class RegExp; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo RegExpTI;
extern const Scaleform::GFx::AS3::ClassInfo RegExpCI;

}  // namespace fl

namespace Instances {

namespace fl {

class RegExp : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_sourceGet,
        mid_globalGet,
        mid_ignoreCaseGet,
        mid_multilineGet,
        mid_lastIndexGet,
        mid_lastIndexSet,
        mid_dotallGet,
        mid_extendedGet,
        mid_AS3exec,
        mid_AS3test,
    };
    typedef Scaleform::GFx::AS3::Instances::fl::RegExp SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::RegExp ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::RegExp TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::RegExp;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::RegExpTI; }
protected:
    RegExp(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    bool hasOption(int);
    Scaleform::GFx::ASString optionFlagsGet();
public:
    void SetGlobal(bool isGlobal) { IsGlobal = isGlobal; }
    long GetMatchOffset() { return MatchOffset; }
    long GetMatchLength() { return MatchLength; }
    Scaleform::GFx::ASString ToString();
    virtual ~RegExp();
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::ASString sourceGet() {
        ASString result(GetStringManager().CreateEmptyString());
        sourceGet(result);
        return result;
    }

    void sourceGet(Scaleform::GFx::ASString &);
    bool globalGet() { return IsGlobal; }
    void globalGet(bool &);
    bool ignoreCaseGet() { return OptionFlags & 1; }
    void ignoreCaseGet(bool &);
    bool multilineGet() { return ((static_cast<unsigned int>(OptionFlags) >> 1) & 1) != 0; }
    void multilineGet(bool &);
    long lastIndexGet();
    void lastIndexGet(long &);
    void lastIndexSet(long);
    void lastIndexSet(const Scaleform::GFx::AS3::Value &, long);
    bool dotallGet() { return ((static_cast<unsigned int>(OptionFlags) >> 2) & 1) != 0; }
    void dotallGet(bool &);
    bool extendedGet() { return ((static_cast<unsigned int>(OptionFlags) >> 3) & 1) != 0; }
    void extendedGet(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> AS3exec(const Scaleform::GFx::ASString & str) {
        SPtr<Instances::fl::Object> result;
        AS3exec(result, str);
        return result;
    }

    void AS3exec(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &, const Scaleform::GFx::ASString &);
    bool AS3test(const Scaleform::GFx::ASString &);
    void AS3test(bool &, const Scaleform::GFx::ASString &);
    static const unsigned long OUTPUT_VECTOR_SIZE;
    real_pcre * CompRegExp;  // 0x40
    long MatchOffset;  // 0x48
    long MatchLength;  // 0x4c
    Scaleform::String Pattern;  // 0x50
    bool IsGlobal;  // 0x58
    long LastIndex;  // 0x5c
    int OptionFlags;  // 0x60
    bool HasNamedGroups;  // 0x64
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class RegExp : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::RegExp InstanceType;
    RegExp(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::RegExp> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::RegExp &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::RegExp> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::RegExp &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[10];
    static const Scaleform::GFx::AS3::TypeInfo * tit[13];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class RegExp : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::RegExp ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::RegExp InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::RegExp InstanceType;
    RegExp(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class RegExp : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::RegExp SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::RegExp ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::RegExp;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::RegExpTI; }
    RegExp(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::RegExp & GetSelf();
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Object> MakePrototype() const;
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
