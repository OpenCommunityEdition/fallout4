#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404b8de0
// BGSMusicSingleTrack::GetTrackTypeS   bgsmusicsingletrack.cpp:98
namespace f4m_1404b8df0 {
extern int DAT_1459d9b80;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicSingleTrack_GetTrackTypeS()
{
    if (DAT_1459d9b80 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9b80, "BGSMusicSingleTrack", 0, 0);
    }
    return DAT_1459d9b80;
}
}   // namespace f4m_1404b8df0

// @f4 0x1404b8ee0
// BGSMusicSingleTrack::~BGSMusicSingleTrack   bgsmusicsingletrack.cpp:112
namespace f4m_1404b8ef0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class FloatArray_1404b8ef0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~FloatArray_1404b8ef0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();
    char pad08[0x18 - 8];
};

class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    struct LoopData
    {
        static void operator delete(void* p) throw()
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
        }
        char data[16];
    };

    virtual ~BGSMusicSingleTrack();

    char pad18[0x30 - 0x18];
    FloatArray_1404b8ef0 CuePointsA;    // 0x30
    char pad48[0x58 - 0x48];
    LoopData* pLoopData;                // 0x58
    char pad60[0x70 - 0x60];
};

// src: PC_PDB_2019 0x1404b8ef0
BGSMusicSingleTrack::~BGSMusicSingleTrack()
{
    delete pLoopData;
}
}   // namespace f4m_1404b8ef0

// @f4 0x1404b8f70
// BGSMusicSingleTrack::Load   bgsmusicsingletrack.cpp:263
namespace f4m_1404b8f80 {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_LNAM = 0x4D414E4C,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

class ScrapHeap
{
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);         // Allocate
    void ScrapHeap_Deallocate(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    ScrapHeap* GetThreadScrapHeap();
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
    // src: symbol map (BSResource::ID)
    struct ID
    {
        ID(const char* path);
        ID& operator=(const ID& other)
        {
            m_dir = other.m_dir;
            const uint64_t fileAndExt = ((uint64_t)other.m_ext << 32) | other.m_file;
            m_file = (uint32_t)fileAndExt;
            m_ext = (uint32_t)(fileAndExt >> 32);
            return *this;
        }

        uint32_t m_file;    // 00
        uint32_t m_ext;     // 04
        uint32_t m_dir;     // 08
    };
}

const char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);  // builds folder\name

// A resource path built into a fixed buffer.
struct ResourcePath
{
    ResourcePath(const char* name, const char* folder) : m_path(BSResource_PrepareName(m_buffer, sizeof(m_buffer), name, folder)) {}

    char m_buffer[0x104];
    const char* m_path;
};

// src: symbol map (FloatArray::SetSize)
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count);

    float* data_() const { return static_cast<float*>(data); }
    float& operator[](uint32_t index) { return data_()[index]; }
};

struct CuePointLess
{
    bool operator()(float a, float b) const { return a < b; }
};

uint32_t ArrayPartitionRecursive(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);  // partitions, returns the pivot
void ArrayQuickSortRecursive_f(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);      // sorts a range

// src: reasoned name (sorts the cue points in place)
inline void SortCuePoints(FloatArray& array)
{
    const uint32_t cueCount = array.size;
    CuePointLess less = {};
    if (cueCount > 1) {
        const uint32_t last = cueCount - 1;
        if (0 < last) {
            const uint32_t pivot = ArrayPartitionRecursive(array, less, 0, last);
            if (pivot > 0)
                ArrayQuickSortRecursive_f(array, less, 0, pivot - 1);
            if (pivot < array.size - 1)
                ArrayQuickSortRecursive_f(array, less, pivot + 1, last);
        }
    }
}

struct LoopData
{
    float m_begin;          // 00
    float m_end;            // 04
    uint32_t m_count;       // 08
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();

    bool BGSMusicTrack_IsConditionChunk(ChunkID chunk);                            // whether the chunk is a condition chunk
    void BGSMusicTrack_LoadConditions(TESFile* file);                            // loads the conditions

    // src: reasoned name (loads a condition chunk if this is one)
    bool LoadCondition(ChunkID chunk, TESFile* file)
    {
        if (BGSMusicTrack_IsConditionChunk(chunk)) {
            BGSMusicTrack_LoadConditions(file);
            return true;
        }
        return false;
    }

