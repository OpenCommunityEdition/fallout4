#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <xmmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x1401d5170
// LipSynchUtility::UpdateOldPhoneme   lipsynchanim.cpp:294
namespace f4m_1401d5180 {
extern float DAT_1458d5640[];
extern const float DAT_142c48d60;

// src: REASONED copies and clamps one row in a grouped sample table.
void UpdateClampedSampleRow(uint32_t row, const float* samples, int group) {
    const int rowsPerGroup = 43;
    const int samplesPerRow = 54;
    if (row >= rowsPerGroup || !samples) {
        return;
    }
    const ptrdiff_t index = static_cast<ptrdiff_t>(group) * rowsPerGroup + row;
    auto destination = DAT_1458d5640 + index * samplesPerRow;
    const auto end = destination + samplesPerRow;
    for (; destination != end; ++destination, ++samples) {
        float sample = *samples;
        if (!(sample >= DAT_142c48d60)) {
            if (!(sample >= 0.0f)) {
                sample = 0.0f;
            }
        } else {
            sample = DAT_142c48d60;
        }
        *destination = sample;
    }
}
}   // namespace f4m_1401d5180

// @f4 0x1401d5250
// LipSynchAnim::LipSynchAnim   lipsynchanim.cpp:667
namespace f4m_1401d5260 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};
// The game's array allocation goes to its heap.  src: reasoned
inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

// Loading of sound data from outside the engine's archives.  src: PC_PDB_2019 (namespace name)
namespace BSExternalAudioIO {
    // A voice file being read.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ExternalLoad {
        ExternalLoad() : pFile(0), pBuffer(0), pCallback(0) {}
        void* pFile;
        void* pBuffer;
        void* pCallback;
    };
}

// The lip movement of one line of dialogue: the weight of every phoneme target in every frame.
// src: PC_PDB_2019 (class name, field names and types)
class LipSynchAnim {
public:
    // src: PC_PDB_2019 0x1401d5260
    LipSynchAnim(unsigned int aiNumFrames, int aiStartingFrame, unsigned int auiNumPhonemeTargets, bool abHasGestures);

    unsigned int iNumFrames;                    // +00
    int iStartingFrame;                         // +04
    unsigned int uiNumPhonemeTargets;           // +08
    float** ppPhonemes;                         // +10
    float** ppModifiers;                        // +18
    float* pPhonemes;                           // +20
    bool bHasGestures;                          // +28
    unsigned int uiVersionNumber;               // +2C
    BSExternalAudioIO::ExternalLoad VoiceData;  // +30
};

// Allocates one block for all frames and points each frame's rows into it.
// src: PC_PDB_2019 0x1401d5260
LipSynchAnim::LipSynchAnim(unsigned int aiNumFrames, int aiStartingFrame, unsigned int auiNumPhonemeTargets, bool abHasGestures) :
    uiNumPhonemeTargets(auiNumPhonemeTargets), pPhonemes(0), bHasGestures(abHasGestures)
{
    iNumFrames = aiNumFrames;
    iStartingFrame = aiStartingFrame;
    ppPhonemes = 0;
    ppModifiers = 0;
    if (iNumFrames) {
        ppPhonemes = new float*[iNumFrames];
        if (abHasGestures)
            ppModifiers = new float*[iNumFrames];
        unsigned int uiRowSize = auiNumPhonemeTargets + (abHasGestures ? 17 : 0);
        float* pData = new float[iNumFrames * uiRowSize];
        memset(pData, 0, sizeof(float) * iNumFrames * uiRowSize);
        for (unsigned int i = 0; i < iNumFrames; ++i) {
            ppPhonemes[i] = pData;
            pData += auiNumPhonemeTargets;
            if (abHasGestures) {
                ppModifiers[i] = pData;
                pData += 17;
            }
        }
    }
}
}   // namespace f4m_1401d5260

// @f4 0x1401d5470
// LipSynchAnim::~LipSynchAnim   lipsynchanim.cpp:736
namespace f4m_1401d5480 {
extern unsigned char DAT_1438cc980[];      // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;         // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool release);  // MemoryManager::Deallocate  // src: PDB 1.10.155

// LipSynchAnim  // src: PDB 1.10.155
struct LipSynchAnim
{
    unsigned int iNumFrames;            // 0x00
    int iStartingFrame;                 // 0x04
    unsigned int uiNumPhonemeTargets;   // 0x08
    float **ppPhonemes;                 // 0x10
    float **ppModifiers;                // 0x18
    float *pPhonemes;                   // 0x20
    bool bHasGestures;                  // 0x28
    unsigned int uiVersionNumber;       // 0x2c
    // BSExternalAudioIO::ExternalLoad VoiceData;  // 0x30
    struct
    {
        unsigned int uiRefCount;        // 0x30
        unsigned int uiBufferSize;      // 0x34
        unsigned int uiSourceSize;      // 0x38
        unsigned int uiStreamOffset;    // 0x3c
        void *pBuffer;                  // 0x40
    } VoiceData;
};

// LipSynchAnim::~LipSynchAnim  // src: PDB 1.10.155
void LipSynchAnim_dtor(LipSynchAnim *self)
{
    float *data = self->ppPhonemes ? *self->ppPhonemes : nullptr;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, data, false);

    float *phonemes = self->pPhonemes;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, phonemes, false);

    float **pp = self->ppPhonemes;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, pp, false);

    float **ppMods = self->ppModifiers;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, ppMods, false);

    void *pBuffer = self->VoiceData.pBuffer;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, pBuffer, false);
}
}   // namespace f4m_1401d5480

// @f4 0x1401d55a0
// LipSynchAnim::LoadFromFile   lipsynchanim.cpp:945
namespace f4m_1401d55b0 {
struct Iter_1401d55b0 {
    char pad00[0x10];
    uint8_t valid;
    char pad11[0x0f];
};

void* BSIStream_ctor(Iter_1401d55b0* it, void* key, void* a, void* b);
void* LipSynchAnim_LoadFromStream(Iter_1401d55b0* it);
void BSIStream_dtor(Iter_1401d55b0* it);

void* LipSynchAnim_LoadFromFile(void* key)
{
    Iter_1401d55b0 it;
    BSIStream_ctor(&it, key, 0, 0);
    void* result = 0;
    if (it.valid)
        result = LipSynchAnim_LoadFromStream(&it);
    BSIStream_dtor(&it);
    return result;
}
}   // namespace f4m_1401d55b0

// @f4 0x1401d5aa0
// LipSynchAnim::SaveToFile   lipsynchanim.cpp:1341
namespace f4m_1401d5ab0 {
// Resource locator; slot 8 prepares a path for reading.
class ResourceLocator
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
    virtual void Prepare(const char* path);
};

// A file path built in place: the text buffer and the resulting path.
struct PathBuffer
{
    char text[0x108];
    const char* path;  // 0x108
};

// Readable resource stream; good is set when the file opened.
struct ResourceStream
{
    uint64_t unknown00[2];
    bool good;  // 0x10
    uint8_t unknown11[0x17];
};

const char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);
void BSResource_GetLocationRoot(ResourceLocator** locator, uint32_t flags);
void BSOStream_ctor(ResourceStream* stream, const char* path, ResourceLocator* locator) throw();
void BSOStream_dtor(ResourceStream* stream) throw();

// Owns a ResourceStream for the lifetime of a scope.
struct ScopedResourceStream : ResourceStream
{
    ScopedResourceStream(const char* path, ResourceLocator* locator) { BSOStream_ctor(this, path, locator); }
    ~ScopedResourceStream() { BSOStream_dtor(this); }
};

struct SoundLoader
{
    bool LipSynchAnim_SaveToFile(const char* name, uint32_t options, bool streaming, bool looping);
};

bool LipSynchAnim_SaveToFile_2(SoundLoader* loader, ResourceStream& stream, bool streaming, uint32_t options, bool looping) throw();

// Opens the named file under the sound folder and loads it; returns false when it cannot be read.
bool SoundLoader::LipSynchAnim_SaveToFile(const char* name, uint32_t options, bool streaming, bool looping)
{
    bool loaded = false;
    PathBuffer buffer;
    buffer.path = BSResource_PrepareName(buffer.text, 0x104, name, "sound\\");
    ResourceLocator* locator;
    BSResource_GetLocationRoot(&locator, 0);
    locator->Prepare(buffer.path);
    ScopedResourceStream stream(buffer.path, locator);
    if (stream.good)
        loaded = LipSynchAnim_SaveToFile_2(this, stream, streaming, options, looping);
    return loaded;
}
}   // namespace f4m_1401d5ab0

// @f4 0x1401d5b70
// LipSynchAnim::IsOldVersion   lipsynchanim.cpp:1580
namespace f4m_1401d5b80 {
bool LipSynchAnim_IsOldVersion(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x2c) != 0x334d4f54u;
}
}   // namespace f4m_1401d5b80

// @f4 0x1401d6470
// LipSynchAnim::Scatter   lipsynchanim.cpp:1170
namespace f4m_1401d6480 {
struct LipSynchAnim {
  unsigned frameCount, startingFrame, channelCount;
  float **phonemes;
  float **modifiers;
  float *sampleStorage;
  bool hasModifierFrames;
  void *animationState[3];
  ~LipSynchAnim();
  static void operator delete(void *storage);
};
struct FrameHeap;
extern FrameHeap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern float DAT_1436da078, DAT_1436da090, DAT_1436da0a8, DAT_1436da0c0;
extern void *op_new(size_t);
extern LipSynchAnim *LipSynchAnim_ctor(void *, unsigned, unsigned, unsigned, bool);
extern void LipSynchAnim_dtor(LipSynchAnim *);
extern void MemoryManager_UpdateInitState(FrameHeap *, unsigned *);
extern void MemoryManager_Deallocate(FrameHeap *, void *, unsigned);

inline LipSynchAnim::~LipSynchAnim() { LipSynchAnim_dtor(this); }
inline void LipSynchAnim::operator delete(void *storage) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
}
// src: FNV LipSynchAnim frame reader and dialogue exaggeration settings.
LipSynchAnim *LipSynchAnim_Scatter(const unsigned char *buffer, unsigned length,
                            bool hasModifiers, bool hasChannelCount) {
  if (!buffer || !length)
    return 0;
  unsigned offset = 0;
  LipSynchAnim *frames = 0;
  unsigned count;
  if (offset + sizeof(count) > length) {
    return 0;
  }
  memcpy(&count, buffer + offset, sizeof(count));
  offset += sizeof(count);
  if (count == 0 || count > 1000000)
    return 0;
  unsigned startingFrame;
  if (offset + sizeof(startingFrame) > length) {
    return 0;
  }
  memcpy(&startingFrame, buffer + offset, sizeof(startingFrame));
  offset += sizeof(startingFrame);
  unsigned channels = 43;
  if (hasChannelCount) {
    if (offset + sizeof(channels) > length) {
      return 0;
    }
    memcpy(&channels, buffer + offset, sizeof(channels));
    offset += sizeof(channels);
  }
  void *storage = op_new(sizeof(LipSynchAnim));
  frames = storage ? LipSynchAnim_ctor(storage, count, startingFrame, channels,
                                   hasModifiers)
                   : 0;
  for (int frame = 0; static_cast<unsigned>(frame) < count; ++frame) {
    for (unsigned channel = 0; channel < channels; ++channel) {
      if (offset + sizeof(float) > length) {
        delete frames;
        return 0;
      }
      memcpy(&frames->phonemes[frame][channel], buffer + offset, sizeof(float));
      offset += sizeof(float);
    }
    if (hasModifiers) {
      for (unsigned channel = 0; channel < 17; ++channel) {
        if (offset + sizeof(float) > length) {
          delete frames;
          return 0;
        }
        memcpy(&frames->modifiers[frame][channel], buffer + offset,
               sizeof(float));
        offset += sizeof(float);
      }
      float *weights = frames->modifiers[frame];
      weights[11] *= DAT_1436da078;
      weights[8] *= DAT_1436da078;
      weights[9] *= DAT_1436da078;
      weights[10] *= DAT_1436da078;
      weights[14] *= DAT_1436da090;
      weights[15] *= DAT_1436da0a8;
      weights[16] *= DAT_1436da0c0;
    }
  }
  return frames;
}
}   // namespace f4m_1401d6480

// @f4 0x1401d66e0
// LipSynchAnim::Gather   lipsynchanim.cpp:1440
namespace f4m_1401d66f0 {
// A table of float rows written to a save buffer as a header followed by every row.
struct FloatTable
{
    uint32_t rowCount;
    uint32_t version;
    uint32_t columnCount;
    uint32_t unk0c;
    float** rows;
    void* unk18;
    void* unk20;
    bool extendedRows;

