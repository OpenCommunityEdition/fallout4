#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x140d1d3e0
// BGSMoviePlayer::Destroy   bgsmovieplayer.cpp:38
namespace f4m_140d1d3f0 {
void MoviePlayer_StopCurrentMovie(char*);
extern char* pMoviePlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_Destroy()
{
    char* value1 = pMoviePlayer;
    MoviePlayer_StopCurrentMovie(value1);
    char* value3 = pMoviePlayer;
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(value3);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[0](value3, 1);
    }
    pMoviePlayer = 0;
}
}   // namespace f4m_140d1d3f0

// @f4 0x140d1d420
// BGSMoviePlayer::BGSMoviePlayer   bgsmovieplayer.cpp:45
namespace f4m_140d1d430 {
extern "C" void MoviePlayer_ctor(void* self);
extern "C" void* BSAudioManager_QInstance();
extern "C" void MoviePlayer_Initialize(void* self, uint8_t flag);
extern "C" void* DAT_142d3a488;

struct BGSMoviePlayer_140d1d430 {
    void* vtable;
};

extern "C" BGSMoviePlayer_140d1d430* BGSMoviePlayer_ctor(BGSMoviePlayer_140d1d430* self)
{
    MoviePlayer_ctor(self);
    self->vtable = &DAT_142d3a488;
    uint8_t* p = static_cast<uint8_t*>(BSAudioManager_QInstance());
    MoviePlayer_Initialize(self, p[0x20c] & 1);
    return self;
}
}   // namespace f4m_140d1d430

// @f4 0x140d1d460
// BGSMoviePlayer::~BGSMoviePlayer   bgsmovieplayer.cpp:50
namespace f4m_140d1d470 {
extern void* DAT_142d3a488[];
void MoviePlayer_Shutdown(void* apThis);
void MoviePlayer_dtor(void* apThis);

void BGSMoviePlayer_dtor(void** apThis)
{
	*apThis = DAT_142d3a488;
	MoviePlayer_Shutdown(apThis);
	MoviePlayer_dtor(apThis);
}
}   // namespace f4m_140d1d470

// @f4 0x140d1d490
// BGSMoviePlayer::MuteAudio   bgsmovieplayer.cpp:56
namespace f4m_140d1d4a0 {
extern int DAT_14378a888;
void TESAudio_PauseUnpauseAllAudio(unsigned char, int);

void BGSMoviePlayer_MuteAudio()
{
    TESAudio_PauseUnpauseAllAudio(1, DAT_14378a888);
}
}   // namespace f4m_140d1d4a0

// @f4 0x140d1d4b0
// BGSMoviePlayer::UnmuteAudio   bgsmovieplayer.cpp:62
namespace f4m_140d1d4c0 {
extern int DAT_14378a888;
void TESAudio_PauseUnpauseAllAudio(int, int);

void BGSMoviePlayer_UnmuteAudio()
{
    TESAudio_PauseUnpauseAllAudio(0, DAT_14378a888);
}
}   // namespace f4m_140d1d4c0

// @f4 0x140d1d4d0
// BGSMoviePlayer::PauseMusic   bgsmovieplayer.cpp:69
namespace f4m_140d1d4e0 {
void BSMusicEvent_ProcessEvent(void*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_PauseMusic()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = DAT_142c4bb83;
    out1.f8 = 0x3;
    BSMusicEvent_ProcessEvent(&out1);
}
}   // namespace f4m_140d1d4e0

// @f4 0x140d1d510
// BGSMoviePlayer::UnPauseMusic   bgsmovieplayer.cpp:75
namespace f4m_140d1d520 {
void BSMusicEvent_ProcessEvent(void*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_UnPauseMusic()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = DAT_142c4bb83;
    out1.f8 = 0x4;
    BSMusicEvent_ProcessEvent(&out1);
}
}   // namespace f4m_140d1d520

