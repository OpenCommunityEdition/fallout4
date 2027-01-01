#include <stddef.h>
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_camera.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_id3info.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_microphone.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_sound.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundmixer.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.h"
#include "scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h"
#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media {

Camera::Camera(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

Camera::Camera(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> Camera::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Camera(vm, AS3::fl_media::CameraCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::CameraCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const TypeInfo *Camera_tit[29] = {
    &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    NULL, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::NumberTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI,
};

const Abc::ConstValue Camera_dva[2] = {
    {Abc::CONSTANT_True, 0}, {Abc::CONSTANT_Int, 3},
};

const ThunkInfo Camera_ti[19] = {
    {&ThunkInfo::EmptyFunc, &Camera_tit[0], "activityLevel", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[1], "bandwidth", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[2], "currentFPS", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[3], "fps", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[4], "height", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[5], "index", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[6], "keyFrameInterval", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[7], "loopback", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[8], "motionLevel", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[9], "motionTimeout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[10], "muted", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[11], "name", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[12], "quality", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[13], "width", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[14], "setKeyFrameInterval", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[16], "setLoopback", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Camera_tit[18], "setMode", NULL, Abc::NS_Public, CT_Method, 3, 4, 0, 1, &Camera_dva[0]},
    {&ThunkInfo::EmptyFunc, &Camera_tit[23], "setMotionLevel", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &Camera_dva[1]},
    {&ThunkInfo::EmptyFunc, &Camera_tit[26], "setQuality", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

const TypeInfo *Camera_tit[2] = {
    &AS3::fl_media::CameraTI, &AS3::fl::StringTI,
};

const Abc::ConstValue Camera_dva[1] = {
    {Abc::CONSTANT_Null, 0},
};

const ThunkInfo Camera_ti[1] = {
    {&ThunkInfo::EmptyFunc, &Camera_tit[0], "getCamera", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 1, &Camera_dva[0]},
};

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo CameraTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_media::Camera::InstanceType),
    1, 0, 19, 0,
    "Camera", "flash.media", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo CameraCI = {
    &CameraTI,
    ClassTraits::fl_media::Camera::MakeClassTraits,
    ClassTraits::fl_media::Camera_ti,
    NULL,
    InstanceTraits::fl_media::Camera_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const MemberInfo ID3Info::mi[7] = {
    {"album", NULL, offsetof(Instances::fl_media::ID3Info, album), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"artist", NULL, offsetof(Instances::fl_media::ID3Info, artist), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"comment", NULL, offsetof(Instances::fl_media::ID3Info, comment), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"genre", NULL, offsetof(Instances::fl_media::ID3Info, genre), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"songName", NULL, offsetof(Instances::fl_media::ID3Info, songName), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"track", NULL, offsetof(Instances::fl_media::ID3Info, track), Abc::NS_Public, SlotInfo::BT_String, 0},
    {"year", NULL, offsetof(Instances::fl_media::ID3Info, year), Abc::NS_Public, SlotInfo::BT_String, 0},
};

ID3Info::ID3Info(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void ID3Info::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ID3Info &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

ID3Info::ID3Info(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ID3Info::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ID3Info(vm, AS3::fl_media::ID3InfoCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::ID3InfoCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo ID3InfoTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_media::ID3Info::InstanceType),
    0, 0, 0, 7,
    "ID3Info", "flash.media", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ID3InfoCI = {
    &ID3InfoTI,
    ClassTraits::fl_media::ID3Info::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_media::ID3Info::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media {

Microphone::Microphone(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

Microphone::Microphone(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> Microphone::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Microphone(vm, AS3::fl_media::MicrophoneCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::MicrophoneCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const TypeInfo *Microphone_tit[23] = {
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::NumberTI,
    &AS3::fl::int_TI,
    &AS3::fl_media::SoundTransformTI,
    NULL, &AS3::fl_media::SoundTransformTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::int_TI,
    NULL, &AS3::fl::BooleanTI,
};

const Abc::ConstValue Microphone_dva[2] = {
    {Abc::CONSTANT_True, 0}, {Abc::CONSTANT_Int, 4},
};

const ThunkInfo Microphone_ti[16] = {
    {&ThunkInfo::EmptyFunc, &Microphone_tit[0], "activityLevel", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[1], "gain", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[2], "gain", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[4], "index", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[5], "muted", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[6], "name", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[7], "rate", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[8], "rate", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[10], "silenceLevel", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[11], "silenceTimeout", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[12], "soundTransform", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[13], "soundTransform", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[15], "useEchoSuppression", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[16], "setLoopBack", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 1, &Microphone_dva[0]},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[18], "setSilenceLevel", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 1, &Microphone_dva[1]},
    {&ThunkInfo::EmptyFunc, &Microphone_tit[21], "setUseEchoSuppression", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

const TypeInfo *Microphone_tit[2] = {
    &AS3::fl_media::MicrophoneTI, &AS3::fl::int_TI,
};

const ThunkInfo Microphone_ti[1] = {
    {&ThunkInfo::EmptyFunc, &Microphone_tit[0], "getMicrophone", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo MicrophoneTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_media::Microphone::InstanceType),
    1, 0, 16, 0,
    "Microphone", "flash.media", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo MicrophoneCI = {
    &MicrophoneTI,
    ClassTraits::fl_media::Microphone::MakeClassTraits,
    ClassTraits::fl_media::Microphone_ti,
    NULL,
    InstanceTraits::fl_media::Microphone_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
double GetMethodDefArg<Instances::fl_media::Sound, 8, 0, double>(StringManager &) {
    return 0;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_bytesLoadedGet, unsigned long>
    TFunc_Instances_Sound_bytesLoadedGet;
typedef ThunkFunc0<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_bytesTotalGet, long> TFunc_Instances_Sound_bytesTotalGet;
typedef ThunkFunc0<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_id3Get, SPtr<Instances::fl_media::ID3Info>>
    TFunc_Instances_Sound_id3Get;
typedef ThunkFunc0<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_isBufferingGet, bool> TFunc_Instances_Sound_isBufferingGet;
typedef ThunkFunc0<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_lengthGet, double> TFunc_Instances_Sound_lengthGet;
typedef ThunkFunc0<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_urlGet, ASString> TFunc_Instances_Sound_urlGet;
typedef ThunkFunc0<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_close, const Value> TFunc_Instances_Sound_close;
typedef ThunkFunc2<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_load, const Value, Instances::fl_net::URLRequest *,
                    Instances::fl_media::SoundLoaderContext *> TFunc_Instances_Sound_load;
typedef ThunkFunc3<Instances::fl_media::Sound, Instances::fl_media::Sound::mid_play, Value, double, long,
                    Instances::fl_media::SoundTransform *> TFunc_Instances_Sound_play;

template <> const TFunc_Instances_Sound_bytesLoadedGet::TMethod TFunc_Instances_Sound_bytesLoadedGet::Method
    = &Instances::fl_media::Sound::bytesLoadedGet;
template <> const TFunc_Instances_Sound_bytesTotalGet::TMethod TFunc_Instances_Sound_bytesTotalGet::Method
    = &Instances::fl_media::Sound::bytesTotalGet;
template <> const TFunc_Instances_Sound_id3Get::TMethod TFunc_Instances_Sound_id3Get::Method = &Instances::fl_media::Sound::id3Get;
template <> const TFunc_Instances_Sound_isBufferingGet::TMethod TFunc_Instances_Sound_isBufferingGet::Method
    = &Instances::fl_media::Sound::isBufferingGet;
template <> const TFunc_Instances_Sound_lengthGet::TMethod TFunc_Instances_Sound_lengthGet::Method = &Instances::fl_media::Sound::lengthGet;
template <> const TFunc_Instances_Sound_urlGet::TMethod TFunc_Instances_Sound_urlGet::Method = &Instances::fl_media::Sound::urlGet;
template <> const TFunc_Instances_Sound_close::TMethod TFunc_Instances_Sound_close::Method = &Instances::fl_media::Sound::close;
template <> const TFunc_Instances_Sound_load::TMethod TFunc_Instances_Sound_load::Method = &Instances::fl_media::Sound::load;
template <> const TFunc_Instances_Sound_play::TMethod TFunc_Instances_Sound_play::Method = &Instances::fl_media::Sound::play;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media {

Sound::Sound(InstanceTraits::Traits &t) : EventDispatcher(t) {}

void Sound::bytesLoadedGet(unsigned long &) {
    WARN_NOT_IMPLEMENTED("Sound::bytesLoadedGet");
}

void Sound::bytesTotalGet(long &) {
    WARN_NOT_IMPLEMENTED("Sound::bytesTotalGet");
}

void Sound::id3Get(SPtr<ID3Info> &) {
    WARN_NOT_IMPLEMENTED("Sound::id3Get");
}

void Sound::isBufferingGet(bool &) {
    WARN_NOT_IMPLEMENTED("Sound::isBufferingGet");
}

void Sound::lengthGet(double &) {
    WARN_NOT_IMPLEMENTED("Sound::lengthGet");
}

void Sound::urlGet(ASString &) {
    WARN_NOT_IMPLEMENTED("Sound::urlGet");
}

void Sound::close(const Value &) {
    WARN_NOT_IMPLEMENTED("Sound::close");
}

void Sound::load(const Value &, fl_net::URLRequest *, SoundLoaderContext *) {
    WARN_NOT_IMPLEMENTED("Sound::load");
}

void Sound::play(Value &, double, long, SoundTransform *) {
    WARN_NOT_IMPLEMENTED("Sound::play");
}

SPtr<ID3Info> Sound::id3Get() {
    SPtr<ID3Info> result;
    WARN_NOT_IMPLEMENTED("Sound::id3Get");
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const TypeInfo *Sound::tit[14] = {
    &AS3::fl::uintTI,
    &AS3::fl::int_TI,
    &AS3::fl_media::ID3InfoTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL,
    NULL, &AS3::fl_net::URLRequestTI, &AS3::fl_media::SoundLoaderContextTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::int_TI, &AS3::fl_media::SoundTransformTI,
};

const Abc::ConstValue Sound::dva[3] = {
    {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Int, 0}, {Abc::CONSTANT_Null, 0},
};

const ThunkInfo Sound::ti[9] = {
    {TFunc_Instances_Sound_bytesLoadedGet::Func, &Sound::tit[0], "bytesLoaded", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sound_bytesTotalGet::Func, &Sound::tit[1], "bytesTotal", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sound_id3Get::Func, &Sound::tit[2], "id3", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sound_isBufferingGet::Func, &Sound::tit[3], "isBuffering", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sound_lengthGet::Func, &Sound::tit[4], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sound_urlGet::Func, &Sound::tit[5], "url", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sound_close::Func, &Sound::tit[6], "close", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Sound_load::Func, &Sound::tit[7], "load", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Sound_play::Func, &Sound::tit[10], "play", NULL, Abc::NS_Public, CT_Method, 0, 3, 0, 3, &Sound::dva[0]},
};

Sound::Sound(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void Sound::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Sound &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

Sound::Sound(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> Sound::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Sound(vm, AS3::fl_media::SoundCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::SoundCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo SoundTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_media::Sound::InstanceType),
    0, 0, 9, 0,
    "Sound", "flash.media", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo SoundCI = {
    &SoundTI,
    ClassTraits::fl_media::Sound::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_media::Sound::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_media::SoundChannel, Instances::fl_media::SoundChannel::mid_leftPeakGet, double>
    TFunc_Instances_SoundChannel_leftPeakGet;
typedef ThunkFunc0<Instances::fl_media::SoundChannel, Instances::fl_media::SoundChannel::mid_positionGet, double>
    TFunc_Instances_SoundChannel_positionGet;
typedef ThunkFunc0<Instances::fl_media::SoundChannel, Instances::fl_media::SoundChannel::mid_rightPeakGet, double>
    TFunc_Instances_SoundChannel_rightPeakGet;
typedef ThunkFunc0<Instances::fl_media::SoundChannel, Instances::fl_media::SoundChannel::mid_soundTransformGet,
                    SPtr<Instances::fl_media::SoundTransform>> TFunc_Instances_SoundChannel_soundTransformGet;
typedef ThunkFunc1<Instances::fl_media::SoundChannel, Instances::fl_media::SoundChannel::mid_soundTransformSet, const Value,
                    Instances::fl_media::SoundTransform *> TFunc_Instances_SoundChannel_soundTransformSet;
typedef ThunkFunc0<Instances::fl_media::SoundChannel, Instances::fl_media::SoundChannel::mid_stop, const Value>
    TFunc_Instances_SoundChannel_stop;

template <> const TFunc_Instances_SoundChannel_leftPeakGet::TMethod TFunc_Instances_SoundChannel_leftPeakGet::Method
    = &Instances::fl_media::SoundChannel::leftPeakGet;
template <> const TFunc_Instances_SoundChannel_positionGet::TMethod TFunc_Instances_SoundChannel_positionGet::Method
    = &Instances::fl_media::SoundChannel::positionGet;
template <> const TFunc_Instances_SoundChannel_rightPeakGet::TMethod TFunc_Instances_SoundChannel_rightPeakGet::Method
    = &Instances::fl_media::SoundChannel::rightPeakGet;
template <> const TFunc_Instances_SoundChannel_soundTransformGet::TMethod TFunc_Instances_SoundChannel_soundTransformGet::Method
    = &Instances::fl_media::SoundChannel::soundTransformGet;
template <> const TFunc_Instances_SoundChannel_soundTransformSet::TMethod TFunc_Instances_SoundChannel_soundTransformSet::Method
    = &Instances::fl_media::SoundChannel::soundTransformSet;
template <> const TFunc_Instances_SoundChannel_stop::TMethod TFunc_Instances_SoundChannel_stop::Method
    = &Instances::fl_media::SoundChannel::stop;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media {

SoundChannel::SoundChannel(InstanceTraits::Traits &t) : EventDispatcher(t) {}

void SoundChannel::leftPeakGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundChannel::leftPeakGet");
}

void SoundChannel::positionGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundChannel::positionGet");
}

void SoundChannel::rightPeakGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundChannel::rightPeakGet");
}

void SoundChannel::soundTransformGet(SPtr<SoundTransform> &) {
    WARN_NOT_IMPLEMENTED("SoundChannel::soundTransformGet");
}

void SoundChannel::soundTransformSet(const Value &, SoundTransform *) {
    WARN_NOT_IMPLEMENTED("SoundChannel::soundTransformSet");
}

void SoundChannel::stop(const Value &) {
    WARN_NOT_IMPLEMENTED("SoundChannel::stop");
}

SPtr<SoundTransform> SoundChannel::soundTransformGet() {
    SPtr<SoundTransform> result;
    WARN_NOT_IMPLEMENTED("SoundChannel::soundTransformGet");
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const TypeInfo *SoundChannel::tit[7] = {
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl_media::SoundTransformTI,
    NULL, &AS3::fl_media::SoundTransformTI,
    NULL,
};

const ThunkInfo SoundChannel::ti[6] = {
    {TFunc_Instances_SoundChannel_leftPeakGet::Func, &SoundChannel::tit[0], "leftPeak", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SoundChannel_positionGet::Func, &SoundChannel::tit[1], "position", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SoundChannel_rightPeakGet::Func, &SoundChannel::tit[2], "rightPeak", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SoundChannel_soundTransformGet::Func, &SoundChannel::tit[3], "soundTransform", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_SoundChannel_soundTransformSet::Func, &SoundChannel::tit[4], "soundTransform", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_SoundChannel_stop::Func, &SoundChannel::tit[6], "stop", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

SoundChannel::SoundChannel(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void SoundChannel::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<SoundChannel &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

SoundChannel::SoundChannel(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> SoundChannel::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SoundChannel(vm, AS3::fl_media::SoundChannelCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::SoundChannelCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo SoundChannelTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_media::SoundChannel::InstanceType),
    0, 0, 6, 0,
    "SoundChannel", "flash.media", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo SoundChannelCI = {
    &SoundChannelTI,
    ClassTraits::fl_media::SoundChannel::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_media::SoundChannel::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media {

SoundLoaderContext::SoundLoaderContext(InstanceTraits::Traits &t) :
    Object(t), bufferTime(1000), checkPolicyFile(false) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const MemberInfo SoundLoaderContext::mi[2] = {
    {"bufferTime", NULL, offsetof(Instances::fl_media::SoundLoaderContext, bufferTime), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"checkPolicyFile", NULL, offsetof(Instances::fl_media::SoundLoaderContext, checkPolicyFile), Abc::NS_Public, SlotInfo::BT_Boolean, 0},
};

SoundLoaderContext::SoundLoaderContext(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void SoundLoaderContext::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<SoundLoaderContext &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

SoundLoaderContext::SoundLoaderContext(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SoundLoaderContext::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SoundLoaderContext(vm, AS3::fl_media::SoundLoaderContextCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::SoundLoaderContextCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo SoundLoaderContextTI = {
    TypeInfo::CompileTime | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_media::SoundLoaderContext::InstanceType),
    0, 0, 0, 2,
    "SoundLoaderContext", "flash.media", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SoundLoaderContextCI = {
    &SoundLoaderContextTI,
    ClassTraits::fl_media::SoundLoaderContext::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_media::SoundLoaderContext::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media {

SoundMixer::SoundMixer(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

SoundMixer::SoundMixer(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SoundMixer::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SoundMixer(vm, AS3::fl_media::SoundMixerCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::SoundMixerCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const TypeInfo *SoundMixer_tit[4] = {
    NULL, &AS3::fl::int_TI,
    NULL, &AS3::fl_media::SoundTransformTI,
};

const ThunkInfo SoundMixer_ti[2] = {
    {&ThunkInfo::EmptyFunc, &SoundMixer_tit[0], "bufferTime", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &SoundMixer_tit[2], "soundTransform", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

const TypeInfo *SoundMixer_tit[6] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl_utils::ByteArrayTI, &AS3::fl::BooleanTI, &AS3::fl::int_TI,
    NULL,
};

const ThunkInfo SoundMixer_ti[3] = {
    {&ThunkInfo::EmptyFunc, &SoundMixer_tit[0], "areSoundsInaccessible", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &SoundMixer_tit[1], "computeSpectrum", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &SoundMixer_tit[5], "stopAll", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo SoundMixerTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_media::SoundMixer::InstanceType),
    3, 0, 2, 0,
    "SoundMixer", "flash.media", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SoundMixerCI = {
    &SoundMixerTI,
    ClassTraits::fl_media::SoundMixer::MakeClassTraits,
    ClassTraits::fl_media::SoundMixer_ti,
    NULL,
    InstanceTraits::fl_media::SoundMixer_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_leftToLeftGet, double>
    TFunc_Instances_SoundTransform_leftToLeftGet;
typedef ThunkFunc1<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_leftToLeftSet, const Value, double>
    TFunc_Instances_SoundTransform_leftToLeftSet;
typedef ThunkFunc0<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_leftToRightGet, double>
    TFunc_Instances_SoundTransform_leftToRightGet;
typedef ThunkFunc1<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_leftToRightSet, const Value, double>
    TFunc_Instances_SoundTransform_leftToRightSet;
typedef ThunkFunc0<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_panGet, double>
    TFunc_Instances_SoundTransform_panGet;
typedef ThunkFunc1<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_panSet, const Value, double>
    TFunc_Instances_SoundTransform_panSet;
typedef ThunkFunc0<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_rightToLeftGet, double>
    TFunc_Instances_SoundTransform_rightToLeftGet;
typedef ThunkFunc1<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_rightToLeftSet, const Value, double>
    TFunc_Instances_SoundTransform_rightToLeftSet;
typedef ThunkFunc0<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_rightToRightGet, double>
    TFunc_Instances_SoundTransform_rightToRightGet;
typedef ThunkFunc1<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_rightToRightSet, const Value, double>
    TFunc_Instances_SoundTransform_rightToRightSet;
typedef ThunkFunc0<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_volumeGet, double>
    TFunc_Instances_SoundTransform_volumeGet;
typedef ThunkFunc1<Instances::fl_media::SoundTransform, Instances::fl_media::SoundTransform::mid_volumeSet, const Value, double>
    TFunc_Instances_SoundTransform_volumeSet;

template <> const TFunc_Instances_SoundTransform_leftToLeftGet::TMethod TFunc_Instances_SoundTransform_leftToLeftGet::Method
    = &Instances::fl_media::SoundTransform::leftToLeftGet;
template <> const TFunc_Instances_SoundTransform_leftToLeftSet::TMethod TFunc_Instances_SoundTransform_leftToLeftSet::Method
    = &Instances::fl_media::SoundTransform::leftToLeftSet;
template <> const TFunc_Instances_SoundTransform_leftToRightGet::TMethod TFunc_Instances_SoundTransform_leftToRightGet::Method
    = &Instances::fl_media::SoundTransform::leftToRightGet;
template <> const TFunc_Instances_SoundTransform_leftToRightSet::TMethod TFunc_Instances_SoundTransform_leftToRightSet::Method
    = &Instances::fl_media::SoundTransform::leftToRightSet;
template <> const TFunc_Instances_SoundTransform_panGet::TMethod TFunc_Instances_SoundTransform_panGet::Method
    = &Instances::fl_media::SoundTransform::panGet;
template <> const TFunc_Instances_SoundTransform_panSet::TMethod TFunc_Instances_SoundTransform_panSet::Method
    = &Instances::fl_media::SoundTransform::panSet;
template <> const TFunc_Instances_SoundTransform_rightToLeftGet::TMethod TFunc_Instances_SoundTransform_rightToLeftGet::Method
    = &Instances::fl_media::SoundTransform::rightToLeftGet;
template <> const TFunc_Instances_SoundTransform_rightToLeftSet::TMethod TFunc_Instances_SoundTransform_rightToLeftSet::Method
    = &Instances::fl_media::SoundTransform::rightToLeftSet;
template <> const TFunc_Instances_SoundTransform_rightToRightGet::TMethod TFunc_Instances_SoundTransform_rightToRightGet::Method
    = &Instances::fl_media::SoundTransform::rightToRightGet;
template <> const TFunc_Instances_SoundTransform_rightToRightSet::TMethod TFunc_Instances_SoundTransform_rightToRightSet::Method
    = &Instances::fl_media::SoundTransform::rightToRightSet;
template <> const TFunc_Instances_SoundTransform_volumeGet::TMethod TFunc_Instances_SoundTransform_volumeGet::Method
    = &Instances::fl_media::SoundTransform::volumeGet;
template <> const TFunc_Instances_SoundTransform_volumeSet::TMethod TFunc_Instances_SoundTransform_volumeSet::Method
    = &Instances::fl_media::SoundTransform::volumeSet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media {

SoundTransform::SoundTransform(InstanceTraits::Traits &t) : Object(t) {}

void SoundTransform::leftToLeftGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundTransform::leftToLeftGet");
}

void SoundTransform::leftToLeftSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("SoundTransform::leftToLeftSet");
}

void SoundTransform::leftToRightGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundTransform::leftToRightGet");
}

void SoundTransform::leftToRightSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("SoundTransform::leftToRightSet");
}

void SoundTransform::panGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundTransform::panGet");
}

void SoundTransform::panSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("SoundTransform::panSet");
}

void SoundTransform::rightToLeftGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundTransform::rightToLeftGet");
}

void SoundTransform::rightToLeftSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("SoundTransform::rightToLeftSet");
}

void SoundTransform::rightToRightGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundTransform::rightToRightGet");
}

void SoundTransform::rightToRightSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("SoundTransform::rightToRightSet");
}

void SoundTransform::volumeGet(double &) {
    WARN_NOT_IMPLEMENTED("SoundTransform::volumeGet");
}

void SoundTransform::volumeSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("SoundTransform::volumeSet");
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

const TypeInfo *SoundTransform::tit[18] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
};

const ThunkInfo SoundTransform::ti[12] = {
    {TFunc_Instances_SoundTransform_leftToLeftGet::Func, &SoundTransform::tit[0], "leftToLeft", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_SoundTransform_leftToLeftSet::Func, &SoundTransform::tit[1], "leftToLeft", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_SoundTransform_leftToRightGet::Func, &SoundTransform::tit[3], "leftToRight", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_SoundTransform_leftToRightSet::Func, &SoundTransform::tit[4], "leftToRight", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_SoundTransform_panGet::Func, &SoundTransform::tit[6], "pan", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SoundTransform_panSet::Func, &SoundTransform::tit[7], "pan", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_SoundTransform_rightToLeftGet::Func, &SoundTransform::tit[9], "rightToLeft", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_SoundTransform_rightToLeftSet::Func, &SoundTransform::tit[10], "rightToLeft", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_SoundTransform_rightToRightGet::Func, &SoundTransform::tit[12], "rightToRight", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_SoundTransform_rightToRightSet::Func, &SoundTransform::tit[13], "rightToRight", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_SoundTransform_volumeGet::Func, &SoundTransform::tit[15], "volume", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_SoundTransform_volumeSet::Func, &SoundTransform::tit[16], "volume", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

SoundTransform::SoundTransform(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void SoundTransform::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<SoundTransform &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

SoundTransform::SoundTransform(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> SoundTransform::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) SoundTransform(vm, AS3::fl_media::SoundTransformCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_media::SoundTransformCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_media {

const TypeInfo SoundTransformTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_media::SoundTransform::InstanceType),
    0, 0, 12, 0,
    "SoundTransform", "flash.media", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo SoundTransformCI = {
    &SoundTransformTI,
    ClassTraits::fl_media::SoundTransform::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_media::SoundTransform::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_media
