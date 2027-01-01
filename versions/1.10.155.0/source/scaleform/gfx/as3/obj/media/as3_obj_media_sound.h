#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media { class Sound; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media { class Sound; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media { class ID3Info; class Sound; class SoundLoaderContext; class SoundTransform; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net { class URLRequest; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media { class Sound; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_media {

extern const Scaleform::GFx::AS3::TypeInfo SoundTI;
extern const Scaleform::GFx::AS3::ClassInfo SoundCI;

}  // namespace fl_media

namespace Instances {

namespace fl_media {

class Sound : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_bytesLoadedGet,
        mid_bytesTotalGet,
        mid_id3Get,
        mid_isBufferingGet,
        mid_lengthGet,
        mid_urlGet,
        mid_close,
        mid_load,
        mid_play,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_media::Sound SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_media::Sound ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_media::SoundTI; }
protected:
    Sound(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    unsigned long bytesLoadedGet();
    void bytesLoadedGet(unsigned long &);
    long bytesTotalGet();
    void bytesTotalGet(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> id3Get();
    void id3Get(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::ID3Info> &);
    bool isBufferingGet();
    void isBufferingGet(bool &);
    double lengthGet();
    void lengthGet(double &);
    Scaleform::GFx::ASString urlGet();
    void urlGet(Scaleform::GFx::ASString &);
    void close();
    void close(const Scaleform::GFx::AS3::Value &);
    void load(Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *);
    void load(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_net::URLRequest *, Scaleform::GFx::AS3::Instances::fl_media::SoundLoaderContext *);
    Scaleform::GFx::AS3::Value play(double, long, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
    void play(Scaleform::GFx::AS3::Value &, double, long, Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *);
};

}  // namespace fl_media

}  // namespace Instances

namespace InstanceTraits {

namespace fl_media {

class Sound : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_media::Sound InstanceType;
    Sound(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_media::Sound> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::Sound> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[9];
    static const Scaleform::GFx::AS3::TypeInfo * tit[14];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[3];
};

}  // namespace fl_media

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_media {

class Sound : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_media::Sound InstanceType;
    Sound(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_media

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
