#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142483720
// Movie::PlaybackSettings::Create   movieplayer.cpp:54
namespace f4m_142483730 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned char u18;
};



Object* Movie_PlaybackSettings_Create(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	apThis->u8 = auiArg1;
	apThis->u10 = auiArg3;
	apThis->u0 = (unsigned int)auiArg4;
	apThis->u18 = (unsigned char)auiArg2;
	return apThis;
}
}   // namespace f4m_142483730

// @f4 0x142483740
// Movie::Movie   movieplayer.cpp:65
namespace f4m_142483750 {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned __int64 u24;
	unsigned __int64 u2c;
	unsigned short u34;
};
#pragma pack(pop)
extern void* DAT_14302d5d8[];

Object* Movie_ctor(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u24 = 0x3f800000;
	apThis->pVtable = DAT_14302d5d8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u2c = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_142483750

// @f4 0x142483780
// Movie::~Movie   movieplayer.cpp:70
namespace f4m_142483790 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_14302d5d8[];
extern void* DAT_14302d5c0[];
unsigned __int64 Movie_Stop();
unsigned __int64 BSAudioManager_QInstance();
void BSAudioManager_MasterVolumeChangedSinkRegistrar(unsigned __int64, unsigned int, Object*);

void Movie_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14302d5d8;
	unsigned __int64 r0 = Movie_Stop();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSAudioManager_QInstance();
	BSAudioManager_MasterVolumeChangedSinkRegistrar(r1, 0, apThis);
	apThis->pVtable = DAT_14302d5c0;
}
}   // namespace f4m_142483790

// @f4 0x1424837c0
// Movie::Play   movieplayer.cpp:100
namespace f4m_1424837d0 {
struct ProcessingSessionService
{
    virtual void Slot0();
    virtual void BeginFirst();
    virtual void EndFirst();
    virtual void BeginSecond();
    virtual void EndSecond();
};

extern ProcessingSessionService* pMoviePlayer;
extern bool Movie_LoadBink(void* processor, void* options);
extern bool Movie_Update(void* processor, bool first, bool second);
extern void Movie_Stop(void* processor);

struct SessionProcessor
{
    bool RunWithSessions(void* options);
};

// src: reasoned name; runs a processor with optional paired sessions and reports input completion.
bool SessionProcessor::RunWithSessions(void* options)
{
    void* processor = this;
    char* state = static_cast<char*>(processor);

    *reinterpret_cast<unsigned int*>(state + 0x30) = 1;
    *reinterpret_cast<bool*>(state + 0x34) = true;
    bool initialized = Movie_LoadBink(processor, options);
    *reinterpret_cast<bool*>(state + 0x34) = false;
    if (initialized) {

    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x10)
        pMoviePlayer->BeginFirst();
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x20)
        pMoviePlayer->BeginSecond();
    while (Movie_Update(processor, (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 2) != 0, (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 8) != 0)) {
    }

    void* input = *reinterpret_cast<void**>(state + 8);
    unsigned int size = *reinterpret_cast<unsigned int*>(
        static_cast<char*>(input) + 8);
    bool complete = *reinterpret_cast<unsigned int*>(state + 0x18) >= size;
    Movie_Stop(processor);
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x10)
        pMoviePlayer->EndFirst();
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x20)
        pMoviePlayer->EndSecond();
    initialized = complete;
    }
    return initialized;
}
}   // namespace f4m_1424837d0

// @f4 0x1424838a0
// Movie::PlayBackground   movieplayer.cpp:171
namespace f4m_1424838b0 {
extern "C" bool Movie_LoadBink(void* self);

struct Cls_1424838b0 {
    uint8_t unk00[0x30];
    uint32_t field30;
    uint8_t field34;
    uint8_t field35;
};

struct Cls_1424838b0_arg {
    uint8_t unk00[0x18];
    uint8_t field18;
};

extern "C" bool Movie_PlayBackground(Cls_1424838b0* self, Cls_1424838b0_arg* arg)
{
    self->field34 = 1;
    bool result = Movie_LoadBink(self);
    self->field34 = 0;
    if (!result) {
        return false;
    }
    uint8_t v = arg->field18;
    self->field30 = 2;
    self->field35 = (v >> 1) & 1;
    return true;
}
}   // namespace f4m_1424838b0

// @f4 0x142483900
// Movie::Stop   movieplayer.cpp:148
namespace f4m_142483910 {
extern "C" __declspec(dllimport) int __stdcall BinkClose(void* bink);
extern "C" void* pMoviePlayer;

struct Cls_142483910 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint16_t unk34;
};

extern "C" void Movie_Stop(Cls_142483910* self)
{
    if (self->unk08 != nullptr) {
        BinkClose(self->unk08);
        self->unk08 = nullptr;
    }
    if (self->unk10 != nullptr) {
        void* mgr = pMoviePlayer;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, self->unk10);
        self->unk10 = nullptr;
    }
    self->unk08 = nullptr;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    self->unk20 = 1;
    self->unk24 = 0x3f800000U;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk30 = 0;
    self->unk34 = 0;
}
}   // namespace f4m_142483910