    uint8_t pad08[0x18 - 0x08];
};

// src: RTTI (BGSMusicSingleTrack)
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    void Load(TESFile* file);

    BSResource::ID m_trackID;       // 18 ANAM
    BSResource::ID m_finaleID;      // 24 BNAM
    FloatArray m_cuePoints;         // 30 FNAM
    uint8_t pad48[0x58 - 0x48];
    LoopData* m_loopData;           // 58 LNAM
};

// src: reasoned name (vtable slot 12 of BGSMusicSingleTrack: reads the track's chunks)
void BGSMusicSingleTrack::Load(TESFile* file)
{
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        if (!LoadCondition(chunk, file)) {
            switch (chunk) {
            case CHUNK_ANAM: {
                char name[0x104];
                if (file->TESFile_GetChunkData(name, sizeof(name))) {
                    m_trackID = BSResource::ID(ResourcePath(name, "music\\").m_path);
                }
                break;
            }
            case CHUNK_BNAM: {
                char name[0x104];
                if (file->TESFile_GetChunkData(name, sizeof(name))) {
                    m_finaleID = BSResource::ID(ResourcePath(name, "music\\").m_path);
                }
                break;
            }
            case CHUNK_FNAM: {
                const uint32_t size = file->m_chunkSize;
                const uint32_t count = size >> 2;
                m_cuePoints.SetSize(count);
                float* cuePoints = (float*)GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(size, 8);
                file->TESFile_GetChunkData(cuePoints, size);
                for (uint32_t i = 0; i < count; ++i)
                    m_cuePoints.data_()[i] = cuePoints[i];
                GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(cuePoints);
                SortCuePoints(m_cuePoints);
                break;
            }
            case CHUNK_LNAM: {
                LoopData* loopData;
                void* memory = GetMemoryManager().Allocate(sizeof(LoopData), 0, false);
                if (memory) {
                    loopData = static_cast<LoopData*>(memory);
                    loopData->m_begin = 0;
                    loopData->m_end = 0;
                    loopData->m_count = 0;
                } else {
                    loopData = 0;
                }
                m_loopData = loopData;
                file->TESFile_GetChunkData(loopData, sizeof(LoopData));
                break;
            }
            }
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
}
}   // namespace f4m_1404b8f80

