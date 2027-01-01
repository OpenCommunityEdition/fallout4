#include "f4_common.h"
#include <windows.h>
#include <sys/stat.h>
#include "BSTEventSink.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x142484ff0
// Movie::OpenBink   movieplayer_win32.cpp:851
namespace f4m_142485000 {
// src: Bink SDK (bink.h)
struct BINK;
struct BINKTEXTURESET;
extern "C" __declspec(dllimport) BINK* __stdcall BinkOpen(const char* name, unsigned int flags);

enum
{
    BINKPRELOADALL = 0x00002000,
    BINKNOTHREADEDIO = 0x08000000
};

// The movie player singleton behind pMoviePlayer (src: RTTI vtables and BGSMoviePlayer::Create, which stores the
// object there). MoviePlayer is the interface; BGSMoviePlayer implements the pure slots. The slot and member names
// below are reasoned from how this function uses them.
class MoviePlayer
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Lock();
    virtual void Unlock();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual DWORD GetThreadID();

    bool IsRunning() const
    {
        if (!hThread)
        {
            return false;
        }
        DWORD exitCode;
        GetExitCodeThread(hThread, &exitCode);
        return exitCode == STILL_ACTIVE;
    }
    void Wake()
    {
        ReleaseSemaphore(hSemaphore, 1, NULL);
        bWoken = true;
    }

    void* unk08;
    HANDLE hThread; // 0x10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HANDLE hSemaphore; // 0x48
    bool bWoken;       // 0x50
};

extern MoviePlayer* pMoviePlayer;

namespace BSAudioUtil
{
struct MasterVolumeChangedEvent;
}

class Movie : public BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
{
public:
    enum PLAYING_STATE
    {
        PLAYING_STATE_NONE = 0
    };

    // Bits of PlaybackSettings::Options that OpenBink reads (names reasoned from use).
    enum
    {
        OPTION_PRELOAD_IF_SMALL = 0x04,
        OPTION_PRELOAD_ALWAYS = 0x40
    };

    struct PlaybackSettings
    {
        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };

    bool OpenBink(const PlaybackSettings& arSettings);

private:
    static void AppendSuffixToFilename(char* const apFilename, unsigned __int64 auiSize, const char* const apSuffix);
    static void SelectSoundTrack(unsigned int auiTrack, unsigned int& aruiOpenFlags);
    static int GetPreloadSizeLimit();
    void SetupAudioHandler(unsigned int auiTrack);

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

// Where the game's movies are.
static const char* const pVideoDirectory = "Data\\Video\\";

// src: PC_PDB_2019 0x142485000
bool Movie::OpenBink(const PlaybackSettings& arSettings)
{
    char localizedVideoPath[MAX_PATH] = "";
    char defaultVideoPath[MAX_PATH] = "";

    strcpy(defaultVideoPath, pVideoDirectory);
    strcat_s(defaultVideoPath, MAX_PATH, arSettings.pFilename);
    if (arSettings.pSuffix)
    {
        strcpy(localizedVideoPath, defaultVideoPath);
        AppendSuffixToFilename(localizedVideoPath, MAX_PATH, arSettings.pSuffix);
    }

    // The localized file wins when it exists; it carries its speech on track 1.
    unsigned int uiaudioTrack = arSettings.PreferredAudioTrack;
    struct stat stats;
    const char* pvideoPath = NULL;
    if (stat(localizedVideoPath, &stats) != -1)
    {
        pvideoPath = localizedVideoPath;
        uiaudioTrack = 1;
    }
    else if (stat(defaultVideoPath, &stats) != -1)
    {
        pvideoPath = defaultVideoPath;
    }

    if (pvideoPath)
    {
        unsigned int uibinkOpenFlags = 0;
        if (arSettings.Options & (OPTION_PRELOAD_IF_SMALL | OPTION_PRELOAD_ALWAYS))
        {
            if (stats.st_size <= GetPreloadSizeLimit() || (arSettings.Options & OPTION_PRELOAD_ALWAYS))
            {
                uibinkOpenFlags |= BINKPRELOADALL;
            }
        }
        SelectSoundTrack(uiaudioTrack, uibinkOpenFlags);
        // Off the player's own thread, Bink must not start its background reader.
        DWORD currentThread = GetCurrentThreadId();
        if (currentThread != pMoviePlayer->GetThreadID())
        {
            uibinkOpenFlags |= BINKNOTHREADEDIO;
        }

        pMoviePlayer->Lock();
        pBink = BinkOpen(pvideoPath, uibinkOpenFlags);
        if (!pBink)
        {
            ePlayingState = PLAYING_STATE_NONE;
        }
        else
        {
            SetupAudioHandler(uiaudioTrack);
        }
        if (pMoviePlayer->IsRunning())
        {
            pMoviePlayer->Wake();
        }
        pMoviePlayer->Unlock();
    }

    return pBink != NULL;
}
}   // namespace f4m_142485000

