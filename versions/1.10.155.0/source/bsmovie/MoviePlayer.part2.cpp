#include "f4_common.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x142483c70
// MoviePlayer::Open   movieplayer.cpp:329
namespace f4m_142483c80 {
struct BINK;
extern "C" __declspec(dllimport) int BinkPause(BINK* handle, int pause);

extern char DAT_1438cc980[];         // src: PC_PDB_2019, cbuffer
extern unsigned int DAT_1438cce00;   // src: PC_PDB_2019, uiinitFence

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    MEM_CONTEXT_MOVIE = 70 // src: reasoned memory context for movie allocations
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x142485000
class Movie {
public:
    struct PlaybackSettings {
        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };

    Movie()
        : pBink(nullptr), pFrameBuffers(nullptr), pAudioBuffer(nullptr), playbackRate(1),
          volume(1.0f), pan(0.0f), frameWidth(0), frameHeight(0), paused(false), loop(false) {}

    virtual ~Movie();
    bool OpenBink(const PlaybackSettings& arSettings);

    BINK* pBink;

private:
    // src: reasoned names from the movie constructor's initial values
    void* pFrameBuffers;
    void* pAudioBuffer;
    unsigned int playbackRate;
    float volume;
    float pan;
    unsigned int frameWidth;
    unsigned int frameHeight;
    bool paused;
    bool loop;
};

// src: PC_PDB_2019 0x142483c80
class MoviePlayer {
public:
    virtual ~MoviePlayer();
    bool Open(const Movie::PlaybackSettings& arSettings);

private:
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
};

// src: PC_PDB_2019 0x142483c80
bool MoviePlayer::Open(const Movie::PlaybackSettings& arSettings) {
    AutoMemContext memoryContext(MEM_CONTEXT_MOVIE);
    void* storage = MemoryManager::Instance().Allocate(sizeof(Movie), 0, false);
    pCurrentMovie = storage ? new (storage) Movie : nullptr;

    const bool opened = pCurrentMovie->OpenBink(arSettings);
    if (!opened) {
        if (pCurrentMovie) {
            delete pCurrentMovie;
            pCurrentMovie = nullptr;
        }
        if (!pCurrentMovie && pPausedMovie) {
            pCurrentMovie = pPausedMovie;
            pPausedMovie = nullptr;
            BinkPause(pCurrentMovie->pBink, 0);
        }
    }

    return opened;
}
}   // namespace f4m_142483c80

// @f4 0x142483da0
// MoviePlayer::Play   movieplayer.cpp:345
namespace f4m_142483db0 {
extern "C" __declspec(dllimport) int BinkPause(void*, int);

class Movie {
public:
    struct PlaybackSettings {
        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };
    virtual ~Movie();
    bool Play(const PlaybackSettings&);
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }
    Movie() : hBink(0), unk10(0), unk18(0), unk20(1), unk24(1.0f),
              unk28(0), unk2c(0), unk30(0), unk34(0) {}
    void* hBink;
    void* unk10;
    void* unk18;
    unsigned int unk20;
    float unk24;
    unsigned int unk28, unk2c, unk30;
    unsigned short unk34;
};

class MoviePlayer {
public:
    virtual ~MoviePlayer();
    bool Play(const Movie::PlaybackSettings& arSettings, bool aAlreadyOpened);
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
};

