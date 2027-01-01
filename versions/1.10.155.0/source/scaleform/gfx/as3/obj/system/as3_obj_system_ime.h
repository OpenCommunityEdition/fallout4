#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class IME; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class EventDispatcher; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class IME; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo IMETI;
extern const Scaleform::GFx::AS3::ClassInfo IMECI;

}  // namespace fl_system

namespace ClassTraits {

namespace fl_system {

class IME : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::IME ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher InstanceType;
    IME(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[9];
};

}  // namespace fl_system

}  // namespace ClassTraits

namespace Classes {

namespace fl_system {

class IME : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_conversionModeSet,
        mid_conversionModeGet,
        mid_enabledGet,
        mid_enabledSet,
        mid_doConversion,
        mid_setCompositionString,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_system::IME SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::IME ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::IME;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::IMETI; }
    IME(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_system::IME & GetSelf();
public:
    void conversionModeSet(const Scaleform::GFx::ASString &);
    void conversionModeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString conversionModeGet();
    void conversionModeGet(Scaleform::GFx::ASString &);
    bool enabledGet();
    void enabledGet(bool &);
    void enabledSet(bool);
    void enabledSet(const Scaleform::GFx::AS3::Value &, bool);
    void doConversion();
    void doConversion(const Scaleform::GFx::AS3::Value &);
    void setCompositionString(const Scaleform::GFx::ASString &);
    void setCompositionString(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
};

}  // namespace fl_system

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