// @f4 0x1424839e0
// Movie::AppendSuffixToFilename   movieplayer.cpp:201
namespace f4m_1424839f0 {
class Movie // src: PC_PDB_2019
{
    static void AppendSuffixToFilename(char* const apPath, size_t aPathSize, const char* const apSuffix);
};

// src: PC_PDB_2019 0x1424839f0
// Inserts the suffix in front of the extension; a path without an extension gets it at its end.
void Movie::AppendSuffixToFilename(char* const apPath, size_t aPathSize, const char* const apSuffix)
{
    const size_t pathLength = strlen(apPath);
    const size_t suffixLength = strlen(apSuffix);

    char* pExtension = apPath + pathLength;
    while (*pExtension != '.' && pExtension != apPath)
        --pExtension;
    if (pExtension == apPath)
        pExtension = apPath + pathLength;

    // Q14: the lambda is chosen for the bytes. With the two calls written directly in the
    // function, the offset of the position in the buffer is computed once and kept across
    // the first call; the game computes it again for the second call.
    auto insertSuffix = [&](char* apWhere)
    {
        memmove_s(apWhere + suffixLength, aPathSize - (apWhere - apPath) - suffixLength, apWhere, strlen(apWhere) + 1);
        memcpy_s(apWhere, aPathSize - (apWhere - apPath), apSuffix, suffixLength);
    };
    insertSuffix(pExtension);
}
}   // namespace f4m_1424839f0

// @f4 0x142483ab0
// Movie::SelectSoundTrack   movieplayer.cpp:234
namespace f4m_142483ac0 {
// Sets the Bink sound track list.  src: symbol (__imp_BinkSetSoundTrack)
extern "C" __declspec(dllimport) void BinkSetSoundTrack(unsigned int aCount, unsigned int* aTracks);

// Marks the audio state and installs the single track.
// src: reasoned name
void Movie_SelectSoundTrack(unsigned int aTrack, unsigned int* aFlags)
{
    *aFlags |= 0x4000;
    unsigned int track = aTrack;
    BinkSetSoundTrack(1, &track);
}
}   // namespace f4m_142483ac0

// @f4 0x142483ae0
// Movie::GetPreloadSizeLimit   movieplayer.cpp:245
namespace f4m_142483af0 {
struct FUN_142483af0_Settings
{
    uint8_t unk00[0x51];
    bool    alternate; // 0x51
};

struct FUN_142483af0_Info
{
    uint64_t unk00;
    uint32_t value; // 0x08
};

extern FUN_142483af0_Settings* pMoviePlayer;
extern FUN_142483af0_Info iPreloadSizeLimitDefault;
extern FUN_142483af0_Info iPreloadSizeLimit;

// Reasoned: the value of the alternate or the normal info.
uint32_t Movie_GetPreloadSizeLimit()
{
    const FUN_142483af0_Info& info = pMoviePlayer->alternate ? iPreloadSizeLimitDefault : iPreloadSizeLimit;
    return info.value;
}
}   // namespace f4m_142483af0

// @f4 0x142483b10
// Movie::ProcessEvent   movieplayer.cpp:262
namespace f4m_142483b20 {
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, uint32_t track, int32_t volume);

extern const float DAT_142c5bf7c; // volume scale

float BSAudioUtil_AudioVolumeToSlider(float volume);

// A playing Bink movie.
struct Movie_142483b20
{
    int Movie_ProcessEvent(const float* volume);

    void*    unk00;
    void*    bink;  // 0x08
    uint8_t  unk10[0x10];
    uint32_t track; // 0x20
};

// Sets the movie's track volume from a 0..1 value.
int Movie_142483b20::Movie_ProcessEvent(const float* volume)
{
    BinkSetVolume(bink, track, (int32_t)(BSAudioUtil_AudioVolumeToSlider(*volume) * DAT_142c5bf7c));
    return 0;
}
}   // namespace f4m_142483b20

// @f4 0x142483b50
// Movie::SetupAudioHandler   movieplayer.cpp:252
namespace f4m_142483b60 {
struct BinkMovie;
struct MovieAudio;

extern "C" __declspec(dllimport) void BinkSetVolume(BinkMovie*, uint32_t track, int32_t volume);

struct AudioSettings {
    uint8_t otherSettings[0x210];
    float movieVolume;
};

AudioSettings* BSAudioManager_QInstance();
void BSAudioManager_MasterVolumeChangedSinkRegistrar(AudioSettings*, bool, MovieAudio*);
float BSAudioUtil_AudioVolumeToSlider(float);

struct MovieAudio {
    const void* dispatch;
    BinkMovie* movie;
    uint64_t playbackState[2];
    uint32_t track;

    void Movie_SetupAudioHandler(uint32_t trackIndex);
};

void MovieAudio::Movie_SetupAudioHandler(uint32_t trackIndex)
{
    track = trackIndex;
    BSAudioManager_MasterVolumeChangedSinkRegistrar(BSAudioManager_QInstance(), true, this);
    const float volume = BSAudioUtil_AudioVolumeToSlider(BSAudioManager_QInstance()->movieVolume);
    return BinkSetVolume(movie, track, static_cast<int32_t>(volume * 32768.0f));
}
}   // namespace f4m_142483b60

