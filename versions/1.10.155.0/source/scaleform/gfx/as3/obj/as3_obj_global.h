#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, class U, class V, class W, class X> class HashSet; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U> struct AllocatorGH; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; class Class; class SlotInfo; class VM; class VMAbcFile; class VMAppDomain; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class ScriptInfo; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class GlobalObjectScript; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class ConstStringHashFn; class GlobalObject; class GlobalObjectCPP; class GlobalObjectScript; class Namespace; class XML; struct ConstStringKey; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class URLRequest; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Instances {

namespace fl {

class GlobalObject : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    virtual void Execute();
protected:
    GlobalObject(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~GlobalObject();
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void Add2VT(const Scaleform::GFx::AS3::ClassInfo &, const Scaleform::GFx::AS3::ThunkInfo &);
};

class GlobalObjectScript : public Scaleform::GFx::AS3::Instances::fl::GlobalObject {
protected:
    GlobalObjectScript(Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript &);
public:
    virtual ~GlobalObjectScript();
    virtual void Execute();
    bool IsInitialized() const;
    void InitUserDefinedClassTraits();
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const;
    const Scaleform::GFx::AS3::Abc::ScriptInfo & GetScript() const;
protected:
    virtual const Scaleform::GFx::AS3::SlotInfo * InitializeOnDemand(const Scaleform::GFx::AS3::SlotInfo *, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, unsigned __int64 &);
private:
    void InitOnDemand();
    bool Initialized;  // 0x40
};

struct ConstStringKey {
    ConstStringKey(const char *);
    bool operator==(const Scaleform::GFx::AS3::Instances::fl::ConstStringKey &) const;
    bool operator!=(const Scaleform::GFx::AS3::Instances::fl::ConstStringKey &) const;
    const char * pChar;  // 0x0
};

class ConstStringHashFn {
public:
    unsigned __int64 operator()(const Scaleform::GFx::AS3::Instances::fl::ConstStringKey &) const;
};

template <class T>
class ConstStringHash : public Scaleform::Hash<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, T, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn, Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, DEPENDENT>, Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, T, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, T, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>, Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, const Scaleform::GFx::AS3::ClassInfo *, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, T, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>, Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, const Scaleform::GFx::AS3::ClassInfo *, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, const Scaleform::GFx::AS3::ClassInfo *, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>::NodeAltHashF, Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, DEPENDENT>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, T, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>, Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::ConstStringKey, const Scaleform::GFx::AS3::ClassInfo *, Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn>::NodeHashF> > > {
};

class GlobalObjectCPP : public Scaleform::GFx::AS3::Instances::fl::GlobalObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP Self;
    GlobalObjectCPP(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~GlobalObjectCPP();
    const Scaleform::GFx::AS3::Value & GetValueArray(Scaleform::GFx::AS3::AbsoluteIndex) const;
    void SetValueArray(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::AS3::Value &);
    const Scaleform::GFx::AS3::SlotInfo & AddFixedSlotValuePair(const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, const Scaleform::GFx::AS3::ClassTraits::Traits *, const Scaleform::GFx::AS3::Value &, unsigned __int64 &);
    void AddFixedSlot(Scaleform::GFx::AS3::Class &);
    const Scaleform::GFx::AS3::SlotInfo & AddFixedSlot(Scaleform::GFx::AS3::Class &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, unsigned __int64 &);
    virtual const Scaleform::GFx::AS3::SlotInfo * InitializeOnDemand(const Scaleform::GFx::AS3::SlotInfo *, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, unsigned __int64 &);
    Scaleform::GFx::AS3::ClassTraits::Traits * GetClassTraits(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void RegisterClassInfoTable(const Scaleform::GFx::AS3::ClassInfo **);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::ASString decodeURI(const Scaleform::GFx::ASString &);
    void decodeURI(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString decodeURIComponent(const Scaleform::GFx::ASString &);
    void decodeURIComponent(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString encodeURI(const Scaleform::GFx::ASString &);
    void encodeURI(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString encodeURIComponent(const Scaleform::GFx::ASString &);
    void encodeURIComponent(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    bool isNaN(double);
    void isNaN(bool &, double);
    bool isFinite(double);
    void isFinite(bool &, double);
    void parseInt(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    double parseFloat(const Scaleform::GFx::ASString &);
    void parseFloat(double &, const Scaleform::GFx::ASString &);
    void escape(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void unescape(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    bool isXMLName(const Scaleform::GFx::AS3::Value &);
    void isXMLName(bool &, const Scaleform::GFx::AS3::Value &);
    void trace();
    void trace(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void print(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void navigateToURL(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, const Scaleform::GFx::ASString &);
    void navigateToURL(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> getClassByAlias(const Scaleform::GFx::ASString &);
    void getClassByAlias(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> &, const Scaleform::GFx::ASString &);
    void registerClassAlias(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Class *);
    void registerClassAlias(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Class *);
    void fscommand(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void clearInterval(unsigned long);
    void clearInterval(const Scaleform::GFx::AS3::Value &, unsigned long);
    void clearTimeout(unsigned long);
    void clearTimeout(const Scaleform::GFx::AS3::Value &, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> describeType(const Scaleform::GFx::AS3::Value &);
    void describeType(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString escapeMultiByte(const Scaleform::GFx::ASString &);
    void escapeMultiByte(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value getDefinitionByName(const Scaleform::GFx::ASString &);
    void getDefinitionByName(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString getQualifiedClassName(const Scaleform::GFx::AS3::Value &);
    void getQualifiedClassName(Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value getQualifiedSuperclassName(const Scaleform::GFx::AS3::Value &);
    void getQualifiedSuperclassName(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    long getTimer();
    void getTimer(long &);
    void setInterval(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void setTimeout(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    Scaleform::GFx::ASString unescapeMultiByte(const Scaleform::GFx::ASString &);
    void unescapeMultiByte(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
private:
    void Add2VT(const Scaleform::GFx::AS3::ClassInfo &, const Scaleform::GFx::AS3::ThunkInfo &);
public:
    static long Ints[5];
    static unsigned long UInts[8];
    static double Numbers[9];
    static const char * Strings[12];
private:
    static Scaleform::GFx::AS3::MemberInfo mi[16];
    Scaleform::GFx::AS3::Instances::fl::ConstStringHash<const Scaleform::GFx::AS3::ClassInfo *> CIRegistrationHash;  // 0x40
    const double PositiveInfinity;  // 0x48
    const double NegativeInfinity;  // 0x50
    const double NaN;  // 0x58
    const Scaleform::GFx::AS3::Value undefined;  // 0x60
    const unsigned long HIDE_NSURI_METHODS;  // 0x80
    const unsigned long INCLUDE_BASES;  // 0x84
    const unsigned long INCLUDE_INTERFACES;  // 0x88
    const unsigned long INCLUDE_VARIABLES;  // 0x8c
    const unsigned long INCLUDE_ACCESSORS;  // 0x90
    const unsigned long INCLUDE_METHODS;  // 0x94
    const unsigned long INCLUDE_METADATA;  // 0x98
    const unsigned long INCLUDE_CONSTRUCTOR;  // 0x9c
    const unsigned long INCLUDE_TRAITS;  // 0xa0
    const unsigned long USE_ITRAITS;  // 0xa4
    const unsigned long HIDE_OBJECT;  // 0xa8
    const unsigned long FLASH10_FLAGS;  // 0xac
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> Values;  // 0xb0
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>, 2, Scaleform::ArrayDefaultPolicy> CTraits;  // 0xc8
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class GlobalObject : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::GlobalObject InstanceType;
    GlobalObject(Scaleform::GFx::AS3::VM &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual bool IsGlobal() const;
    static const Scaleform::GFx::AS3::TypeInfo TInfo;
    static const Scaleform::GFx::AS3::ClassInfo CInfo;
};

class GlobalObjectScript : public Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript InstanceType;
    GlobalObjectScript(Scaleform::GFx::AS3::VMAbcFile &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Abc::ScriptInfo &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual unsigned int GetFixedMemSize() const;
    virtual Scaleform::GFx::AS3::VMAbcFile * GetFilePtr() const;
    Scaleform::GFx::AS3::VMAppDomain & GetAppDomain() const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> MakeInstance();
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const;
    const Scaleform::GFx::AS3::Abc::ScriptInfo & GetScript() const;
private:
    Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript & operator=(const Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> File;  // 0xf0
    const Scaleform::GFx::AS3::Abc::ScriptInfo & Script;  // 0xf8
};

}  // namespace fl

}  // namespace InstanceTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
