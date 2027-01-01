#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"namespace.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; struct ASStringNode; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class CheckResult; class GlobalSlotIndex; class Multiname; class Object; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class XMLList; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class XMLList; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class Namespace; class Object; class QName; class XML; class XMLList; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class XMLList; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo XMLListTI;
extern const Scaleform::GFx::AS3::ClassInfo XMLListCI;

}  // namespace fl

namespace Instances {

namespace fl {

class XMLList : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_prototypeGet,
        mid_prototypeSet,
        mid_AS3length,
        mid_AS3toString,
        mid_AS3valueOf,
        mid_AS3hasOwnProperty,
        mid_AS3propertyIsEnumerable,
        mid_AS3attribute,
        mid_AS3attributes,
        mid_AS3child,
        mid_AS3children,
        mid_AS3comments,
        mid_AS3contains,
        mid_AS3copy,
        mid_AS3descendants,
        mid_AS3elements,
        mid_AS3hasComplexContent,
        mid_AS3hasSimpleContent,
        mid_AS3name,
        mid_AS3normalize,
        mid_AS3parent,
        mid_AS3processingInstructions,
        mid_AS3text,
        mid_AS3toXMLString,
        mid_AS3addNamespace,
        mid_AS3appendChild,
        mid_AS3childIndex,
        mid_AS3inScopeNamespaces,
        mid_AS3insertChildAfter,
        mid_AS3insertChildBefore,
        mid_AS3nodeKind,
        mid_AS3namespace_,
        mid_AS3localName,
        mid_AS3namespaceDeclarations,
        mid_AS3prependChild,
        mid_AS3removeNamespace,
        mid_AS3replace,
        mid_AS3setChildren,
        mid_AS3setLocalName,
        mid_AS3setName,
        mid_AS3setNamespace,
    };
    class CallBack {
    public:
        virtual ~CallBack() { }
        virtual void Call(unsigned __int64, unsigned __int64) = 0;
        CallBack(Scaleform::GFx::AS3::Instances::fl::XMLList & list) : List(list) { }
    private:
        Scaleform::GFx::AS3::Instances::fl::XMLList::CallBack & operator=(const Scaleform::GFx::AS3::Instances::fl::XMLList::CallBack &);
    protected:
        Scaleform::GFx::AS3::Instances::fl::XMLList & List;  // 0x8
    };
    typedef Scaleform::GFx::AS3::Instances::fl::XMLList SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::XMLList ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::XMLList TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::XMLList;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::XMLListTI; }
