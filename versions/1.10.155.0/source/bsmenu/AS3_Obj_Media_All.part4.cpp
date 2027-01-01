#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1423ba920
// Scaleform::GFx::AS3::ClassTraits::fl_media::Camera::Camera   as3_obj_media_camera.cpp:116
namespace f4m_1423ba930 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_events_EventDispatcher_ctor(ConstructedObject* object);

extern const char DAT_142f06be0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_media_Camera_ctor(ConstructedObject* object)
{
    fl_events_EventDispatcher_ctor(object);
    object->vtable = &DAT_142f06be0;
    return object;
}
}   // namespace f4m_1423ba930

// @f4 0x1423ba950
// Scaleform::GFx::AS3::Classes::fl_media::Camera::Camera   as3_obj_media_camera.cpp:89
namespace f4m_1423ba960 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06c40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Camera_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Camera_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f06c40;
    return this;
}
}   // namespace f4m_1423ba960

// @f4 0x1423ba980
// Scaleform::GFx::AS3::ClassTraits::fl_media::ID3Info::ID3Info   as3_obj_media_id3info.cpp:92
namespace f4m_1423ba990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06e30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_ID3Info_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_ID3Info_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f06e30;
    return this;
}
}   // namespace f4m_1423ba990

// @f4 0x1423ba9b0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info::ID3Info   as3_obj_media_id3info.cpp:70
namespace f4m_1423ba9c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06db0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_ID3Info_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_ID3Info_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f06db0;
    return this;
}
}   // namespace f4m_1423ba9c0

// @f4 0x1423baaf0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Microphone::Microphone   as3_obj_media_microphone.cpp:108
namespace f4m_1423bab00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06e90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Microphone_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Microphone_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f06e90;
    return this;
}
}   // namespace f4m_1423bab00

// @f4 0x1423bab20
// Scaleform::GFx::AS3::Classes::fl_media::Microphone::Microphone   as3_obj_media_microphone.cpp:84
namespace f4m_1423bab30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06ef0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Microphone_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Microphone_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f06ef0;
    return this;
}
}   // namespace f4m_1423bab30

// @f4 0x1423bab50
// Scaleform::GFx::AS3::ClassTraits::fl_media::Sound::Sound   as3_obj_media_sound.cpp:363
namespace f4m_1423bab60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f073e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Sound_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Sound_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f073e0;
    return this;
}
}   // namespace f4m_1423bab60

// @f4 0x1423bab80
// Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound::Sound   as3_obj_media_sound.cpp:341
namespace f4m_1423bab90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07360[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Sound_ctor_2();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Sound_ctor_2()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f07360;
    return this;
}
}   // namespace f4m_1423bab90

// @f4 0x1423babb0
// Scaleform::GFx::AS3::Instances::fl_media::Sound::Sound   as3_obj_media_sound.cpp:78
namespace f4m_1423babc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f072c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_Sound_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_Sound_ctor_3()
{
    fl_events_EventDispatcher_ctor_3(this);
    vftable = DAT_142f072c0;
    return this;
}
}   // namespace f4m_1423babc0

// @f4 0x1423babe0
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundChannel::SoundChannel   as3_obj_media_soundchannel.cpp:204
namespace f4m_1423babf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07260[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundChannel_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundChannel_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f07260;
    return this;
}
}   // namespace f4m_1423babf0

// @f4 0x1423bac10
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel::SoundChannel   as3_obj_media_soundchannel.cpp:182
namespace f4m_1423bac20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f071e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundChannel_ctor_2();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundChannel_ctor_2()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f071e0;
    return this;
}
}   // namespace f4m_1423bac20

// @f4 0x1423bac40
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::SoundChannel   as3_obj_media_soundchannel.cpp:51
namespace f4m_1423bac50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07140[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundChannel_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundChannel_ctor_3()
{
    fl_events_EventDispatcher_ctor_3(this);
    vftable = DAT_142f07140;
    return this;
}
}   // namespace f4m_1423bac50

// @f4 0x1423bac70
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundLoaderContext::SoundLoaderContext   as3_obj_media_soundloadercontext.cpp:82
namespace f4m_1423bac80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundLoaderContext_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundLoaderContext_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f07560;
    return this;
}
}   // namespace f4m_1423bac80

// @f4 0x1423baca0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext::SoundLoaderContext   as3_obj_media_soundloadercontext.cpp:60
namespace f4m_1423bacb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f074e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundLoaderContext_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundLoaderContext_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f074e0;
    return this;
}
}   // namespace f4m_1423bacb0

// @f4 0x1423bad10
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer::SoundMixer   as3_obj_media_soundmixer.cpp:81
namespace f4m_1423bad20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07920[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundMixer_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundMixer_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f07920;
    return this;
}
}   // namespace f4m_1423bad20