class ScopedMovieContext {
    unsigned int previous;
public:
    ScopedMovieContext() : previous(etMemContextS) { etMemContextS = 70; }
    ~ScopedMovieContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x142483db0
bool MoviePlayer::Play(const Movie::PlaybackSettings& arSettings, bool aAlreadyOpened)
{
    ScopedMovieContext context;
    if (!aAlreadyOpened) {
        if (pCurrentMovie) {
            BinkPause(pCurrentMovie->hBink, 1);
            pPausedMovie = pCurrentMovie;
            pCurrentMovie = 0;
        }
        Movie* movie;
        if (bUseThreadLoadedMovie && pThreadLoadedMovie) {
            movie = pThreadLoadedMovie;
            pThreadLoadedMovie = 0;
            bUseThreadLoadedMovie = false;
        } else {
            movie = new Movie;
        }
        pCurrentMovie = movie;
    }
    bool played = pCurrentMovie->Play(arSettings);
    if (pCurrentMovie) {
        delete pCurrentMovie;
        pCurrentMovie = 0;
    }
    if (!pCurrentMovie && pPausedMovie) {
        pCurrentMovie = pPausedMovie;
        pPausedMovie = 0;
        BinkPause(pCurrentMovie->hBink, 0);
    }
    return played;
}
}   // namespace f4m_142483db0

// @f4 0x142b38100
// `dynamic initializer for 'bPreloadIntroSequence''   movieplayer.cpp:37
namespace f4m_142b38110 {
// src: PC_PDB_2019 0x142b38110: bPreloadIntroSequence. One definition, two functions: its dynamic initializer 0x142b38110 and its atexit
// destructor 0x142c01c40.
SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
}   // namespace f4m_142b38110

// @f4 0x142b38160
// `dynamic initializer for 'iIntroSequencePriority''   movieplayer.cpp:40
namespace f4m_142b38170 {
// src: PC_PDB_2019 0x142b38170: iIntroSequencePriority. One definition, two functions: its dynamic initializer 0x142b38170 and its atexit
// destructor 0x142c01c80.
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);
}   // namespace f4m_142b38170

// @f4 0x142b381c0
// `dynamic initializer for 'iPreloadSizeLimit''   movieplayer.cpp:38
namespace f4m_142b381d0 {
// src: PC_PDB_2019 0x142b381d0: iPreloadSizeLimit. One definition, two functions: its dynamic initializer 0x142b381d0 and its atexit
// destructor 0x142c01cc0.
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
}   // namespace f4m_142b381d0

// @f4 0x142b38220
// `dynamic initializer for 'iPreloadSizeLimitDefault''   movieplayer.cpp:39
namespace f4m_142b38230 {
// src: PC_PDB_2019 0x142b38230: iPreloadSizeLimitDefault. One definition, two functions: its dynamic initializer 0x142b38230 and its atexit
// destructor 0x142c01d00.
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
}   // namespace f4m_142b38230

// @f4 0x142c01c30
// `dynamic atexit destructor for 'bPreloadIntroSequence''
namespace f4m_142c01c40 {
// src: PC_PDB_2019 0x142b38110: bPreloadIntroSequence. One definition, two functions: its dynamic initializer 0x142b38110 and its atexit
// destructor 0x142c01c40.
SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
}   // namespace f4m_142c01c40

// @f4 0x142c01c70
// `dynamic atexit destructor for 'iIntroSequencePriority''
namespace f4m_142c01c80 {
// src: PC_PDB_2019 0x142b38170: iIntroSequencePriority. One definition, two functions: its dynamic initializer 0x142b38170 and its atexit
// destructor 0x142c01c80.
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);
}   // namespace f4m_142c01c80

// @f4 0x142c01cb0
// `dynamic atexit destructor for 'iPreloadSizeLimit''
namespace f4m_142c01cc0 {
// src: PC_PDB_2019 0x142b381d0: iPreloadSizeLimit. One definition, two functions: its dynamic initializer 0x142b381d0 and its atexit
// destructor 0x142c01cc0.
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
}   // namespace f4m_142c01cc0

// @f4 0x142c01cf0
// `dynamic atexit destructor for 'iPreloadSizeLimitDefault''
namespace f4m_142c01d00 {
// src: PC_PDB_2019 0x142b38230: iPreloadSizeLimitDefault. One definition, two functions: its dynamic initializer 0x142b38230 and its atexit
// destructor 0x142c01d00.
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
}   // namespace f4m_142c01d00