// @f4 0x140d1d550
// BGSMoviePlayer::LockRenderer   bgsmovieplayer.cpp:81
namespace f4m_140d1d560 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_Lock(void*);

void* BGSMoviePlayer_LockRenderer(void) {
    return BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
}
}   // namespace f4m_140d1d560

// @f4 0x140d1d570
// BGSMoviePlayer::UnlockRenderer   bgsmovieplayer.cpp:87
namespace f4m_140d1d580 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_Unlock(void*);

void* BGSMoviePlayer_UnlockRenderer(void) {
    return BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}   // namespace f4m_140d1d580

// @f4 0x140d1d590
// BGSMoviePlayer::GetScreenWidth   bgsmovieplayer.cpp:93
namespace f4m_140d1d5a0 {
// mov eax, dword ptr [rip -> DAT_146541f68]. // src: reasoned name

extern "C" { extern int DAT_146541f68; }

int BGSMoviePlayer_GetScreenWidth(void)
{
    return DAT_146541f68;
}
}   // namespace f4m_140d1d5a0

// @f4 0x140d1d5a0
// BGSMoviePlayer::GetScreenHeight   bgsmovieplayer.cpp:99
namespace f4m_140d1d5b0 {
// mov eax, dword ptr [rip -> DAT_146541f6c]. // src: reasoned name

extern "C" { extern int DAT_146541f6c; }

int BGSMoviePlayer_GetScreenHeight(void)
{
    return DAT_146541f6c;
}
}   // namespace f4m_140d1d5b0

// @f4 0x140d1d5b0
// BGSMoviePlayer::IsRendererInsideFrame   bgsmovieplayer.cpp:105
namespace f4m_140d1d5c0 {
extern uint8_t DAT_146541f90;

uint32_t BGSMoviePlayer_IsRendererInsideFrame()
{
    return DAT_146541f90;
}
}   // namespace f4m_140d1d5c0

// @f4 0x140d1d5c0
// BGSMoviePlayer::QueueResourceDeletion   bgsmovieplayer.cpp:112
namespace f4m_140d1d5d0 {
struct BINKTEXTURESET;

struct MovieResource
{
    BINKTEXTURESET *pTextureSet;
    unsigned int uiQueueFrame;
};

extern unsigned int Main_iFrameCounter;

void __fastcall DeferredDeleter_Add(MovieResource *pResource);

void __fastcall BGSMoviePlayer_QueueResourceDeletion(void * /*this*/, BINKTEXTURESET *apTextureSet)
{
    MovieResource del;

    del.pTextureSet = apTextureSet;
    del.uiQueueFrame = Main_iFrameCounter;
    DeferredDeleter_Add(&del);
}
}   // namespace f4m_140d1d5d0

// @f4 0x140d1d5f0
// BGSMoviePlayer::GetMainThreadID   bgsmovieplayer.cpp:119
namespace f4m_140d1d600 {
struct FUN_140d1d600_State
{
    uint8_t  unk00[0x40];
    uint32_t value; // 0x40
};

extern FUN_140d1d600_State* appMain;

// Reasoned: the global state's value, or 0 without a state.
uint32_t BGSMoviePlayer_GetMainThreadID()
{
    FUN_140d1d600_State* state = appMain;
    if (state)
        return state->value;
    return 0;
}
}   // namespace f4m_140d1d600