    bool LipSynchAnim_Gather(uint8_t* buffer, uint32_t bufferSize, bool tagged);
};

// Writes the table into the buffer, optionally preceded by a one-byte tag; fails when the buffer is too small.
bool FloatTable::LipSynchAnim_Gather(uint8_t* buffer, uint32_t bufferSize, bool tagged)
{
    int rowLength = columnCount;
    uint8_t* end = buffer + bufferSize;
    if (extendedRows)
        rowLength += 0x11;

    if (buffer + (tagged ? 1 : 0) + 3 * sizeof(uint32_t) + rowCount * rowLength * sizeof(float) <= end)
    {
        if (tagged)
        {
            *buffer = 2;
            ++buffer;
        }
        memcpy_s(buffer, end - buffer, &rowCount, sizeof(uint32_t));
        buffer += sizeof(uint32_t);
        memcpy_s(buffer, end - buffer, &version, sizeof(uint32_t));
        buffer += sizeof(uint32_t);
        memcpy_s(buffer, end - buffer, &columnCount, sizeof(uint32_t));
        buffer += sizeof(uint32_t);

        for (uint32_t row = 0; row < rowCount; ++row)
        {
            memcpy_s(buffer, end - buffer, rows[row], rowLength * 4);
            buffer += rowLength * 4;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1401d66f0

// @f4 0x1401d6800
// LipSynchAnim::Decompress   lipsynchanim.cpp:1269
namespace f4m_1401d6810 {
class BSIOStreamTraits {
public:
    unsigned int Read(void* apData, unsigned int aiSize);
};

class BSIStream {
public:
    void* vftable;
    BSIOStreamTraits m_traits;
};

class LipSynchAnim {
private:
    static bool Decompress(BSIStream& arStream, char* apDest, unsigned int aiBufferSize, unsigned int aiDecompSize);
};

// src: PC_PDB_2019 0x1401d6810
bool LipSynchAnim::Decompress(BSIStream& arStream, char* apDest, unsigned int aiBufferSize, unsigned int aiDecompSize) {
    (void)aiDecompSize;
    bool bRet = true;
    while (aiBufferSize != 0) {
        char c = 0;
        if (!arStream.m_traits.Read(&c, 1)) {
            bRet = false;
            break;
        }
        if (c != 0) {
            *apDest++ = c;
            --aiBufferSize;
        } else {
            unsigned short scount = 0;
            arStream.m_traits.Read(&scount, 2);
            memset(apDest, 0, scount);
            apDest += scount;
            aiBufferSize -= 3;
        }
    }
    return bRet;
}
}   // namespace f4m_1401d6810

// @f4 0x1401d68d0
// LipSynchAnim::Compress   lipsynchanim.cpp:1489
namespace f4m_1401d68e0 {
class LipSynchAnim
{
    bool Compress(char* pBuffer, unsigned int& nBufferSize) const;
};

// src: PC_PDB_2019 0x1401d68e0
bool LipSynchAnim::Compress(char* pBuffer, unsigned int& nBufferSize) const
{
    if (!pBuffer || !nBufferSize)
        return false;

    MemoryManager::AutoScrapBuffer scrap(nBufferSize * 2, 8);
    char* output = static_cast<char*>(scrap.pPtr);
    const char* end = pBuffer + nBufferSize;
    char* const input = pBuffer;
    const char* zeroStart = nullptr;
    memset(output, 0, nBufferSize);

    unsigned int written = 0;
    for (++pBuffer; pBuffer < end; ++pBuffer)
    {
        if (*pBuffer == 0)
        {
            if (!zeroStart)
                zeroStart = pBuffer;
        }
        else
        {
            if (zeroStart)
            {
                output[written++] = 0;
                const unsigned short length = static_cast<unsigned short>(pBuffer - zeroStart);
                char* lengthSlot = output + written;
                written += sizeof(length); // Q14: Advance the count before writing the run length.
                zeroStart = nullptr; // Q14: Clear the run pointer before writing its saved length.
                memcpy(lengthSlot, &length, sizeof(length));
            }
            output[written++] = *pBuffer;
        }
    }

    if (zeroStart)
    {
        output[written++] = 0;
        const unsigned short length = static_cast<unsigned short>(pBuffer - zeroStart);
        char* const& lengthSlot = output + written; // Q14: Preserve the separate address calculation for the final run.
        memcpy(lengthSlot, &length, sizeof(length));
        written += sizeof(length);
    }

    const bool compressed = written < nBufferSize;
    if (compressed)
    {
        memcpy(input, output, written);
        nBufferSize = written;
    }
    return compressed;
}
}   // namespace f4m_1401d68e0

// @f4 0x1401d6a00
// LipSynchAnimDB::DBTraits::Create   lipsynchanim.cpp:1861
namespace f4m_1401d6a10 {
struct Localm28;
struct Arg3;

struct Localm28
{
	char pad00[0x20];
};

struct Arg3
{
	unsigned __int64 u0;
};

void BSIStream_ctor_2(void*, unsigned __int64, unsigned char);
unsigned __int64 LipSynchAnim_LoadFromStream(void*);
void BSIStream_dtor(void*);

void LipSynchAnimDB_DBTraits_Create(unsigned __int64 auiArg0, void*, void*, Arg3* apArg3)
{
	Localm28 kLocalm28;
	BSIStream_ctor_2(&kLocalm28, auiArg0, 1);
	unsigned __int64 r1 = LipSynchAnim_LoadFromStream(&kLocalm28);
	apArg3->u0 = r1;
	BSIStream_dtor(&kLocalm28);
}
}   // namespace f4m_1401d6a10

// @f4 0x1401d6a40
// LipSynchAnimDB::DBTraits::Destroy   lipsynchanim.cpp:1901
namespace f4m_1401d6a50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void LipSynchAnim_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void LipSynchAnimDB_DBTraits_Destroy(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        LipSynchAnim_dtor(obj);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
    else
    {
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1401d6a50

// @f4 0x1401d6ac0
// LipSynchAnimDB::DBTraits::IsReleasable   lipsynchanim.cpp:1912
namespace f4m_1401d6ad0 {
struct Entry
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

struct Container
{
    bool LipSynchAnimDB_DBTraits_IsReleasable(Entry* const& object);
};

bool Container::LipSynchAnimDB_DBTraits_IsReleasable(Entry* const& object)
{
    Entry* entry = object;
    if (entry != NULL && entry->unknown030 != 0)
        return false;
    return true;
}
}   // namespace f4m_1401d6ad0

// @f4 0x1401d6b90
// LipSynchAnimDB::KillSDM   lipsynchanim.cpp:1928
namespace f4m_1401d6ba0 {
struct TaskQueue;

struct QueueOwner
{
    TaskQueue* GetQueue() { return reinterpret_cast<TaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x2600); }
};

struct TaskManager
{
    virtual ~TaskManager();
    virtual void Flush();
};

struct ProcessContext
{
    void* owner;
};

struct HandleResult
{
    void* unk00;
};

extern TaskManager* DAT_1458d0790;
extern uint32_t DAT_1458dbb84;
extern uint32_t DAT_1458dbba4;

void BSResource_EntryBucketQueue_Process(TaskQueue* queue, ProcessContext* context);
void BSResource_UnregisterDBExtension(uint32_t id, HandleResult* result);

void LipSynchAnimDB_KillSDM()
{
    DAT_1458d0790->Flush();
    QueueOwner* owner = reinterpret_cast<QueueOwner*>(reinterpret_cast<uint8_t*>(DAT_1458d0790) + 0x100);
    ProcessContext context = { owner };
    TaskQueue* queue = owner->GetQueue();
    for (int i = 0; i < 2; ++i)
        BSResource_EntryBucketQueue_Process(queue, &context);
    HandleResult result;
    BSResource_UnregisterDBExtension(DAT_1458dbb84, &result);
    BSResource_UnregisterDBExtension(DAT_1458dbba4, &result);
    if (DAT_1458d0790)
    {
        DAT_1458d0790->~TaskManager();
        DAT_1458d0790 = 0;
    }
}
}   // namespace f4m_1401d6ba0

// @f4 0x1401d6c30
// LipSynchAnimDB::Request   lipsynchanim.cpp:1945
namespace f4m_1401d6c40 {
class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits {};
}
namespace BSResource {
enum ErrorCode { OK, NotFound, Pending = 6 };
struct FileID {
    unsigned file, ext;
    FileID(unsigned, unsigned) throw();
};
struct ID : FileID {
    unsigned dir;
    ID(unsigned file, unsigned ext, unsigned directory) : FileID(file, ext), dir(directory) {}
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs {
        char userArgs;
        BSFixedString name;
    };
};
template <class Storage, class Args> class Entry {
  public:
    ID NameID;
    volatile unsigned Ctrl;
};
template <class T, class DB> class RHandleType {
  public:
    T *pEntry;
    RHandleType &operator=(T *) throw();
};
typedef EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs Args;
typedef Entry<LipSynchAnim *, Args> LipEntry;
typedef RHandleType<LipEntry, LipDB> LipHandle;
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
struct HandlePolicy {
    static void ReleaseReader(Cursor *) throw();
};
bool Exists(Cursor &, const ID &) throw();
}
}
template <class T, class P> class BSTSmartPointer {
  public:
    T *pPtr;
    ~BSTSmartPointer() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
};
namespace BSResource {
namespace SDirectory2 {
typedef BSTSmartPointer<Cursor, ReaderHandlePolicy> Reader;
Reader GetReader() throw();
}
struct CursorInitializer {
    SDirectory2::Reader &reader;
};
struct LipCache {
    char storage[0x80];
};
struct LipStreamer {};
struct LipEntryDatabase {
    char baseData[0x80];
    LipCache cache;
    LipStreamer streamer;
};
struct LipDBRoot {
    char databaseData[0x100];
    LipEntryDatabase base;
};
}
using namespace BSResource;
extern LipDBRoot *DAT_1458d0790;
extern unsigned DAT_1458dbb84, DAT_1458dbba4;
extern bool DAT_1436da0d8;
extern void (*DAT_1436d8c38)();
extern LipEntry *BSResource_REntryCache_AcquireIfExist(LipCache *, const ID &) throw();
extern LipEntry *BSResource_REntryCache_Acquire(LipCache *, const ID &, const CursorInitializer &) throw();
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(const LipEntryDatabase *, LipEntry *, unsigned &, unsigned) throw();
extern bool BSResource_Streamer_Request(LipStreamer *, LipEntry *, unsigned, const Args &) throw();
extern bool BSResource_EntryDBBase_PopIfSameOrBetter(LipEntryDatabase *, unsigned, bool) throw();
extern bool BSResource_EntryDBBase_LoadEntryFromQueue(LipEntryDatabase *, LipEntry *, const Args &, bool) throw();
extern bool LipSynchAnimDB_WavEquivExists(const ID &) throw();
extern BSFixedString *BSFixedString_ctor(BSFixedString *, const char *) throw();
extern void BSFixedString_ctor_2(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();

namespace LipSynchAnimDB {
static __forceinline ErrorCode RequestEntry(LipEntryDatabase &db, LipEntry *entry, LipHandle &arResult) {
    unsigned action = 0;
    ErrorCode result = BSResource_EntryDBBaseUtil_RequestEntryAction(&db, entry, action, 1);
    arResult = entry;
    if (action == 1) {
        Args args;
        BSFixedString empty;
        BSFixedString_ctor_2(&args.name, *BSFixedString_ctor(&empty, 0));
        BSFixedString_dtor(&empty);
        result = Pending;
        while (!BSResource_Streamer_Request(&db.streamer, entry, 1, args)) {
            if (!BSResource_EntryDBBase_PopIfSameOrBetter(&db, 0, true)) {
                BSResource_EntryDBBase_LoadEntryFromQueue(&db, entry, args, false);
                result = (entry->Ctrl & 0x70000000) == 0x30000000 ? OK : NotFound;
                break;
            }
        }
        BSFixedString_dtor(&args.name);
    }
    return result;
}
static __forceinline ErrorCode RequestID(const ID &id, LipHandle &arResult) {
    ErrorCode result = NotFound;
    LipEntryDatabase &db = DAT_1458d0790->base;
    LipEntry *entry = BSResource_REntryCache_AcquireIfExist(&db.cache, id);
    if (!entry) {
        SDirectory2::Reader reader = SDirectory2::GetReader();
        if (SDirectory2::Exists(*reader.pPtr, id)) {
            CursorInitializer init = {reader};
            entry = BSResource_REntryCache_Acquire(&db.cache, id, init);
        }
    }
    if (entry) {
        if (arResult.pEntry == entry)
            arResult = 0;
        result = RequestEntry(db, entry, arResult);
        if (result == Pending)
            DAT_1436d8c38();
    }
    return result;
}

// src: PC_PDB_2019 0x1401d6c40
ErrorCode Request(const ID &arNameID, LipHandle &arResult) {
    ErrorCode result = NotFound;
    if (DAT_1436da0d8) {
        ID lipID(arNameID.file, DAT_1458dbb84, arNameID.dir);
        result = RequestID(lipID, arResult);
    }
    bool tryLv = false;
    if (result == NotFound)
        tryLv = !LipSynchAnimDB_WavEquivExists(arNameID);
    if (tryLv) {
        ID lvID(arNameID.file, DAT_1458dbba4, arNameID.dir);
        return RequestID(lvID, arResult);
    }
    return result;
}
}
}   // namespace f4m_1401d6c40

// @f4 0x1401d6fa0
// LipSynchAnimDB::Request   lipsynchanim.cpp:1984
namespace f4m_1401d6fb0 {
struct SoundResource;

struct ResourceId
{
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

struct RelativeSoundPath
{
    char buffer[260];
    const char* path;
};

const char* BSResource_PrepareName(char* buffer, uint32_t capacity, const char* path, const char* prefix);
ResourceId* BSResource_ID_ctor(ResourceId* id, const char* path);
uint32_t LipSynchAnimDB_Request(const ResourceId* id, SoundResource* resource);

uint32_t LipSynchAnimDB_Request_2(const char* filename, SoundResource* resource)
{
    RelativeSoundPath relative;
    relative.path = BSResource_PrepareName(relative.buffer, sizeof(relative.buffer), filename, "sound\\");
    ResourceId id;
    BSResource_ID_ctor(&id, relative.path);
    return LipSynchAnimDB_Request(&id, resource);
}
}   // namespace f4m_1401d6fb0

// @f4 0x1401d7200
// LipSynchAnimDB::Demand   lipsynchanim.cpp:2037
namespace f4m_1401d7210 {
struct SoundResource;

struct ResourceId
{
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

struct RelativeSoundPath
{
    char buffer[260];
    const char* path;
};

const char* BSResource_PrepareName(char* buffer, uint32_t capacity, const char* path, const char* prefix);
ResourceId* BSResource_ID_ctor(ResourceId* id, const char* path);
uint32_t LipSynchAnimDB_Demand(const ResourceId* id, SoundResource* resource);

uint32_t LipSynchAnimDB_Demand_2(const char* filename, SoundResource* resource)
{
    RelativeSoundPath relative;
    relative.path = BSResource_PrepareName(relative.buffer, sizeof(relative.buffer), filename, "sound\\");
    ResourceId id;
    BSResource_ID_ctor(&id, relative.path);
    return LipSynchAnimDB_Demand(&id, resource);
}
}   // namespace f4m_1401d7210

// @f4 0x1401d7320
// LipSynchAnimDB::QLipAudioInterface   lipsynchanim.cpp:2067
namespace f4m_1401d7330 {
// src: reasoned name

extern unsigned char LipSynchAnimDB_AudioInterface[];

void* LipSynchAnimDB_QLipAudioInterface()
{
    return LipSynchAnimDB_AudioInterface;
}
}   // namespace f4m_1401d7330

// @f4 0x1401d7330
// LIP_SYNC::GetFaceGenPhonemeText   lipsynchanim.cpp:148
namespace f4m_1401d7340 {
extern const char* const LIP_SYNC_pFXPhonemeNames[2][43];

// src: rows contain IY through FLAP and FemaleIY through FemaleFLAP.
const char* GetLipSyncPhonemeName(int voiceSet, int phoneme)
{
    const char* name = 0;
    if (phoneme >= 0 && phoneme <= 42)
        name = LIP_SYNC_pFXPhonemeNames[voiceSet][phoneme];
    return name;
}
}   // namespace f4m_1401d7340

// @f4 0x1401d7360
// LipSynchUtility::TranslateFrameFromOldLipToNewMorphs   lipsynchanim.cpp:306
namespace f4m_1401d7370 {
// src: PC_PDB_2019 0x1401d7370
// Shared/Misc/LipSynchAnim.cpp

// src: the 1.10.155 PDB and include/SEX.h.
// It stays a private copy rather than including SEX.h: the enum is part of the parameter's decorated name
// (W4SEX@2@, a back-reference to this namespace), so moving it to file scope would rename the function.
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

extern float DAT_1458d5640[2][43][54];

namespace LipSynchUtility {
    void TranslateFrameFromOldLipToNewMorphs(
        float const* apSourcePhonemes, float* apDestMorphs, unsigned int auiTargetCount, SEX aeSex);
}

void LipSynchUtility::TranslateFrameFromOldLipToNewMorphs(
    float const* apSourcePhonemes, float* apDestMorphs, unsigned int auiTargetCount, SEX aeSex)
{
    memset(apDestMorphs, 0, auiTargetCount * sizeof(float));

    for (unsigned int phoneme = 0; phoneme < 43; ++phoneme) {
        float weight = apSourcePhonemes[phoneme];
        if (weight > 0.0f) {
            const float* apMorphs = DAT_1458d5640[aeSex][phoneme];
            for (unsigned int morph = 0; morph < auiTargetCount; ++morph)
                apDestMorphs[morph] += weight * apMorphs[morph];
        }
    }
}
}   // namespace f4m_1401d7370

// @f4 0x1401d74c0
// LipSynchUtility::TranslateFrameFromOldLipModifierToNewMorphs   lipsynchanim.cpp:343
namespace f4m_1401d74d0 {
enum SEX
{
	SEX_MALE = 0,
	SEX_FEMALE = 1
};

extern const float DAT_1458d9ed0[2][17][54];

struct LipSynchUtility
{
	static void TranslateFrameFromOldLipModifierToNewMorphs(
		float const* apSourceModifiers,
		float* apDestMorphs,
		unsigned int auiTargetCount,
		SEX aeSex);
};

// src: PC_PDB_2019 0x1401d74d0
void LipSynchUtility::TranslateFrameFromOldLipModifierToNewMorphs(
	float const* apSourceModifiers,
	float* apDestMorphs,
	unsigned int auiTargetCount,
	SEX aeSex)
{
	for (unsigned int i = 0; i < 8; ++i)
	{
		float modifier = apSourceModifiers[i];
		if (modifier > 0.0f)
		{
			float const* weights = DAT_1458d9ed0[aeSex][i];
			for (unsigned int j = 0; j < auiTargetCount; ++j)
			{
				apDestMorphs[j] += modifier * weights[j];
			}
		}
	}
}
}   // namespace f4m_1401d74d0

// @f4 0x1401d7610
// LipSynchAnimDB::`anonymous namespace'::WavEquivExists   lipsynchanim.cpp:390
namespace f4m_1401d7620 {
extern unsigned DAT_1458dbb94;

// Resource name used to build the WAV stream ID.
struct WavNameID {
    unsigned int uiFile;  // 0x00
    unsigned int uiExt;   // 0x04
    unsigned int uiDir;   // 0x08
};

struct Stream;

// Slot 0 of the stream's vtable is its ref-count release.
struct StreamVTable {
    void (__fastcall *release)(Stream* self, __int64 flags);
};

struct Stream {
    StreamVTable* vtable;   // 0x00
    char pad0008[4];        // 0x08
    unsigned int uiFlags;   // 0x0C
};

struct StreamHandle {
    Stream* pPtr;  // 0x00
};

void BSResource_FileID_ctor(WavNameID* out, unsigned int file, unsigned int ext);
unsigned int BSResource_GetStream(const WavNameID* id, StreamHandle* out);

// Returns whether the equivalent WAV stream opened successfully.
// src: PDB 1.10.155 - LipSynchAnimDB::`anonymous namespace'::WavEquivExists
bool LipSynchAnimDB_WavEquivExists(const WavNameID* arNameID)
{
    unsigned int uiDir = arNameID->uiDir;
    WavNameID wavID;
    BSResource_FileID_ctor(&wavID, arNameID->uiFile, DAT_1458dbb94);
    wavID.uiDir = uiDir;

    StreamHandle handle;
    handle.pPtr = nullptr;
    unsigned int status = BSResource_GetStream(&wavID, &handle);
    Stream* pPtr = handle.pPtr;
    bool clean = (status == 0);

    if (pPtr != nullptr) {
        unsigned int flags = pPtr->uiFlags;
        unsigned int expected;
        unsigned int desired;
        do {
            expected = flags;
            desired = flags - 0x1000u;
            flags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pPtr->uiFlags, (long)desired, (long)expected);
        } while (flags != expected);

        if ((desired & 0xFFFFF000u) == 0)
            pPtr->vtable->release(pPtr, 1);
    }

    return clean;
}
}   // namespace f4m_1401d7620

// @f4 0x1401d76e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:415
namespace f4m_1401d76f0 {
namespace BSResource {

struct FileID_1401d76f0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1401d76f0 : public FileID_1401d76f0 {
    uint32_t uiDir;
};

struct Entry_1401d76f0 {
    ID_1401d76f0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1401d76f0 {
    volatile long v;
    explicit VolInt_1401d76f0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436cb704;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1401d76f0* BSResource_REntryCache_Create(void* self, const BSResource::ID_1401d76f0& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_1401d76f0** BSResource_REntryCache_Search(void* self, const BSResource::ID_1401d76f0& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_1401d76f0& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_1401d76f0 {
    volatile long lock;
    uint32_t pad04;
    Entry_1401d76f0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1401d76f0 expected(cur);
        VolInt_1401d76f0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_1401d76f0 exp2(cur);
            VolInt_1401d76f0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1401d76f0 desired((long)0x80000000);
        VolInt_1401d76f0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_1401d76f0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1401d76f0** table, uint32_t cap, Entry_1401d76f0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_1401d76f0* Acquire(const ID_1401d76f0& arID, void (&arFunctor)(const Entry_1401d76f0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1401d76f0
Entry_1401d76f0* REntryCache_1401d76f0::Acquire(const ID_1401d76f0& arID, void (&arFunctor)(const Entry_1401d76f0&)) {
    Entry_1401d76f0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1401d76f0** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1436cb704);
        if (ppSlot) {
            Entry_1401d76f0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1401d76f0*)&DAT_1436cb704);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_1401d76f0** newTable = (Entry_1401d76f0**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1401d76f0* e = pTable[i];
                if (e && e != (Entry_1401d76f0*)&DAT_1436cb704) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1401d76f0* e = (Entry_1401d76f0*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_1401d76f0), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_1401d76f0

// @f4 0x1401d7a70
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:415
namespace f4m_1401d7a80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits;
} // namespace LipSynchAnimDB
namespace BSResource {
typedef EntryCacheTraits<
    LipSynchAnim *,
    EntryDBTraits<LipSynchAnimDB::DBTraits,
                  EntryDB<LipSynchAnimDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436cb704;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x1401d7a80
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436cb704);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436cb704;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436cb704)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1401d7a80

// @f4 0x1401d7e30
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:45
namespace f4m_1401d7e40 {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* left;           // 10
    TreeNode* right;          // 18
    uint64_t unk20;
    uintptr_t parentAndColor; // 28 low bit is the color
};

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* BSTIntrusiveRBTree_Iterate(TreeNode* node)
{
    TreeNode* result = 0;
    if (node) {
        if (node->right) {
            TreeNode* right = node->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    node = next;
                    next = next->left;
                } while (next);
                return node;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(node->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == node) {
                result = parent;
            } else {
                node = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d7e40

// @f4 0x1401d7ea0
// BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,2>::Process<<lambda_3e6bbc5c244   bsresourceentryqueue.h:275
namespace f4m_1401d7eb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct WorkItem
{
    void* handler;
    void* payload;
    uintptr_t state;
    WorkItem* next;
};

struct SpinLock
{
    volatile long state;

    void Acquire()
    {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0) != 0)
        {
            if (attempts < 10000)
            {
                ++attempts;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }
};

struct WorkQueue
{
    SpinLock lock;
    WorkItem* head;
    WorkItem** tailLink;

    bool TryPop(WorkItem*& item)
    {
        lock.Acquire();
        WorkItem* headItem = head;
        bool found;
        if (headItem)
        {
            item = headItem;
            head = headItem->next;
            headItem->next = 0;

            found = true;
            if (!head)
                tailLink = &head;
        }
        else
        {
            found = false;
        }
        lock.Release();
        return found;
    }
};

struct DoubleBufferedQueue
{
    WorkQueue buffers[2];
    volatile long active;
};

struct WorkConsumer;

void BSResource_EntryDBBase_ReleaseEntry(WorkConsumer* consumer, WorkItem* item, uint32_t bufferIndex);

void BSResource_EntryBucketQueue_Process(DoubleBufferedQueue* queue, WorkConsumer** consumer)
{

    uint32_t current;
    do
    {
        current = queue->active;
    } while (_InterlockedCompareExchange(&queue->active, (current - 1) & 1, current) != static_cast<long>(current));

    WorkQueue& previous = queue->buffers[current];
    WorkItem* item = 0;
    while (previous.TryPop(item))
        BSResource_EntryDBBase_ReleaseEntry(*consumer, item, current);
}
}   // namespace f4m_1401d7eb0

// @f4 0x1401d7fb0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:547
namespace f4m_1401d7fc0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1401d7fc0

// @f4 0x1401d80f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:547
namespace f4m_1401d8100 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1401d8100

// @f4 0x1401d8230
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:491
namespace f4m_1401d8240 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1401d8240

// @f4 0x1401d8380
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:491
namespace f4m_1401d8390 {
struct TreeNode
{
    uintptr_t key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t ordering;
    uintptr_t parentAndColor;

    TreeNode* Parent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1)); }
    void SetParent(TreeNode* parent)
    {
        parentAndColor = (parentAndColor & 1) | reinterpret_cast<uintptr_t>(parent);
    }

    uint8_t Color() const { return static_cast<uint8_t>(parentAndColor & 1); }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~uintptr_t(1); }
};

struct OrderedTree
{
    TreeNode* root;
};

uint8_t BSTIntrusiveRBTree_ResolveInsertUpwards_2(OrderedTree* tree, TreeNode*& node, TreeNode*& parent, TreeNode* grandparent)
{
    TreeNode* uncle = grandparent->left;
    if (uncle && uncle->IsRed())
    {
        parent->SetBlack();
        uncle->SetBlack();
        parent = grandparent->Parent();
        if (parent)
        {
            node = grandparent;
            grandparent->SetRed();
            return parent->Color();
        }
        return true;
    }

    if (node == parent->left)
    {
        // Rotate the parent right when the inserted node is on the inside.
        TreeNode* previousRoot = parent;
        TreeNode* child = previousRoot->left;
        TreeNode* subtree = child->right;
        TreeNode* ancestor = previousRoot->Parent();
        child->right = previousRoot;
        previousRoot->SetParent(child);
        previousRoot->left = subtree;
        if (subtree)
            subtree->SetParent(previousRoot);
        if (!ancestor)
            tree->root = child;
        else if (ancestor->right == previousRoot)
            ancestor->right = child;
        else
            ancestor->left = child;
        child->SetParent(ancestor);
        TreeNode* previousParent = parent;
        parent = node;
        node = previousParent;
    }

    parent->SetBlack();
    // Recolor the grandparent before rotating it left.
    uintptr_t tag = grandparent->parentAndColor;
    TreeNode* child = grandparent->right;
    tag &= ~uintptr_t(1);
    grandparent->parentAndColor = tag;
    TreeNode* subtree = child->left;
    TreeNode* ancestor = reinterpret_cast<TreeNode*>(tag & ~uintptr_t(1));
    child->left = grandparent;
    grandparent->SetParent(child);
    grandparent->right = subtree;
    if (subtree)
        subtree->SetParent(grandparent);
    if (!ancestor)
        tree->root = child;
    else if (ancestor->left == grandparent)
        ancestor->left = child;
    else
        ancestor->right = child;
    child->SetParent(ancestor);
    return true;
}
}   // namespace f4m_1401d8390

// @f4 0x1401d84d0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:436
namespace f4m_1401d84e0 {
struct TaggedTreeNode1401d84e0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode1401d84e0* left;
    TaggedTreeNode1401d84e0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1401d84e0(TaggedTreeNode1401d84e0*& root, TaggedTreeNode1401d84e0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode1401d84e0* pivot = node->right;
    TaggedTreeNode1401d84e0* parent = reinterpret_cast<TaggedTreeNode1401d84e0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode1401d84e0* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_1401d84e0

// @f4 0x1401d8540
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:436
namespace f4m_1401d8550 {
// Right rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode_1401d8550
{
	void* unk00;
	void* unk08;
	TreeNode_1401d8550* left;
	TreeNode_1401d8550* right;
	void* unk20;
	uintptr_t parentAndColor;

	TreeNode_1401d8550* GetParent() const { return reinterpret_cast<TreeNode_1401d8550*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode_1401d8550* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree_1401d8550
{
	TreeNode_1401d8550* root;

	void BSTIntrusiveRBTree_Rotate(TreeNode_1401d8550* a_node);
};

void Tree_1401d8550::BSTIntrusiveRBTree_Rotate(TreeNode_1401d8550* a_node)
{
	TreeNode_1401d8550* pivot = a_node->left;
	TreeNode_1401d8550* parent = a_node->GetParent();
	TreeNode_1401d8550* inner = pivot->right;
	pivot->right = a_node;
	a_node->SetParent(pivot);
	a_node->left = inner;
	if (inner)
		inner->SetParent(a_node);
	if (!parent)
		root = pivot;
	else if (parent->right == a_node)
		parent->right = pivot;
	else
		parent->left = pivot;
	pivot->SetParent(parent);
}
}   // namespace f4m_1401d8550

// @f4 0x1401d85b0
// BSResource::StreamRequestGetStreamKey<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> >   bsresourcestreamer.h:24
namespace f4m_1401d85c0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018();
};

struct Object
{
    uint8_t unknown000[0x10];
    SubObject* subObject;
};

void* BSResource_StreamRequestGetStreamKey(Object* object)
{
    SubObject* subObject = object->subObject;
    if (subObject != nullptr)
        return subObject->unknown018();
    return nullptr;
}
}   // namespace f4m_1401d85c0

// @f4 0x1401d85d0
// std::move<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>   type_traits:1790
namespace f4m_1401d85e0 {
// Returns the object itself.
void* std_move(void* self) { return self; }
}   // namespace f4m_1401d85e0

// @f4 0x1401d85e0
// BSTAtomicValue<unsigned int volatile >::BSTAtomicValue<unsigned int volatile >   bscoremath.h:143
namespace f4m_1401d85f0 {
struct S { volatile unsigned int value; };

S* BSTAtomicValue_ctor(S* self, S value, unsigned int a3, unsigned int a4, unsigned int a5)
{
    self->value = value.value;
    return self;
}
}   // namespace f4m_1401d85f0

// @f4 0x1401d85f0
// BSTAtomicValue<unsigned int>::BSTAtomicValue<unsigned int>   bscoremath.h:143
namespace f4m_1401d8600 {
// A record whose first field is a 32-bit value.
struct IntRecord {
    int unk00;
};

// Stores value in the record's first field and returns the record.
IntRecord* BSTAtomicValue_ctor_2(IntRecord* record, int value)
{
    record->unk00 = value;
    return record;
}
}   // namespace f4m_1401d8600

// @f4 0x1401d8600
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::BSTObjectAre   bstobjectarena.h:145
namespace f4m_1401d8610 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1401d8610

// @f4 0x1401d86b0
// BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnim   bsresourceentry.h:140
namespace f4m_1401d86c0 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1401d86c0

// @f4 0x1401d8710
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::EntryDB<LipSynchAnimDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_1401d8720 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142c5f940[];

struct _1401d8720_Derived;
extern "C" _1401d8720_Derived* DAT_1458d0790;

struct _1401d8720_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1401d8720_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _1401d8720_Base1 {
    uint8_t pad[0x2680];
    _1401d8720_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _1401d8720_Base2 {
    uint64_t val;
};

struct _1401d8720_Derived : public _1401d8720_Base0, public _1401d8720_Base1, public _1401d8720_Base2 {
    // src: reasoned name
    _1401d8720_Derived();
};

_1401d8720_Derived::_1401d8720_Derived() {
    _1401d8720_Base2* b = (_1401d8720_Base2*)((char*)this + 0x2780);
    DAT_1458d0790 = b ? (_1401d8720_Derived*)((char*)b - 0x2780) : 0;
    vtbl = DAT_142c5f940;
}
}   // namespace f4m_1401d8720

// @f4 0x1401d8780
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource:   bsresourceentrydb.h:486
namespace f4m_1401d8790 {
// addr: 0x1401d8790
// src: public symbol name, PC_PDB_2019 0x1401d8790

void* BSResource_DAP_Allocate(uint32_t size);

// BSTAtomicValue
struct AtomicValue_1401d8790
{
    AtomicValue_1401d8790(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_1401d8790& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// BSResource::REntryCache
struct EntryCache_1401d8790
{
    void Init()
    {
        lock = AtomicValue_1401d8790(0);
        void* mem = BSResource_DAP_Allocate(0x200);
        capacity = 0x40;
        tombstones = 0;
        count = 0;
        buckets = mem;
        growAt = 0x10;
        reserved = 0;
        memset(mem, 0, 0x200);
    }

    AtomicValue_1401d8790 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

// BSResource::Streamer
struct Streamer_1401d8790
{
    Streamer_1401d8790* BSResource_Streamer_ctor();
    uint8_t pad[0x2500];
};

// BSResource::EntryQueue
struct EntryQueue_1401d8790
{
    void Init() { uiLock = 0; ppTail = &pHead; pHead = 0; }

    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryDBBase
struct EntryDBBase_1401d8790
{
    EntryDBBase_1401d8790* BSResource_EntryDBBase_ctor();

    void* pHead;                        // 0x00
    uint32_t uiSize;                    // 0x08
    bool bFlag;                         // 0x0c
    uint8_t pad0d[0x80 - 0x0d];
    EntryCache_1401d8790 cache;         // 0x80
    uint8_t pada8[0x100 - 0xa8];
    Streamer_1401d8790 streamer;        // 0x100
    EntryQueue_1401d8790 queues[2];     // 0x2600
    uint32_t uiQueueIndex;              // 0x2630
};

EntryDBBase_1401d8790* EntryDBBase_1401d8790::BSResource_EntryDBBase_ctor()
{
    uiSize = 8;
    pHead = 0;
    bFlag = false;
    cache.Init();
    streamer.BSResource_Streamer_ctor();
    for (int i = 1, j = 0; i >= 0; --i, ++j)
        queues[j].Init();
    uiQueueIndex = 0;
    return this;
}
}   // namespace f4m_1401d8790

// @f4 0x1401d8860
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAn
namespace f4m_1401d8870 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1401d8870

// @f4 0x1401d8880
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits   bstlocklessqueue.h:386
namespace f4m_1401d8890 {
typedef __declspec(align(64)) uint32_t AlignedQueueCounter;

// Queue entry for BSResource::EntryDB<LipSynchAnimDB::DBTraits>.
// src: RTTI (??_7?$EntryDB@UDBTraits@LipSynchAnimDB@@@BSResource@@6B@)
struct LipSynchAnimQueueEntry {
    int64_t nameHash;
    int64_t pathHash;
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
    uint64_t data3;
    uint64_t data4;
    uint64_t data5;

    LipSynchAnimQueueEntry()
        : nameHash(-1),
          pathHash(-1),
          data0(0),
          data1(0),
          data2(0),
          data3(0),
          data4(0),
          data5(0) {}
};

template <class T, uint32_t SIZE>
struct LipSynchAnimPtrMultiProdCons {
    T* data[SIZE];
    volatile AlignedQueueCounter start;
    uint8_t padStart[64];
    volatile AlignedQueueCounter fetched;
    uint8_t padFetched[64];
    volatile AlignedQueueCounter end;
    uint8_t padEnd[64];
    volatile AlignedQueueCounter allocated;
    uint8_t padAllocated[64];

    LipSynchAnimPtrMultiProdCons() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128>* queue,
                              LipSynchAnimQueueEntry* item);

// Lockless object queue base used by BSResource::EntryDB<LipSynchAnimDB::DBTraits>.
// src: RTTI (??_7?$EntryDB@UDBTraits@LipSynchAnimDB@@@BSResource@@6B@)
struct LipSynchAnimObjQueueBase {
    LipSynchAnimQueueEntry entries[64];
    LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128> queued;
    LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128> freeList;

    LipSynchAnimObjQueueBase();
};

LipSynchAnimObjQueueBase::LipSynchAnimObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&freeList, &entries[i]);
    }
}
}   // namespace f4m_1401d8890

// @f4 0x1401d8a90
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAn   bstlocklessqueue.h:193
namespace f4m_1401d8aa0 {
struct Object
{
    uint8_t unknown000[0x400];
    uint32_t unknown400;
    uint8_t unknown404[0x7C];
    uint32_t unknown480;
    uint8_t unknown484[0x7C];
    uint32_t unknown500;
    uint8_t unknown504[0x7C];
    uint32_t unknown580;
};

extern "C" void* memset(void* destination, int value, uint64_t count);

Object* BSTLocklessQueue_PtrMultiProdCons_ctor(Object* object)
{
    memset(object, 0, 0x400);
    object->unknown400 = 0;
    object->unknown500 = 0;
    object->unknown480 = 0;
    object->unknown580 = 0;
    return object;
}
}   // namespace f4m_1401d8aa0

// @f4 0x1401d8ad0
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::REn   bsresourceentrycache.h:341
namespace f4m_1401d8ae0 {
// addr: 0x1401d8ae0
// src: reasoned constructor for BSResource::REntryCache

extern "C" void* BSResource_DAP_Allocate(uint32_t size);

struct Ctrl_1401d8ae0
{
    volatile uint32_t value;
};

struct Cache_1401d8ae0
{
    Ctrl_1401d8ae0 ctrl;
    uint32_t pad04;
    void** table;
    uint32_t capacity;
    uint32_t tombstones;
    uint32_t count;
    uint32_t growThreshold;
    uint32_t totalCount;
};

Cache_1401d8ae0* BSResource_REntryCache_ctor(Cache_1401d8ae0* self)
{
    Ctrl_1401d8ae0 init = { 0 };
    self->ctrl.value = init.value;
    self->ctrl.value;
    void* buf = BSResource_DAP_Allocate(0x200);
    self->capacity = 0x40;
    self->tombstones = 0;
    self->count = 0;
    self->table = (void**)buf;
    self->growThreshold = 0x10;
    self->totalCount = 0;
    memset(buf, 0, 0x200);
    return self;
}
}   // namespace f4m_1401d8ae0

// @f4 0x1401d8b40
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:441
namespace f4m_1401d8b50 {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
    };
};
}

class LipSynchAnimObjQueueBase {
public:
    uint8_t unk00[0x1c00];
    LipSynchAnimObjQueueBase();
};

extern "C" uint8_t DAT_1436da154[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];
    LipSynchAnimObjQueueBase Queue;
    TargetArgs CArgsA[N];
    BSNonReentrantSpinLock SchedProtect;
    uint8_t unk2404[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unk2484;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x1401d8b50
template <>
BSResource::Streamer<BSResource::TargetHandle, 64>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(DAT_1436da154))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace f4m_1401d8b50

// @f4 0x1401d8c40
// BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_1401d8c50 {
void BSFixedString_ctor_2(void*);

void* EntryDBTraits_CArgs_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1401d8c50

// @f4 0x1401d8c60
// BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_1401d8c70 {
void BSFixedString_ctor_2(void*, void*);

void* EntryDBTraits_CArgs_ctor_2(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_ctor_2(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1401d8c70

// @f4 0x1401d8c80
// BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_1401d8c90 {
void BSFixedString_ctor_3(void*);

void* EntryDBTraits_CArgs_ctor_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_3(ptr);
    return apArg1;
}
}   // namespace f4m_1401d8c90

// @f4 0x1401d8d30
// LipSynchAnimDB::`anonymous namespace'::NameContext::NameContext   lipsynchanim.cpp:374
namespace f4m_1401d8d40 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* LipSynchAnimDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "sound\\");
	return apThis;
}
}   // namespace f4m_1401d8d40

// @f4 0x1401d8da0
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::~BSTObjectAr   bstobjectarena.h:149
namespace f4m_1401d8db0 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_1401d8db0

// @f4 0x1401d8f00
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::~EntryDB<LipSynchAnimDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1401d8f10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x2600];
    unsigned char m2600;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_1458d0790;
extern unsigned char DAT_142c5f940[];
void BSResource_EntryBucketQueue_Process(void*, void*);
void BSResource_REntryCache_Clear(void*);
void BSResource_EntryDBBase_EmptyLoadQueue(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c5f940;
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 2;
        do
        {
            Object2* sub = (Object2*)sub2;
            BSResource_EntryBucketQueue_Process(&sub->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_1458d0790 = cur;
    int cur3 = (int)cur + 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace f4m_1401d8f10

// @f4 0x1401d8fc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource   bsresourceentrydb.h:488
namespace f4m_1401d8fd0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Entry_1401d8fd0
{
    BSFixedString_FUN_141b41e60 name;
    void* value;
};

class Member_FUN_1401d9bb0
{
public:
    ~Member_FUN_1401d9bb0() throw();
    char data[8];
};

void BSResource_DAP_Deallocate(void* memory) throw();

class Owner_1401d8fd0
{
public:
    void BSResource_EntryDBBase_dtor();

    char pad00[0x80];
    Member_FUN_1401d9bb0 member;        // 0x80
    void* buffer;                       // 0x88
    char pad90[0x2108 - 0x90];
    Entry_1401d8fd0 entries[64];        // 0x2108
};

void Owner_1401d8fd0::BSResource_EntryDBBase_dtor()
{
    int i = 63;
    Entry_1401d8fd0* p = entries + 64;
    for (; i >= 0; --i)
    {
        --p;
        p->name.~BSFixedString_FUN_141b41e60();
    }
    member.~Member_FUN_1401d9bb0();
    BSResource_DAP_Deallocate(buffer);
}
}   // namespace f4m_1401d8fd0

// @f4 0x1401d9050
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::~RE   bsresourceentrycache.h:346
namespace f4m_1401d9060 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1401d9060

// @f4 0x1401d9070
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:449
namespace f4m_1401d9080 {
// The BSFixedString destructor.  src: traced callee
extern "C" void BSFixedString_dtor(void* pObject);

// The object that owns the string array.  src: reasoned name
struct StringArrayOwner {
    uint8_t m_pad000[0x2008];
    uint8_t m_strings[64 * 16];   // +0x2008
};

// Destroys the string array from the last entry back.  src: reasoned name
void BSResource_Streamer_dtor(StringArrayOwner* self)
{
    int i = 63;
    uint8_t* p = self->m_strings + 64 * 16;

    for (; i >= 0; --i) {
        p -= 0x10;
        BSFixedString_dtor(p);
    }
}
}   // namespace f4m_1401d9080

// @f4 0x1401d9110
// BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::EntryDB<LipSynchAnimDB::   bsresourceentrydb.h:353
namespace f4m_1401d9120 {
// src: PC_PDB_2019 0x1401d9120

class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<LipSynchAnim*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[608];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {

template <>
RHandleType<
    Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    EntryDB<LipSynchAnimDB::DBTraits>
>& RHandleType<
    Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    EntryDB<LipSynchAnimDB::DBTraits>
>::operator=(Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<LipSynchAnimDB::DBTraits>* db = DAT_1458d0790;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1401d9120

// @f4 0x1401d9190
// BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1401d91a0 {
void BSFixedString_op_assign(void*, void*);

void* EntryDBTraits_CArgs_op_assign(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_op_assign(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1401d91a0

// @f4 0x1401d9350
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::`scalar deleting destructor'
namespace f4m_1401d9360 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSResource_EntryDB_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSResource_EntryDB_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d9360

// @f4 0x1401d93b0
// BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1401d93c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1401d93c0

// @f4 0x1401d9410
// BSExternalAudioIO::ExternalIOInterface::`scalar deleting destructor'
namespace f4m_1401d9420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5f928;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSExternalAudioIO_ExternalIOInterface_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5f928;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401d9420

// @f4 0x1401d9460
// LipSynchAnimDB::LipAudioInterface::`scalar deleting destructor'
namespace f4m_1401d9470 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5f928;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* LipSynchAnimDB_LipAudioInterface_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5f928;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401d9470

// @f4 0x1401d94b0
// LipSynchAnim::`scalar deleting destructor'
namespace f4m_1401d94c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void LipSynchAnim_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* LipSynchAnim_scalar_deleting_destructor(void* object, uint32_t flags)
{
    LipSynchAnim_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d94c0

// @f4 0x1401d9520
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:365
namespace f4m_1401d9530 {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* BSFixedString_op_assign(void* destination, void* source, Heap* heap);

void* BSResource_Streamer_AcquireEntry(uint8_t* begin, uint8_t* node, Heap* heap)
{
    void* target = ((Node*)node)->target;
    BSFixedString_op_assign(&heap->unknown008, &((Storage*)begin)->entries[(uint32_t)((node - begin - 0x400) >> 6)], heap);
    ((Node*)node)->target = nullptr;
    return target;
}
}   // namespace f4m_1401d9530

// @f4 0x1401d9570
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:562
namespace f4m_1401d9580 {
struct _1401d9580_VolInt {
    volatile long v;
    _1401d9580_VolInt() {}
    explicit _1401d9580_VolInt(long x) : v(x) {}
};

static __forceinline long _1401d9580_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1401d9580_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1401d9580_Lock* self, void* arg);
}


struct _1401d9580_Lock {
    _1401d9580_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1401d9580_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1401d9580_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x1401d9580
    void WithReadLock_1401d9580(void* arg);
};


void _1401d9580_Lock::WithReadLock_1401d9580(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1401d9580

// @f4 0x1401d9620
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:296
namespace f4m_1401d9630 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436cb704;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436cb704);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb704 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1401d9630

// @f4 0x1401d96a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:92
namespace f4m_1401d96b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace f4m_1401d96b0

// @f4 0x1401d9730
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:167
namespace f4m_1401d9740 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1401d9740

// @f4 0x1401d97b0
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_1401d97c0 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_Reserve(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_Add(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = BSTObjectArena_Reserve(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_1401d97c0

// @f4 0x1401d97e0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAn   bstlocklessqueue.h:218
namespace f4m_1401d97f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing1401d97f0 {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1401d97f0(LockFreePointerRing1401d97f0* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1401d97f0

// @f4 0x1401d98f0
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_1401d9900 {
struct EventSlot
{
    uint64_t value;
};

struct EventPage
{
    EventSlot slots[128];
    EventPage* next;
};

class EventIterator
{
public:
    EventIterator(EventSlot* position, EventPage* page) : position(position), page(page) {}

private:
    EventSlot* position;
    EventPage* page;
};

struct EventQueue
{
    EventPage* firstPage;
    EventPage* lastPage;
    EventPage* freePage;
    EventPage* readPage;
    uint64_t unknown20;
    EventSlot* readPosition;
    EventSlot* writePosition;

    EventSlot* EmptyPosition() const
    {
        EventSlot* position = readPosition;
        if (readPage && position >= readPage->slots + 128)
        {
            EventPage* next = readPage->next;
            if (next)
            {
                position = next->slots;
            }
        }
        return position;
    }

    EventIterator BSTObjectArena_Begin() const;
};

EventIterator EventQueue::BSTObjectArena_Begin() const
{
    return writePosition == readPosition
        ? EventIterator(EmptyPosition(), 0)
        : EventIterator(lastPage ? writePosition : 0, lastPage);
}
}   // namespace f4m_1401d9900

// @f4 0x1401d9960
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:615
namespace f4m_1401d9970 {
struct Source_1401d9970;

struct Reader_1401d9970
{
    void  BSIStream_ctor_2(Source_1401d9970* source, bool flag); // constructor
    void* LipSynchAnim_LoadFromStream();
    void  BSIStream_dtor();                                     // destructor

    uint8_t unk00[0x20];
};

struct Result_1401d9970
{
    uint8_t unk00[0x20];
    void*   value; // 0x20
};

// Reads a value from the source and stores it in the result.
void BSResource_EntryDBBase_CallFactoryCreate(void* unk1, Source_1401d9970* source, void* unk3, void* unk4, Result_1401d9970* result)
{
    Reader_1401d9970 reader;
    reader.BSIStream_ctor_2(source, true);
    result->value = reader.LipSynchAnim_LoadFromStream();
    reader.BSIStream_dtor();
}
}   // namespace f4m_1401d9970

// @f4 0x1401d99b0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1401d99c0 {
struct EntryNode_1401d99c0 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1401d99c0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1401d99c0* apEntry);

struct QueueSlot_1401d99c0 {
    EntryNode_1401d99c0* pHead;
    EntryNode_1401d99c0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1401d99c0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1401d99c0 {
    QueueSlot_1401d99c0 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1401d99c0* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase_1401d99c0 {
    uint64_t aHeader[1216];
    BucketQueue_1401d99c0 Queue;

    void CancelEntry(EntryNode_1401d99c0* apEntry);
};

// src: PC_PDB_2019 0x1401d99c0
void EntryDBBase_1401d99c0::CancelEntry(EntryNode_1401d99c0* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        Queue.Push(apEntry);
    }
}
}   // namespace f4m_1401d99c0

// @f4 0x1401d9a00
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1401d9a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
}
}   // namespace f4m_1401d9a10

// @f4 0x1401d9a10
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_1401d9a20 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1401d9a20

// @f4 0x1401d9b60
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAn   bstlocklessqueue.h:202
namespace f4m_1401d9b70 {
struct Object
{
    uint8_t unknown000[0x400];
    uint32_t unknown400;
    uint8_t unknown404[0x7c];
    uint32_t unknown480;
    uint8_t unknown484[0x7c];
    uint32_t unknown500;
    uint8_t unknown504[0x7c];
    uint32_t unknown580;
};

void BSTLocklessQueue_PtrMultiProdCons_Clear(Object* object)
{
    memset(object, 0, 0x400);
    object->unknown400 = 0;
    object->unknown500 = 0;
    object->unknown480 = 0;
    object->unknown580 = 0;
}
}   // namespace f4m_1401d9b70

// @f4 0x1401d9ba0
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Cle   bsresourceentrycache.h:756
namespace f4m_1401d9bb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1401d9bb0

// @f4 0x1401d9c60
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1401d9c70 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1401d9c70

// @f4 0x1401d9e80
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Cre   bsresourceentrycache.h:770
namespace f4m_1401d9e90 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1401d9e90

// @f4 0x1401d9f10
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::Demand   bsresourceentrydb.h:1604
namespace f4m_1401d9f20 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_Demand(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1401d9f20

// @f4 0x1401d9f40
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_1401d9f50 {
struct FUN_1401d9f50_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
void* BSResource_REntryCache_Acquire(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_op_assign(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry(FUN_1401d9f50_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand(FUN_1401d9f50_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire_2(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire(&owner->table, key, &args);
        }
        SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1401d9f50

// @f4 0x1401da050
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::Demand   bsresourceentrydb.h:1078
namespace f4m_1401da060 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1401da060

// @f4 0x1401da080
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_1401da090 {
namespace bs_de_1401da090 {

struct BSFixedString {
    const char* data;
    BSFixedString();
    ~BSFixedString();
    const char* c_str() const;
};

struct StreamVtbl {
    void (*dtor)(void* self, uint32_t flags);
    uint64_t f08[14];
    bool (*GetName)(void* self, BSFixedString* out);
};

struct Stream {
    StreamVtbl* vtbl;
    uint32_t f08;
    volatile long refCount;
};

struct Entry {
    uint64_t f00[4];
    uint64_t f20;
};

struct StreamReader {
    uint64_t f00[5];
    StreamReader(Stream** s, bool flag);
    ~StreamReader();
    uint64_t Read();
};

} // namespace bs_de_1401da090

extern "C" void BSFixedString_ctor_3(bs_de_1401da090::BSFixedString* s);
extern "C" void BSFixedString_dtor(bs_de_1401da090::BSFixedString* s);
extern "C" const char* BSFixedString_QString(const bs_de_1401da090::BSFixedString* s);
extern "C" uint32_t BSResource_EntryDBBaseUtil_DemandEntryAction(void* self, const char* name, bs_de_1401da090::Entry* entry, bs_de_1401da090::Stream** outStream, uint32_t* outState, bool flag);
extern "C" void BSResource_RHandleType_op_assign(void* outHandle, bs_de_1401da090::Entry* entry);
extern "C" void BSIStream_ctor_2(bs_de_1401da090::StreamReader* r, bs_de_1401da090::Stream** s, bool flag);
extern "C" uint64_t LipSynchAnim_LoadFromStream(bs_de_1401da090::StreamReader* r);
extern "C" void BSIStream_dtor(bs_de_1401da090::StreamReader* r);
extern "C" void BSResource_EntryDBBaseUtil_PostDemandEntryAction(bs_de_1401da090::Entry* entry);

namespace bs_de_1401da090 {

inline BSFixedString::BSFixedString() { BSFixedString_ctor_3(this); }
inline BSFixedString::~BSFixedString() { BSFixedString_dtor(this); }
inline const char* BSFixedString::c_str() const { return BSFixedString_QString(this); }
inline StreamReader::StreamReader(Stream** s, bool flag) { BSIStream_ctor_2(this, s, flag); }
inline StreamReader::~StreamReader() { BSIStream_dtor(this); }
inline uint64_t StreamReader::Read() { return LipSynchAnim_LoadFromStream(this); }

inline void ReleaseStream(Stream* s) {
    if (s) {
        long cur = s->refCount;
        long prev;
        long next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = _InterlockedCompareExchange(&s->refCount, next, cur);
        } while (cur != prev);
        if ((next & 0xFFFFF000u) == 0) {
            s->vtbl->dtor(s, 1);
        }
    }
}

} // namespace bs_de_1401da090

extern "C" uint32_t BSResource_EntryDBBase_DemandEntry(void* self, const char* name, bs_de_1401da090::Entry* entry, void* outHandle, void*, bool flag) {
    using namespace bs_de_1401da090;
    Stream* stream = 0;
    uint32_t state = 0;
    uint32_t err = BSResource_EntryDBBaseUtil_DemandEntryAction(self, name, entry, &stream, &state, flag);
    BSResource_RHandleType_op_assign(outHandle, entry);
    if (state == 1) {
        BSFixedString tmp;
        if (!name || !name[0]) {
            if (stream->vtbl->GetName(stream, &tmp)) {
                name = tmp.c_str();
            }
        }
        {
            StreamReader rdr(&stream, true);
            entry->f20 = rdr.Read();
        }
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(entry);
    }
    ReleaseStream(stream);
    return err;
}
}   // namespace f4m_1401da090

// @f4 0x1401da1b0
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_1401da1c0 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

void BSResource_EntryDBBase_PopIfSameOrBetter(uint8_t* object, void* context, bool flag);

void BSResource_EntryDB_DoLoadIfSameOrBetter(Object* object, void* context)
{
    BSResource_EntryDBBase_PopIfSameOrBetter(&object->unknown100, context, true);
}
}   // namespace f4m_1401da1c0

// @f4 0x1401da1c0
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_1401da1d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_1401da1d0

// @f4 0x1401da2c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_1401da2d0 {
void BSResource_EntryBucketQueue_Process(void* owner, void* value);

void BSResource_EntryDBBase_FlushReleaseQueue(void* owner)
{
    void* saved = owner;
    BSResource_EntryBucketQueue_Process((char*)owner + 0x2600, &saved);
}
}   // namespace f4m_1401da2d0

// @f4 0x1401da2e0
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_1401da2f0 {
extern "C" void BSResource_EntryBucketQueue_Process(void* target, void** pptr);

struct _1401da2f0_Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct _1401da2f0_Obj {
    uint8_t pad00[0x100];
    _1401da2f0_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1401da2f0(_1401da2f0_Obj* self, bool all) {
    if (all) {
        _1401da2f0_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x2; ++i) {
            BSResource_EntryBucketQueue_Process(&p->target, &ptr);
        }
    } else {
        _1401da2f0_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process(&p->target, &ptr);
    }
}
}   // namespace f4m_1401da2f0

// @f4 0x1401da360
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_1401da370 {
void BSResource_EntryBucketQueue_Process(void* arg0, void* arg1);

void BSResource_EntryDB_FlushReleases(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    BSResource_EntryBucketQueue_Process((char*)p + 0x2600, &local);
}
}   // namespace f4m_1401da370

// @f4 0x1401da3a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_1401da3b0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire_2(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1401da3b0

// @f4 0x1401da4a0
// BSTSingletonSDM<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1401da4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0790;
extern SingletonSource DAT_1458dbbb0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1458d0790)
        DAT_1458d0790 = BSResource_EntryDB_ctor(&DAT_1458dbbb0);
}
}   // namespace f4m_1401da4b0

// @f4 0x1401da4d0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_1401da4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0790;
extern SingletonSource DAT_1458dbbb0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1458d0790)
        DAT_1458d0790 = BSResource_EntryDB_ctor(&DAT_1458dbbb0);
}
}   // namespace f4m_1401da4e0

// @f4 0x1401da500
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:94
namespace f4m_1401da510 {
class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            LipSynchAnim*,
            BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<LipSynchAnimDB::DBTraits> >,
    64> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x1401da510
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1401da510

// @f4 0x1401da710
// BSTSingletonSDM<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1401da720 {
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBLipSynchAnimDB_DBTraits {
public:
    virtual ~BSResource_EntryDBLipSynchAnimDB_DBTraits();
};

extern BSResource_EntryDBLipSynchAnimDB_DBTraits* g_1458d0790;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBLipSynchAnimDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBLipSynchAnimDB_DBTraitsSDM::KillSDM()
{
    if (g_1458d0790) {
        g_1458d0790->~BSResource_EntryDBLipSynchAnimDB_DBTraits();
        g_1458d0790 = nullptr;
    }
}
}   // namespace f4m_1401da720

// @f4 0x1401da740
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1401da750 {
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBLipSynchAnimDB_DBTraits {
public:
    virtual ~BSResource_EntryDBLipSynchAnimDB_DBTraits();
};

extern BSResource_EntryDBLipSynchAnimDB_DBTraits* g_1458d0790;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>>
struct BSResource_EntryDBLipSynchAnimDB_DBTraitsSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBLipSynchAnimDB_DBTraitsSingleton::KillSDM()
{
    if (g_1458d0790) {
        g_1458d0790->~BSResource_EntryDBLipSynchAnimDB_DBTraits();
        g_1458d0790 = nullptr;
    }
}
}   // namespace f4m_1401da750

// @f4 0x1401da910
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAn   bstlocklessqueue.h:289
namespace f4m_1401da920 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1401da920 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1401da920(LockFreePointerRing1401da920* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1401da920

// @f4 0x1401da9c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::NoO   bsresourceentrycache.h:69
namespace f4m_1401da9d0 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor()
{
}
}   // namespace f4m_1401da9d0

// @f4 0x1401da9d0
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::PageEnd   bstobjectarena.h:66
namespace f4m_1401da9e0 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1401da9e0

// @f4 0x1401da9e0
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::PageEndT   bstobjectarena.h:68
namespace f4m_1401da9f0 {
// Object with an embedded member at 0x400.
struct LargeObject
{
    uint8_t headerData[0x400];
    uint8_t member[0x10];  // 0x400
};

// Address of the member at 0x400.
void* BSTObjectArena_PageEndT(LargeObject* object)
{
    return object->member;
}
}   // namespace f4m_1401da9f0

// @f4 0x1401da9f0
// BSResource::EntryQueue<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> >::Pop   bsresourceentryqueue.h:71
namespace f4m_1401daa00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_1401daa00

// @f4 0x1401dac40
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_1401dac50 {
struct FixedString
{
    const char* text;
};

struct Job;
struct JobQueue;
struct JobRunner
{
    JobQueue& Queue()
    {
        return *reinterpret_cast<JobQueue*>(reinterpret_cast<uint8_t*>(this) + 0x100);
    }
};

struct JobInfo
{
    uintptr_t token;
    FixedString name;
};

void BSFixedString_ctor_3(FixedString* name);
void BSFixedString_dtor(FixedString* name);
Job* BSResource_Streamer_PopRequestIfSameOrBetter(JobQueue* queue, uint32_t priorityLimit, JobInfo* info);
bool BSResource_EntryDBBase_LoadEntryFromQueue(JobRunner* runner, Job* job, JobInfo* info, bool waitForCompletion);

bool BSResource_EntryDBBase_PopIfSameOrBetter(JobRunner* runner, uint32_t priorityLimit, bool waitForCompletion)
{
    JobInfo info;
    BSFixedString_ctor_3(&info.name);
    Job* job = BSResource_Streamer_PopRequestIfSameOrBetter(&runner->Queue(), priorityLimit, &info);
    const bool found = job != 0;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue(runner, job, &info, waitForCompletion))
    {
        job = BSResource_Streamer_PopRequestIfSameOrBetter(&runner->Queue(), priorityLimit, &info);
        if (job)
        {
            do
            {
                if (BSResource_EntryDBBase_LoadEntryFromQueue(runner, job, &info, waitForCompletion))
                    break;
                job = BSResource_Streamer_PopRequestIfSameOrBetter(&runner->Queue(), priorityLimit, &info);
            } while (job);
        }
    }
    BSFixedString_dtor(&info.name);
    return found;
}
}   // namespace f4m_1401dac50

// @f4 0x1401daf00
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:273
namespace f4m_1401daf10 {
// src: PC_PDB_2019 0x1401daf10

struct LipSynchEntry {
    uint8_t unk00[0x0c];
    uint32_t flags; // +0x0c
};

struct StreamRequest {
    uint8_t unk00[0x10];
    StreamRequest* left;   // +0x10
    StreamRequest* right;  // +0x18
    uint8_t unk20[0x08];
    uintptr_t parent;      // +0x28
    void** unk30;          // +0x30
    LipSynchEntry* pEntry; // +0x38
};

extern "C" void BSTIntrusiveRBTree_Remove(StreamRequest* pReq);

struct LipSynchStreamer {
    uint8_t unk00[0x2490];
    StreamRequest* root;  // +0x2490
    void* unk2498;        // +0x2498
    uint32_t count;       // +0x24a0

    StreamRequest* PruneHeadProcessed(StreamRequest** ppOut);
};

StreamRequest* LipSynchStreamer::PruneHeadProcessed(StreamRequest** ppOut) {
    StreamRequest* cur = root;
    while (cur != nullptr) {
        if (cur->pEntry != nullptr) {
            uint32_t st = cur->pEntry->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u)
                break;
        }
        StreamRequest* c = cur;
        StreamRequest* next = nullptr;
        if (cur->right != nullptr) {
            next = cur->right;
            while (next->left != nullptr) {
                next = next->left;
            }
        } else {
            uintptr_t p = cur->parent & ~uintptr_t(1);
            while (p != 0 && next == nullptr) {
                StreamRequest* pNode = reinterpret_cast<StreamRequest*>(p);
                if (pNode->left == c) {
                    next = pNode;
                } else {
                    c = pNode;
                    p = pNode->parent & ~uintptr_t(1);
                }
            }
        }
        if (cur == root) {
            root = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->unk30 = unk2498;
        cur->unk30 = nullptr;
        --count;
        cur->right = *ppOut;
        *ppOut = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1401daf10

// @f4 0x1401db4c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:204
namespace f4m_1401db4d0 {
struct _1401db4d0_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove(_1401db4d0_Node** root, _1401db4d0_Node** fixNode, _1401db4d0_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(_1401db4d0_Node** root, _1401db4d0_Node** fixNode, _1401db4d0_Node** fixParent);

struct _1401db4d0_Node {
    uint8_t pad_0[0x10];
    _1401db4d0_Node* left;
    _1401db4d0_Node* right;
    _1401db4d0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_1401db4d0(_1401db4d0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _1401db4d0_Node** rootPtr = z->root;
    _1401db4d0_Node* leftNode = z->left;
    _1401db4d0_Node* y = z;
    _1401db4d0_Node* fixNode;
    _1401db4d0_Node* fixParent;
    _1401db4d0_Node* fn;
    _1401db4d0_Node* fp;
    _1401db4d0_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_1401db4d0_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_1401db4d0_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _1401db4d0_Node* zParent = (_1401db4d0_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_1401db4d0

// @f4 0x1401db660
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::RemoveHeadPa   bstobjectarena.h:105
namespace f4m_1401db670 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_1401db670

// @f4 0x1401db6e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Rem   bsresourceentrycache.h:881
namespace f4m_1401db6f0 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436cb704;

struct _1401db6f0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1401db6f0 {
    uint64_t f00;
    _1401db6f0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1401db6f0_Page {
    _1401db6f0_Entry* items[128];
    _1401db6f0_Page* next;
};

struct _1401db6f0_Iter {
    _1401db6f0_Entry** cur;
    _1401db6f0_Page* page;

    _1401db6f0_Iter(_1401db6f0_Entry** c, _1401db6f0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1401db6f0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _1401db6f0_Alloc {
    uint64_t unk00;
    _1401db6f0_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1401db6f0_ChunkQueue {
    _1401db6f0_Alloc alloc;
    _1401db6f0_Page* head;
    _1401db6f0_Page** tailNext;
    _1401db6f0_Page* tail;
    _1401db6f0_Page* freeList;
    _1401db6f0_Entry** tailEnd;
    _1401db6f0_Entry** headPtr;
    uint32_t count;

    _1401db6f0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1401db6f0_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _1401db6f0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1401db6f0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1401db6f0_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1401db6f0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_1401db6f0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1401db6f0_Entry** EndPtr() const {
        _1401db6f0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1401db6f0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1401db6f0_Iter(EndPtr(), NULL)
            : _1401db6f0_Iter(head ? headPtr : NULL, head);
    }

    _1401db6f0_Iter End() const {
        return _1401db6f0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1401db6f0::RehashClearTombstones() {
    if (count != 0) {
        _1401db6f0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1401db6f0_Entry* const* slot = &buckets[i];
            _1401db6f0_Entry* e = *slot;
            if (e && e != (_1401db6f0_Entry*)&DAT_1436cb704) {
                _1401db6f0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1401db6f0_Iter it = queue.Begin();
        _1401db6f0_Iter end = queue.End();
        while (it != end) {
            _1401db6f0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1401db6f0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_1401db6f0

// @f4 0x1401db960
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::Request   bsresourceentrydb.h:1429
namespace f4m_1401db970 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*DAT_1436d8c38)();

uint32_t BSResource_EntryDBBase_Request(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t BSResource_EntryDB_Request(Object* object, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value)
{
    uint32_t result = BSResource_EntryDBBase_Request(&object->unknown100, 0, source, context, flags, count, value);
    if (result == 6)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_1401db970

// @f4 0x1401db9b0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1401db9c0 {
// Finds (or makes) the node for a key in the table at +0x80, then hands it to BSResource_EntryDBBase_RequestEntry.
struct Node_1401db9c0;

struct Finder_1401db9c0
{
	void BSResource_SDirectory2_GetReader();
	void* p;
};

struct FinderRef_1401db9c0
{
	Finder_1401db9c0* finder;
};

bool BSResource_SDirectory2_Exists(void* p, void* key);
void SDirectory2_HandlePolicy_ReleaseReader(void* p);
void BSResource_REntryCache_NoOpFunctor();

struct NodeSlot_1401db9c0
{
	Node_1401db9c0* node;
	void BSResource_RHandleType_op_assign(int arg);
};

struct Table_1401db9c0
{
	Node_1401db9c0* BSResource_REntryCache_Acquire_2(void* key, void (*fn)());
	Node_1401db9c0* BSResource_REntryCache_AcquireIfExist(void* key);
	Node_1401db9c0* BSResource_REntryCache_Acquire(void* key, FinderRef_1401db9c0* ref);
};

struct Owner_1401db9c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	Table_1401db9c0 table;

	int BSResource_EntryDBBase_RequestEntry(void* a2, Node_1401db9c0* node, NodeSlot_1401db9c0* slot, int a6, void* a7);
	int BSResource_EntryDBBase_Request(void* a2, void* key, NodeSlot_1401db9c0* slot, bool create, int a6, void* a7);
};

int Owner_1401db9c0::BSResource_EntryDBBase_Request(void* a2, void* key, NodeSlot_1401db9c0* slot, bool create, int a6, void* a7)
{
	Node_1401db9c0* node;
	if (create)
	{
		node = table.BSResource_REntryCache_Acquire_2(key, BSResource_REntryCache_NoOpFunctor);
	}
	else
	{
		node = table.BSResource_REntryCache_AcquireIfExist(key);
		if (!node)
		{
			Finder_1401db9c0 finder;
			finder.BSResource_SDirectory2_GetReader();
			if (BSResource_SDirectory2_Exists(finder.p, key))
			{
				FinderRef_1401db9c0 ref;
				ref.finder = &finder;
				node = table.BSResource_REntryCache_Acquire(key, &ref);
			}
			SDirectory2_HandlePolicy_ReleaseReader(finder.p);
		}
	}
	if (!node)
		return 1;
	if (slot->node == node)
		slot->BSResource_RHandleType_op_assign(0);
	return BSResource_EntryDBBase_RequestEntry(a2, node, slot, a6, a7);
}
}   // namespace f4m_1401db9c0

// @f4 0x1401dbab0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::Request   bsresourceentrydb.h:1001
namespace f4m_1401dbac0 {
void BSResource_EntryDBBase_Request(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	BSResource_EntryDBBase_Request(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_1401dbac0

// @f4 0x1401dbae0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:460
namespace f4m_1401dbaf0 {
// Provider with a virtual query in slot 3.
struct Provider {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual uint64_t Query();
};

// Holder of an optional provider at +0x10.
struct Binding {
    uint64_t field_00;
    uint64_t field_08;
    Provider* provider;
};

struct NameSource {
    uint64_t field_00;
    BSFixedString name;
};

struct Element {
    uint64_t field_00;
    BSFixedString name;
};

struct Entry {
    uint64_t key;
    uint64_t value;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    Binding* binding;
};

struct Table {
    uint64_t field_00;
};

struct Registry {
    uint8_t pad_0000[0x400];
    Entry entries[0x40];
    Table table;
    uint8_t pad_1408[0x1a00 - 0x1408];
    void* pool;
    uint8_t pad_1a08[0x2000 - 0x1a08];
    Element elements[0x48];
    uint32_t counter;
};

Entry* BSTLocklessQueue_PtrMultiProdCons_Next(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add(Table* table, Entry* entry);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

bool BSResource_Streamer_Request(Registry* registry, Binding* binding, uint32_t kind, NameSource* name)
{
    Entry* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&registry->pool);
    if (entry == nullptr) {
        return false;
    }
    Element* element = &registry->elements[static_cast<uint32_t>(entry - registry->entries)];
    if (element != nullptr) {
        BSFixedString_ctor_2(&element->name, &name->name);
    }
    uint32_t serial = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&registry->counter), 1)) + 1;
    uint64_t result = binding->provider != nullptr ? binding->provider->Query() : 0;
    uint64_t key = (static_cast<uint64_t>(kind) << 32) | (result >> 32);
    uint64_t value = ((result & 0xffffffff) << 32) | serial;
    entry->binding = binding;
    entry->field_30 = 0;
    entry->key = key;
    entry->value = value;
    BSTLocklessQueue_PtrMultiProdCons_Add(&registry->table, entry);
    return true;
}
}   // namespace f4m_1401dbaf0

// @f4 0x1401dbbd0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1401dbbe0 {
uint32_t BSResource_EntryDBBaseUtil_RequestEntryAction(void* first, void* third, uint32_t* status, uint32_t flags);
void BSResource_RHandleType_op_assign(void* fourth, void* third);
uint32_t BSResource_EntryDBBase_QueueToStreamer(void* first, void* second, void* third, uint32_t flags, void* extra);

// Evaluates the request; when the status reports 1 it forwards everything to the full handler, otherwise returns the first result.
uint32_t BSResource_EntryDBBase_RequestEntry(void* first, void* second, void* third, void* fourth, uint32_t flags, void* extra)
{
    uint32_t status = 0;
    uint32_t result = BSResource_EntryDBBaseUtil_RequestEntryAction(first, third, &status, flags);
    BSResource_RHandleType_op_assign(fourth, third);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(first, second, third, flags, extra);
    }
    return result;
}
}   // namespace f4m_1401dbbe0

// @f4 0x1401dbc60
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:478
namespace f4m_1401dbc70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace LipSynchStreaming {

enum { RequestCapacity = 64, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The LipSynchAnimDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

} // namespace LipSynchStreaming
}   // namespace f4m_1401dbc70

// @f4 0x1401dc050
// BSTObjectArena<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_1401dc060 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1401dc060

// @f4 0x1401dc0e0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:325
namespace f4m_1401dc0f0 {
struct TreeKey
{
	uint64_t high;
	uint64_t low;
};

struct TreeNode
{
	TreeKey key;
	TreeNode* left;
	TreeNode* right;
	TreeNode* parent;
	uint64_t color;
};

// Shared sentinel node that stands in for null children.
extern TreeNode BSResource_StreamerTraits_MaxKeyValue;

void BSTIntrusiveRBTree_Insert(TreeNode** root, TreeNode* node, TreeNode** inserted);

struct NodePtr
{
	TreeNode* node;

	NodePtr(TreeNode* n) : node(n) {}
};

inline bool KeyLess(const NodePtr& lhs, const NodePtr& rhs)
{
	bool sameHigh = lhs.node->key.high == rhs.node->key.high;
	bool lowLess = lhs.node->key.low < rhs.node->key.low;
	bool highLess = lhs.node->key.high < rhs.node->key.high;
	return (lowLess & sameHigh) | highLess;
}

inline NodePtr NilIfNull(TreeNode* n)
{
	return n ? NodePtr(n) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue);
}

// Inserts a node into the owner's tree and keeps the cached smallest node current.
void BSResource_Streamer_ScheduleRequest(char* owner, TreeNode* node)
{
	TreeNode** first = reinterpret_cast<TreeNode**>(owner + 0x2490);
	if (KeyLess(NilIfNull(node), NilIfNull(*first)))
		*first = node;
	TreeNode* inserted;
	BSTIntrusiveRBTree_Insert(reinterpret_cast<TreeNode**>(owner + 0x2488), node, &inserted);
}
}   // namespace f4m_1401dc0f0

// @f4 0x1401dc170
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:311
namespace f4m_1401dc180 {
struct TreeNode_1401dc180 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1401dc180* next;
};

struct NodePtr_1401dc180 {
    TreeNode_1401dc180* p;
    NodePtr_1401dc180(TreeNode_1401dc180* x) : p(x) {}
    NodePtr_1401dc180(const NodePtr_1401dc180& o) : p(o.p) {}
};

extern TreeNode_1401dc180 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_1401dc180* node, TreeNode_1401dc180** outInserted);

struct Owner_1401dc180 {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode_1401dc180* minNode;
};

static inline bool KeyLess_1401dc180(const TreeNode_1401dc180* a, const TreeNode_1401dc180* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree_1401dc180(Owner_1401dc180* owner, TreeNode_1401dc180** listHead) {
    TreeNode_1401dc180* node = *listHead;
    while (node != 0) {
        TreeNode_1401dc180* next = node->next;
        NodePtr_1401dc180 curMin = owner->minNode ? NodePtr_1401dc180(owner->minNode) : NodePtr_1401dc180(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_1401dc180(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1401dc180* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1401dc180

// @f4 0x1401dc230
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits>    bstintrusiverbtree.h:349
namespace f4m_1401dc240 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1401dc240

// @f4 0x1401dc360
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Sea   bsresourceentrycache.h:814
namespace f4m_1401dc370 {
struct HashKey_1401dc370
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1401dc370** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1401dc370* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1401dc370** BSResource_REntryCache_Search(HashTable* table, const HashKey_1401dc370* key, HashKey_1401dc370* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1401dc370** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1401dc370** slot = &table->entries[index];
        HashKey_1401dc370* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1401dc370

// @f4 0x1401dc5d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Try   bsresourceentrycache.h:156
namespace f4m_1401dc5e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AtomicValue
{
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}
};

struct UpgradeLock
{
    uint32_t value;

    uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
    {
        AtomicValue exchange(newValue);
        AtomicValue comparand(expected);
        return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
    }

    bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(uint32_t& spinCount);
};

bool UpgradeLock::BSResource_REntryCache_TryAcquireWriteOrResetCtrl(uint32_t& spinCount)
{
    bool acquired = CompareExchange(0x80000000, 1) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(reinterpret_cast<long*>(&value));
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    else
        _mm_mfence();
    return acquired;
}
}   // namespace f4m_1401dc5e0

// @f4 0x1401dc690
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:352
namespace f4m_1401dc6a0 {
class CachedObject;

class Container
{
public:
    void BSResource_Streamer_UnscheduleRequest(CachedObject* object);

    uint8_t unknown000[0x2490];
    CachedObject* unknown2490;
};

CachedObject* BSTIntrusiveRBTree_Iterate(CachedObject* object);
void BSTIntrusiveRBTree_Remove(CachedObject* object);

void Container::BSResource_Streamer_UnscheduleRequest(CachedObject* object)
{
    if (object == unknown2490)
        unknown2490 = BSTIntrusiveRBTree_Iterate(object);
    BSTIntrusiveRBTree_Remove(object);
}
}   // namespace f4m_1401dc6a0

// @f4 0x1401dc700
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1401dc710 {
class LipSynchAnimEntryDB
{
public:
    int BSResource_EntryDB_UserFlush() const;
};

int LipSynchAnimEntryDB::BSResource_EntryDB_UserFlush() const
{
    return 0;
}
}   // namespace f4m_1401dc710

// @f4 0x1429b27c0
// LipSynchAnimDB::`dynamic initializer for 'AudioInterface''   lipsynchanim.cpp:2066
namespace f4m_1429b27d0 {
void LipSynchAnimDB_destroy_AudioInterface();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object LipSynchAnimDB_AudioInterface is statically initialised with the LipSynchAnimDB::LipAudioInterface vtable)
// Registers the exit-time destructor of that LipSynchAnimDB::LipAudioInterface object.
int RegisterExitDestructor_LipSynchAnimDB_LipAudioInterface()
{
    return atexit_f(LipSynchAnimDB_destroy_AudioInterface);
}
}   // namespace f4m_1429b27d0

// @f4 0x1429b27d0
// LipSynchAnimDB::`anonymous namespace'::`dynamic initializer for 'LipID''   lipsynchanim.cpp:383
namespace f4m_1429b27e0 {
extern unsigned char DAT_1458dbb80[];
extern void* DAT_1436d9f40;
void BSResource_ID_ctor(void*, void*);

void LipSynchAnimDB_init_LipID()
{
    BSResource_ID_ctor(DAT_1458dbb80, DAT_1436d9f40);
}
}   // namespace f4m_1429b27e0

// @f4 0x1429b27f0
// LipSynchAnimDB::`dynamic initializer for 'LipVoiceID''   lipsynchanim.cpp:398
namespace f4m_1429b2800 {
extern unsigned char LipSynchAnimDB_LipVoiceID[];
extern void* DAT_1436d9f50;
void BSResource_ID_ctor(void*, void*);

void LipSynchAnimDB_init_LipVoiceID()
{
    BSResource_ID_ctor(LipSynchAnimDB_LipVoiceID, DAT_1436d9f50);
}
}   // namespace f4m_1429b2800

// @f4 0x1429b2810
// LipSynchAnimDB::`anonymous namespace'::`dynamic initializer for 'WavID''   lipsynchanim.cpp:384
namespace f4m_1429b2820 {
extern unsigned char DAT_1458dbb90[];
extern void* DAT_1436d9f48;
void BSResource_ID_ctor(void*, void*);

void LipSynchAnimDB_init_WavID()
{
    BSResource_ID_ctor(DAT_1458dbb90, DAT_1436d9f48);
}
}   // namespace f4m_1429b2820

// @f4 0x1429b2830
// `anonymous namespace'::`dynamic initializer for 'bEnableLipLookup''   lipsynchanim.cpp:232
namespace f4m_1429b2840 {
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
extern Setting DAT_1436da0d0;   // INISetting "bEnableLipLookup"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bEnableLipLookup();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableLipLookup": registers it with the INISettingCollection.
// src: STRING "bEnableLipLookup" (the key of the setting at DAT_1436da0d0)
void InitINISetting_bEnableLipLookup()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436da0d0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bEnableLipLookup);
}
}   // namespace f4m_1429b2840

// @f4 0x1429b2890
// `anonymous namespace'::`dynamic initializer for 'fDialogueHeadPitchExaggeration''   lipsynchanim.cpp:220
namespace f4m_1429b28a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436da088;
void DestroyINISetting_fDialogueHeadPitchExaggeration_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fDialogueHeadPitchExaggeration:Audio"
void InitINISetting_fDialogueHeadPitchExaggeration_Audio()
{
    INISettingCollection::Register(&DAT_1436da088, 2.0f);
    atexit_f(DestroyINISetting_fDialogueHeadPitchExaggeration_Audio);
}
}   // namespace f4m_1429b28a0

// @f4 0x1429b2970
// `anonymous namespace'::`dynamic initializer for 'fDialogueHeadYawExaggeration''   lipsynchanim.cpp:222
namespace f4m_1429b2980 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436da0b8;
void DestroyINISetting_fDialogueHeadYawExaggeration_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fDialogueHeadYawExaggeration:Audio"
void InitINISetting_fDialogueHeadYawExaggeration_Audio()
{
    INISettingCollection::Register(&DAT_1436da0b8, 2.0f);
    atexit_f(DestroyINISetting_fDialogueHeadYawExaggeration_Audio);
}
}   // namespace f4m_1429b2980

// @f4 0x1429b29e0
// `anonymous namespace'::`dynamic initializer for 'fDialogueLookingExaggeration''   lipsynchanim.cpp:219
namespace f4m_1429b29f0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436da070;
void DestroyINISetting_fDialogueLookingExaggeration_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fDialogueLookingExaggeration:Audio"
void InitINISetting_fDialogueLookingExaggeration_Audio()
{
    INISettingCollection::Register(&DAT_1436da070, 0.0f);
    atexit_f(DestroyINISetting_fDialogueLookingExaggeration_Audio);
}
}   // namespace f4m_1429b29f0

// @f4 0x142b5aca0
// LipSynchAnimDB::`dynamic atexit destructor for 'AudioInterface''
namespace f4m_142b5acb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c5f928;
extern void* LipSynchAnimDB_AudioInterface;

void LipSynchAnimDB_destroy_AudioInterface_2()
{
    LipSynchAnimDB_AudioInterface = &DAT_142c5f928;
}
}   // namespace f4m_142b5acb0

// @f4 0x142b5acb0
// `anonymous namespace'::`dynamic atexit destructor for 'bEnableLipLookup''
namespace f4m_142b5acc0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bEnableLipLookup".
extern SettingT<INISettingCollection> DAT_1436da0d0;

// Exit-time destructor of the INI setting "bEnableLipLookup".  src: STRING "bEnableLipLookup" (the setting's key)
void DestroyINISetting_bEnableLipLookup()
{
    DAT_1436da0d0.~SettingT();
}
}   // namespace f4m_142b5acc0

// @f4 0x142b5acf0
// `anonymous namespace'::`dynamic atexit destructor for 'fDialogueHeadPitchExaggeration''
namespace f4m_142b5ad00 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDialogueHeadPitchExaggeration:Audio".
extern SettingT<INISettingCollection> DAT_1436da088;

// Exit-time destructor of the INI setting "fDialogueHeadPitchExaggeration:Audio".  src: STRING "fDialogueHeadPitchExaggeration:Audio" (the setting's key)
void DestroyINISetting_fDialogueHeadPitchExaggeration_Audio()
{
    DAT_1436da088.~SettingT();
}
}   // namespace f4m_142b5ad00

// @f4 0x142b5ad30
// `anonymous namespace'::`dynamic atexit destructor for 'fDialogueHeadRollExaggeration''
namespace f4m_142b5ad40 {
class INISettingCollection;

// One setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

// The INI setting collection singleton.
extern SettingCollection* SettingT_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT();
};

// INI settings unregister from the INI collection.
template <>
inline SettingT<INISettingCollection>::~SettingT()
{
    SettingT_InitCollection();
    SettingT_pCollection->RemoveSetting(this);
    Setting_dtor(this);
}

extern SettingT<INISettingCollection> DAT_1436da0a0;

// At-exit destructor of an INI setting.
void destroy_fDialogueHeadRollExaggeration()
{
    DAT_1436da0a0.SettingT<INISettingCollection>::~SettingT();
}
}   // namespace f4m_142b5ad40

// @f4 0x142b5ad70
// `anonymous namespace'::`dynamic atexit destructor for 'fDialogueHeadYawExaggeration''
namespace f4m_142b5ad80 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDialogueHeadYawExaggeration:Audio".
extern SettingT<INISettingCollection> DAT_1436da0b8;

// Exit-time destructor of the INI setting "fDialogueHeadYawExaggeration:Audio".  src: STRING "fDialogueHeadYawExaggeration:Audio" (the setting's key)
void DestroyINISetting_fDialogueHeadYawExaggeration_Audio()
{
    DAT_1436da0b8.~SettingT();
}
}   // namespace f4m_142b5ad80

// @f4 0x142b5adb0
// `anonymous namespace'::`dynamic atexit destructor for 'fDialogueLookingExaggeration''
namespace f4m_142b5adc0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDialogueLookingExaggeration:Audio".
extern SettingT<INISettingCollection> DAT_1436da070;

// Exit-time destructor of the INI setting "fDialogueLookingExaggeration:Audio".  src: STRING "fDialogueLookingExaggeration:Audio" (the setting's key)
void DestroyINISetting_fDialogueLookingExaggeration_Audio()
{
    DAT_1436da070.~SettingT();
}
}   // namespace f4m_142b5adc0
