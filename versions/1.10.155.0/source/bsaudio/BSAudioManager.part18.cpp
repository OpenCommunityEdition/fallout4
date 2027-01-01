#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x141ad3ec0
// AudioLoadToCacheTask::Run   bsaudiomanager.cpp:3985
namespace f4m_141ad3ed0 {
// src: engine TLS memory-context slot (allocations made in this scope are tagged with the context)
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

class NiAVObject;
class NiPoint3;

// src: PC_PDB_2019 (BSAudio stream the sound streams from; only what this function touches)
class BSAudioStreamSource
{
public:
    virtual ~BSAudioStreamSource();
    virtual void Open() throw();

    uint32_t uiRefCount;                    // 08
    uint32_t uiFlags;                       // 0C
};

// src: PC_PDB_2019 (BSGameSound)
class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void Func1();
    virtual void Func2();
    virtual void Func3();
    virtual void Func4();
    virtual bool CanCache() throw();

    uint8_t aBaseData[0x48 - 8];
    uint32_t uiFileID;                      // 48
    uint32_t uiPad4C;
    uint32_t uiDirID;                       // 50
    uint8_t aMiddleData[0x68 - 0x54];
    BSAudioStreamSource* pStream;           // 68
};

class BSSoundMessage;

enum SOUND_MSG
{
    SOUND_MSG_LOAD_TO_CACHE = 0x1b
};

// src: PC_PDB_2019 (SoundMessageList)
class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage) throw();
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    bool IsInCache(unsigned __int64 auiID) const throw();

    int iCurrentList;                       // 000
    SoundMessageList* pMessageLists[2];     // 008
    uint8_t aData[0x20c - 0x18];
    uint8_t ucFlags;                        // 20C

protected:
    void AddToCache(BSGameSound* apSound) throw();
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, unsigned int auiID, __int64 aiParam, void* apData, NiAVObject* apObject, const NiPoint3& arPos) throw();

    friend class AudioLoadToCacheTask;
};

extern BSAudioManager* DAT_145b0d208;
extern BSSpinLock DAT_145b0d300;
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 (`anonymous-namespace'::AudioLoadTask, base of the audio loader tasks)
class AudioLoadTaskBase
{
public:
    virtual ~AudioLoadTaskBase();
    virtual void Func1();
    virtual void Run() = 0;

    uint8_t aTaskData[0x60 - 8];
};

// src: PC_PDB_2019 (AudioLoadToCacheTask)
class AudioLoadToCacheTask : public AudioLoadTaskBase
{
public:
    virtual void Run();

    BSGameSound* pSound;                    // 60
};

// src: PC_PDB_2019 0x141ad3ed0
void AudioLoadToCacheTask::Run()
{
    MemoryContextScope kScope(0x2f);
    if (DAT_145b0d208->ucFlags & 1)
    {
        if (!DAT_145b0d208->IsInCache(((unsigned __int64)pSound->uiDirID << 32) | pSound->uiFileID) && pSound->CanCache())
        {
            BSAudioStreamSource* pStream = pSound->pStream;
            if (pStream && (pStream->uiFlags & 0x3000000))
                pStream->Open();
            DAT_145b0d208->AddToCache(pSound);
        }
    }
    BSAudioManager* pManager = DAT_145b0d208;
    BSGameSound* pLoaded = pSound;
    if (pManager->ucFlags & 1)
    {
        DAT_145b0d300.Lock();
        BSSoundMessage* pMessage = pManager->AcquireMessage(SOUND_MSG_LOAD_TO_CACHE, 0, 0, pLoaded, 0, NiPoint3_ZERO);
        pManager->pMessageLists[pManager->iCurrentList]->AddTail(pMessage);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141ad3ed0