// @f4 0x1404b9340
// BGSMusicSingleTrack::DoUpdate   bgsmusicsingletrack.cpp:118
namespace f4m_1404b9350 {
namespace BSResource {
    struct FileID {
        uint32_t uiFile;
        uint32_t uiExt;
    };
    struct ID : FileID {
        uint32_t uiDir;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    // The game keeps QBuffer on BSTArrayHeapAllocator (out-of-line copy 0x140011fe0); the shared header lacks it.
    void* QBuffer() { return data; }
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
};

class BSSoundHandle {
public:
    uint32_t GetPlaybackPosition() const;
    void Seek(uint64_t position);
    uint32_t iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

bool BSSoundHandle_IsValid(const BSSoundHandle* handle); // BSSoundHandle::GetSoundType
void DoCrossFade_f(BSSoundHandle* track, BSSoundHandle* finale); // DoCrossFade
namespace BSAudioUtil { uint32_t SecondsToMilliseconds(float seconds); }

class BSIMusicTrack {
protected:
    enum Status { Playing = 1, Finishing = 3, Finished = 4 }; // inferred labels
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void DoFinish(bool immediate, float fade);
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual Status GetStatus() const; // inferred name
    Status eStatus;
};

class TESCondition;
class BGSMusicTrack : public BSIMusicTrack {
    TESCondition* pConditions; // inferred from InitItem and LoadConditions
};

class BGSMusicSingleTrack : public BGSMusicTrack {
    virtual void DoUpdate();
    struct LoopData {
        float fStart; // inferred names
        float fEnd;
    };
    BSResource::ID TrackID;
    BSResource::ID FinaleID;
    BSTArray<float> CuePointsA;
    uint32_t uiNextCuePoint;
    uint32_t uiLoopsRemaining;
    uint32_t uiLastKnownPlaybackPosition;
    LoopData* pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};

// src: PC_PDB_2019 0x1404b9350
void BGSMusicSingleTrack::DoUpdate()
{
    uint32_t position = hTrackHandle.GetPlaybackPosition();
    if ((GetStatus() == Playing || GetStatus() == Finishing) &&
        !BSSoundHandle_IsValid(&hTrackHandle) && !BSSoundHandle_IsValid(&hFinaleHandle)) {
        eStatus = Finished;
        uiNextCuePoint = 0;
        uiLastKnownPlaybackPosition = 0;
        return;
    }

    if (GetStatus() == Finishing) {
        uint32_t lastCue = BSAudioUtil::SecondsToMilliseconds(CuePointsA[CuePointsA.QSize() - 1]);
        if (lastCue > uiLastKnownPlaybackPosition) {
            uint32_t nextCue = BSAudioUtil::SecondsToMilliseconds(CuePointsA[uiNextCuePoint]);
            if (position >= nextCue || nextCue - position < 50) {
                if (CuePointsA.QSize() && FinaleID.uiFile)
                    DoCrossFade_f(&hTrackHandle, &hFinaleHandle);
                else
                    hTrackHandle.Seek(lastCue);
                uiLastKnownPlaybackPosition = lastCue;
            } else {
                uiLastKnownPlaybackPosition = position;
            }
        }
    } else if (GetStatus() == Playing && uiLoopsRemaining && pLoopData &&
               uiLastKnownPlaybackPosition != hTrackHandle.GetPlaybackPosition()) {
        uint32_t end = BSAudioUtil::SecondsToMilliseconds(pLoopData->fEnd);
        if (position >= end || end - position < 50) {
            hTrackHandle.Seek(BSAudioUtil::SecondsToMilliseconds(pLoopData->fStart));
            --uiLoopsRemaining;
            uiLastKnownPlaybackPosition = position;
        }
    }
}
}   // namespace f4m_1404b9350

// @f4 0x1404b94c0
// BGSMusicSingleTrack::DoPlay   bgsmusicsingletrack.cpp:163
namespace f4m_1404b94d0 {
struct AudioManager;
struct MusicRoute { void* dispatch; };

struct SoundHandle
{
    uint32_t id;
    uint16_t flags;
};

struct MusicFade
{
    float start;
    float end;
    uint32_t duration;
};

struct AudioOutput
{
    uint8_t routingState[0x30];
    MusicRoute musicRoute;
};

struct GameAudio
{
    uint8_t playbackState[0x600];
    AudioOutput* output;
};

struct MusicTrack
{
    void* dispatch;
    uint32_t state;
    uint8_t baseTrackState[0xc];
    const char* soundPath;
    const char* alternatePath;
    const char* outroPath;
    void* cueTimes;
    uint32_t cueCapacity;
    uint32_t cueCount;
    uint32_t cueIndex;
    uint32_t cueFlags;
    uint32_t fadeFlags;
    uint32_t fadeDuration;
    uint32_t lastUpdate;
    MusicFade* fade;
    SoundHandle sound;
    SoundHandle alternateSound;
};

bool BSSoundHandle_IsValid(SoundHandle*);
AudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByFile(AudioManager*, SoundHandle*, const char* const*, uint32_t, uint8_t, void*);
GameAudio* BSTSingletonImplicit_QInstance();
void BSSoundHandle_SetSoundCategory(SoundHandle*, MusicRoute*, uint16_t);
void BSSoundHandle_Play(SoundHandle*);

void BGSMusicSingleTrack_DoPlay(MusicTrack* track)
{
    if (!BSSoundHandle_IsValid(&track->sound))
    {
        BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &track->sound, &track->soundPath, 0xb2, 0x40, 0);
        AudioOutput* output = BSTSingletonImplicit_QInstance()->output;
        BSSoundHandle_SetSoundCategory(&track->sound, output ? &output->musicRoute : 0, 1000);
    }

    const MusicFade* fade = track->fade;
    if (fade && fade->end > fade->start && fade->end > 0.0f)
        track->fadeDuration = fade->duration;

    BSSoundHandle_Play(&track->sound);
    track->state = 1;
}
}   // namespace f4m_1404b94d0

// @f4 0x1404b9580
// BGSMusicSingleTrack::DoPause   bgsmusicsingletrack.cpp:187
namespace f4m_1404b9590 {
// Sets a track value's setting.
// src: reasoned name
extern "C" void BSSoundHandle_FadeOutAndRelease(void* value, uint16_t setting);

// Resets a track value.
// src: reasoned name
extern "C" void BSSoundHandle_Pause(void* value);

// A music track: vtable, a state word and two values at 0x60 and 0x68.
// src: RTTI (BGSMusicSingleTrack)
class Track {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual int32_t GetKind(int32_t argument);  // 0x40

