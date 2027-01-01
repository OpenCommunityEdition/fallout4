#pragma once
#include "bsaudio/bsaudiodefines.h"
#include "bsaudio/bsisoundcategory.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssemaphore.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthread.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/iomanager.h"
#include "bsmain/queuedfiles.h"
#include "bssystem/bstsmartpointer.h"

class BSGameSound;
class BSISoundCategory;
class BSISoundDescriptor;
class BSSoundInfo;
class BSSoundMessage;
class BSTArrayHeapAllocator;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

class AudioLoadTask : public QueuedFile {
public:
    AudioLoadTask(BSGameSound *);
    virtual ~AudioLoadTask();
    virtual void Run() = 0;
    static unsigned int GetOutstandingTaskCount();
    virtual void GenerateKey();
    virtual bool GetDescription(char *, unsigned int) const;
protected:
    static unsigned int uiTaskCount;
    BSGameSound * pSound;  // 0x60
};

struct SoundKiller {
    BSContainer::ForEachResult operator()(const unsigned int &, BSGameSound *) const;
};

struct FreeSoundInfoStack {
private:
    FreeSoundInfoStack(const `anonymous-namespace'::FreeSoundInfoStack &);
public:
    FreeSoundInfoStack(unsigned int);
    ~FreeSoundInfoStack();
    void Push(BSSoundInfo &);
    BSSoundInfo * Pop();
private:
    `anonymous-namespace'::FreeSoundInfoStack & operator=(const `anonymous-namespace'::FreeSoundInfoStack &);
    BSSoundInfo * pTop;  // 0x0
};

class VolumeFadeDesc : public BSIntrusiveRefCounted {
    void SetupDuckReturn(unsigned short, unsigned short, unsigned short, float);
public:
    VolumeFadeDesc(float, float, unsigned short, unsigned short, unsigned short, float);
    void Reset(float, float, unsigned short, unsigned short, unsigned short, float);
    void AdvanceFade(unsigned __int64);
    bool QDone();
    float CalcCurrentVolume();
    unsigned __int64 uiElapsedMS;  // 0x8
    float fStartVolume;  // 0x10
    float fTargetVolume;  // 0x14
    float fEndVolume;  // 0x18
    unsigned int uiFadeEndMS;  // 0x1c
    unsigned int uiDuckEndMS;  // 0x20
    unsigned int uiReturnEndMS;  // 0x24
};

class CategoryFadeDesc : public BSIntrusiveRefCounted {
public:
    CategoryFadeDesc(unsigned short, unsigned short, unsigned short, BSISoundCategoryUtils::FadeType);
    void Reset(unsigned short, unsigned short, unsigned short, BSISoundCategoryUtils::FadeType);
    void AdvanceFade(unsigned __int64);
    bool QDone() const;
    bool QFirstUpdate() const;
    BSISoundCategoryUtils::FadeType QFadeType() const;
    bool QIsPauseType() const;
    bool QIsUnpauseType() const;
    bool QIsMuteType() const;
    bool QIsUnmuteType() const;
    unsigned short CalcCurrentAtten() const;
private:
    float fStartAtten;  // 0x4
    float fTargetAtten;  // 0x8
    float fElapsedMS;  // 0xc
    float fFadeEndMS;  // 0x10
    BSISoundCategoryUtils::FadeType eFadeType;  // 0x14
};

class CategoryFadeEntry : public BSIntrusiveRefCounted {
public:
    BSTHashMap<BSISoundCategoryUtils::FadeType, BSTSmartPointer<CategoryFadeDesc, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> Data;  // 0x8
};

class CategoryChangeCrossfade : public BSIntrusiveRefCounted {
public:
    CategoryChangeCrossfade(const BSISoundCategory *, const BSISoundCategory *, unsigned int);
    void AdvanceFade(unsigned __int64);
    bool QDone() const;
    unsigned short GetCurrentAttenuation();
private:
    const BSISoundCategory * pFromCat;  // 0x8
    const BSISoundCategory * pToCat;  // 0x10
    float fElapsedMS;  // 0x18
    float fFadeEndMS;  // 0x1c
};

class SyncedSeekInfo : public BSIntrusiveRefCounted {
public:
    SyncedSeekInfo(unsigned int);
    BSTArray<unsigned int, BSTArrayHeapAllocator> WaitingSoundsA;  // 0x8
};

class FadeMessageInterface {
    FadeMessageInterface(const `anonymous-namespace'::FadeMessageInterface &);
public:
    FadeMessageInterface(BSSoundMessage &);
    bool QIsInitialized();
    void Initialize(unsigned __int64, unsigned short);
    unsigned short QTargetAttenuation();
    unsigned short QInitialAttenuation();
    unsigned __int64 QStartTime();
    unsigned __int64 QEndTime();
    bool QDone(unsigned __int64);
    SOUND_MSG QFollowupAction();
    unsigned short GetAttenuationAt(unsigned __int64);
private:
    `anonymous-namespace'::FadeMessageInterface & operator=(const `anonymous-namespace'::FadeMessageInterface &);
    static const unsigned int uiStartAttnIndex;
    static const unsigned int uiEndAttnIndex;
    static const unsigned int uiFollowupActionIndex;
    BSSoundMessage & rMsg;  // 0x0
};

struct PendingAudioIO {
    PendingAudioIO(unsigned __int64, unsigned int);
    unsigned __int64 uiHash;  // 0x0
    unsigned int uiSource;  // 0x8
    BSTSmallArray<BSGameSound *, 4> WaitingA;  // 0x10
};

class SourceInvalidator {
    SourceInvalidator(const `anonymous-namespace'::SourceInvalidator &);
public:
    SourceInvalidator(unsigned int, const BSISoundDescriptor *);
    BSContainer::ForEachResult operator()(const unsigned int &, BSGameSound *);
private:
    `anonymous-namespace'::SourceInvalidator & operator=(const `anonymous-namespace'::SourceInvalidator &);
    const BSISoundDescriptor * pDescriptor;  // 0x0
    const unsigned int uiSource;  // 0x8
};

struct SndCallbackEntry {
    SndCallbackEntry();
    SndCallbackEntry(void (*)(void *, bool), void *);
    void Call(bool);
    void (*pfnCallback)(void *, bool);  // 0x0
    void * pContext;  // 0x8
};

}  // namespace `anonymous-namespace'

class AudioLoadForPlaybackTask : public `anonymous-namespace'::AudioLoadTask {
public:
    AudioLoadForPlaybackTask(BSGameSound * apSound);
    virtual void Run();
    virtual void Cancel(BS_TASK_STATE, void *);
};

class AudioLoadToCacheTask : public `anonymous-namespace'::AudioLoadTask {
public:
    AudioLoadToCacheTask(BSGameSound * apSound);
    virtual void Run();
    virtual void Cancel(BS_TASK_STATE, void *);
};

class BSAudioManagerThread : public BSThread {
public:
    BSAudioManagerThread();
    virtual ~BSAudioManagerThread();
    virtual unsigned int ThreadProc();
    void WaitSuspended();
    void Suspend();
    bool IsSuspended() const;
    void Resume();
    void Exited();
    void SetExiting();
    void SetSleepTime(unsigned int auiNewSleepTime);
    unsigned int GetSleepTime() const;
private:
    BSSemaphore SuspendSema;  // 0x50
    BSSemaphore SuspendedSema;  // 0x58
    bool bExit;  // 0x60
    bool bSuspended;  // 0x61
    unsigned int iSleepTime;  // 0x64
};