// @f4 0x142483bb0
// Movie::SetSoundVolume   movieplayer.cpp:270
namespace f4m_142483bc0 {
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, unsigned long trackID, long volume);

extern float DAT_142c5bf7c; // the Bink volume scale (32768)

float BSAudioUtil_AudioVolumeToSlider(float volume); // the curved volume

// src: reasoned (a Bink movie player)
struct BinkPlayer_142483bc0
{
    void Movie_SetSoundVolume(float volume);

    uint64_t unk00;
    void*    bink;    // 0x08
    uint8_t  unk10[0x10];
    uint32_t trackID; // 0x20
};

// Sets the movie's sound track volume.
void BinkPlayer_142483bc0::Movie_SetSoundVolume(float volume)
{
    BinkSetVolume(bink, trackID, (long)(BSAudioUtil_AudioVolumeToSlider(volume) * DAT_142c5bf7c));
}
}   // namespace f4m_142483bc0

// @f4 0x142483bf0
// MoviePlayer::MoviePlayer   movieplayer.cpp:305
namespace f4m_142483c00 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
    const char* name);

// Two flags that start cleared.  src: reasoned
struct PlayFlags {
    PlayFlags() : skippable(false), done(false) {}

    bool skippable;
    bool done;
};

// Plays the full-screen videos.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MoviePlayer {
public:
    MoviePlayer();

    virtual ~MoviePlayer();
    void* movie;
    void* texture;
    void* sound;
    void* file;
    void* callback;
    bool playing;
    void* name;
    void* thread;
    void* semaphore;
    PlayFlags flags;
};

// src: modding community (Buffout 4 PDB)
MoviePlayer::MoviePlayer() : movie(0), texture(0), sound(0), file(0), callback(0), playing(false), name(0), thread(0), semaphore(CreateSemaphoreA(0, 0, 1, 0))
{
}
}   // namespace f4m_142483c00

// @f4 0x142483c50
// MoviePlayer::~MoviePlayer   movieplayer.cpp:310
namespace f4m_142483c60 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle); // src: kernel32 import

extern void* DAT_14302d5f8[]; // ??_7MoviePlayer@@6B@

// src: RTTI
class MoviePlayer
{
public:
    void MoviePlayer_dtor(); // destructor

    void**  vtable; // 0x00
    uint8_t unk08[0x40];
    void*   handle; // 0x48
};

void MoviePlayer::MoviePlayer_dtor()
{
    vtable = DAT_14302d5f8;
    CloseHandle(handle);
}
}   // namespace f4m_142483c60

// @f4 0x142483f10
// MoviePlayer::PlayBackground   movieplayer.cpp:378
namespace f4m_142483f20 {
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}


inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}




struct BINK;
struct BINKTEXTURESET;

enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

namespace BSAudioUtil
{
    struct MasterVolumeChangedEvent;
}

template <class T> class BSTEventSource;


enum MEM_CONTEXT
{
    MC_UI_MOVIE = 0x46
};



class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    AutoMemContext() {}

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        const MEM_CONTEXT previous = static_cast<MEM_CONTEXT>(etMemContextS); iOldMemContext = previous;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};


class Movie : public BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
{
public:
    struct PlaybackSettings
    {
        bool hasOptions(unsigned char aOption) const { return (Options & aOption) != 0; }

        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };

    enum PLAYING_STATE
    {
        MOVIE_NOT_PLAYING = 0,
        MOVIE_PLAYING = 1,
        MOVIE_PLAYING_BACKGROUND = 2
    };

    Movie();
    virtual ~Movie();
    virtual BSEventNotifyControl ProcessEvent(const BSAudioUtil::MasterVolumeChangedEvent& arEvt, BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>*);

    bool LoadBink(const PlaybackSettings& arSettings);

    static const int DEFAULT_SOUNDTRACK;

    BINK* pBink;
    BINKTEXTURESET* pTextureSet;
    unsigned int uiFrameCount;
    unsigned int uiNumFramesSkipped;
    unsigned int PreferredAudioTrack;
    float fScale;
    float fXCoordOffset;
    float fYCoordOffset;
    PLAYING_STATE ePlayingState;
    bool bLoading;
    bool Loop;
    bool IsStreamInstalling;
};


class BSSemaphoreBase
{
public:
    BSSemaphoreBase(int aiCount, int aiMaxCount);
    ~BSSemaphoreBase();

    static const int NO_TIMEOUT;

    void* hSemaphore;
};


class BSSemaphore : protected BSSemaphoreBase
{
public:
    BSSemaphore(int aiCount, int aiMaxCount);
    BSSemaphore();
};


