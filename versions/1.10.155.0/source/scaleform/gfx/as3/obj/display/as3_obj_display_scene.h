#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class Sprite; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class Scene; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class Scene; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class Scene; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class Scene; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo SceneTI;
extern const Scaleform::GFx::AS3::ClassInfo SceneCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class Scene : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_labelsGet,
        mid_nameGet,
        mid_numFramesGet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::Scene SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::Scene ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::SceneTI; }
protected:
    Scene(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    void Set(Scaleform::GFx::Sprite *);
    void Set(const Scaleform::GFx::MovieDataDef::SceneInfo *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> labelsGet();
    void labelsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    Scaleform::GFx::ASString nameGet();
    void nameGet(Scaleform::GFx::ASString &);
    long numFramesGet();
    void numFramesGet(long &);
    const Scaleform::GFx::MovieDataDef::SceneInfo * SceneInfo;  // 0x40
    Scaleform::Ptr<Scaleform::GFx::Sprite> SpriteObj;  // 0x48
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class Scene : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::Scene InstanceType;
    Scene(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Scene> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[3];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class Scene : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::Scene InstanceType;
    Scene(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