// @f4 0x1424851f0
// Movie::LoadBink   movieplayer_win32.cpp:940
namespace f4m_142485200 {
// src: PC_PDB_2019 0x142485200
//
// Opens the Bink video described by the playback settings and rebuilds the
// scaling and offset values used to draw it.

struct BINKTEXTURESET;

class MoviePlayer
{
public:
    float CalculateScale(unsigned int uiWidth, unsigned int uiHeight, bool abFullscreen);
    float CalculateXOffset(float fScale, unsigned int uiWidth, bool abFullscreen);
    float CalculateYOffset(float fScale, unsigned int uiHeight, bool abFullscreen);
};

extern MoviePlayer* pMoviePlayer;

BINKTEXTURESET* Open_RAD_3D_image_pow2(unsigned int uiWidth, unsigned int uiHeight,
    unsigned int uiChannels, unsigned int uiFlags, float fScale, float fXOffset, float fYOffset);

class Movie
{
public:
    struct PlaybackSettings
    {
        char m_pad00[0x18];
        unsigned char m_uiReserved : 3;   // +0x18 bits 0..2
        unsigned char m_bFullscreen : 1;  // +0x18 bit 3
    };

    class BinkData
    {
    public:
        unsigned int m_uiWidth;    // +0x00
        unsigned int m_uiHeight;   // +0x04
    };

    bool LoadBink(PlaybackSettings const& arSettings);
    bool OpenBink(PlaybackSettings const& arSettings);

    char m_pad00[8];
    BinkData* m_pBinkData;             // +0x08
    BINKTEXTURESET* m_pTextureSet;     // +0x10
    char m_pad18[0x0c];
    float m_fScale;                    // +0x24
    float m_fXOffset;                  // +0x28
    float m_fYOffset;                  // +0x2c
    int m_iUnknown30;                  // +0x30
};

bool Movie::LoadBink(PlaybackSettings const& arSettings)
{
    if (this->m_pBinkData == 0)
    {
        if (!this->OpenBink(arSettings))
            return false;
    }

    this->m_fScale = pMoviePlayer->CalculateScale(
        this->m_pBinkData->m_uiWidth, this->m_pBinkData->m_uiHeight, arSettings.m_bFullscreen);
    this->m_fXOffset = pMoviePlayer->CalculateXOffset(
        this->m_fScale, this->m_pBinkData->m_uiWidth, arSettings.m_bFullscreen);
    this->m_fYOffset = pMoviePlayer->CalculateYOffset(
        this->m_fScale, this->m_pBinkData->m_uiHeight, arSettings.m_bFullscreen);

    this->m_pTextureSet = Open_RAD_3D_image_pow2(
        this->m_pBinkData->m_uiWidth, this->m_pBinkData->m_uiHeight, 4, 0x100,
        this->m_fScale, this->m_fXOffset, this->m_fYOffset);

    if (this->m_pTextureSet == 0)
    {
        this->m_iUnknown30 = 0;
        return false;
    }

    return true;
}
}   // namespace f4m_142485200