class MoviePlayer
{
public:
    MoviePlayer();
    virtual ~MoviePlayer();
    virtual void MuteAudio() = 0;
    virtual void UnmuteAudio() = 0;
    virtual void PauseMusic() = 0;
    virtual void UnPauseMusic() = 0;
    virtual void SuspendAudioThread() = 0;
    virtual void ResumeAudioThread() = 0;
    virtual void LockRenderer() = 0;
    virtual void UnlockRenderer() = 0;
    virtual unsigned int GetScreenWidth() = 0;
    virtual unsigned int GetScreenHeight() = 0;
    virtual bool IsRendererInsideFrame() = 0;
    virtual void QueueResourceDeletion(BINKTEXTURESET*) = 0;
    virtual unsigned int GetMainThreadID() = 0;

    bool PlayBackground(const Movie::PlaybackSettings& aSettings);

    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void (*fpThreadLoadCallback)(void);
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    BSSemaphore OpenBinkSema;
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;
};

extern "C" __declspec(dllimport) void __stdcall BinkPause(BINK* apBink, int aiPause);



Movie::Movie()
{
    pBink = 0;
    pTextureSet = 0;
    uiFrameCount = 0;
    uiNumFramesSkipped = 0;
    PreferredAudioTrack = 1;
    fScale = 1.0f;
    fXCoordOffset = 0.0f;
    fYCoordOffset = 0.0f;
    ePlayingState = MOVIE_NOT_PLAYING;
    bLoading = false;
    Loop = false;
}


// src: PC_PDB_2019 0x142483f20
bool MoviePlayer::PlayBackground(const Movie::PlaybackSettings& aSettings)
{
    AutoMemContext memContext;
    memContext.Enter(MC_UI_MOVIE, false, __FILE__, __LINE__);
    if (pCurrentMovie)
    {
        BinkPause(pCurrentMovie->pBink, 1);
        pPausedMovie = pCurrentMovie;
        pCurrentMovie = 0;
    }
    if (bUseThreadLoadedMovie && pThreadLoadedMovie)
    {
        pCurrentMovie = pThreadLoadedMovie;
        pThreadLoadedMovie = 0;
        bUseThreadLoadedMovie = false;
    }
    else
    {
        pCurrentMovie = new Movie();
    }
    Loop = aSettings.hasOptions(2);
    bLetterBoxedSequence = aSettings.hasOptions(8);
    bStopSequence = false;
    Movie* pMovie = pCurrentMovie;
    pMovie->bLoading = true;
    const bool bLoaded = pMovie->LoadBink(aSettings);
    pMovie->bLoading = false;
    bool bResult = false;
    if (!bLoaded)
    {
        if (pCurrentMovie)
        {
            delete pCurrentMovie;
            pCurrentMovie = 0;
        }
        if (pCurrentMovie == 0 && pPausedMovie)
        {
            pCurrentMovie = pPausedMovie;
            pPausedMovie = 0;
            BinkPause(pCurrentMovie->pBink, 0);
        }
        goto done;
    }
    const bool bLoopOpt = aSettings.hasOptions(2);
    pMovie->ePlayingState = Movie::MOVIE_PLAYING_BACKGROUND;
    pMovie->Loop = bLoopOpt;
    bResult = true;
done:
    memContext.Leave();
    return bResult;
}
}   // namespace f4m_142483f20

// @f4 0x1424840c0
// MoviePlayer::Update   movieplayer.cpp:429
namespace f4m_1424840d0 {
struct Movie;
struct BinkMovieStoppedPlayingEvent
{
    uint8_t value;
};

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a68660;
extern "C" uint8_t* DAT_145a68650;

extern "C" bool Movie_Update(Movie* movie, bool a, bool b);
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* buffer, void* source);
extern "C" void BSTEventSource_Notify(void* eventSource, void* event);
extern "C" void MoviePlayer_Stop(void* player);

struct Movie
{
    uint8_t pad[0x30];
    int field30;
};

class MoviePlayer
{
public:
    virtual void vf0();
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    void* pPausedMovie;
    void* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    uint8_t pad31[7];
    void* fpThreadLoadCallback;
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    uint8_t pad48[8];
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;

    bool Update();
};

// Saves the thread's allocation-context word around the update.
struct AutoMovieContext
{
    unsigned int previous;
    AutoMovieContext() { previous = etMemContextS; etMemContextS = 0x46; }
    ~AutoMovieContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x1424840d0
bool MoviePlayer::Update()
{
    AutoMovieContext context;
    bool result = false;

    Movie* movie = this->pCurrentMovie;
    if (movie != 0 && movie->field30 != 0)
    {
        result = Movie_Update(movie, this->Loop, this->bLetterBoxedSequence);
        if (!result)
        {
            BinkMovieStoppedPlayingEvent event;
            memset(&event, 0, sizeof(event));
            uint8_t* source = DAT_145a68650;
            if (source == 0)
            {
                source = (uint8_t*)BSTGlobalEvent_EventSource_ctor(&DAT_145a68660, DAT_1458cec18 + 0x10);
                DAT_145a68650 = source;
            }
            BSTEventSource_Notify(source + 0x10, &event);
            this->bStopSequence = true;
            MoviePlayer_Stop(this);
        }
    }

    return result;
}
}   // namespace f4m_1424840d0

