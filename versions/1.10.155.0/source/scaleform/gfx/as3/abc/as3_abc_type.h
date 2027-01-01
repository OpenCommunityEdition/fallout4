#pragma once
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class MbiInd; class MiInd; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

template <class T>
class SPtr {
public:
    typedef T ObjType;
    typedef Scaleform::GFx::AS3::SPtr<T> SelfType;
    SPtr(Scaleform::Pickable<T>);
    SPtr(Scaleform::GFx::AS3::SPtr<T> &, Scaleform::PickType);
    SPtr(const Scaleform::GFx::AS3::SPtr<T> &);
    SPtr(T *);
    ~SPtr();
    Scaleform::GFx::AS3::SPtr<T> & operator=(Scaleform::Pickable<T>);
    Scaleform::GFx::AS3::SPtr<T> & operator=(T *);
    Scaleform::GFx::AS3::SPtr<T> & operator=(const Scaleform::GFx::AS3::SPtr<T> &);
    Scaleform::GFx::AS3::SPtr<T> & Pick(T *);
    Scaleform::GFx::AS3::SPtr<T> & Pick(Scaleform::Pickable<T>);
    Scaleform::GFx::AS3::SPtr<T> & Pick(Scaleform::GFx::AS3::SPtr<T> &);
    Scaleform::GFx::AS3::SPtr<T> & SetPtr(T *);
    Scaleform::GFx::AS3::SPtr<T> & Set(const Scaleform::GFx::AS3::SPtr<T> &);
    T * operator->() const;
    T & operator*() const;
    T *& GetRawRef();
    T ** GetRawPtr() const;
    T * GetPtr() const;
    operator T *() const;
private:
    void AddRef() const;
    void Release();
    T * pObject;
};

struct TypeInfo {
    enum TimeType {
        RunTime,
        CompileTime,
    };
    enum ObjectType {
        SealedObject,
        DynamicObject = 2,
    };
    enum ImplType {
        Cpp,
        Abc = 4,
    };
    enum FinalType {
        Alterable,
        Final = 8,
    };
    enum ClassType {
        TypeClass,
        TypeInterface = 16,
    };
    enum NotImplType {
        Implemented,
        NotImplemented = 32,
    };
    bool IsCompileTime() const;
    bool IsDynamicObject() const;
    bool IsAbcObject() const;
    bool IsFinalType() const;
    bool IsInterface() const;
    bool IsClass() const;
    bool IsNotImplemented() const;
    bool IsImplemented() const;
    const char * GetName() const;
    const char * GetPkgName() const;
    const Scaleform::GFx::AS3::TypeInfo * GetParent() const;
    bool IsBoolean() const;
    bool IsInt() const;
    bool IsUInt() const;
    bool IsNumber() const;
    bool IsString() const;
    static const Scaleform::GFx::AS3::TypeInfo * None[0];
    unsigned long Flags;  // 0x0
    unsigned short InstanceSize;  // 0x4
    unsigned short ClassMethodNum;  // 0x6
    unsigned short ClassMemberNum;  // 0x8
    unsigned short InstanceMethodNum;  // 0xa
    unsigned short InstanceMemberNum;  // 0xc
    const char * Name;  // 0x10
    const char * PkgName;  // 0x18
    const Scaleform::GFx::AS3::TypeInfo * Parent;  // 0x20
    const Scaleform::GFx::AS3::TypeInfo ** Implements;  // 0x28
};

struct ClassInfo {
    bool IsCompileTime() const;
    bool IsDynamicObject() const;
    bool IsAbcObject() const;
    bool IsFinalType() const;
    bool IsNotImplemented() const;
    bool IsImplemented() const;
    const char * GetName() const;
    const char * GetPkgName() const;
    const Scaleform::GFx::AS3::TypeInfo * GetParent() const;
    unsigned short GetInstanceSize() const;
    unsigned short GetClassMethodNum() const;
    unsigned short GetClassMemberNum() const;
    unsigned short GetInstanceMethodNum() const;
    unsigned short GetInstanceMemberNum() const;
    const Scaleform::GFx::AS3::TypeInfo * Type;  // 0x0
    Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> (*Factory)(Scaleform::GFx::AS3::VM &);  // 0x8
    const Scaleform::GFx::AS3::ThunkInfo * ClassMethod;  // 0x10
    const Scaleform::GFx::AS3::MemberInfo * ClassMember;  // 0x18
    const Scaleform::GFx::AS3::ThunkInfo * InstanceMethod;  // 0x20
    const Scaleform::GFx::AS3::MemberInfo * InstanceMember;  // 0x28
};

namespace Abc {

enum NamespaceKind {
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal,
};

class MiInd {
public:
    MiInd(long);
    bool operator==(const Scaleform::GFx::AS3::Abc::MiInd &) const;
    long Get() const;
    bool IsValid() const;
private:
    long Ind;  // 0x0
};

class MbiInd {
public:
    MbiInd(long);
    bool operator==(const Scaleform::GFx::AS3::Abc::MbiInd &) const;
    long Get() const;
    bool IsValid() const;
private:
    long Ind;  // 0x0
};

}  // namespace Abc

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
