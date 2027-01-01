#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external { class ExtensionContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_external { class ExtensionContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_external { class ExtensionContext; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_external { class ExtensionContext; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_external {

extern const Scaleform::GFx::AS3::TypeInfo ExtensionContextTI;
extern const Scaleform::GFx::AS3::ClassInfo ExtensionContextCI;

}  // namespace fl_external

namespace Instances {

namespace fl_external {

class ExtensionContext : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_actionScriptDataGet,
        mid_actionScriptDataSet,
        mid_call,
        mid_dispose,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_external::ExtensionContextTI; }
protected:
    ExtensionContext(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~ExtensionContext();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> actionScriptDataGet();
    void actionScriptDataGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &);
    void actionScriptDataSet(const Scaleform::GFx::AS3::Value &);
    void actionScriptDataSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void call(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void dispose();
    void dispose(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString ExtensionID;  // 0x58
    Scaleform::GFx::ASString ContextID;  // 0x60
};

}  // namespace fl_external

}  // namespace Instances

namespace InstanceTraits {

namespace fl_external {

class ExtensionContext : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext InstanceType;
    ExtensionContext(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[6];
};

}  // namespace fl_external

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_external {

class ExtensionContext : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext InstanceType;
    ExtensionContext(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl_external

}  // namespace ClassTraits

namespace Classes {

namespace fl_external {

class ExtensionContext : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_createExtensionContext,
        mid_getExtensionDirectory,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_external::ExtensionContextTI; }
    ExtensionContext(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> createExtensionContext(const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    void createExtensionContext(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> &, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString getExtensionDirectory(const Scaleform::GFx::ASString &);
    void getExtensionDirectory(Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
};

}  // namespace fl_external

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