// @f4 0x1424841b0
// MoviePlayer::Stop   movieplayer.cpp:405
namespace f4m_1424841c0 {
struct BinkMovie;

struct MovieSlot
{
    void** dispatch;
    BinkMovie* movie;
};

struct MoviePlayer
{
    void* dispatch;
    void* playbackContext;
    void* movieName;
    MovieSlot* playing;
    MovieSlot* queued;
};

extern "C" __declspec(dllimport) void BinkPause(BinkMovie* movie, int32_t pause);

void MoviePlayer_Stop(MoviePlayer* player)
{
    MovieSlot* playing = player->playing;
    if (playing)
    {
        typedef void (*ReleaseMovie)(MovieSlot*, uint32_t);
        reinterpret_cast<ReleaseMovie>(playing->dispatch[0])(playing, 1);
        player->playing = 0;
    }
    if (!player->playing)
    {
        MovieSlot* queued = player->queued;
        if (queued)
        {
            player->playing = queued;
            player->queued = 0;
            BinkPause(queued->movie, 0);
        }
    }
}
}   // namespace f4m_1424841c0

// @f4 0x142484210
// MoviePlayer::ClearPreloaded   movieplayer.cpp:417
namespace f4m_142484220 {
class DispatchInterface142484220_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void MoviePlayer_ClearPreloaded(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface142484220_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x30) = 0;
    return;
}
}   // namespace f4m_142484220

// @f4 0x142484250
// MoviePlayer::Pause   movieplayer.cpp:520
namespace f4m_142484260 {
extern "C" __declspec(dllimport) int BinkPause(void* bink, int pause);

// A Bink movie slot: the Bink handle sits after a leading field.
struct BinkMovieSlot
{
    void* unk00;
    void* bink;    // 0x08
};

// Owner of the current and previous Bink movie slots.
struct BinkMovieOwner
{
    char  unk00[0x18];
    BinkMovieSlot* current;   // 0x18
    BinkMovieSlot* previous;  // 0x20
};

void MoviePlayer_Pause(BinkMovieOwner* self)
{
    if (self->current)
    {
        BinkPause(self->current->bink, 1);

        BinkMovieSlot* old = self->current;
        self->current = 0;
        self->previous = old;
    }
}
}   // namespace f4m_142484260

// @f4 0x1424842d0
// MoviePlayer::PlaySequence   movieplayer.cpp:451
namespace f4m_1424842e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern __declspec(thread) unsigned int etMemContextS;
extern bool DAT_1438a3078;

class Movie {
public:
    struct PlaybackSettings {
        unsigned PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
        static PlaybackSettings Create(const char* apFilename, unsigned char aOptions = 0x30,
                                       const char* apSuffix = 0, unsigned aPreferredAudioTrack = 1) {
            PlaybackSettings settings = { aPreferredAudioTrack, apFilename, apSuffix, aOptions };
            return settings;
        }
    };
};
inline void* operator new[](size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
inline void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
struct MovieMemoryContext {
    unsigned previous;
    MovieMemoryContext() : previous(etMemContextS) { etMemContextS = 70; }
    ~MovieMemoryContext() { etMemContextS = previous; }
};
struct BSSemaphore { void* handle; };
class MoviePlayer {
public:
    virtual ~MoviePlayer();
    virtual void MuteAudio();
    virtual void UnmuteAudio();
    virtual void PauseMusic();
    virtual void UnPauseMusic();
    virtual void ResumeAudioThread();
    virtual void SuspendAudioThread();
    virtual void LockRenderer();
    virtual void UnlockRenderer();
    virtual unsigned GetScreenWidth();
    virtual unsigned GetScreenHeight();
    virtual bool IsRendererInsideFrame();
    virtual void QueueResourceDeletion();
    virtual unsigned GetMainThreadID();

    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void (*fpThreadLoadCallback)();
    bool bWaitingForSequenceToEnd, bStopSequence, bLetterBoxedSequence, Loop;
    int iCurrentSequenceThreadPriority;
    BSSemaphore OpenBinkSema;
    bool bBinkOpenSignaled, StreamingInstallComplete;

    bool Play(const Movie::PlaybackSettings&, bool);
    void PlaySequence(char* apString) throw();
};

// src: PC_PDB_2019 0x1424842e0
void MoviePlayer::PlaySequence(char* apString) throw()
{
    MovieMemoryContext context;
    LockRenderer();
    char* sequence = new char[strlen(apString) + 1];
    char* dest = sequence;
    const char* src = apString;
    char ch;
    do {
        ch = *src++;
        *dest++ = ch;
    } while (ch);
    char* ptokContext = 0;
    char* token = strtok_s(sequence, ",", &ptokContext);
    Movie::PlaybackSettings settings = Movie::PlaybackSettings::Create(token);
    bBinkOpenSignaled = false;
    settings.Options |= 1;
    if (DAT_1438a3078)
        settings.Options |= 4;
    else
        settings.Options &= ~4;
    if (bLetterBoxedSequence)
        settings.Options |= 8;
    else
        settings.Options &= ~8;
    while (token) {
        if (!bStopSequence) {
            const char* extension = settings.pFilename + strlen(settings.pFilename) - 3;
            if (!_stricmp(extension, "bik") || !_stricmp(extension, "bk2"))
                Play(settings, false);
        }
        settings.pFilename = token = strtok_s(0, ",", &ptokContext);
    }
    delete[] sequence;
    bStopSequence = false;
    if (!bWaitingForSequenceToEnd)
        hSequenceThreadHandle = 0;
    unsigned long currentThread = GetCurrentThreadId();
    if (currentThread != GetMainThreadID() && !bBinkOpenSignaled) {
        ReleaseSemaphore(OpenBinkSema.handle, 1, 0);
        bBinkOpenSignaled = true;
    }
    UnlockRenderer();
}
}   // namespace f4m_1424842e0