    int32_t state;        // 0x08
    uint8_t pad0c[0x54];  // 0x0c
    uint8_t value60[8];   // 0x60
    uint8_t value68[8];   // 0x68
};

// Applies the track's playback settings according to its kind.
// src: RTTI (BGSMusicSingleTrack, virtual function slot 3)
void BGSMusicSingleTrack_ApplySettings(Track* self, int32_t argument)
{
    if (self->GetKind(argument) == 3) {
        self->state = 4;
        BSSoundHandle_FadeOutAndRelease(self->value60, 0x1f4);
        BSSoundHandle_FadeOutAndRelease(self->value68, 0x1f4);
    } else {
        self->state = 2;
        BSSoundHandle_Pause(self->value60);
    }
}
}   // namespace f4m_1404b9590

// @f4 0x1404b95e0
// BGSMusicSingleTrack::DoFinish   bgsmusicsingletrack.cpp:208
namespace f4m_1404b95f0 {
namespace BSResource {
struct ID {
    unsigned int file;
    unsigned int ext;
    unsigned int dir;
};
}

class BSISoundCategory {
public:
    unsigned int categoryID;
};

class BSSoundHandle {
public:
    unsigned int soundID;
    unsigned int soundState;
    unsigned int GetPlaybackPosition() const;
    bool FadeOutAndRelease(unsigned short fadeMs);
    void SetSoundCategory(const BSISoundCategory* category, unsigned short fadeMs);
};

class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& handle, const BSResource::ID& id, unsigned int flags, unsigned char type, const char* name);
};

class BGSDefaultObjectManager {
public:
    char pad[0x600];
    struct Entry {
        char pad[0x30];
        BSISoundCategory category;
    }* musicCategory;
};

namespace BSAudioUtil {
unsigned int SecondsToMilliseconds(float seconds);
unsigned short ClampFadeTimeSeconds(float seconds);
}

BSAudioManager* BSAudioManager_QInstance();
BGSDefaultObjectManager* BSTSingletonImplicit_QInstance();
struct FloatArray;
unsigned int FindClosestCuePoint_f(FloatArray* cuePoints, float position);
extern const float fSecondsPerMillisecondC;

struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    float& operator[](unsigned int index) { return static_cast<float*>(data)[index]; }
};

struct BGSMusicTrack {
    virtual ~BGSMusicTrack();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int GetStatus();
    unsigned int state;
    unsigned int reserved;
    unsigned int priority;
    unsigned int flags;
};

struct BGSMusicSingleTrack : BGSMusicTrack {
    void DoFinish(bool abImmediate, float afFadeTime);

    BSResource::ID TrackID;
    BSResource::ID FinaleID;
    FloatArray CuePointsA;
    unsigned int uiNextCuePoint;
    unsigned int uiLoopsRemaining;
    unsigned int uiLastKnownPlaybackPosition;
    void* pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};

// src: PC_PDB_2019 0x1404b95f0
void BGSMusicSingleTrack::DoFinish(bool abImmediate, float afFadeTime)
{
    if (!abImmediate && GetStatus() != 2 && CuePointsA.size != 0) {
        state = 3;
        uiLastKnownPlaybackPosition = hTrackHandle.GetPlaybackPosition();
        unsigned int count = CuePointsA.size;
        float* items = static_cast<float*>(CuePointsA.data);
        unsigned int endMs = BSAudioUtil::SecondsToMilliseconds(items[count - 1]);
        unsigned int position = uiLastKnownPlaybackPosition;
        uiNextCuePoint = FindClosestCuePoint_f(&CuePointsA, position * fSecondsPerMillisecondC);
        if (CuePointsA.size != 0 && FinaleID.file != 0 && endMs > position) {
            BSAudioManager* audio = BSAudioManager_QInstance();
            audio->GetSoundHandleByFile(hFinaleHandle, FinaleID, 0xb2, 0x40, 0);
            BGSDefaultObjectManager* mgr = BSTSingletonImplicit_QInstance();
            BGSDefaultObjectManager::Entry* entry = mgr->musicCategory;
            hFinaleHandle.SetSoundCategory(entry ? &entry->category : 0, 1000);
        }
        return;
    }
    state = 4;
    unsigned int fadeMs = 500;
    hTrackHandle.FadeOutAndRelease(abImmediate ? fadeMs : BSAudioUtil::ClampFadeTimeSeconds(afFadeTime));
    if (!abImmediate)
        fadeMs = BSAudioUtil::ClampFadeTimeSeconds(afFadeTime);
    hFinaleHandle.FadeOutAndRelease(fadeMs);
}
}   // namespace f4m_1404b95f0