// @f4 0x142485300
// Movie::Update   movieplayer_win32.cpp:976
namespace f4m_142485310 {
struct BINK {
    uint32_t width;
    uint32_t height;
    uint32_t frames;    // 0x08
};

extern "C" __declspec(dllimport) int32_t BinkWait(BINK* bink);
extern "C" __declspec(dllimport) void BinkNextFrame(BINK* bink);
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

struct NiColorA {
    NiColorA(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
    float r, g, b, a;
};

extern float BSShaderManager_kFramebufferViewport, DAT_1438c50fc, DAT_1438c5100, DAT_1438c5104;   // movie clear color
extern char DAT_146541f91;
extern char BSGraphics_gState;

struct Renderer_1461e0900;
struct RenderPipeline;
extern Renderer_1461e0900 BSGraphics_gRenderer;
extern RenderPipeline BSGraphics_gRenderTargetManager;

void BSGraphics_Renderer_Lock(Renderer_1461e0900* renderer);
void BSGraphics_Renderer_Unlock(Renderer_1461e0900* renderer);
void BSGraphics_Renderer_Flush(Renderer_1461e0900* renderer);
void BSGraphics_Renderer_Begin(Renderer_1461e0900* renderer, uint32_t flags);
void BSGraphics_Renderer_End(Renderer_1461e0900* renderer);
void BSGraphics_State_SetCameraViewPort(void* target, const NiColorA* color, float depth, float stencil);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderPipeline*, unsigned, int, unsigned);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderPipeline*, unsigned, unsigned, unsigned, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(RenderPipeline*);

class MovieTexture_1424865c0;
int32_t Decompress_frame_f(BINK* bink, MovieTexture_1424865c0* texture, bool copyAll);
void Blit_RAD_3D_image_pow2(MovieTexture_1424865c0* texture);

class Main_146593be8 {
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
    virtual bool IsRenderTargetBound();

    char pad08[0x41 - 0x08];
    bool quitting;              // 0x41
};

extern Main_146593be8* pMoviePlayer;

class BinkMoviePlayer_142485310 {
public:
    bool Movie_Update(bool forceContinue, bool skipClear);

    void* vtable;
    BINK* bink;                 // 0x08
    MovieTexture_1424865c0* texture;    // 0x10
    uint32_t frameCount;        // 0x18
    uint32_t skippedFrames;     // 0x1c
    char pad20[0x30 - 0x20];
    uint32_t state;             // 0x30
};

bool BinkMoviePlayer_142485310::Movie_Update(bool forceContinue, bool skipClear) {
    bool result = pMoviePlayer->quitting == false;
    if (result) {
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        bool frameReady = BinkWait(bink) == 0;
        if (frameReady) {
            int32_t skipped = Decompress_frame_f(bink, texture, true);
            if (skipped)
                skippedFrames += skipped;
            BinkNextFrame(bink);
            frameCount += skipped + 1;
        }
        if (state == 2 || frameReady) {
            if (!skipClear && DAT_146541f91) {
                NiColorA color(BSShaderManager_kFramebufferViewport, DAT_1438c50fc, DAT_1438c5100, DAT_1438c5104);
                BSGraphics_State_SetCameraViewPort(&BSGraphics_gState, &color, 0.0f, 1.0f);
            }
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0, 0);
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 0, 0, false);
            BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
            BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
            bool bindTarget = pMoviePlayer->IsRenderTargetBound() == false;
            if (bindTarget)
                BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
            Blit_RAD_3D_image_pow2(texture);
            if (bindTarget)
                BSGraphics_Renderer_End(&BSGraphics_gRenderer);
        }
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        result = frameCount < bink->frames || forceContinue;
        if (state != 2)
            Sleep(1);
    }
    return result;
}
}   // namespace f4m_142485310

// @f4 0x1424854e0
// Movie::HandleDelete   movieplayer_win32.cpp:968
namespace f4m_1424854f0 {
void Close_RAD_3D_image_pow2_f();

void Movie_HandleDelete(void)
{
    Close_RAD_3D_image_pow2_f();
    return;
}
}   // namespace f4m_1424854f0

// @f4 0x1424854f0
// MoviePlayer::Initialize   movieplayer_win32.cpp:1061
namespace f4m_142485500 {
// src: Bink imports (declared by hand)
extern "C" __declspec(dllimport) void* __stdcall BinkOpenDirectSound(uint64_t param);
extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void* open, uint64_t param);

// Reasoned: selects DirectSound for Bink when asked.
void MoviePlayer_Initialize(void* unused, bool enable)
{
    if (enable)
        BinkSetSoundSystem(BinkOpenDirectSound, 0);
}
}   // namespace f4m_142485500