// @f4 0x142484520
// MoviePlayer::StopSequence   movieplayer.cpp:508
namespace f4m_142484530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

void MoviePlayer_StopSequence(UnkObject* self) {
    self->unk41 = 1;
}
}   // namespace f4m_142484530

// @f4 0x142484530
// MoviePlayer::WaitForSequenceToBegin   movieplayer.cpp:514
namespace f4m_142484540 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct FUN_142484540_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint8_t* unk18;
};

extern "C" void MoviePlayer_WaitForSequenceToBegin(FUN_142484540_Struct* self)
{
    while (self->unk10 != nullptr) {
        uint8_t* p = self->unk18;
        if (p != nullptr && p[0x34] == 0) {
            break;
        }
        Sleep(1);
    }
}
}   // namespace f4m_142484540

// @f4 0x142484570
// MoviePlayer::CalculateScale   movieplayer.cpp:545
namespace f4m_142484580 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual uint32_t unknown048();
    virtual uint32_t unknown050();
};

float MoviePlayer_CalculateScale(Object* object, uint32_t firstCount, uint32_t secondCount, bool useFirst)
{
    if (useFirst)
        return (float)object->unknown048() / (float)firstCount;
    return (float)object->unknown050() / (float)secondCount;
}
}   // namespace f4m_142484580

// @f4 0x1424845c0
// MoviePlayer::CalculateXOffset   movieplayer.cpp:553
namespace f4m_1424845d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual unsigned int V9();
};



float MoviePlayer_CalculateXOffset(Object* apThis, float afArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	if ((unsigned char)auiArg3)
	{
	return 0.0f;
	}
	unsigned int r0 = apThis->V9();
	return ((float)((__int64)((unsigned __int64)((unsigned int)r0))) - ((float)((__int64)((unsigned __int64)((unsigned int)auiArg2))) * afArg1)) * 0.5f;
}
}   // namespace f4m_1424845d0

// @f4 0x142484620
// MoviePlayer::CalculateYOffset   movieplayer.cpp:561
namespace f4m_142484630 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual unsigned int V10();
};



float MoviePlayer_CalculateYOffset(Object* apThis, float afArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	if (!(unsigned char)auiArg3)
	{
	return 0.0f;
	}
	unsigned int r0 = apThis->V10();
	return ((float)((__int64)((unsigned __int64)((unsigned int)r0))) - ((float)((__int64)((unsigned __int64)((unsigned int)auiArg2))) * afArg1)) * 0.5f;
}
}   // namespace f4m_142484630

// @f4 0x1424846c0
// MoviePlayer::MovieLoadingThread   movieplayer.cpp:584
namespace f4m_1424846d0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const unsigned char DAT_14302d5d8[];
extern void* pMoviePlayer;

extern void MemoryManager_UpdateInitState(void* buffer, void* flag);
extern void* MemoryManager_Allocate(void* pool, unsigned size, unsigned alignment, bool aligned);
extern void Movie_OpenBink(void* movie, void* settings);

union SettingValue
{
    unsigned int track;
    unsigned char option;
    __int64 all;
};

struct PlaybackSettings
{
    __int64 preferredAudioTrackAndPad;
    const char* pFilename;
    const char* pSuffix;
    __int64 optionsAndPad;
};

struct Movie
{
    virtual void ProcessEvent();
    void* pBink;
    void* pTextureSet;
    unsigned int uiFrameCount;
    unsigned int uiNumFramesSkipped;
    unsigned int PreferredAudioTrack;
    float fScale;
    float fXCoordOffset;
    float fYCoordOffset;
    unsigned int ePlayingState;
    bool bLoading;
    bool Loop;
    bool IsStreamInstalling;

    __forceinline Movie();
};

__forceinline Movie::Movie()
{
    pBink = nullptr;
    pTextureSet = nullptr;
    uiFrameCount = 0;
    uiNumFramesSkipped = 0;
    PreferredAudioTrack = 1;
    fScale = 1.0f;
    fXCoordOffset = 0.0f;
    fYCoordOffset = 0.0f;
    ePlayingState = 0;
    bLoading = false;
    Loop = false;
}