// @f4 0x1404b9740
// BGSMusicSingleTrack::DoSetDuckingAttenuation   bgsmusicsingletrack.cpp:243
namespace f4m_1404b9750 {
// Sets the track's ducking: its sound fades to the ducking level over the ducking time setting, clamped to milliseconds.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_1436ef9c0;   // the ducking time setting, in seconds

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float seconds);   // a fade time in milliseconds, clamped

// src: CommonLibF4 BSSoundHandle.h
class BSSoundHandle
{
public:
    bool BSSoundHandle_FadeTo(uint16_t volume, uint16_t milliseconds);   // fades the sound

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSingleTrack); the sound handle field is named in our own words
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    void BGSMusicSingleTrack_DoSetDuckingAttenuation(uint16_t ducking);   // DoSetDuckingAttenuation (src: CommonLibF4 FormComponents.h, BSIMusicTrack slot 09)

    unsigned char unknown010[0x50];
    BSSoundHandle soundHandle;   // 060
};

void BGSMusicSingleTrack::BGSMusicSingleTrack_DoSetDuckingAttenuation(uint16_t ducking)
{
    soundHandle.BSSoundHandle_FadeTo(ducking, BSAudioUtil_ClampFadeTimeSeconds(DAT_1436ef9c0));
}
}   // namespace f4m_1404b9750

// @f4 0x1404b9780
// BGSMusicSingleTrack::DoClearDucking   bgsmusicsingletrack.cpp:249
namespace f4m_1404b9790 {
extern float DAT_1436ef9d8;
uint16_t BSAudioUtil_ClampFadeTimeSeconds(float v);
void BSSoundHandle_FadeTo(void* self, uint32_t a, uint32_t b);

struct BGSMusicSingleTrack
{
    char pad[0x60];
    char member[8];

    void BGSMusicSingleTrack_DoClearDucking();
};

void BGSMusicSingleTrack::BGSMusicSingleTrack_DoClearDucking()
{
    uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(DAT_1436ef9d8);
    BSSoundHandle_FadeTo(member, 0, v);
}
}   // namespace f4m_1404b9790

// @f4 0x1404b97b0
// BGSMusicSingleTrack::GetDurationImpl   bgsmusicsingletrack.cpp:256
namespace f4m_1404b97c0 {
// The track's duration in seconds: its sound's duration (in milliseconds) scaled by a global factor.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fSecondsPerMillisecondC;   // milliseconds to seconds

// src: CommonLibF4 BSSoundHandle.h
class BSSoundHandle
{
public:
    uint64_t BSSoundHandle_GetDuration() const;   // the sound's duration in milliseconds

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSingleTrack); the sound handle field is named in our own words
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    float BGSMusicSingleTrack_GetDurationImpl() const;   // GetDurationImpl (src: CommonLibF4 FormComponents.h, BSIMusicTrack slot 05)

    unsigned char unknown010[0x50];
    BSSoundHandle soundHandle;   // 060
};

float BGSMusicSingleTrack::BGSMusicSingleTrack_GetDurationImpl() const
{
    return static_cast<float>(soundHandle.BSSoundHandle_GetDuration()) * fSecondsPerMillisecondC;
}
}   // namespace f4m_1404b97c0

