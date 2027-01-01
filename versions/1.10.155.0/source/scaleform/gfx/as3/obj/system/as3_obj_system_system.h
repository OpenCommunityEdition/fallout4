#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class System; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class System; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo SystemTI;
extern const Scaleform::GFx::AS3::ClassInfo SystemCI;

}  // namespace fl_system

namespace ClassTraits {

namespace fl_system {

class System : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::System ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    System(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[1];
    static const Scaleform::GFx::AS3::ThunkInfo ti[7];
    static const Scaleform::GFx::AS3::TypeInfo * tit[9];
};

}  // namespace fl_system

}  // namespace ClassTraits

namespace Classes {

namespace fl_system {

class System : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_imeGet,
        mid_totalMemoryGet,
        mid_exit,
        mid_gc,
        mid_pause,
        mid_resume,
        mid_setClipboard,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_system::System SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::System ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::System;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::SystemTI; }
    System(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_system::System & GetSelf();
public:
    Scaleform::GFx::AS3::Value imeGet();
    void imeGet(Scaleform::GFx::AS3::Value &);
    unsigned long totalMemoryGet();
    void totalMemoryGet(unsigned long &);
    void exit(unsigned long);
    void exit(const Scaleform::GFx::AS3::Value &, unsigned long);
    void gc();
    void gc(const Scaleform::GFx::AS3::Value &);
    void pause();
    void pause(const Scaleform::GFx::AS3::Value &);
    void resume();
    void resume(const Scaleform::GFx::AS3::Value &);
    void setClipboard(const Scaleform::GFx::ASString &);
    void setClipboard(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool useCodePage;  // 0x50
};

}  // namespace fl_system

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
