#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_array.h"

struct XML_ParserStruct;
namespace Scaleform { class MemoryHeap; class StringBuffer; class StringDataPtr; struct ArrayDefaultPolicy; template <class T, class U, class V, int W, class X> class HashSetDH; template <class T, class U> class HashsetCachedEntry; template <class T, int U, class V> class ArrayLH; template <class T> class FixedSizeHash; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class CheckResult; class GlobalSlotIndex; class Multiname; class NamespaceArray; class Object; class PropRef; class VM; class Value; class XMLParser; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class XML; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class XML; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class Namespace; class Object; class QName; class XML; class XMLAttr; class XMLComment; class XMLElement; class XMLList; class XMLProcInstr; class XMLText; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class XML; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo XMLTI;
extern const Scaleform::GFx::AS3::ClassInfo XMLCI;

}  // namespace fl

class NamespaceArray {
public:
    NamespaceArray(Scaleform::MemoryHeap * pheap) : Namespaces(pheap) { }
    ~NamespaceArray();
    void Add(Scaleform::GFx::AS3::Instances::fl::Namespace &, bool);
    void AddUnique(const Scaleform::GFx::AS3::NamespaceArray &);
    Scaleform::GFx::AS3::Instances::fl::Namespace & operator[](unsigned __int64 i) const { return *Namespaces[i]; }
    Scaleform::GFx::AS3::Instances::fl::Namespace & Get(unsigned __int64 i) const { return *Namespaces[i]; }
    unsigned __int64 GetSize() const { return Namespaces.GetSize(); }
    void Clear();
    bool Find(const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    bool FindByPrefix(const Scaleform::GFx::ASString &) const;
    bool FindByUri(const Scaleform::GFx::ASString &) const;
private:
    Scaleform::ArrayDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> Namespaces;  // 0x0
};

namespace Instances {

namespace fl {

class XML : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum Kind {
        kNone,
        kElement,
        kText,
        kComment,
        kInstruction,
        kAttr,
    };
    enum MethodID {
        mid_prototypeGet,
        mid_prototypeSet,
        mid_AS3toString,
        mid_AS3hasOwnProperty,
        mid_AS3propertyIsEnumerable,
        mid_AS3addNamespace,
        mid_AS3appendChild,
        mid_AS3attribute,
        mid_AS3attributes,
        mid_AS3child,
        mid_AS3childIndex,
        mid_AS3children,
        mid_AS3comments,
        mid_AS3contains,
        mid_AS3copy,
        mid_AS3descendants,
        mid_AS3elements,
        mid_AS3hasComplexContent,
        mid_AS3hasSimpleContent,
        mid_AS3inScopeNamespaces,
        mid_AS3insertChildAfter,
        mid_AS3insertChildBefore,
        mid_AS3length,
        mid_AS3localName,
        mid_AS3name,
        mid_AS3namespace_,
        mid_AS3namespaceDeclarations,
        mid_AS3nodeKind,
        mid_AS3normalize,
        mid_AS3parent,
        mid_AS3processingInstructions,
        mid_AS3prependChild,
        mid_AS3removeNamespace,
        mid_AS3replace,
        mid_AS3setChildren,
        mid_AS3setLocalName,
        mid_AS3setName,
        mid_AS3setNamespace,
        mid_AS3text,
        mid_AS3toXMLString,
        mid_AS3valueOf,
    };
    typedef Scaleform::GFx::AS3::Instances::fl::XML SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::XML ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::XML TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::XML;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> NamespaceH;
    virtual const Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> * GetInScopeNamespaces() const;
    virtual void AddInScopeNamespace(const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual void AppendChild(const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &);
    virtual Scaleform::GFx::AS3::CheckResult AppendChild(const Scaleform::GFx::AS3::Value &);
    virtual void ToString(Scaleform::StringBuffer &, long);
    virtual void ToXMLString(Scaleform::StringBuffer &, long, const Scaleform::GFx::AS3::NamespaceArray *, const Scaleform::GFx::AS3::NamespaceArray *);
    virtual Scaleform::GFx::AS3::Instances::fl::XML::Kind GetKind() const;
    virtual Scaleform::GFx::AS3::Boolean3 EqualsInternal(const Scaleform::GFx::AS3::Instances::fl::XML &);
    virtual bool HasSimpleContent() const;
    virtual bool HasOwnProperty(const Scaleform::GFx::ASString &);
    virtual const Scaleform::GFx::ASString & GetName() const;
    virtual const Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace() const;
    virtual void SetNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual void SetNamespace2(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace & GetCurrNamespace() const;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> DeepCopy(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual void GetChildren(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual void GetChildren(Scaleform::GFx::AS3::Instances::fl::XMLList &, Scaleform::GFx::AS3::Instances::fl::XML::Kind, const Scaleform::GFx::ASString *);
    virtual Scaleform::GFx::AS3::CheckResult GetChildIndex(unsigned __int64 &) const;
    virtual Scaleform::GFx::AS3::CheckResult InsertChildAt(unsigned __int64, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult InsertChildAfter(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult InsertChildBefore(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    virtual void DeleteChildren(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual void DeleteByIndex(unsigned __int64);
    virtual void GetAttributes(Scaleform::GFx::AS3::Instances::fl::XMLList &);
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> GetQName();
    virtual void Normalize();
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace * FindNamespaceByPrefix(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace * FindNamespaceByURI(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual void ResolveNamespaces(Scaleform::HashSetDH<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString> > > &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual Scaleform::GFx::AS3::Instances::fl::XML * RemoveNamespace(const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult Replace(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult AS3Replace(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual void SetChildren(const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Instances::fl::XMLList &);
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::XMLTI; }
    XML(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
protected:
    XML(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual ~XML();
    Scaleform::GFx::AS3::Instances::fl::XML * GetParent() const { return Parent; }
    void SetParent(Scaleform::GFx::AS3::Instances::fl::XML * pxml) { Parent.SetPtr(pxml); }
    Scaleform::GFx::AS3::Instances::fl::XML * ResolveValue() { return this; }
    Scaleform::GFx::ASString & GetText() { return Text; }
    const Scaleform::GFx::ASString & GetText() const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> MakeInstance();
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeXMLListInstance(Scaleform::GFx::AS3::Instances::fl::Object &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Namespace &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeXMLListInstance(const Scaleform::GFx::AS3::Multiname &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> MakeXMLListInstance();
    bool Equals(const Scaleform::GFx::AS3::Instances::fl::XML &arXML) { return EqualsInternal(arXML) == Scaleform::GFx::AS3::true3; }
    bool Matches(const Scaleform::GFx::AS3::Multiname &) const;
    static void AppendIdent(Scaleform::StringBuffer &, long);
    static void EscapeElementValue(Scaleform::StringBuffer &, const Scaleform::GFx::ASString &);
    static void EscapeAttributeValue(Scaleform::StringBuffer &, const Scaleform::GFx::ASString &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void GetDescendants(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> prototypeGet();
    void prototypeGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    void prototypeSet(const Scaleform::GFx::AS3::Value &);
    void prototypeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString AS3toString();
    void AS3toString(Scaleform::GFx::ASString &);
    bool AS3hasOwnProperty(const Scaleform::GFx::ASString &);
    void AS3hasOwnProperty(bool &, const Scaleform::GFx::ASString &);
    void AS3propertyIsEnumerable(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3addNamespace(const Scaleform::GFx::AS3::Value &);
    void AS3addNamespace(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3appendChild(const Scaleform::GFx::AS3::Value &);
    void AS3appendChild(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3attribute(const Scaleform::GFx::AS3::Value &);
    void AS3attribute(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3attributes();
    void AS3attributes(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3child(const Scaleform::GFx::AS3::Value &);
    void AS3child(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &, const Scaleform::GFx::AS3::Value &);
    long AS3childIndex();
    void AS3childIndex(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3children();
    void AS3children(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3comments();
    void AS3comments(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    bool AS3contains(const Scaleform::GFx::AS3::Value &);
    void AS3contains(bool &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3copy();
    void AS3copy(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &);
    void AS3descendants(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void AS3elements(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    bool AS3hasComplexContent();
    void AS3hasComplexContent(bool &);
    bool AS3hasSimpleContent();
    void AS3hasSimpleContent(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3inScopeNamespaces();
    void AS3inScopeNamespaces(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    Scaleform::GFx::AS3::Value AS3insertChildAfter(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3insertChildAfter(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value AS3insertChildBefore(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3insertChildBefore(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    long AS3length() { return 1; }
    void AS3length(long &);
    Scaleform::GFx::ASString AS3localName();
    void AS3localName(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> AS3name();
    void AS3name(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> &);
    void AS3namespace_(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> AS3namespaceDeclarations();
    void AS3namespaceDeclarations(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    Scaleform::GFx::ASString AS3nodeKind();
    void AS3nodeKind(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3normalize();
    void AS3normalize(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &);
    Scaleform::GFx::AS3::Value AS3parent();
    void AS3parent(Scaleform::GFx::AS3::Value &);
    void AS3processingInstructions(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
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
    void AS3setName(const Scaleform::GFx::AS3::Value &arValue) { AS3setName(Scaleform::GFx::AS3::Value::GetUndefined(), arValue); }
    void AS3setName(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void AS3setNamespace(const Scaleform::GFx::AS3::Value &);
    void AS3setNamespace(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> AS3text();
    void AS3text(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList> &);
    Scaleform::GFx::ASString AS3toXMLString();
    void AS3toXMLString(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> AS3valueOf();
    void AS3valueOf(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &);
protected:
    Scaleform::GFx::ASString Text;  // 0x40
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> Parent;  // 0x48
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class XML : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::XML InstanceType;
    XML(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::XML &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::XML &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void PropertyIsEnumerableProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void HasOwnPropertyProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLElement> MakeInstanceElement(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLText> MakeInstanceText(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::StringDataPtr &, Scaleform::GFx::AS3::Instances::fl::XML *);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLText> MakeInstanceText(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLAttr> MakeInstanceAttr(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLProcInstr> MakeInstanceProcInstr(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLComment> MakeInstanceComment(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    static const Scaleform::GFx::AS3::ThunkInfo ti[41];
    static const Scaleform::GFx::AS3::TypeInfo * tit[60];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class XML : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::XML ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::XML InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::XML InstanceType;
    XML(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[5];
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[8];
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class XML : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_AS3settings,
        mid_settings,
        mid_AS3setSettings,
        mid_setSettings,
        mid_AS3defaultSettings,
        mid_defaultSettings,
    };
    typedef Scaleform::GFx::AS3::Classes::fl::XML SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::XML ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::XML;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::XMLTI; }
    XML(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::XML & GetSelf();
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
    void SetDefaultValues();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> AS3settings();
    void AS3settings(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> settings();
    void settings(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void AS3setSettings(const Scaleform::GFx::AS3::Value &);
    void AS3setSettings(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void setSettings(const Scaleform::GFx::AS3::Value &);
    void setSettings(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> AS3defaultSettings();
    void AS3defaultSettings(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> defaultSettings();
    void defaultSettings(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    static const Scaleform::GFx::AS3::TypeInfo * tit[4];
    static const Scaleform::GFx::AS3::ThunkInfo f[3];
    bool ignoreComments;  // 0x50
    bool ignoreProcessingInstructions;  // 0x51
    bool ignoreWhitespace;  // 0x52
    bool prettyPrinting;  // 0x53
    long prettyIndent;  // 0x54
};

}  // namespace fl

}  // namespace Classes

namespace Instances {

namespace fl {

class XMLAttr : public Scaleform::GFx::AS3::Instances::fl::XML {
public:
    XMLAttr(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual ~XMLAttr();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    bool NameMatches(const Scaleform::GFx::AS3::Instances::fl::XMLAttr &) const;
    const Scaleform::GFx::ASString & GetData() const { return Data; }
    void SetData(const Scaleform::GFx::ASString &data) { Data = data; }
    virtual Scaleform::GFx::AS3::Instances::fl::XML::Kind GetKind() const;
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace & GetCurrNamespace() const;
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> GetQName();
    virtual void ToString(Scaleform::StringBuffer &, long);
    virtual void ToXMLString(Scaleform::StringBuffer &, long, const Scaleform::GFx::AS3::NamespaceArray *, const Scaleform::GFx::AS3::NamespaceArray *);
    virtual Scaleform::GFx::AS3::Boolean3 EqualsInternal(const Scaleform::GFx::AS3::Instances::fl::XML &);
    virtual bool HasSimpleContent() const;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> DeepCopy(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual const Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace() const;
    virtual void ResolveNamespaces(Scaleform::HashSetDH<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString> > > &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual void SetNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual void SetNamespace2(Scaleform::GFx::AS3::Instances::fl::Namespace &);
private:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> Ns;  // 0x50
    Scaleform::GFx::ASString Data;  // 0x58
};

class XMLElement : public Scaleform::GFx::AS3::Instances::fl::XML {
public:
    class CallBack {
    public:
        virtual ~CallBack() { }
        virtual bool Call(unsigned __int64) = 0;
        CallBack(Scaleform::GFx::AS3::Instances::fl::XMLElement &element) : Element(element) { }
    private:
        Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack & operator=(const Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack &);
    protected:
        Scaleform::GFx::AS3::Instances::fl::XMLElement & Element;  // 0x8
    };
    XMLElement(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual ~XMLElement();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual Scaleform::GFx::AS3::Instances::fl::XML::Kind GetKind() const;
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace & GetCurrNamespace() const;
    void AddAttr(Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    bool FindAttr(const Scaleform::GFx::AS3::Multiname &, unsigned __int64 &) const;
    bool FindChild(const Scaleform::GFx::AS3::Multiname &, unsigned __int64 &) const;
    Scaleform::GFx::AS3::Instances::fl::XML * ToXML(const Scaleform::GFx::AS3::Value &) const;
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    void MakeNsPrefix(Scaleform::StringBuffer &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, bool) const;
    void MakeNsSuffix(Scaleform::StringBuffer &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, bool) const;
    unsigned long ForEachAttr(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack &);
    unsigned long ForEachChild(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Instances::fl::XMLElement::CallBack &);
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, 2, Scaleform::ArrayDefaultPolicy> & GetElementAttrs();
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2, Scaleform::ArrayDefaultPolicy> & GetElementChildren() {
        return Children;
    }
    Scaleform::GFx::AS3::Instances::fl::XMLAttr *GetAttr(unsigned __int64 aiValue) const { return Attrs[aiValue]; }
    Scaleform::GFx::AS3::Instances::fl::XML *GetChild(unsigned __int64 aiValue) const { return Children[aiValue]; }
    virtual const Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> * GetInScopeNamespaces() const;
    virtual void AddInScopeNamespace(const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual Scaleform::GFx::AS3::CheckResult AppendChild(const Scaleform::GFx::AS3::Value &);
    virtual void AppendChild(const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &);
    virtual void GetAttributes(Scaleform::GFx::AS3::Instances::fl::XMLList &);
    virtual void GetChildren(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual void GetChildren(Scaleform::GFx::AS3::Instances::fl::XMLList &, Scaleform::GFx::AS3::Instances::fl::XML::Kind, const Scaleform::GFx::ASString *);
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> GetQName();
    virtual void ToString(Scaleform::StringBuffer &, long);
    virtual void ToXMLString(Scaleform::StringBuffer &, long, const Scaleform::GFx::AS3::NamespaceArray *, const Scaleform::GFx::AS3::NamespaceArray *);
    virtual Scaleform::GFx::AS3::Boolean3 EqualsInternal(const Scaleform::GFx::AS3::Instances::fl::XML &);
    virtual bool HasSimpleContent() const;
    virtual bool HasOwnProperty(const Scaleform::GFx::ASString &);
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> DeepCopy(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual Scaleform::GFx::AS3::CheckResult GetChildIndex(unsigned __int64 &) const;
    virtual const Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace() const;
    virtual void SetNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual void SetNamespace2(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual Scaleform::GFx::AS3::CheckResult InsertChildAt(unsigned __int64, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult InsertChildAfter(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult InsertChildBefore(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    virtual void DeleteChildren(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual void DeleteByIndex(unsigned __int64);
    virtual void Normalize();
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace * FindNamespaceByPrefix(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace * FindNamespaceByURI(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual void ResolveNamespaces(Scaleform::HashSetDH<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString> > > &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual Scaleform::GFx::AS3::Instances::fl::XML * RemoveNamespace(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::CheckResult Replace(unsigned __int64, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult Replace(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult AS3Replace(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual void SetChildren(const Scaleform::GFx::AS3::Value &);
protected:
    virtual void GetDescendants(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Instances::fl::XMLList &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual Scaleform::GFx::AS3::PropRef FindDynamicSlot(const Scaleform::GFx::AS3::Multiname &);
private:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> Ns;  // 0x50
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> Namespaces;  // 0x58
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, 2, Scaleform::ArrayDefaultPolicy> Attrs;  // 0x70
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2, Scaleform::ArrayDefaultPolicy> Children;  // 0x88
};

class XMLText : public Scaleform::GFx::AS3::Instances::fl::XML {
public:
    XMLText(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual Scaleform::GFx::AS3::Instances::fl::XML::Kind GetKind() const;
    virtual bool HasSimpleContent() const;
    virtual void ToXMLString(Scaleform::StringBuffer &, long, const Scaleform::GFx::AS3::NamespaceArray *, const Scaleform::GFx::AS3::NamespaceArray *);
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> DeepCopy(Scaleform::GFx::AS3::Instances::fl::XML *);
};

class XMLProcInstr : public Scaleform::GFx::AS3::Instances::fl::XML {
public:
    XMLProcInstr(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual Scaleform::GFx::AS3::Instances::fl::XML::Kind GetKind() const;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> DeepCopy(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> GetQName();
    virtual void ToXMLString(Scaleform::StringBuffer &, long, const Scaleform::GFx::AS3::NamespaceArray *, const Scaleform::GFx::AS3::NamespaceArray *);
    virtual Scaleform::GFx::AS3::Boolean3 EqualsInternal(const Scaleform::GFx::AS3::Instances::fl::XML &);
private:
    Scaleform::GFx::ASString Data;  // 0x50
};

class XMLComment : public Scaleform::GFx::AS3::Instances::fl::XML {
public:
    XMLComment(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual Scaleform::GFx::AS3::Instances::fl::XML::Kind GetKind() const;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML> DeepCopy(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual void ToString(Scaleform::StringBuffer &, long);
    virtual void ToXMLString(Scaleform::StringBuffer &, long, const Scaleform::GFx::AS3::NamespaceArray *, const Scaleform::GFx::AS3::NamespaceArray *);
    virtual Scaleform::GFx::AS3::Boolean3 EqualsInternal(const Scaleform::GFx::AS3::Instances::fl::XML &);
};

}  // namespace fl

}  // namespace Instances

class XMLParser {
public:
    enum Kind {
        kNone,
        kElement,
        kText,
        kComment,
        kDecl,
        kCData,
        kDocType,
        kProcInstr,
    };
    XMLParser(Scaleform::GFx::AS3::InstanceTraits::fl::XML &);
    ~XMLParser();
    Scaleform::GFx::AS3::CheckResult Parse(const Scaleform::StringDataPtr &, unsigned __int64 &, bool);
    Scaleform::GFx::AS3::Instances::fl::XML * GetCurrNode() const { return pCurrElem; }
    void GetRootNodes(Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2, Scaleform::ArrayDefaultPolicy> &) const;
private:
    Scaleform::GFx::AS3::XMLParser & operator=(const Scaleform::GFx::AS3::XMLParser &);
    static void StartElementExpatCallback(void *, const char *, const char **);
    static void EndElementExpatCallback(void *, const char *);
    static void CharacterDataExpatCallback(void *, const char *, int);
    static void CommentExpatCallback(void *, const char *);
    static void DeclExpatCallback(void *, const char *, const char *, int);
    static void StartCDataSectionExpatCallback(void *);
    static void EndCDataSectionExpatCallback(void *);
    static void StartDoctypeDeclExpatCallback(void *, const char *, const char *, const char *, int);
    static void EndDoctypeDeclExpatCallback(void *);
    static void ProcessingInstructionExpatCallback(void *, const char *, const char *);
    static void DefaultExpatCallback(void *, const char *, int);
    void SetNodeKind(Scaleform::GFx::AS3::XMLParser::Kind);
    void PushNodeKind(Scaleform::GFx::AS3::XMLParser::Kind kind) { KindStack.PushBack(kind); }
    void PopNodeKind() { KindStack.PopBack(); }
    const char NsSep;  // 0x0
    Scaleform::GFx::AS3::XMLParser::Kind NodeKind;  // 0x4
    Scaleform::GFx::AS3::InstanceTraits::fl::XML & ITr;  // 0x8
    XML_ParserStruct * Parser;  // 0x10
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> pCurrElem;  // 0x18
    Scaleform::ArrayDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2, Scaleform::ArrayDefaultPolicy> RootElements;  // 0x20
    Scaleform::GFx::ASString Text;  // 0x40
    Scaleform::ArrayDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2, Scaleform::ArrayDefaultPolicy> KindStack;  // 0x48
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
