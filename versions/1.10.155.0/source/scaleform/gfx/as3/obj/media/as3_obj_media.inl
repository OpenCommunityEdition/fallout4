#pragma once
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_sound.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.h"

// What the combined source of the package fl_media has inline: the default arguments of its methods and the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <>
inline double GetMethodDefArg<Instances::fl_media::Sound, 8, 0, double>(StringManager &) {
    return 0;
}

}  // namespace Impl

inline Instances::fl_media::Sound::Sound(InstanceTraits::Traits &t) : EventDispatcher(t) { }

inline Instances::fl_media::SoundChannel::SoundChannel(InstanceTraits::Traits &t) : EventDispatcher(t) { }

inline Instances::fl_media::SoundLoaderContext::SoundLoaderContext(InstanceTraits::Traits &t) :
    Object(t), bufferTime(1000), checkPolicyFile(false) {
}

inline Instances::fl_media::SoundTransform::SoundTransform(InstanceTraits::Traits &t) : Object(t) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