struct MoviePlayer
{
    void* vftable;
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    void* pCurrentMovie;
    void* pPausedMovie;
    void* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void (*fpThreadLoadCallback)();

    static unsigned long MovieLoadingThread(void* apFileName);
};

// src: PC_PDB_2019 0x1424846d0
unsigned long MoviePlayer::MovieLoadingThread(void* apFileName)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    Movie* movie = (Movie*)MemoryManager_Allocate(DAT_1438cc980, 0x38, 0, false);
    if (movie)
        movie->Movie::Movie();
    else
        movie = nullptr;

    PlaybackSettings settings;
    SettingValue values[4];
    values[0].track = 1;
    __int64 trackValue = values[0].all;
    values[3].option = 117;
    settings.preferredAudioTrackAndPad = trackValue;
    __int64 optionValue = values[3].all;
    settings.pFilename = (const char*)apFileName;
    settings.pSuffix = nullptr;
    settings.optionsAndPad = optionValue;
    Movie_OpenBink(movie, &settings);

    MoviePlayer* player = (MoviePlayer*)pMoviePlayer;
    player->pThreadLoadedMovie = movie;
    player->hMovieLoadingThreadHandle = nullptr;
    player->bUseThreadLoadedMovie = (movie != nullptr);
    player->fpThreadLoadCallback();
    player->fpThreadLoadCallback = nullptr;
    return 0;
}
}   // namespace f4m_1424846d0

// @f4 0x1424847b0
// MoviePlayer::MovieLoadingThreadWithSettings   movieplayer.cpp:599
namespace f4m_1424847c0 {
// src: PC_PDB_2019 0x1424847c0 (MoviePlayer::MovieLoadingThreadWithSettings, BSMovie/MoviePlayer.cpp)
// Loading-thread entry point: creates a Movie, opens the Bink file described by the settings, hands the movie to the
// player and runs (then clears) the load callback.

extern unsigned int DAT_1438cce00;      // MemoryManager::uiinitFence
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitFence);   // MemoryManager::UpdateInitState

// src: PC_PDB_2019 (Movie, reduced; field names reasoned from the constructor defaults)
class Movie
{
public:
    // src: PC_PDB_2019 (Movie::PlaybackSettings)
    struct PlaybackSettings
    {
        unsigned int uiID;          // 00
        const char* pFileName;      // 08
        void* pUserData;            // 10
        unsigned char ucFlags;      // 18
    };

    Movie()
        : pBink(0), pTexture(0), pSound(0), iPlayCount(1), fVolume(1.0f), uiFrame(0), uiFrameCount(0), uiLoops(0),
          bPlaying(false), bPaused(false)
    {
    }
    virtual ~Movie();

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory);

    bool OpenBink(const PlaybackSettings& arSettings);

    void* pBink;            // 08
    void* pTexture;         // 10
    void* pSound;           // 18
    int iPlayCount;         // 20
    float fVolume;          // 24
    unsigned int uiFrame;   // 28
    unsigned int uiFrameCount;  // 2c
    unsigned int uiLoops;   // 30
    bool bPlaying;          // 34
    bool bPaused;           // 35
};

// src: PC_PDB_2019 (MoviePlayer)
class MoviePlayer
{
public:
    virtual ~MoviePlayer();

    static unsigned long MovieLoadingThreadWithSettings(void* apSettings);

    void* hMovieLoadingThreadHandle;    // 08
    void* hSequenceThreadHandle;        // 10
    Movie* pCurrentMovie;               // 18
    Movie* pPausedMovie;                // 20
    Movie* pThreadLoadedMovie;          // 28
    bool bUseThreadLoadedMovie;         // 30
    void (*fpThreadLoadCallback)();     // 38
};

extern MoviePlayer* pMoviePlayer;      // MoviePlayer singleton

unsigned long MoviePlayer::MovieLoadingThreadWithSettings(void* apSettings)
{
    const Movie::PlaybackSettings* pSettings = (const Movie::PlaybackSettings*)apSettings;
    Movie* pMovie = new Movie;
    Movie::PlaybackSettings settings = {};
    settings.ucFlags = pSettings->ucFlags;
    settings.uiID = pSettings->uiID;
    settings.pFileName = pSettings->pFileName;
    settings.pUserData = pSettings->pUserData;
    settings.ucFlags |= 0x75;
    pMovie->OpenBink(settings);
    MoviePlayer* pPlayer = pMoviePlayer;
    pPlayer->pThreadLoadedMovie = pMovie;
    pPlayer->hMovieLoadingThreadHandle = 0;
    pPlayer->bUseThreadLoadedMovie = pMovie != 0;
    pPlayer->fpThreadLoadCallback();
    pPlayer->fpThreadLoadCallback = 0;
    return 0;
}
}   // namespace f4m_1424847c0

// @f4 0x1424848b0
// MoviePlayer::SetThreadLoadedMovie   movieplayer.cpp:617
namespace f4m_1424848c0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* source;
    bool hasSource;
    uint8_t unknown031[0x7];
    void (*callback)(Object* object);
};

