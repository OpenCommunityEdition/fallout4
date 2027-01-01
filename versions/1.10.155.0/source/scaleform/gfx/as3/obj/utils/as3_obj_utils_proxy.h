#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class CheckResult; class Class; class GlobalSlotIndex; class Multiname; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_utils { class Proxy; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_utils { class Proxy; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class XMLList; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class Proxy; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_utils { class Proxy; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_utils {

extern const Scaleform::GFx::AS3::TypeInfo ProxyTI;
extern const Scaleform::GFx::AS3::ClassInfo ProxyCI;

}  // namespace fl_utils

namespace Instances {

namespace fl_utils {

class Proxy : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_flash_proxycallProperty,
        mid_flash_proxydeleteProperty,
        mid_flash_proxygetDescendants,
        mid_flash_proxygetProperty,
        mid_flash_proxyhasProperty,
        mid_flash_proxyisAttribute,
        mid_flash_proxynextName,
        mid_flash_proxynextNameIndex,
        mid_flash_proxynextValue,
        mid_flash_proxysetProperty,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Proxy SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_utils::Proxy ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_utils::ProxyTI; }
protected:
    Proxy(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::AS3::CheckResult MakeName(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &) const;
    long GetMethodInd(const char *) const;
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual Scaleform::GFx::AS3::CheckResult ExecutePropertyUnsafe(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex);
    virtual void GetDescendants(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
public:
    void flash_proxycallProperty(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    bool flash_proxydeleteProperty(const Scaleform::GFx::AS3::Value &);
    void flash_proxydeleteProperty(bool &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value flash_proxygetDescendants(const Scaleform::GFx::AS3::Value &);
    void flash_proxygetDescendants(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value flash_proxygetProperty(const Scaleform::GFx::AS3::Value &);
    void flash_proxygetProperty(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    bool flash_proxyhasProperty(const Scaleform::GFx::AS3::Value &);
    void flash_proxyhasProperty(bool &, const Scaleform::GFx::AS3::Value &);
    bool flash_proxyisAttribute(const Scaleform::GFx::AS3::Value &);
    void flash_proxyisAttribute(bool &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString flash_proxynextName(long);
    void flash_proxynextName(Scaleform::GFx::ASString &, long);
    long flash_proxynextNameIndex(long);
    void flash_proxynextNameIndex(long &, long);
    Scaleform::GFx::AS3::Value flash_proxynextValue(long);
    void flash_proxynextValue(Scaleform::GFx::AS3::Value &, long);
    void flash_proxysetProperty(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void flash_proxysetProperty(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    long callPropertyInd;  // 0x40
    long deletePropertyInd;  // 0x44
    long getDescendantsInd;  // 0x48
    long getPropertyInd;  // 0x4c
    long hasPropertyInd;  // 0x50
    long isAttributeInd;  // 0x54
    long nextNameInd;  // 0x58
    long nextNameIndexInd;  // 0x5c
    long nextValueInd;  // 0x60
    long setPropertyInd;  // 0x64
};

}  // namespace fl_utils

}  // namespace Instances

namespace InstanceTraits {

namespace fl_utils {

class Proxy : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Proxy InstanceType;
    Proxy(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::Proxy> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::Proxy> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[10];
    static const Scaleform::GFx::AS3::TypeInfo * tit[21];
};

}  // namespace fl_utils

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_utils {

class Proxy : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_utils::Proxy InstanceType;
    Proxy(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_utils

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