// @f4 0x142485510
// MoviePlayer::Shutdown   movieplayer_win32.cpp:1066
namespace f4m_142485520 {
extern unsigned char BSGraphics_gRenderer[];
extern void* DAT_146593bf0;
extern void* DAT_146593bf8;

void BSGraphics_Renderer_DestroyShader(void*, void*);
void BSGraphics_Renderer_DestroyShader_2(void*, void*);

void MoviePlayer_Shutdown()
{
    if (DAT_146593bf0 != 0) {
        BSGraphics_Renderer_DestroyShader(BSGraphics_gRenderer, DAT_146593bf0);
    }
    if (DAT_146593bf8 != 0) {
        BSGraphics_Renderer_DestroyShader_2(BSGraphics_gRenderer, DAT_146593bf8);
    }
}
}   // namespace f4m_142485520

// @f4 0x142485560
// MoviePlayer::GetPlayingSequence   movieplayer_win32.cpp:1101
namespace f4m_142485570 {
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void* handle, uint32_t* exitCode);

struct FUN_142485570_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* threadHandle;
};

extern "C" bool MoviePlayer_GetPlayingSequence(FUN_142485570_Struct* self)
{
    void* handle = self->threadHandle;
    if (handle == nullptr) {
        return false;
    }
    uint32_t exitCode;
    GetExitCodeThread(handle, &exitCode);
    return exitCode == 0x103;
}
}   // namespace f4m_142485570

// @f4 0x1424855a0
// MoviePlayer::PlaySequenceThread   movieplayer_win32.cpp:1076
namespace f4m_1424855b0 {
extern void *pMoviePlayer;
void MoviePlayer_PlaySequence(void *manager, void *object);

int MoviePlayer_PlaySequenceThread(void *object)
{
    MoviePlayer_PlaySequence(pMoviePlayer, object);
    return 0;
}
}   // namespace f4m_1424855b0

// @f4 0x1424855c0
// MoviePlayer::StartSequence   movieplayer_win32.cpp:1083
namespace f4m_1424855d0 {
extern void* imp_CreateThread;
extern void* imp_ResumeThread;
extern void* imp_WaitForSingleObject;
extern int DAT_1438a30a8;
extern char DAT_14302dc60;

void SetThreadName_f(unsigned long, char const*);
void MoviePlayer_SetSequenceThreadPriority(void*, int);
unsigned long MoviePlayer_PlaySequenceThread(void*);

class MoviePlayer
{
public:
    uint8_t pad0[0x10];
    void* hSequenceThreadHandle;
    uint8_t pad18[0x2a];
    bool bLetterBoxedSequence;
    uint8_t pad43[5];
    void* OpenBinkSema;

    void StartSequence(char const* apString, bool abLetterBoxed, int aiSequencePriority);
};

// src: PC_PDB_2019 0x1424855d0
void MoviePlayer::StartSequence(char const* apString, bool abLetterBoxed, int aiSequencePriority)
{
    unsigned long isequenceThreadID;
    bool letterBoxed = abLetterBoxed;
    int priority = aiSequencePriority;
    MoviePlayer* player = this;
    char const* sequenceName = apString;

    player->hSequenceThreadHandle = ((void* (__stdcall*)(void*, void*, unsigned long (*)(void*), void*, unsigned long, unsigned long*))imp_CreateThread)(nullptr, nullptr, MoviePlayer_PlaySequenceThread, (void*)sequenceName, 4, &isequenceThreadID);
    SetThreadName_f(isequenceThreadID, &DAT_14302dc60);
    player->bLetterBoxedSequence = letterBoxed;

    int threadPriority = DAT_1438a30a8;
    if (priority == -1)
    {
        MoviePlayer_SetSequenceThreadPriority(player, threadPriority);
    }
    else
    {
        MoviePlayer_SetSequenceThreadPriority(player, priority);
    }

    ((unsigned long (__stdcall*)(void*))imp_ResumeThread)(player->hSequenceThreadHandle);
    isequenceThreadID = 0;
    ((unsigned long (__stdcall*)(void*, unsigned long))imp_WaitForSingleObject)(player->OpenBinkSema, 0xFFFFFFFF);
}
}   // namespace f4m_1424855d0