protected:
    XMLList(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual ~XMLList();
    Scaleform::GFx::AS3::CheckResult Equals(bool &, const Scaleform::GFx::AS3::Value &);
    void Apppend(Scaleform::GFx::AS3::Instances::fl::XMLList &);
    void Apppend(Scaleform::GFx::AS3::Instances::fl::XML & xml) { List.PushBack(SPtr<XML>(&xml)); }
    Scaleform::GFx::AS3::CheckResult HasOneItem() const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> DeepCopy(Scaleform::GFx::AS3::Instances::fl::XML *);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> ShallowCopy();
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeInstance(Scaleform::GFx::AS3::Instances::fl::Object &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Namespace &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeInstance(const Scaleform::GFx::AS3::Multiname &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeInstance();
    unsigned __int64 GetSize() const { return List.GetSize(); }
    unsigned long ForEachChild(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Instances::fl::XMLList::CallBack &);
    Scaleform::GFx::AS3::Instances::fl::Object * GetTargetObject() const;
    void SetTargetObject(Scaleform::GFx::AS3::Instances::fl::Object *apObject) { TargetObject.SetPtr(apObject); }
    Scaleform::GFx::ASStringNode * GetTargetProperty() const { return TargetProperty; }
    void SetTargetProperty(Scaleform::GFx::ASStringNode *);
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetTargetNamespace() const;
    void SetTargetNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace & ns) { TargetNamespace = &ns; }
    Scaleform::GFx::AS3::CheckResult ResolveValue(Scaleform::GFx::AS3::Instances::fl::XML *&);
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Instances::fl::XMLList &);
    Scaleform::GFx::AS3::Instances::fl::Namespace * FindNamespaceByURI(const Scaleform::GFx::ASString &) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void GetDescendants(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual void GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> prototypeGet();
    void prototypeGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    void prototypeSet(const Scaleform::GFx::AS3::Value &);
    void prototypeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    long AS3length();
    void AS3length(long &);
    Scaleform::GFx::ASString AS3toString();
    void AS3toString(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3valueOf();
    void AS3valueOf(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    static void AS3hasOwnProperty(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    void AS3propertyIsEnumerable(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3attribute(const Scaleform::GFx::AS3::Value &);
    void AS3attribute(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3attributes();
    void AS3attributes(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3child(const Scaleform::GFx::AS3::Value &);
    void AS3child(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3children();
    void AS3children(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3comments();
    void AS3comments(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    bool AS3contains(const Scaleform::GFx::AS3::Value &);
    void AS3contains(bool &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3copy();
    void AS3copy(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    void AS3descendants(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3elements(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    bool AS3hasComplexContent();
    void AS3hasComplexContent(bool &);
    bool AS3hasSimpleContent();
    void AS3hasSimpleContent(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> AS3name();
    void AS3name(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3normalize();
    void AS3normalize(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    Scaleform::GFx::AS3::Value AS3parent();
    void AS3parent(Scaleform::GFx::AS3::Value &);
    void AS3processingInstructions(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3text();
    void AS3text(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    Scaleform::GFx::ASString AS3toXMLString() {
        ASString result(GetStringManager().CreateEmptyString());
        AS3toXMLString(result);
        return result;
    }

    void AS3toXMLString(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3addNamespace(const Scaleform::GFx::AS3::Value &);
    void AS3addNamespace(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3appendChild(const Scaleform::GFx::AS3::Value &);
    void AS3appendChild(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    long AS3childIndex();
    void AS3childIndex(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3inScopeNamespaces();
    void AS3inScopeNamespaces(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    Scaleform::GFx::AS3::Value AS3insertChildAfter(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3insertChildAfter(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value AS3insertChildBefore(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3insertChildBefore(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString AS3nodeKind();
    void AS3nodeKind(Scaleform::GFx::ASString &);
    void AS3namespace_(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::ASString AS3localName();
    void AS3localName(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3namespaceDeclarations();
    void AS3namespaceDeclarations(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3prependChild(const Scaleform::GFx::AS3::Value &);
    void AS3prependChild(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3removeNamespace(const Scaleform::GFx::AS3::Value &);
    void AS3removeNamespace(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3replace(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3replace(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3setChildren(const Scaleform::GFx::AS3::Value &);
    void AS3setChildren(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    void AS3setLocalName(const Scaleform::GFx::AS3::Value &);
    void AS3setLocalName(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3setName(const Scaleform::GFx::AS3::Value &);
    void AS3setName(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3setNamespace(const Scaleform::GFx::AS3::Value &);
    void AS3setNamespace(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
private:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> TargetObject;  // 0x40
    Scaleform::GFx::ASStringNode * TargetProperty;  // 0x48
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> TargetNamespace;  // 0x50
public:
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2, Scaleform::ArrayDefaultPolicy> List;  // 0x58
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class XMLList : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::XMLList InstanceType;
    XMLList(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Instances::fl::Object &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Namespace &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::XMLList &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::XMLList &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const Scaleform::GFx::AS3::ThunkInfo ti[41];
    static const Scaleform::GFx::AS3::TypeInfo * tit[60];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class XMLList : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::XMLList ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::XMLList InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::XMLList InstanceType;
    XMLList(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class XMLList : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::XMLList SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::XMLList ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::XMLList;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::XMLListTI; }
    XMLList(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::XMLList & GetSelf();
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
    static const Scaleform::GFx::AS3::ThunkInfo f[2];
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
