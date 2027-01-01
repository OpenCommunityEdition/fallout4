#pragma once
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include <string.h>

namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct MemberInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}

namespace Scaleform {

inline String operator+(const char *l, const String &r) {
    return String(l, r.ToCStr(), 0);
}

inline String operator+(const char *l, const GFx::ASString &r) {
    return String(l) + String(r.ToCStr(), r.GetSize());
}

inline String operator+(const String &l, const GFx::ASString &r) {
    return l + String(r.ToCStr(), r.GetSize());
}

namespace GFx {

namespace AS3 {

// A pointer to an object of the garbage collector. A pointer with its lowest bit set does not own a reference.
template <class T>
class SPtr {
public:
    typedef T ObjType;
    typedef SPtr<T> SelfType;

    SPtr(T *p = 0) : pObject(p) { AddRef(); }
    SPtr(const SPtr<T> &other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr(SPtr<T> &other, PickType) : pObject(other.pObject) { other.pObject = 0; }
    SPtr(Pickable<T> p) : pObject(p.GetPtr()) { }

    SPtr<T> &operator=(const SPtr<T> &other) { return Set(other); }
    SPtr<T> &operator=(T *p) { return SetPtr(p); }
    SPtr<T> &operator=(Pickable<T> p) { return Pick(p.GetPtr()); }

    SPtr<T> &Pick(T *p) {
        if (p != pObject) {
            Release();
            pObject = p;
        }
        return *this;
    }

    SPtr<T> &Pick(Pickable<T> p) {
        if (p.GetPtr() != pObject) {
            Release();
            pObject = p.GetPtr();
        }
        return *this;
    }

    SPtr<T> &Pick(SPtr<T> &other) {
        if (&other != this) {
            Release();
            pObject = other.pObject;
            other.pObject = 0;
        }
        return *this;
    }

    SPtr<T> &SetPtr(T *p) {
        if (p != pObject) {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }

    SPtr<T> &Set(const SPtr<T> &other) {
        if (&other != this) {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }

    T *operator->() const { return pObject; }
    T &operator*() const { return *pObject; }
    T *&GetRawRef() { return pObject; }
    T **GetRawPtr() const { return const_cast<T **>(&pObject); }
    T *GetPtr() const { return pObject; }
    operator T *() const { return pObject; }

private:
    void AddRef() const {
        if (pObject)
            pObject->AddRef();
    }

    void Release() {
        if (pObject) {
            if (UPInt(pObject) & 1)
                pObject = (T *)(UPInt(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T *pObject;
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
    bool IsCompileTime() const { return (Flags & CompileTime) != 0; }
    bool IsDynamicObject() const { return (Flags & DynamicObject) != 0; }
    bool IsAbcObject() const { return (Flags & Abc) != 0; }
    bool IsFinalType() const { return (Flags & Final) != 0; }
    bool IsInterface() const { return (Flags & TypeInterface) != 0; }
    bool IsClass() const { return !IsInterface(); }
    bool IsNotImplemented() const { return (Flags & NotImplemented) != 0; }
    bool IsImplemented() const { return !IsNotImplemented(); }
    const char *GetName() const { return Name; }
    const char *GetPkgName() const { return PkgName; }
    const TypeInfo *GetParent() const { return Parent; }
    bool IsBoolean() const { return (!PkgName || !*PkgName) && strcmp(Name, "Boolean") == 0; }
    bool IsInt() const { return (!PkgName || !*PkgName) && strcmp(Name, "int") == 0; }
    bool IsUInt() const { return (!PkgName || !*PkgName) && strcmp(Name, "uint") == 0; }
    bool IsNumber() const { return (!PkgName || !*PkgName) && strcmp(Name, "Number") == 0; }
    bool IsString() const { return (!PkgName || !*PkgName) && strcmp(Name, "String") == 0; }
    static const TypeInfo *None[0];
    unsigned long Flags;
    unsigned short InstanceSize;
    unsigned short ClassMethodNum;
    unsigned short ClassMemberNum;
    unsigned short InstanceMethodNum;
    unsigned short InstanceMemberNum;
    const char *Name;
    const char *PkgName;
    const TypeInfo *Parent;
    const TypeInfo **Implements;
};

struct ClassInfo {
    bool IsCompileTime() const { return Type->IsCompileTime(); }
    bool IsDynamicObject() const { return Type->IsDynamicObject(); }
    bool IsAbcObject() const { return Type->IsAbcObject(); }
    bool IsFinalType() const { return Type->IsFinalType(); }
    bool IsNotImplemented() const { return Type->IsNotImplemented(); }
    bool IsImplemented() const { return Type->IsImplemented(); }
    const char *GetName() const { return Type->GetName(); }
    const char *GetPkgName() const { return Type->GetPkgName(); }
    const TypeInfo *GetParent() const { return Type->GetParent(); }
    unsigned short GetInstanceSize() const { return Type->InstanceSize; }
    unsigned short GetClassMethodNum() const { return Type->ClassMethodNum; }
    unsigned short GetClassMemberNum() const { return Type->ClassMemberNum; }
    unsigned short GetInstanceMethodNum() const { return Type->InstanceMethodNum; }
    unsigned short GetInstanceMemberNum() const { return Type->InstanceMemberNum; }
    const TypeInfo *Type;
    Pickable<ClassTraits::Traits> (*Factory)(VM &);
    const ThunkInfo *ClassMethod;
    const MemberInfo *ClassMember;
    const ThunkInfo *InstanceMethod;
    const MemberInfo *InstanceMember;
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
    explicit MiInd(long ind) : Ind(ind) { }
    bool operator==(const MiInd &other) const { return Ind == other.Ind; }
    long Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }
private:
    long Ind;
};

class MbiInd {
public:
    explicit MbiInd(long ind) : Ind(ind) { }
    bool operator==(const MbiInd &other) const { return Ind == other.Ind; }
    long Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }
private:
    long Ind;
};

}  // namespace Abc

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