// @f4 0x142485660
// MoviePlayer::WaitForSequenceToEnd   movieplayer_win32.cpp:1113
namespace f4m_142485670 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);

struct FUN_142485670_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

extern "C" void MoviePlayer_WaitForSequenceToEnd(FUN_142485670_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        self->unk40 = 1;
        WaitForSingleObject(handle, 0xFFFFFFFF);
        self->handle = nullptr;
        self->unk40 = 0;
    }
}
}   // namespace f4m_142485670

// @f4 0x1424856a0
// MoviePlayer::SetSequenceThreadPriority   movieplayer_win32.cpp:1126
namespace f4m_1424856b0 {
class Movie;
class BSSemaphore {
public:
    void* hSemaphore;
};

class MoviePlayer {
public:
    virtual ~MoviePlayer();

    void SetSequenceThreadPriority(int aiPriority);

    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void* fpThreadLoadCallback;
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    BSSemaphore OpenBinkSema;
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;
};

// src: PC_PDB_2019 0x1424856b0
void MoviePlayer::SetSequenceThreadPriority(int aiPriority) {
    int iThreadPriority;
    switch (aiPriority) {
    case 0:
        iThreadPriority = THREAD_PRIORITY_LOWEST;
        break;
    case 1:
        iThreadPriority = THREAD_PRIORITY_BELOW_NORMAL;
        break;
    case 2:
        iThreadPriority = THREAD_PRIORITY_NORMAL;
        break;
    case 3:
        iThreadPriority = THREAD_PRIORITY_ABOVE_NORMAL;
        break;
    case 4:
        iThreadPriority = THREAD_PRIORITY_HIGHEST;
        break;
    case 5:
        iThreadPriority = THREAD_PRIORITY_TIME_CRITICAL;
        break;
    default:
        iThreadPriority = THREAD_PRIORITY_NORMAL;
        break;
    }
    iCurrentSequenceThreadPriority = aiPriority;
    SetThreadPriority(hSequenceThreadHandle, iThreadPriority);
}
}   // namespace f4m_1424856b0

// @f4 0x142485760
// MoviePlayer::ThreadLoadMovie   movieplayer_win32.cpp:1148
namespace f4m_142485770 {
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void*, size_t, unsigned long (__stdcall *)(void*), void*, unsigned long, unsigned long*);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);

void SetThreadName(unsigned long threadId, const char* const name);

class MoviePlayer
{
public:
    virtual void Slot0();
    void ThreadLoadMovie(const char* apFileName, void (*afpCallback)());
    static unsigned long __stdcall MovieLoadingThread(void* apParam);

    void* hMovieLoadingThreadHandle;    // 0x08
    char pad10[0x38 - 0x10];
    void (*fpThreadLoadCallback)();     // 0x38
};

// src: PC_PDB_2019 0x142485770
void MoviePlayer::ThreadLoadMovie(const char* apFileName, void (*afpCallback)())
{
    unsigned long imovieLoadingThreadID;
    fpThreadLoadCallback = afpCallback;
    hMovieLoadingThreadHandle = CreateThread(0, 0, MovieLoadingThread, (void*)apFileName, 4, &imovieLoadingThreadID);
    SetThreadName(imovieLoadingThreadID, "MovieLoader");
    ResumeThread(hMovieLoadingThreadHandle);
}
}   // namespace f4m_142485770

// @f4 0x1424857c0
// MoviePlayer::ThreadLoadMovieWithSettings   movieplayer_win32.cpp:1168
namespace f4m_1424857d0 {
extern "C" void* __imp_CreateThread;
extern "C" void* __imp_ResumeThread;
extern "C" const char DAT_14302dc70[];
extern "C" void SetThreadName_f(uint32_t id, const char* name);
extern "C" uint32_t MoviePlayer_MovieLoadingThreadWithSettings(void* param);

struct Cls_1424857d0 {
    uint8_t unk00[8];
    void* thread;
    uint8_t unk10[0x28];
    void* unk38;
};

extern "C" void MoviePlayer_ThreadLoadMovieWithSettings(Cls_1424857d0* self, void* param, void* arg)
{
    self->unk38 = arg;
    uint32_t threadId;
    void* h = reinterpret_cast<void*(*)(void*, size_t, void*, void*, uint32_t, uint32_t*)>(__imp_CreateThread)(nullptr, 0, reinterpret_cast<void*>(&MoviePlayer_MovieLoadingThreadWithSettings), param, 4, &threadId);
    self->thread = h;
    SetThreadName_f(threadId, DAT_14302dc70);
    reinterpret_cast<uint32_t(*)(void*)>(__imp_ResumeThread)(self->thread);
}
}   // namespace f4m_1424857d0