// @f4 0x1404b97f0
// `anonymous namespace'::FindClosestCuePoint   bgsmusicsingletrack.cpp:58
namespace f4m_1404b9800 {
struct FloatSamples
{
    float* values;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

uint32_t FindClosestCuePoint_f(const FloatSamples* samples, float threshold)
{
    uint32_t result = 0;
    bool found = false;
    uint32_t index = 0;
    for (; index < samples->count; ++index)
    {
        if (found)
        {
            break;
        }
        if (!(threshold >= samples->values[index]))
        {
            result = index;
            found = true;
        }
    }
    return result;
}
}   // namespace f4m_1404b9800

// @f4 0x1404b9890
// `anonymous namespace'::DoCrossFade   bgsmusicsingletrack.cpp:85
namespace f4m_1404b98a0 {
extern float DAT_1436ef9f0;
extern float DAT_1436efa08;

void BSSoundHandle_FadeInPlay(void*, uint32_t);
void BSSoundHandle_FadeOutAndRelease(void*, uint32_t);
uint16_t BSAudioUtil_ClampFadeTimeSeconds(float);

void DoCrossFade_f(void* object, void* object2)
{
    BSSoundHandle_FadeOutAndRelease(object, BSAudioUtil_ClampFadeTimeSeconds(DAT_1436efa08));
    BSSoundHandle_FadeInPlay(object2, BSAudioUtil_ClampFadeTimeSeconds(DAT_1436ef9f0));
}
}   // namespace f4m_1404b98a0

// @f4 0x1404b99f0
// ArrayQuickSortRecursive<float,ArrayQuickSortFunctor<float>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1404b9a00 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1404b9a00

// @f4 0x1404b9a90
// QuickSort<float,ArrayQuickSortFunctor<float>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1404b9aa0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1404b9aa0

// @f4 0x1404b9b10
// QuickSort<float,BSTArrayHeapAllocator>   bstarrayalg.inl:107
namespace f4m_1404b9b20 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_2();
};

uint32_t ArrayPartitionRecursive(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_f(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_f(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_2()
{
    SortAll(this, &Less());
}
}   // namespace f4m_1404b9b20

// @f4 0x1404b9ce0
// BGSAudio::MusicContext::MusicContext   bgsaudio.h:90
namespace f4m_1404b9cf0 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BGSAudio_MusicContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "music\\");
	return apThis;
}
}   // namespace f4m_1404b9cf0

// @f4 0x1404b9e60
// BGSMusicSingleTrack::`scalar deleting destructor'
namespace f4m_1404b9e70 {
// BGSMusicSingleTrack_scalar_deleting_destructor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BGSMusicSingleTrack
{
public:
    virtual BGSMusicSingleTrack* BGSMusicSingleTrack_scalar_deleting_destructor(unsigned int a_flags);

    void BGSMusicSingleTrack_dtor();
};

BGSMusicSingleTrack* BGSMusicSingleTrack::BGSMusicSingleTrack_scalar_deleting_destructor(unsigned int a_flags)
{
    BGSMusicSingleTrack_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1404b9e70

// @f4 0x1404b9f30
// BGSMusicSingleTrack::GetType   bgsmusicsingletrack.h:124
namespace f4m_1404b9f40 {
extern int DAT_1459d9b80;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicSingleTrack_GetType()
{
    if (DAT_1459d9b80 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9b80, "BGSMusicSingleTrack", 0, 0);
    }
    return DAT_1459d9b80;
}
}   // namespace f4m_1404b9f40

// @f4 0x1429d0380
// `dynamic initializer for 'registerBGSMusicSingleTrackTrack''   bgsmusicsingletrack.cpp:36
namespace f4m_1429d0390 {
extern uint32_t DAT_1459d9b80;
extern void* registerBGSMusicSingleTrackTrack_f;
extern char DAT_142c90ef0;
extern char DAT_142c90f10;
extern char destroy_registerBGSMusicSingleTrackTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicSingleTrackTrack() {
    if (DAT_1459d9b80 == 0) {
        BSCRC32_GenerateCRC(&DAT_1459d9b80, "BGSMusicSingleTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9b80;
        registerBGSMusicSingleTrackTrack_f = &DAT_142c90ef0;
        void* factory = &registerBGSMusicSingleTrackTrack_f;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_2()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash(registry);
        }
    }
    registerBGSMusicSingleTrackTrack_f = &DAT_142c90f10;
    return atexit_f(&destroy_registerBGSMusicSingleTrackTrack);
}
}   // namespace f4m_1429d0390

// @f4 0x142b6bd70
// `dynamic atexit destructor for 'registerBGSMusicSingleTrackTrack''
namespace f4m_142b6bd80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c90cc8;
extern void* registerBGSMusicSingleTrackTrack_f;

void destroy_registerBGSMusicSingleTrackTrack_2()
{
    registerBGSMusicSingleTrackTrack_f = &DAT_142c90cc8;
}
}   // namespace f4m_142b6bd80
