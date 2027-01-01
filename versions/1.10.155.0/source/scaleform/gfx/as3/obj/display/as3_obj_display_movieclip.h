#pragma once
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h"
#include "scaleform/gfx/gfx_moviedef.h"

namespace Scaleform { class MemoryHeap; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class Sprite; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class MovieClip; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class MovieClip; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class MovieClip; class Scene; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class MovieClip; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo MovieClipTI;
extern const Scaleform::GFx::AS3::ClassInfo MovieClipCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class MovieClip : public Scaleform::GFx::AS3::Instances::fl_display::Sprite {
public:
    enum MethodID {
        mid_currentFrameGet,
        mid_currentFrameLabelGet,
        mid_currentLabelGet,
        mid_currentLabelsGet,
        mid_currentSceneGet,
        mid_enabledGet,
        mid_enabledSet,
        mid_framesLoadedGet,
        mid_scenesGet,
        mid_totalFramesGet,
        mid_trackAsMenuGet,
        mid_trackAsMenuSet,
        mid_addFrameScript,
        mid_gotoAndPlay,
        mid_gotoAndStop,
        mid_nextFrame,
        mid_nextScene,
        mid_play,
        mid_prevFrame,
        mid_prevScene,
        mid_stop,
    };
    class FrameScript {
    public:
        struct Descr {
            Descr(const Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr & descr) : Method(descr.Method), Frame(descr.Frame) {
            }

            Descr(unsigned int frame, const Scaleform::GFx::AS3::Value & method) : Method(method), Frame(frame) { }
            Descr();
            bool operator<(const Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr &) const;
            Scaleform::GFx::AS3::Value Method;  // 0x0
            unsigned int Frame;  // 0x20
        };
    private:
        Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr * GetDescs() const {
            return reinterpret_cast<Descr *>(pData + (FrameCnt + 31) / 32 * 4);
        }

        unsigned __int64 GetDescSize(unsigned int descrCnt) const { return (FrameCnt + 31) / 32 * 4 + descrCnt * sizeof(Descr); }
    public:
        FrameScript() : pData(NULL), DescrCnt(0), FrameCnt(0) { }
        ~FrameScript();
        void Set(Scaleform::MemoryHeap *, unsigned int, unsigned int, const Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr *);
        const Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr * Get(unsigned int);
        void Clear();
        bool IsEmpty() const { return DescrCnt == 0; }
        void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    private:
        unsigned char * pData;  // 0x0
        unsigned short DescrCnt;  // 0x8
        unsigned short FrameCnt;  // 0xa
    };
    typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::MovieClip ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::MovieClipTI; }
protected:
    MovieClip(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> CreateFakeScene();
    const Scaleform::GFx::MovieDataDef::SceneInfo * GetSceneInfo(unsigned int) const;
    const Scaleform::GFx::MovieDataDef::SceneInfo * GetSceneInfoByName(const Scaleform::GFx::ASString &) const;
    bool GetLabeledFrame(Scaleform::GFx::Sprite *, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, unsigned int *);
public:
    virtual bool HasFrameScript() const;
    virtual bool GetFrameScript(unsigned int, Scaleform::GFx::AS3::Value *);
    virtual bool IsMovieClip() const { return true; }
    long currentFrameGet();
    void currentFrameGet(long &);
    Scaleform::GFx::ASString currentFrameLabelGet();
    void currentFrameLabelGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString currentLabelGet();
    void currentLabelGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> currentLabelsGet();
    void currentLabelsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> currentSceneGet();
    void currentSceneGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> &);
    bool enabledGet();
    void enabledGet(bool &);
    void enabledSet(bool);
    void enabledSet(const Scaleform::GFx::AS3::Value &, bool);
    long framesLoadedGet();
    void framesLoadedGet(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> scenesGet();
    void scenesGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    long totalFramesGet();
    void totalFramesGet(long &);
    bool trackAsMenuGet();
    void trackAsMenuGet(bool &);
    void trackAsMenuSet(bool);
    void trackAsMenuSet(const Scaleform::GFx::AS3::Value &, bool);
    void addFrameScript(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void gotoAndPlay(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void gotoAndPlay(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void gotoAndStop(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void gotoAndStop(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void nextFrame();
    void nextFrame(const Scaleform::GFx::AS3::Value &);
    void nextScene();
    void nextScene(const Scaleform::GFx::AS3::Value &);
    void play();
    void play(const Scaleform::GFx::AS3::Value &);
    void prevFrame();
    void prevFrame(const Scaleform::GFx::AS3::Value &);
    void prevScene();
    void prevScene(const Scaleform::GFx::AS3::Value &);
    void stop();
    void stop(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript mFrameScript;  // 0x80
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class MovieClip : public Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip InstanceType;
    MovieClip(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::MovieClip> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::MovieClip> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[21];
    static const Scaleform::GFx::AS3::TypeInfo * tit[27];
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class MovieClip : public Scaleform::GFx::AS3::ClassTraits::fl_display::Sprite {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip InstanceType;
    MovieClip(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
