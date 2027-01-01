#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_event.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class IMEEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx { class IMEEventEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class IMEEventEx; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class IMEEventEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo IMEEventExTI;
extern const Scaleform::GFx::AS3::ClassInfo IMEEventExCI;

}  // namespace fl_gfx

namespace Instances {

namespace fl_gfx {

class IMEEventEx : public Scaleform::GFx::AS3::Instances::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::IMEEventExTI; }
protected:
    IMEEventEx(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void SetMessage(const char *apString) { message = apString; }
    Scaleform::GFx::ASString message;  // 0x60
};

}  // namespace fl_gfx

}  // namespace Instances

namespace InstanceTraits {

namespace fl_gfx {

class IMEEventEx : public Scaleform::GFx::AS3::InstanceTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx InstanceType;
    IMEEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
};

}  // namespace fl_gfx

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_gfx {

class IMEEventEx : public Scaleform::GFx::AS3::ClassTraits::fl_events::Event {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx InstanceType;
    IMEEventEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[8];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class IMEEventEx : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::IMEEventExTI; }
    IMEEventEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx & GetSelf();
public:
    const char * SET_CURRENT_INPUT_LANGUAGE;  // 0x50
    const char * SET_SUPPORTED_LANGUAGES;  // 0x58
    const char * SET_SUPPORTED_IMENAMES;  // 0x60
    const char * SET_IMENAME;  // 0x68
    const char * SET_CURRENT_LANGUAGE;  // 0x70
    const char * REMOVE_STATUS_WINDOW;  // 0x78
    const char * DISPLAY_STATUS_WINDOW;  // 0x80
    const char * SET_CONVERSION_STATUS;  // 0x88
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
