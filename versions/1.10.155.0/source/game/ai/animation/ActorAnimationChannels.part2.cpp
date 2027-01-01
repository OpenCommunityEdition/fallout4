#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab2b70
// `anonymous namespace'::`dynamic initializer for 'fControllerIronSightMultSC''   actoranimationchannels.cpp:49
namespace f4m_142ab2b80 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14379b6e0;

void SettingT_InitCollection();
void destroy_fControllerIronSightMultSC();
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fControllerIronSightMultSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14379b6e0);
	etMemContextS = saved;
	return atexit_f(destroy_fControllerIronSightMultSC);
}
}   // namespace f4m_142ab2b80

// @f4 0x142ab2be0
// `anonymous namespace'::`dynamic initializer for 'fControllerXMaxSC''   actoranimationchannels.cpp:45
namespace f4m_142ab2bf0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fControllerXMaxSC();
extern "C" uint8_t DAT_14379b680[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2bf0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b680);
    etMemContextS = prev;
    atexit_f(destroy_fControllerXMaxSC);
}
}   // namespace f4m_142ab2bf0

// @f4 0x142ab2c50
// `anonymous namespace'::`dynamic initializer for 'fControllerXOffsetSC''   actoranimationchannels.cpp:50
namespace f4m_142ab2c60 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14379b6f8;

void SettingT_InitCollection();
void DestroyINISetting_fControllerXOffset_Animation();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fControllerXOffsetSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14379b6f8);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fControllerXOffset_Animation);
}
}   // namespace f4m_142ab2c60

// @f4 0x142ab2cc0
// `anonymous namespace'::`dynamic initializer for 'fControllerXSpeedSC''   actoranimationchannels.cpp:47
namespace f4m_142ab2cd0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fControllerXSpeedSC();
extern "C" uint8_t DAT_14379b6b0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2cd0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b6b0);
    etMemContextS = prev;
    atexit_f(destroy_fControllerXSpeedSC);
}
}   // namespace f4m_142ab2cd0

// @f4 0x142ab2d30
// `anonymous namespace'::`dynamic initializer for 'fControllerYMaxSC''   actoranimationchannels.cpp:46
namespace f4m_142ab2d40 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fControllerYMaxSC();
extern "C" uint8_t DAT_14379b698[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2d40() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b698);
    etMemContextS = prev;
    atexit_f(destroy_fControllerYMaxSC);
}
}   // namespace f4m_142ab2d40

// @f4 0x142ab2da0
// `anonymous namespace'::`dynamic initializer for 'fControllerYOffsetSC''   actoranimationchannels.cpp:51
namespace f4m_142ab2db0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14379b710;

void SettingT_InitCollection();
void DestroyINISetting_fControllerYOffset_Animation();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fControllerYOffsetSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14379b710);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fControllerYOffset_Animation);
}
}   // namespace f4m_142ab2db0

// @f4 0x142ab2e10
// `anonymous namespace'::`dynamic initializer for 'fControllerYSpeedSC''   actoranimationchannels.cpp:48
namespace f4m_142ab2e20 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fControllerYSpeedSC();
extern "C" uint8_t DAT_14379b6c8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2e20() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b6c8);
    etMemContextS = prev;
    atexit_f(destroy_fControllerYSpeedSC);
}
}   // namespace f4m_142ab2e20

// @f4 0x142ab2e80
// `anonymous namespace'::`dynamic initializer for 'fDirectionDeadZoneS''   actoranimationchannels.cpp:36
namespace f4m_142ab2e90 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14379b5a8;

void SettingT_InitCollection();
void DestroyINISetting_fDirectionDeadZone();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDirectionDeadZoneS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14379b5a8);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fDirectionDeadZone);
}
}   // namespace f4m_142ab2e90

// @f4 0x142ab2ef0
// `anonymous namespace'::`dynamic initializer for 'fDirectionSmoothedAccelerationSC''   actoranimationchannels.cpp:44
namespace f4m_142ab2f00 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14379b668;

void SettingT_InitCollection();
void DestroyINISetting_fDirectionSmoothedAcceleration_Animation();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDirectionSmoothedAccelerationSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14379b668);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fDirectionSmoothedAcceleration_Animation);
}
}   // namespace f4m_142ab2f00

// @f4 0x142ab2f60
// `anonymous namespace'::`dynamic initializer for 'fDirectionSmoothedMaxSpeedSC''   actoranimationchannels.cpp:43
namespace f4m_142ab2f70 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDirectionSmoothedMaxSpeedSC();
extern "C" uint8_t DAT_14379b650[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2f70() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b650);
    etMemContextS = prev;
    atexit_f(destroy_fDirectionSmoothedMaxSpeedSC);
}
}   // namespace f4m_142ab2f70

// @f4 0x142ab3010
// `anonymous namespace'::`dynamic initializer for 'fPlayerFirstSpeedBlendOutTimeSC''   actoranimationchannels.cpp:42
namespace f4m_142ab3020 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPlayerFirstSpeedBlendOutTimeSC();
extern "C" uint8_t DAT_14379b638[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab3020() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b638);
    etMemContextS = prev;
    atexit_f(destroy_fPlayerFirstSpeedBlendOutTimeSC);
}
}   // namespace f4m_142ab3020

// @f4 0x142ab30f0
// `anonymous namespace'::`dynamic initializer for 'fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC''   actoranimationchannels.cpp:40
namespace f4m_142ab3100 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC();
extern "C" uint8_t DAT_14379b608[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab3100() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b608);
    etMemContextS = prev;
    atexit_f(destroy_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC);
}
}   // namespace f4m_142ab3100

// @f4 0x142ab3160
// `anonymous namespace'::`dynamic initializer for 'fRotationSpeedBlendOutTimeSC''   actoranimationchannels.cpp:39
namespace f4m_142ab3170 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fRotationSpeedBlendOutTimeSC();
extern "C" uint8_t DAT_14379b5f0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab3170() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14379b5f0);
    etMemContextS = prev;
    atexit_f(destroy_fRotationSpeedBlendOutTimeSC);
}
}   // namespace f4m_142ab3170

// @f4 0x142ab3240
// `anonymous namespace'::`dynamic initializer for 'fRotationSpeedDeltaSmoothedMaxSpeedSC''   actoranimationchannels.cpp:37
namespace f4m_142ab3250 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14379b5c0;

void SettingT_InitCollection();
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fRotationSpeedDeltaSmoothedMaxSpeedSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14379b5c0);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation);
}
}   // namespace f4m_142ab3250