// @f4 0x140d1d610
// MovieResource::MovieResource   bgsmovieplayer.h:32
namespace f4m_140d1d620 {
struct Object_140d1d620
{
    Object_140d1d620* MovieResource_ctor(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Object_140d1d620* Object_140d1d620::MovieResource_ctor(void* pointer, uint32_t value)
{
    this->pointer = pointer;
    this->value = value;
    return this;
}
}   // namespace f4m_140d1d620

// @f4 0x140d1d620
// BGSMoviePlayer::`scalar deleting destructor'
namespace f4m_140d1d630 {
void MoviePlayer_Shutdown(void* object);
extern const void* const DAT_142d3a488[];
void MoviePlayer_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSMoviePlayer; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSMoviePlayer(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d3a488;
    MoviePlayer_Shutdown(object);
    MoviePlayer_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d1d630

// @f4 0x140d1d690
// BGSMoviePlayer::ResumeAudioThread   bgsmovieplayer.h:53
namespace f4m_140d1d6a0 {
class BGSMoviePlayer;

// src: RTTI (slot 6 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BGSMoviePlayer_ResumeAudioThread(BGSMoviePlayer* object)
{
}
}   // namespace f4m_140d1d6a0

// @f4 0x140d1d6a0
// BGSMoviePlayer::SuspendAudioThread   bgsmovieplayer.h:52
namespace f4m_140d1d6b0 {
class BGSMoviePlayer;

// src: RTTI (slot 5 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BGSMoviePlayer_SuspendAudioThread(BGSMoviePlayer* object)
{
}
}   // namespace f4m_140d1d6b0

// @f4 0x142a9e860
// `dynamic initializer for 'BGSMoviePlayer::sIntroMovie''   bgsmovieplayer.cpp:25
namespace f4m_142a9e870 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BGSMoviePlayer_sIntroMovie;   // INISetting "sIntroMovie:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sIntroMovie();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sIntroMovie:General": registers it with the INISettingCollection.
// src: STRING "sIntroMovie:General" (the key of the setting at BGSMoviePlayer_sIntroMovie)
void InitINISetting_sIntroMovie_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BGSMoviePlayer_sIntroMovie);
    etMemContextS = uiSaved;
    atexit_f(destroy_sIntroMovie);
}
}   // namespace f4m_142a9e870

// @f4 0x142a9e8c0
// `dynamic initializer for 'BGSMoviePlayer::sIntroSequence''   bgsmovieplayer.cpp:24
namespace f4m_142a9e8d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BGSMoviePlayer_sIntroSequence;   // INISetting "sIntroSequence:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sIntroSequence();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sIntroSequence:General": registers it with the INISettingCollection.
// src: STRING "sIntroSequence:General" (the key of the setting at BGSMoviePlayer_sIntroSequence)
void InitINISetting_sIntroSequence_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BGSMoviePlayer_sIntroSequence);
    etMemContextS = uiSaved;
    atexit_f(destroy_sIntroSequence);
}
}   // namespace f4m_142a9e8d0

// @f4 0x142bd9070
// `dynamic atexit destructor for 'BGSMoviePlayer::fChancesToPlayAlternateIntro''
namespace f4m_142bd9080 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fChancesToPlayAlternateIntro:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_fChancesToPlayAlternateIntro;

void SettingDestructor_fChancesToPlayAlternateIntro_General()
{
    BGSMoviePlayer_fChancesToPlayAlternateIntro = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&BGSMoviePlayer_fChancesToPlayAlternateIntro);

    Setting_dtor(&BGSMoviePlayer_fChancesToPlayAlternateIntro);
}
}   // namespace f4m_142bd9080

// @f4 0x142bd90b0
// `dynamic atexit destructor for 'BGSMoviePlayer::sIntroMovie''
namespace f4m_142bd90c0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sIntroMovie:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_sIntroMovie;

void SettingDestructor_sIntroMovie_General()
{
    BGSMoviePlayer_sIntroMovie = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&BGSMoviePlayer_sIntroMovie);

    Setting_dtor(&BGSMoviePlayer_sIntroMovie);
}
}   // namespace f4m_142bd90c0

// @f4 0x142bd90f0
// `dynamic atexit destructor for 'BGSMoviePlayer::sIntroSequence''
namespace f4m_142bd9100 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sIntroSequence:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_sIntroSequence;

void SettingDestructor_sIntroSequence_General()
{
    BGSMoviePlayer_sIntroSequence = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&BGSMoviePlayer_sIntroSequence);

    Setting_dtor(&BGSMoviePlayer_sIntroSequence);
}
}   // namespace f4m_142bd9100
