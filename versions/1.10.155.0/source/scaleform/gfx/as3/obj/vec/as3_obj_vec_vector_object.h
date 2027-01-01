#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class ArrayBase; class CheckResult; class GlobalSlotIndex; class Multiname; class VM; class VMAbcFile; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec { class Vector_object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_vec { class Vector_object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class Namespace; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec { class Vector_object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec { class Vector_object; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_vec {

extern const Scaleform::GFx::AS3::TypeInfo Vector_objectTI;
extern const Scaleform::GFx::AS3::ClassInfo Vector_objectCI;

}  // namespace fl_vec

namespace Instances {

namespace fl_vec {

class Vector_object : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_lengthGet,
        mid_lengthSet,
        mid_fixedSet,
        mid_fixedGet,
        mid_AS3toString,
        mid_AS3toLocaleString,
        mid_AS3join,
        mid_AS3every,
        mid_AS3forEach,
        mid_AS3map,
        mid_AS3push,
        mid_AS3some,
        mid_AS3unshift,
        mid_AS3concat,
        mid_AS3filter,
        mid_AS3pop,
        mid_AS3reverse,
        mid_AS3shift,
        mid_AS3slice,
        mid_AS3sort,
        mid_AS3splice,
        mid_AS3indexOf,
        mid_AS3lastIndexOf,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_vec::Vector_object SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_vec::Vector_object ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object;
    typedef Scaleform::GFx::AS3::Value ValueType;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_vec::Vector_objectTI; }
protected:
    Vector_object(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void Append(const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &arArrayDH) { V.Append(arArrayDH); }
    void Append(const Scaleform::GFx::AS3::Instances::fl::Array &);
    void Append(unsigned int, const Scaleform::GFx::AS3::Value * const);
    void Append(const Scaleform::GFx::AS3::Instances::fl_vec::Vector_object &arVector_object) { V.Append(arVector_object.V); }
    bool AppendCoerce(const Scaleform::GFx::AS3::Value & v) { return V.AppendCoerce(v, GetEnclosedClassTraits()); }
    void AppendCoerce(const Scaleform::GFx::AS3::Instances::fl::Array &);
    void PushBack(const Scaleform::GFx::AS3::Value & v) { V.PushBack(v); }
    const Scaleform::GFx::AS3::ClassTraits::Traits & GetEnclosedClassTraits() const;
    const Scaleform::GFx::AS3::ArrayBase & GetArrayBase() const { return V; }
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::AbsoluteIndex GetNextArrayIndex(Scaleform::GFx::AS3::AbsoluteIndex ind) const { return V.GetNextArrayIndex(ind); }
    void GetNextValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    Scaleform::GFx::AS3::CheckResult Set(unsigned long aiValue, const Scaleform::GFx::AS3::Value &arValue, const Scaleform::GFx::AS3::ClassTraits::Traits &arTraits) {
        return V.Set(aiValue, arValue, arTraits);
    }
    void Get(unsigned long aiValue, Scaleform::GFx::AS3::Value &arValue) const { V.Get(aiValue, arValue); }
    Scaleform::GFx::AS3::CheckResult RemoveAt(unsigned long aiValue) { return V.RemoveAt(aiValue); }
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual void GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    unsigned long lengthGet();
    void lengthGet(unsigned long &);
    void lengthSet(unsigned long);
    void lengthSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    void fixedSet(bool);
    void fixedSet(const Scaleform::GFx::AS3::Value &, bool);
    bool fixedGet();
    void fixedGet(bool &);
    Scaleform::GFx::ASString AS3toString();
    void AS3toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3toLocaleString();
    void AS3toLocaleString(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString AS3join(const Scaleform::GFx::ASString &);
    void AS3join(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    bool AS3every(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3every(bool &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3forEach(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3forEach(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> AS3map(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3map(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3push(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    bool AS3some(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3some(bool &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3unshift(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3concat(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> AS3filter(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3filter(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value AS3pop();
    void AS3pop(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> AS3reverse();
    void AS3reverse(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> &);
    Scaleform::GFx::AS3::Value AS3shift();
    void AS3shift(Scaleform::GFx::AS3::Value &);
    void AS3slice(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> AS3sort(const Scaleform::GFx::AS3::Value &);
    void AS3sort(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> &, const Scaleform::GFx::AS3::Value &);
    void AS3splice(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    long AS3indexOf(const Scaleform::GFx::AS3::Value &, long);
    void AS3indexOf(long &, const Scaleform::GFx::AS3::Value &, long);
    long AS3lastIndexOf(const Scaleform::GFx::AS3::Value &, long);
    void AS3lastIndexOf(long &, const Scaleform::GFx::AS3::Value &, long);
private:
    Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value> V;  // 0x40
};

}  // namespace fl_vec

}  // namespace Instances

namespace InstanceTraits {

namespace fl_vec {

class Vector_object : public Scaleform::GFx::AS3::InstanceTraits::RTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_vec::Vector_object InstanceType;
    Vector_object(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::ASString &, Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace>, const Scaleform::GFx::AS3::InstanceTraits::Traits *, bool, bool);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[23];
    static const Scaleform::GFx::AS3::TypeInfo * tit[43];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[2];
};

}  // namespace fl_vec

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_vec {

class Vector_object : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_vec::Vector_object ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_vec::Vector_object InstanceType;
    Vector_object(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::ClassTraits::Traits &);
    Vector_object(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual Scaleform::GFx::AS3::VMAbcFile * GetFilePtr() const;
    const Scaleform::GFx::AS3::ClassTraits::Traits & GetEnclosedClassTraits() const { return *EnclosedClassTraits; }
private:
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::ClassTraits::Traits> EnclosedClassTraits;  // 0xd0
};

}  // namespace fl_vec

}  // namespace ClassTraits

namespace Classes {

namespace fl_vec {

class Vector_object : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_vec::Vector_object SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_vec::Vector_object ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_vec::Vector_objectTI; }
    Vector_object(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_vec::Vector_object & GetSelf();
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
};

}  // namespace fl_vec

}  // namespace Classes

inline const ClassTraits::Traits &Instances::fl_vec::Vector_object::GetEnclosedClassTraits() const {
    return static_cast<const ClassTraits::fl_vec::Vector_object &>(GetTraits().GetConstructor().GetClassTraits()).GetEnclosedClassTraits();
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