// @f4 0x1423bad40
// Scaleform::GFx::AS3::Classes::fl_media::SoundMixer::SoundMixer   as3_obj_media_soundmixer.cpp:53
namespace f4m_1423bad50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07980[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundMixer_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundMixer_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f07980;
    return this;
}
}   // namespace f4m_1423bad50

// @f4 0x1423bad70
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundTransform::SoundTransform   as3_obj_media_soundtransform.cpp:248
namespace f4m_1423bad80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f070e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundTransform_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundTransform_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f070e0;
    return this;
}
}   // namespace f4m_1423bad80

// @f4 0x1423bada0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform::SoundTransform   as3_obj_media_soundtransform.cpp:226
namespace f4m_1423badb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f07060[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundTransform_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundTransform_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f07060;
    return this;
}
}   // namespace f4m_1423badb0

// @f4 0x1423badd0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::SoundTransform   as3_obj_media_soundtransform.cpp:62
namespace f4m_1423bade0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f06fc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_media_SoundTransform_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_media_SoundTransform_ctor_3()
{
    fl_Object_ctor_3(this);
    vftable = DAT_142f06fc0;
    return this;
}
}   // namespace f4m_1423bade0

// @f4 0x1423baf10
// Scaleform::GFx::AS3::ClassTraits::fl_media::Camera::~Camera
namespace f4m_1423baf20 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_Camera_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423baf20

// @f4 0x1423baf80
// Scaleform::GFx::AS3::ClassTraits::fl_media::ID3Info::~ID3Info
namespace f4m_1423baf90 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_ID3Info_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423baf90

// @f4 0x1423bb070
// Scaleform::GFx::AS3::ClassTraits::fl_media::Microphone::~Microphone
namespace f4m_1423bb080 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_Microphone_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb080

// @f4 0x1423bb0e0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Sound::~Sound
namespace f4m_1423bb0f0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_Sound_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb0f0

// @f4 0x1423bb160
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundChannel::~SoundChannel
namespace f4m_1423bb170 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundChannel_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb170

// @f4 0x1423bb1e0
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundLoaderContext::~SoundLoaderContext
namespace f4m_1423bb1f0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundLoaderContext_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb1f0

// @f4 0x1423bb260
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer::~SoundMixer
namespace f4m_1423bb270 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundMixer_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb270

// @f4 0x1423bb2d0
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundTransform::~SoundTransform
namespace f4m_1423bb2e0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_media_SoundTransform_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bb2e0

// @f4 0x1423bb350
// Scaleform::GFx::AS3::ClassTraits::fl_media::Camera::`scalar deleting destructor'
namespace f4m_1423bb360 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_Camera_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb360

// @f4 0x1423bb3c0
// Scaleform::GFx::AS3::Classes::fl_media::Camera::`scalar deleting destructor'
namespace f4m_1423bb3d0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_media_Camera_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb3d0

// @f4 0x1423bb400
// Scaleform::GFx::AS3::ClassTraits::fl_media::ID3Info::`scalar deleting destructor'
namespace f4m_1423bb410 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object);

struct GcPointer
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    void** dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    GcPointer objectLink;
    GcPointer ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    GcPointer retainedObject;

    ScriptObject* fl_media_ID3Info_scalar_deleting_destructor(unsigned deleteFlags);
};

void AS3_Traits_dtor(ScriptObject* object);

