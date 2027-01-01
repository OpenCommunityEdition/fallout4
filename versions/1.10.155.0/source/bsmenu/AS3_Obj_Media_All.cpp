#include "scaleform/gfx/as3/obj/media/as3_obj_media_camera.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_id3info.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_microphone.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_sound.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundmixer.h"
#include "scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media {

SoundChannel::SoundChannel(InstanceTraits::Traits &arTraits) : fl_events::EventDispatcher(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media {

SoundMixer::SoundMixer(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

SoundLoaderContext::SoundLoaderContext(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media {

SoundTransform::SoundTransform(InstanceTraits::Traits &arTraits) : fl::Object(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

ID3Info::ID3Info(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_media {

Sound::Sound(InstanceTraits::Traits &arTraits) : fl_events::EventDispatcher(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

SoundMixer::SoundMixer(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

SoundLoaderContext::SoundLoaderContext(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_media {

Microphone::Microphone(ClassTraits::Traits &arTraits) : Class(arTraits) {}

Camera::Camera(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

ID3Info::ID3Info(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

Microphone::Microphone(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

Camera::Camera(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

SoundChannel::SoundChannel(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

SoundChannel::SoundChannel(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

SoundTransform::SoundTransform(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

SoundTransform::SoundTransform(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_media {

Sound::Sound(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_media

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_media {

Sound::Sound(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_media