// @f4 0x142485980
// `anonymous namespace'::CreateShaders   movieplayer_win32.cpp:87
namespace f4m_142485990 {
extern unsigned char MoviePlayer_v[];
extern unsigned char MoviePlayer_p[];
extern unsigned char BSGraphics_gRenderer[];
extern void* DAT_146593bf0;
extern void* DAT_146593bf8;

void* BSGraphics_Renderer_CreateVertexShaderFromBuffer(void*, void*, uint32_t, int, uint64_t, int64_t, int64_t);
void* BSGraphics_Renderer_CreatePixelShaderFromBuffer(void*, void*, uint32_t, int, int64_t, int64_t);

void CreateShaders_f()
{
    DAT_146593bf0 = BSGraphics_Renderer_CreateVertexShaderFromBuffer(BSGraphics_gRenderer, MoviePlayer_v, 636, 0, 0xc0300000000fffull, 0, 0);
    DAT_146593bf8 = BSGraphics_Renderer_CreatePixelShaderFromBuffer(BSGraphics_gRenderer, MoviePlayer_p, 696, 0, 0, 0);
}
}   // namespace f4m_142485990

// @f4 0x142485a00
// Round_up_to_next_2_power   movieplayer_win32.cpp:136
namespace f4m_142485a10 {
// Rounds a size up to the next bucket: values up to 2 are kept, then 4, 8, 16, 32, 64, 128, 256, 512, and 1024
// for anything larger.  src: reasoned name
unsigned int RoundUpToBucketSize(unsigned int size)
{
    if (size > 16) {
        if (size > 64) {
            if (size > 128) {
                if (size > 256) {
                    return size > 512 ? 1024 : 512;
                }
                return 256;
            }
            return 128;
        }
        return size > 32 ? 64 : 32;
    }
    if (size > 4) {
        return size > 8 ? 16 : 8;
    }
    return size > 2 ? 4 : size;
}
}   // namespace f4m_142485a10

// @f4 0x1424862b0
// Close_RAD_3D_image_pow2   movieplayer_win32.cpp:419
namespace f4m_1424862c0 {
namespace BSGraphics
{
    class Texture;

    class Renderer
    {
    public:
        void DecRef(Texture* apTexture);
    };
}

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    static MemoryManager& GetSingleton();
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSTriShape
{
public:
    virtual void* Destroy(uint32_t auiFlags);
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer
{
public:
    void Release()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long count = _InterlockedDecrement(&pObject->refCount);
            if (count == 0)
                pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        NiPointer<BSTriShape>* items = static_cast<NiPointer<BSTriShape>*>(data);
        if (items)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items->Release();
                ++items;
            }
            Deallocate();
            size = 0;
        }
    }
};

struct BINKTEXTURESET
{
    unsigned int pixel_size;
    unsigned int width;
    unsigned int height;
    unsigned int texture_count;
    int lin_texture;
    unsigned int pitch;
    unsigned int total_textures;
    unsigned int textures_across;
    unsigned int textures_down;
    unsigned int remnant_width;
    unsigned int remnant_height;
    unsigned int remnant_input_width;
    unsigned int remnant_input_height;
    unsigned int maximum_texture_size;
    BSGraphics::Texture** d3d_textures;
    ShapeArray ShapesA;
    BSGraphics::Texture* texture;
};

// src: PC_PDB_2019 0x1424862c0
void Close_RAD_3D_image_pow2(BINKTEXTURESET* rad_image)
{
    if (rad_image->d3d_textures)
    {
        for (unsigned int i = 0; i < rad_image->total_textures; ++i)
        {
            if (rad_image->d3d_textures[i])
                BSGraphics_gRenderer.DecRef(rad_image->d3d_textures[i]);
        }
        rad_image->d3d_textures = 0;
        rad_image->ShapesA.Clear();
        MemoryManager::GetSingleton().Deallocate(rad_image, false);
    }
}
}   // namespace f4m_1424862c0

