#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayDH; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class Object; class Traits; class VM; class VMAbcFile; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class MbiInd; class MethodBodyInfo; class Multiname; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Function; class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { class Function; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Function; class MethodInd; class Thunk; class ThunkFunction; class Traits; class VTableInd; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { class CheckTypeTF; class Function; class FunctionBase; class ThunkFunction; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObject; class GlobalObjectScript; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class FunctionBase; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Function; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo FunctionTI;
extern const Scaleform::GFx::AS3::ClassInfo FunctionCI;

}  // namespace fl

namespace Instances {

class FunctionBase : public Scaleform::GFx::AS3::Instances::fl::Object {
    friend class Scaleform::GFx::AS3::InstanceTraits::Function;

public:
    typedef Scaleform::GFx::AS3::Instances::FunctionBase SelfType;
    typedef Scaleform::GFx::AS3::Classes::Function ClassType;
    virtual void ExecuteUnsafe(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void Execute(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual unsigned long GetMaxParamNum() const;
protected:
    FunctionBase(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~FunctionBase();
public:
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    void lengthGet(unsigned long &);
    static void call(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void apply(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
protected:
    void PushResult(Scaleform::GFx::AS3::Value &) const;
    void PickPushResult(Scaleform::GFx::AS3::Value &) const;
    void RetrieveResult(Scaleform::GFx::AS3::Value &) const;
    void RetrieveResultUnsafe(Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Object> Prototype;  // 0x40
};

class FunctionAOT : public Scaleform::GFx::AS3::Instances::FunctionBase {
public:
    FunctionAOT(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, Scaleform::GFx::AS3::Instances::fl::GlobalObject &);
    Scaleform::GFx::AS3::Instances::fl::GlobalObject & GetGlobalObject() const;
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetStoredScopeStack() const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
private:
    Scaleform::GFx::AS3::Instances::fl::GlobalObject & GO;  // 0x48
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> StoredScopeStack;  // 0x50
};

class Function : public Scaleform::GFx::AS3::Instances::FunctionBase {
public:
    typedef Scaleform::GFx::AS3::Instances::Function SelfType;
    typedef Scaleform::GFx::AS3::Instances::FunctionBase ParentType;
private:
    Function(Scaleform::GFx::AS3::InstanceTraits::Function &, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &);
public:
    virtual ~Function();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void Execute(unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void Execute(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void ExecuteUnsafe(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual unsigned long GetMaxParamNum() const;
    const Scaleform::GFx::AS3::Abc::Multiname & GetReturnType() const;
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetStoredScopeStack() const {
        return StoredScopeStack;
    }
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const;
    Scaleform::GFx::AS3::Instances::Function & GetSelf();
    const Scaleform::GFx::AS3::InstanceTraits::Function & GetInstanceTraitsFunction() const;
    const Scaleform::GFx::AS3::Traits & GetOriginationTraits() const;
private:
    void StoreScopeStack(const unsigned __int64, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &);
    void Add2StoredScopeStack(const Scaleform::GFx::AS3::Value &);
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> StoredScopeStack;  // 0x48
};

class ThunkFunction : public Scaleform::GFx::AS3::Instances::FunctionBase {
protected:
    ThunkFunction(Scaleform::GFx::AS3::InstanceTraits::Traits &arTraits, const Scaleform::GFx::AS3::ThunkInfo &arThunkInfo) :
        Scaleform::GFx::AS3::Instances::FunctionBase(arTraits),
        Thunk(arThunkInfo) {
    }
public:
    virtual void ExecuteUnsafe(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void Execute(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    const Scaleform::GFx::AS3::ThunkInfo & GetThunk() const { return Thunk; }
    void length(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
private:
    const Scaleform::GFx::AS3::ThunkInfo & Thunk;  // 0x48
};

class CheckTypeTF : public Scaleform::GFx::AS3::Instances::ThunkFunction {
public:
    typedef Scaleform::GFx::AS3::Instances::CheckTypeTF SelfType;
    typedef Scaleform::GFx::AS3::Instances::ThunkFunction ParentType;
protected:
    CheckTypeTF(Scaleform::GFx::AS3::InstanceTraits::ThunkFunction &tr, const Scaleform::GFx::AS3::ThunkInfo &func, const Scaleform::GFx::AS3::Class &cls);
public:
    virtual void ExecuteUnsafe(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void Execute(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
private:
    const Scaleform::GFx::AS3::Class & DataTypeClass;  // 0x50
};

}  // namespace Instances

namespace InstanceTraits {

class Thunk : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::InstanceTraits::Thunk InstanceType;
    Thunk(Scaleform::GFx::AS3::VM &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::ASString GetThunkName(const Scaleform::GFx::AS3::Value &) const;
    static void lengthGet(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
private:
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
    static const Scaleform::GFx::AS3::ThunkInfo f[3];
};

class MethodInd : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    MethodInd(Scaleform::GFx::AS3::VM &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::ASString GetMethodIndName(const Scaleform::GFx::AS3::Value &) const;
    static void lengthGet(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
private:
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
    static const Scaleform::GFx::AS3::ThunkInfo f[3];
};

class VTableInd : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    VTableInd(Scaleform::GFx::AS3::VM &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static void lengthGet(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
private:
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
    static const Scaleform::GFx::AS3::ThunkInfo f[3];
};

class ThunkFunction : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::ThunkFunction InstanceType;
    ThunkFunction(Scaleform::GFx::AS3::VM &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::ASString GetThunkName(const Scaleform::GFx::AS3::Value &) const;
private:
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
    static const Scaleform::GFx::AS3::ThunkInfo f[1];
};

class Function : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::Function InstanceType;
protected:
    Function(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
public:
    Function(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::ClassInfo &, const unsigned long, Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::FunctionBase> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::Traits & t) {
        return Pickable<Instances::FunctionBase>(new (t.Alloc()) Instances::FunctionBase(t));
    }

    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual unsigned int GetFixedMemSize() const;
    Scaleform::GFx::ASString GetFunctionName(const Scaleform::GFx::AS3::Value &) const;
    static const Scaleform::GFx::AS3::ThunkInfo & GetApplyThunkInfo();
    static const Scaleform::GFx::AS3::ThunkInfo & GetCallThunkInfo();
    Scaleform::GFx::AS3::VMAbcFile &GetFile() const { return *File; }
    Scaleform::GFx::AS3::Abc::MiInd GetMethodInfoInd() const { return MethodInfoInd; }
    Scaleform::GFx::AS3::Abc::MbiInd GetMethodBodyInfoInd() const;
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo & GetMBI() const;
    const Scaleform::GFx::AS3::Abc::Multiname & GetReturnType() const;
    const Scaleform::GFx::AS3::Traits & GetOriginationTraits() const;
    Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript & GetGOS() const;
private:
    void RegisterSlots();
    static const Scaleform::GFx::AS3::ThunkInfo &GetThunkInfo(UPInt ind) { return f[ind]; }
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
    static const Scaleform::GFx::AS3::ThunkInfo f[3];
    const Scaleform::GFx::AS3::Abc::MiInd MethodInfoInd;  // 0xf0
    const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> File;  // 0xf8
    const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> GOS;  // 0x100
};

}  // namespace InstanceTraits

namespace ClassTraits {

class Function : public Scaleform::GFx::AS3::ClassTraits::Traits {
public:
    typedef Scaleform::GFx::AS3::Classes::Function ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::Function InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::Function InstanceType;
    Function(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::InstanceTraits::Thunk & GetThunkTraits() const { return *ThunkTraits; }
    Scaleform::GFx::AS3::InstanceTraits::ThunkFunction & GetThunkFunctionTraits() const { return *ThunkFunctionTraits; }
    Scaleform::GFx::AS3::InstanceTraits::MethodInd & GetMethodIndTraits() const { return *MethodIndTraits; }
    Scaleform::GFx::AS3::InstanceTraits::VTableInd &GetVTableTraits() const { return *VTableTraits; }
    virtual bool Coerce(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
    bool CoerceValue(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
private:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Thunk> ThunkTraits;  // 0xd0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::ThunkFunction> ThunkFunctionTraits;  // 0xd8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::MethodInd> MethodIndTraits;  // 0xe0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::VTableInd> VTableTraits;  // 0xe8
};

}  // namespace ClassTraits

namespace Classes {

class Function : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::Function SelfType;
protected:
    Function(Scaleform::GFx::AS3::ClassTraits::Traits &arTraits) : Scaleform::GFx::AS3::Class(arTraits) {}
public:
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Object> MakePrototype() const;
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
protected:
    Scaleform::GFx::AS3::ClassTraits::Function & GetClassTraits();
public:
    const Scaleform::GFx::AS3::ClassTraits::Function &GetClassTraits() const { return static_cast<const Scaleform::GFx::AS3::ClassTraits::Function &>(GetTraits()); }
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::Function> MakeInstance(Scaleform::GFx::AS3::VMAbcFile &, const unsigned long, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript &) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::ThunkFunction> MakeThunkFunction(const Scaleform::GFx::AS3::ThunkInfo &) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::CheckTypeTF> MakeCheckTypeInstance(const Scaleform::GFx::AS3::Class &, const Scaleform::GFx::AS3::ThunkInfo &) const;
private:
    Scaleform::GFx::AS3::Classes::Function & GetSelf();
    static const Scaleform::GFx::AS3::TypeInfo * tit[6];
    static const Scaleform::GFx::AS3::ThunkInfo f[4];
};

}  // namespace Classes

inline Instances::CheckTypeTF::CheckTypeTF(InstanceTraits::ThunkFunction &tr, const ThunkInfo &func, const Class &cls) :
    ThunkFunction(tr, func), DataTypeClass(cls) {
}

inline const InstanceTraits::Function &Instances::Function::GetInstanceTraitsFunction() const {
    return static_cast<const InstanceTraits::Function &>(GetTraits());
}

inline VMAbcFile &Instances::Function::GetFile() const { return GetInstanceTraitsFunction().GetFile(); }

inline const Abc::Multiname &Instances::Function::GetReturnType() const { return GetInstanceTraitsFunction().GetReturnType(); }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
