#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class DisplayObject; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class Sprite; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class Sprite; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class Graphics; class Sprite; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Rectangle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class SoundTransform; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class Sprite; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo SpriteTI;
extern const Scaleform::GFx::AS3::ClassInfo SpriteCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class Sprite : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer {
public:
    enum MethodID {
        mid_buttonModeGet,
        mid_buttonModeSet,
        mid_dropTargetGet,
        mid_graphicsGet,
        mid_hitAreaGet,
        mid_hitAreaSet,
        mid_soundTransformGet,
        mid_soundTransformSet,
        mid_useHandCursorGet,
        mid_useHandCursorSet,
        mid_startDrag,
        mid_stopDrag,
        mid_startTouchDrag,
        mid_stopTouchDrag,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::Sprite SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::Sprite ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite;
    virtual bool HasFrameScript() const { return false; }
    virtual bool GetFrameScript(unsigned int, Scaleform::GFx::AS3::Value *) { return false; }
    virtual bool IsMovieClip() const { return false; }
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::SpriteTI; }
protected:
    Sprite(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~Sprite();
    virtual void InitInstance(bool);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual Scaleform::GFx::DisplayObject * CreateStageObject();
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    bool buttonModeGet();
    void buttonModeGet(bool &);
    void buttonModeSet(bool);
    void buttonModeSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> dropTargetGet();
    void dropTargetGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> graphicsGet();
    void graphicsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> hitAreaGet();
    void hitAreaGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> &);
    void hitAreaSet(Scaleform::GFx::AS3::Instances::fl_display::Sprite *);
    void hitAreaSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::Sprite *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> soundTransformGet();
    void soundTransformGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> &);
    void soundTransformSet(Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
    void soundTransformSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
    bool useHandCursorGet();
    void useHandCursorGet(bool &);
    void useHandCursorSet(bool);
    void useHandCursorSet(const Scaleform::GFx::AS3::Value &, bool);
    void startDrag(bool, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void startDrag(const Scaleform::GFx::AS3::Value &, bool, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void stopDrag();
    void stopDrag(const Scaleform::GFx::AS3::Value &);
    void startTouchDrag(long, bool, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void startTouchDrag(const Scaleform::GFx::AS3::Value &, long, bool, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *);
    void stopTouchDrag(long);
    void stopTouchDrag(const Scaleform::GFx::AS3::Value &, long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> pGraphics;  // 0x78
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class Sprite : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::Sprite InstanceType;
    Sprite(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Sprite> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[14];
    static const Scaleform::GFx::AS3::TypeInfo * tit[24];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class Sprite : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObjectContainer {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::Sprite InstanceType;
    Sprite(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