// @f4 0x1424863a0
// Lock_RAD_3D_image_pow2   movieplayer_win32.cpp:462
namespace f4m_1424863b0 {
// src: PC_PDB_2019 0x1424863b0

namespace BSGraphics {

class Texture;

enum Map {
    Map_WriteDiscard = 4
};

class TextureAccess {
public:
    void* data;
    uint32_t pitch;
    uint32_t reserved;
};

class Renderer {
public:
    bool MapTexture(Texture* tex, Map mapMode, TextureAccess& access);
};

} // namespace BSGraphics

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

struct BINKTEXTURESET {
    uint32_t unk00[3];
    uint32_t cur_idx;
    uint32_t unk10[2];
    uint32_t count;
    uint32_t full_cols;
    uint32_t full_rows;
    uint32_t rem_w;
    uint32_t rem_h;
    uint32_t unk2c[2];
    uint32_t tile_size;
    BSGraphics::Texture** textures;
};

int Lock_RAD_3D_image_pow2(BINKTEXTURESET* set, void* out_ptr, unsigned int* out_pitch,
                           unsigned int* out_x, unsigned int* out_y,
                           unsigned int* out_w, unsigned int* out_h) {
    if (set->cur_idx < set->count) {
        BSGraphics::TextureAccess access;
        if (BSGraphics_gRenderer.MapTexture(set->textures[set->cur_idx], BSGraphics::Map_WriteDiscard, access)) {
            if (out_ptr) {
                *reinterpret_cast<void**>(out_ptr) = access.data;
            }
            if (out_pitch) {
                *out_pitch = access.pitch;
            }
            uint32_t idx = set->cur_idx;
            uint32_t cols = (set->rem_w != 0 ? 1 : 0) + set->full_cols;
            uint32_t row = idx / cols;
            uint32_t col = idx - row * cols;
            if (out_x) {
                *out_x = col * set->tile_size;
            }
            if (out_y) {
                *out_y = row * set->tile_size;
            }
            if (out_w) {
                *out_w = (col >= set->full_cols) ? set->rem_w : set->tile_size;
            }
            if (out_h) {
                if (row >= set->full_rows) {
                    *out_h = set->rem_h;
                } else {
                    *out_h = set->tile_size;
                }
            }
            ++set->cur_idx;
            return 1;
        }
    }
    set->cur_idx = 0;
    return 0;
}
}   // namespace f4m_1424863b0

// @f4 0x1424864f0
// Setup_Renderstate   movieplayer_win32.cpp:550
namespace f4m_142486500 {
struct F4Ctx {
    uint32_t flags00;       // +0x00
    uint8_t pad04[0x14];    // +0x04
    uint32_t flags18;       // +0x18
    uint8_t pad1c[0xac];    // +0x1c
    uint32_t f0c8;          // +0xc8
    uint8_t pad0cc[0x294];  // +0xcc
    uint32_t f360;          // +0x360
    uint8_t pad364[0x3c];   // +0x364
    uint32_t f3a0;          // +0x3a0
};

struct F4Base {
    uint8_t pad00[0x1b70];
    F4Ctx ctx;              // +0x1b70
};

extern __declspec(thread) F4Base* BSGraphics_pCurContext;
extern F4Base* BSGraphics_pDefaultContext;

namespace {

inline F4Ctx* F4GetCtx()
{
    if (BSGraphics_pCurContext != nullptr) {
        return &BSGraphics_pCurContext->ctx;
    }
    return &BSGraphics_pDefaultContext->ctx;
}

}  // namespace

void Setup_Renderstate_f()
{
    F4Ctx* ctx = F4GetCtx();
    if (ctx->f0c8 != 0) {
        ctx->flags00 |= 0x10;
        ctx->f0c8 = 0;
    }

    ctx = F4GetCtx();
    if (ctx->f3a0 != 2) {
        ctx->flags18 |= 1;
        ctx->f3a0 = 2;
    }

    ctx = F4GetCtx();
    if (ctx->f360 != 0) {
        ctx->flags18 |= 1;
        ctx->f360 = 0;
    }
}
}   // namespace f4m_142486500

