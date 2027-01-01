#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_udbase.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class CheckResult; class Object; class Traits; class VM; class VMAbcFile; class VMAppDomain; class Value; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class ClassInfo; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class UserDefined; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { class UserDefined; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; class UserDefined; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObjectScript; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace InstanceTraits {

class UserDefined : public Scaleform::GFx::AS3::InstanceTraits::RTraits {
public:
    virtual Scaleform::GFx::AS3::CheckResult PreInit(const Scaleform::GFx::AS3::Value &) const;
    UserDefined(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::InstanceTraits::Traits *, const Scaleform::GFx::AS3::Abc::ClassInfo &);
    virtual void AS3Constructor(const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *) const;
    virtual bool SupportsInterface(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    virtual Scaleform::GFx::AS3::VMAbcFile * GetFilePtr() const;
    Scaleform::GFx::AS3::VMAppDomain & GetAppDomain() const;
    virtual Scaleform::GFx::AS3::CheckResult SetupSlotValues(Scaleform::GFx::AS3::Object &) const;
    virtual void InitOnDemand() const;
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const;
    bool HasScriptSetUp() const { return Script.GetPtr() != NULL; }
    Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript & GetScript() const;
    virtual Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript * GetGlobalObjectScript() const;
    const Scaleform::GFx::AS3::Abc::ClassInfo & GetClassInfo() const { return class_info; }
private:
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void SetScript(Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript &);
    virtual void AddInterfaceSlots2This(Scaleform::GFx::AS3::VMAbcFile *, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::AS3::InstanceTraits::UserDefined & operator=(const Scaleform::GFx::AS3::InstanceTraits::UserDefined &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> Script;  // 0xd8
    const Scaleform::GFx::AS3::Abc::ClassInfo & class_info;  // 0xe0
};

}  // namespace InstanceTraits

namespace ClassTraits {

class UserDefined : public Scaleform::GFx::AS3::ClassTraits::Traits {
public:
    UserDefined(Scaleform::GFx::AS3::VMAbcFile &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Abc::ClassInfo &);
    virtual ~UserDefined();
    virtual Scaleform::GFx::AS3::VMAbcFile * GetFilePtr() const;
    Scaleform::GFx::AS3::VMAppDomain & GetAppDomain() const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Classes::UserDefined> MakeClass();
    virtual unsigned int GetFixedMemSize() const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::CheckResult RegisterSlots();
    virtual Scaleform::GFx::AS3::CheckResult SetupSlotValues(Scaleform::GFx::AS3::Object &) const;
    virtual Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript * GetGlobalObjectScript() const;
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const { return *File; }
    const Scaleform::GFx::AS3::Abc::ClassInfo & GetClassInfo() const { return class_info; }
    Scaleform::GFx::AS3::CheckResult Initialize();
private:
    static const Scaleform::GFx::AS3::ClassTraits::Traits * GetSuperClassTraits(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::ClassInfo &);
    Scaleform::GFx::AS3::ClassTraits::UserDefined & operator=(const Scaleform::GFx::AS3::ClassTraits::UserDefined &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> File;  // 0xd0
    const Scaleform::GFx::AS3::Abc::ClassInfo & class_info;  // 0xd8
};

}  // namespace ClassTraits

namespace Classes {

class UserDefined : public Scaleform::GFx::AS3::Classes::UDBase {
public:
    typedef Scaleform::GFx::AS3::Classes::UserDefined Self;
    UserDefined(Scaleform::GFx::AS3::ClassTraits::UserDefined &);
    virtual ~UserDefined();
    static void * operator new(unsigned __int64 value, void * ptr) { return ptr; }
    static void operator delete(void *apBuffer) { Scaleform::Memory::pGlobalHeap->Free(apBuffer); }
    static void operator delete(void *, void *);
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const { return static_cast<const ClassTraits::UserDefined &>(GetTraits()).GetFile(); }
    const Scaleform::GFx::AS3::Abc::ClassInfo & GetClassInfo() const {
        return static_cast<const ClassTraits::UserDefined &>(GetTraits()).GetClassInfo();
    }

    virtual void PostInit(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *) const;
private:
    Scaleform::GFx::AS3::Classes::UserDefined & GetSelf();
    void CallStaticConstructor();
};

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