ScriptObject* ScriptObject::fl_media_ID3Info_scalar_deleting_destructor(unsigned deleteFlags)
{
    retainedObject.Release();
    AS3_Traits_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1423bb410

// @f4 0x1423bb470
// Scaleform::GFx::AS3::InstanceTraits::fl_media::ID3Info::`scalar deleting destructor'
namespace f4m_1423bb480 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb480(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb480

// @f4 0x1423bb4f0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Microphone::`scalar deleting destructor'
namespace f4m_1423bb500 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_Microphone_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb500

// @f4 0x1423bb560
// Scaleform::GFx::AS3::Classes::fl_media::Microphone::`scalar deleting destructor'
namespace f4m_1423bb570 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_media_Microphone_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb570

// @f4 0x1423bb5a0
// Scaleform::GFx::AS3::ClassTraits::fl_media::Sound::`scalar deleting destructor'
namespace f4m_1423bb5b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_Sound_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb5b0

// @f4 0x1423bb610
// Scaleform::GFx::AS3::InstanceTraits::fl_media::Sound::`scalar deleting destructor'
namespace f4m_1423bb620 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb620(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb620

// @f4 0x1423bb650
// Scaleform::GFx::AS3::Instances::fl_media::Sound::`scalar deleting destructor'
namespace f4m_1423bb660 {
extern "C" void fl_events_EventDispatcher_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Destroy(unsigned int flag);
};

void *ObjectStub::Destroy(unsigned int flag)
{
    fl_events_EventDispatcher_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1423bb660

// @f4 0x1423bb690
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundChannel::`scalar deleting destructor'
namespace f4m_1423bb6a0 {
struct Allocator_1423bb6a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_1423bb6a0* Scaleform_Memory_pGlobalHeap;

struct Resource_1423bb6a0
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void AS3_RefCountBaseGC_ReleaseInternal(Resource_1423bb6a0* resource);

struct Object_1423bb6a0
{
    Object_1423bb6a0* fl_media_SoundChannel_scalar_deleting_destructor(uint32_t flags);

    uint8_t unk00[0xC8];
    // 0xC8: a resource pointer, or a tagged value when the low bit is set
    Resource_1423bb6a0* resource;
};

void AS3_Traits_dtor(Object_1423bb6a0* object); // base destructor

// Deleting destructor: releases the resource, runs the base destructor and frees the object when bit 0 is set.
Object_1423bb6a0* Object_1423bb6a0::fl_media_SoundChannel_scalar_deleting_destructor(uint32_t flags)
{
    Resource_1423bb6a0* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<Resource_1423bb6a0*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(r);
            }
        }
    }
    AS3_Traits_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1423bb6a0

// @f4 0x1423bb700
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundChannel::`scalar deleting destructor'
namespace f4m_1423bb710 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb710(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb710

// @f4 0x1423bb740
// Scaleform::GFx::AS3::Instances::fl_media::SoundChannel::`scalar deleting destructor'
namespace f4m_1423bb750 {
struct Deletable;

// The allocator singleton: a virtual interface whose Free slot the deleting destructor uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* Scaleform_Memory_pGlobalHeap;
extern "C" void fl_events_EventDispatcher_dtor(Deletable* self);

// Destroys the object and releases its storage through the allocator when the low flag asks for it.
// src: reasoned name
Deletable* Deletable_ScalarDeletingDtor(Deletable* self, unsigned int flags)
{
    fl_events_EventDispatcher_dtor(self);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace f4m_1423bb750

// @f4 0x1423bb780
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundLoaderContext::`scalar deleting destructor'
namespace f4m_1423bb790 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_SoundLoaderContext_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb790

// @f4 0x1423bb7f0
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundLoaderContext::`scalar deleting destructor'
namespace f4m_1423bb800 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb800(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb800

// @f4 0x1423bb870
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundMixer::`scalar deleting destructor'
namespace f4m_1423bb880 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_media_SoundMixer_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb880

// @f4 0x1423bb8e0
// Scaleform::GFx::AS3::Classes::fl_media::SoundMixer::`scalar deleting destructor'
namespace f4m_1423bb8f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_media_SoundMixer_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb8f0

// @f4 0x1423bb920
// Scaleform::GFx::AS3::ClassTraits::fl_media::SoundTransform::`scalar deleting destructor'
namespace f4m_1423bb930 {
// Deleting destructor of a Scaleform AS3 object holding one garbage-collected reference: releases the reference (a
// tagged pointer with bit 0 set is only untagged), runs the base destructor and returns the object to the global
// heap when asked to.  The classes are stand-ins (the real ones are unknown).

class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Free(void* a_memory);  // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // the global heap

struct RefCountBaseGC
{
	void Release()
	{
		uint32_t count = refCount;
		if (count & 0x3FFFFF) {
			refCount = count - 1;
			AS3_RefCountBaseGC_ReleaseInternal();
		}
	}

	void AS3_RefCountBaseGC_ReleaseInternal() throw();  // release internal

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint32_t refCount;  // 20
};

struct GCReference
{
	~GCReference()
	{
		if (object) {
			if ((uintptr_t)object & 1)
				object = reinterpret_cast<RefCountBaseGC*>((uintptr_t)object - 1);
			else
				object->Release();
		}
	}

	RefCountBaseGC* object;  // 00
};

class __declspec(novtable) AS3ObjectBase
{
public:
	virtual ~AS3ObjectBase() { AS3_Traits_dtor(); }

	void AS3_Traits_dtor() throw();  // base destructor

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
};

template <int SIZE>
class AS3ObjectWithReference : public AS3ObjectBase
{
public:
	AS3ObjectWithReference() {}

	static void operator delete(void* a_memory) { Scaleform_Memory_pGlobalHeap->Free(a_memory); }

	GCReference reference;  // C8
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AS3ObjectWithReference<0xD0>::AS3ObjectWithReference();
}   // namespace f4m_1423bb930

// @f4 0x1423bb990
// Scaleform::GFx::AS3::InstanceTraits::fl_media::SoundTransform::`scalar deleting destructor'
namespace f4m_1423bb9a0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb9a0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bb9a0

// @f4 0x1423bb9d0
// Scaleform::GFx::AS3::Instances::fl_media::SoundTransform::`scalar deleting destructor'
namespace f4m_1423bb9e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_media_SoundTransform_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb9e0