// @f4 0x142486960
// Decompress_frame   movieplayer_win32.cpp:677
namespace f4m_142486970 {
extern "C" __declspec(dllimport) void BinkDoFrame(void* bink);
extern "C" __declspec(dllimport) uint32_t BinkShouldSkip(void* bink);
extern "C" __declspec(dllimport) void BinkNextFrame(void* bink);
extern "C" __declspec(dllimport) uint32_t BinkCopyToBufferRect(void* bink, void* dest, uint32_t destPitch,
                                                               uint32_t destHeight, uint32_t destX, uint32_t destY,
                                                               uint32_t srcX, uint32_t srcY, uint32_t srcW,
                                                               uint32_t srcH, uint32_t flags);

extern uint8_t BSGraphics_gRenderer;

struct BinkHandle_142486970 {
    uint32_t unk00;
    uint32_t height;
};

struct FrameState_142486970 {
    uint8_t unk00[0xc];
    uint32_t frame;
    uint8_t unk10[8];
    uint32_t frameCount;
    uint32_t columns;
    uint32_t rows;
    uint32_t partialWidth;
    uint32_t partialHeight;
    uint8_t unk2c[8];
    uint32_t tileSize;
    void** frames;
};

struct BufferInfo_142486970 {
    void* data;
    uint32_t pitch;
};

bool BSGraphics_Renderer_MapTexture(void* context, void* frameData, uint32_t mode, BufferInfo_142486970* out);
void BSGraphics_Renderer_UnmapTexture(void* context, void* frameData);

// src: PC_PDB_2019 0x142486970
uint32_t Decompress_frame(BinkHandle_142486970* bink, FrameState_142486970* state, bool enable)
{
    uint32_t flags = (enable ? 0x80000000u : 0u) | 3u;
    uint32_t skipped = 0;

    BinkDoFrame(bink);
    while (BinkShouldSkip(bink)) {
        BinkNextFrame(bink);
        BinkDoFrame(bink);
        ++skipped;
    }

    uint32_t zero = 0;
    while (state->frame < state->frameCount) {
        BufferInfo_142486970 buffer;
        if (!BSGraphics_Renderer_MapTexture(&BSGraphics_gRenderer, state->frames[state->frame], 4, &buffer))
            break;

        uint32_t frame = state->frame;
        uint32_t divisor = state->columns + (state->partialWidth != 0);
        uint32_t row = frame / divisor;
        uint32_t column = frame - row * divisor;
        uint32_t tile = state->tileSize;
        uint32_t srcX = column * tile;
        uint32_t srcY = row * tile;
        uint32_t srcW = column >= state->columns ? state->partialWidth : tile;
        uint32_t srcH = row < state->rows ? tile : state->partialHeight;

        state->frame = frame + 1;
        bool succeeded = BinkCopyToBufferRect(bink, buffer.data, buffer.pitch, bink->height,
                                              zero, zero, srcX, srcY, srcW, srcH, flags) != 0;
        BSGraphics_Renderer_UnmapTexture(&BSGraphics_gRenderer, state->frames[state->frame - 1]);
        if (!succeeded)
            continue;
        return skipped;
    }

    state->frame = zero;
    return skipped;
}
}   // namespace f4m_142486970

// @f4 0x142486b10
// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::Add<BSTriShape *>   bstarray.inl:629
namespace f4m_142486b20 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_142486b20

// @f4 0x142486bb0
// BSAutoLock<BSGraphics::Renderer,BSAutoLockDefaultPolicy>::BSAutoLock<BSGraphics::Renderer,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_142486bc0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BSGraphics_Renderer_Lock(unsigned __int64);

Object* BSAutoLock_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	BSGraphics_Renderer_Lock(auiArg1);
	return apThis;
}
}   // namespace f4m_142486bc0

// @f4 0x142486c10
// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142486c20 {
struct NiPointerBSTriShape;  // NiPointer<BSTriShape>

// BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTriShape>) */);
}
}   // namespace f4m_142486c20
