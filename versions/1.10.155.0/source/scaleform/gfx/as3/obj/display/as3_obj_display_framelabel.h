#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_moviedef.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class FrameLabel; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class FrameLabel; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class FrameLabel; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class FrameLabel; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo FrameLabelTI;
extern const Scaleform::GFx::AS3::ClassInfo FrameLabelCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class FrameLabel : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_frameGet,
        mid_nameGet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::FrameLabel SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::FrameLabel ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::FrameLabelTI; }
protected:
    FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void Set(unsigned long frameNum, const Scaleform::GFx::ASString & name) {
        FrameNumber = frameNum;
        FrameName = name;
    }

    void Set(unsigned long firstFrame, const Scaleform::GFx::MovieDataDef::FrameLabelInfo * plabelInfo) {
        FrameNumber = plabelInfo->Number - firstFrame + 1;
        FrameName = plabelInfo->Name;
    }

    long frameGet();
    void frameGet(long &);
    Scaleform::GFx::ASString nameGet();
    void nameGet(Scaleform::GFx::ASString &);
    unsigned long FrameNumber;  // 0x40
    Scaleform::GFx::ASString FrameName;  // 0x48
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class FrameLabel : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::FrameLabel InstanceType;
    FrameLabel(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class FrameLabel : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::FrameLabel InstanceType;
    FrameLabel(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
