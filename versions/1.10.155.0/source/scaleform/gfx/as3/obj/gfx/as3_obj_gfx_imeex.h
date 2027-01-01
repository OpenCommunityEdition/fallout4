#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class IMEEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class Sprite; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class EventDispatcher; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx { class IMECandidateListStyle; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class IMEEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo IMEExTI;
extern const Scaleform::GFx::AS3::ClassInfo IMEExCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class IMEEx : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher InstanceType;
    IMEEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[5];
    static const Scaleform::GFx::AS3::TypeInfo * tit[9];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class IMEEx : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_getIMECandidateListStyle,
        mid_setIMECandidateListStyle,
        mid_SendLangBarMessage,
        mid_GetOSVersion,
        mid_GetCompositionString,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::IMEExTI; }
    IMEEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> getIMECandidateListStyle();
    void getIMECandidateListStyle(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> &);
    void setIMECandidateListStyle(Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle *);
    void setIMECandidateListStyle(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle *);
    void SendLangBarMessage(Scaleform::GFx::AS3::Instances::fl_display::Sprite *, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    void SendLangBarMessage(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::Sprite *, const Scaleform::GFx::ASString &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString GetOSVersion();
    void GetOSVersion(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString GetCompositionString();
    void GetCompositionString(Scaleform::GFx::ASString &);
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