void MoviePlayer_SetThreadLoadedMovie(Object* object, void* source)
{
    object->source = source;
    object->hasSource = source != nullptr;
    object->unknown008 = 0;
    object->callback(object);
    object->callback = nullptr;
}
}   // namespace f4m_1424848c0

// @f4 0x1424848f0
// MoviePlayer::StopCurrentMovie   movieplayer.cpp:314
namespace f4m_142484900 {
// src: reasoned name. Stops the Bink movie queue: deletes the current movie; when another is queued it becomes the
// current one and is un-paused (BinkPause(bink, 0)), and that one is deleted in turn, until none is left.

extern "C" __declspec(dllimport) int BinkPause(void* bink, int pause);

class BinkMovie
{
public:
    virtual ~BinkMovie();

    void* bink;   // 08
};

class BinkMovieQueue
{
public:
    void Clear();

    char unk00[0x18];
    BinkMovie* current;   // 18
    BinkMovie* next;      // 20
};

void BinkMovieQueue::Clear()
{
    while (current) {
        if (current) {
            delete current;
            current = 0;
        }
        if (next) {
            current = next;
            next = 0;
            BinkPause(current->bink, 0);
        }
    }
}
}   // namespace f4m_142484900

// @f4 0x142484970
// BinkAlloc   movieplayer.cpp:289
namespace f4m_142484980 {
// src: reasoned name. Allocation hook of the audio code (BSAudio neighbours): takes a 32-bit size and allocates it
// from the MemoryManager under memory context 0x46.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();
};

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state) throw();

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void* AudioMemoryAllocate(uint32_t size)
{
    MemoryContextScope scope(0x46);
    return GetMemoryManager().Allocate(size, 0, false);
}
}   // namespace f4m_142484980

// @f4 0x1424849f0
// BinkFree   movieplayer.cpp:295
namespace f4m_142484a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BinkFree(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142484a00

// @f4 0x142484a30
// BSTGlobalEvent::Notify<BinkMovieStoppedPlayingEvent>   bstglobalevent.h:86
namespace f4m_142484a40 {
struct Manager142484a40 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source142484a40 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager142484a40* DAT_145a68650;
extern Source142484a40* DAT_1458cec18;
extern char DAT_145a68660[];
Manager142484a40* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager142484a40* manager = DAT_145a68650;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a68660, DAT_1458cec18->data);
        DAT_145a68650 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_142484a40

// @f4 0x142484b10
// BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>::`scalar deleting destructor'
namespace f4m_142484b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioUtil {
    struct MasterVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMasterVolumeChangedEvent@BSAudioUtil@@@@)
template <>
class BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142484b20

// @f4 0x142484b60
// Movie::`scalar deleting destructor'
namespace f4m_142484b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_14302d5c0[];
extern unsigned char DAT_14302d5d8[];
extern unsigned char DAT_1438cc980[];
void* BSAudioManager_QInstance();
void* BSAudioManager_MasterVolumeChangedSinkRegistrar(void*, int, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* Movie_Stop(Object*, int);

void* Movie_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302d5d8;
    Movie_Stop(apArg1, apArg2);
    void* result2 = BSAudioManager_QInstance();
    BSAudioManager_MasterVolumeChangedSinkRegistrar(result2, 0, apArg1);
    apArg1->m0 = DAT_14302d5c0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142484b70

// @f4 0x142484be0
// MoviePlayer::`scalar deleting destructor'
namespace f4m_142484bf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_14302d5f8[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* MoviePlayer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302d5f8;
    CloseHandle(apArg1->m48);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142484bf0

// @f4 0x142484c50
// BSTEventSource<BinkMovieStoppedPlayingEvent>::Notify   bstevent.h:207
namespace f4m_142484c60 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142484c60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown142484c60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent142484c60;
class Unknown142484c60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink142484c60 {
public:
    virtual ~UnknownSink142484c60();
    virtual int ProcessEvent(const UnknownEvent142484c60* event, Unknown142484c60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown142484c60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink142484c60*> sinks;
    BSTArray<UnknownSink142484c60*> pendingRegisters;
    BSTArray<UnknownSink142484c60*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent142484c60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown142484c60::BSTEventSource_Notify(const UnknownEvent142484c60* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_142484c60

// @f4 0x142484f60
// MoviePlayer::SignalBinkOpen   movieplayer.h:238
namespace f4m_142484f70 {
// The object whose semaphore is released.  src: reasoned name
struct Object
{
    uint8_t pad000[0x48];
    void*   semaphore;   // +0x48
    uint8_t released;    // +0x50
};

// ReleaseSemaphore from the delay-loaded kernel import.  src: reasoned name
extern "C" int (*imp_ReleaseSemaphore)(void* semaphore, int32_t count, int32_t* previous);

// Releases one count and records that the object was released.  src: reasoned name
void MoviePlayer_SignalBinkOpen(Object* self)
{
    imp_ReleaseSemaphore(self->semaphore, 1, NULL);
    self->released = 1;
}
}   // namespace f4m_142484f70
