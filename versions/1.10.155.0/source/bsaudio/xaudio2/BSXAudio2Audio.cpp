#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include <xaudio2.h>
#include <xaudio2fx.h>
#include "BSScrapArray.h"
#include <windows.h>
#include <math.h>
#include <xapobase.h>
#include <xapo.h>
#include "hkPlanarPrelude.h"

// @f4 0x141af1260
// BSXAudio2Audio::GetSystemName   bsxaudio2audio.cpp:775
namespace f4m_141af1270 {
extern char DAT_145b0d6b0;

class BGSProcedureRangeExecState
{
public:
    const void* BSXAudio2Audio_GetSystemName() const;
};

const void* BGSProcedureRangeExecState::BSXAudio2Audio_GetSystemName() const
{
    return &DAT_145b0d6b0;
}
}   // namespace f4m_141af1270

// @f4 0x141af1270
// BSXAudio2Audio::BSXAudio2Audio   bsxaudio2audio.cpp:795
namespace f4m_141af1280 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};
extern void* DAT_142e09978[];
void BSAudio_ctor(Object* apThis);

Object* BSXAudio2Audio_ctor(Object* apThis)
{
	BSAudio_ctor(apThis);
	apThis->pVtable = DAT_142e09978;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141af1280

// @f4 0x141af12b0
// BSXAudio2Audio::~BSXAudio2Audio   bsxaudio2audio.cpp:801
namespace f4m_141af12c0 {
extern "C" void* DAT_142e09978;
extern "C" void BSXAudio2GameSound_ClearDefaultOutputMatrices();
extern "C" void BSAudio_dtor(void* self);

struct BSXAudio2Audio_141af12c0 {
    void* vtable;
    void* unk08;
};

extern "C" void BSXAudio2Audio_dtor(BSXAudio2Audio_141af12c0* self)
{
    self->vtable = &DAT_142e09978;
    void* p = self->unk08;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
    }
    self->unk08 = nullptr;
    BSXAudio2GameSound_ClearDefaultOutputMatrices();
    BSAudio_dtor(self);
}
}   // namespace f4m_141af12c0

// @f4 0x141af1300
// BSXAudio2Audio::QMasteringVoice   bsxaudio2audio.cpp:812
namespace f4m_141af1310 {
struct IXAudio2MasteringVoice;

class MasteringDevice {
public:
    IXAudio2MasteringVoice* GetVoice() const {
        return *reinterpret_cast<IXAudio2MasteringVoice* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};

extern "C" MasteringDevice* DAT_145b0d6c0;
extern "C" MasteringDevice* DAT_145b0d6c8;

class BSXAudio2Audio {
public:
    IXAudio2MasteringVoice* QMasteringVoice(bool useAlternate) const;
};

// src: PC_PDB_2019 0x141af1310
IXAudio2MasteringVoice* BSXAudio2Audio::QMasteringVoice(bool useAlternate) const {
    MasteringDevice* const& selected = useAlternate && DAT_145b0d6c8 ? DAT_145b0d6c8 : DAT_145b0d6c0;
    return selected->GetVoice();
}
}   // namespace f4m_141af1310

// @f4 0x141af1330
// BSXAudio2Audio::QChannelMask   bsxaudio2audio.cpp:819
namespace f4m_141af1340 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

// src: reasoned; the global audio object channel mask. Name unknown.
unsigned int BSXAudio2Audio_QChannelMask()
{
    return DAT_145b0d6c0->channelMask;
}
}   // namespace f4m_141af1340

// @f4 0x141af1350
// BSXAudio2Audio::QXAudio2InstancePtr   bsxaudio2audio.cpp:909
namespace f4m_141af1360 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

// src: reasoned; the global audio object device pointer, or null without one. Name unknown.
void* BSXAudio2Audio_QXAudio2InstancePtr()
{
    Audio_145b0d6c0* audio = DAT_145b0d6c0;
    return audio ? audio->device : 0;
}
}   // namespace f4m_141af1360

// @f4 0x141af1370
// BSXAudio2Audio::GetCompatableSourceVoice   bsxaudio2audio.cpp:922
namespace f4m_141af1380 {
struct Manager_141af1380;
extern Manager_141af1380* DAT_145b0d6c0; // default manager
extern Manager_141af1380* DAT_145b0d6c8; // alternate manager

void BSXAudio2Graph_GetCompatableSourceVoice(Manager_141af1380* manager, void* a, void* b, void* c, bool d, bool e);

struct Object_141af1380
{
    void BSXAudio2Audio_GetCompatableSourceVoice(void* a, void* b, void* c, bool d, bool e, bool useAlternate);
};

// Forwards to the alternate manager when asked and present, otherwise to the default one.
void Object_141af1380::BSXAudio2Audio_GetCompatableSourceVoice(void* a, void* b, void* c, bool d, bool e, bool useAlternate)
{
    Manager_141af1380** manager = useAlternate && DAT_145b0d6c8 ? &DAT_145b0d6c8 : &DAT_145b0d6c0;
    BSXAudio2Graph_GetCompatableSourceVoice(*manager, a, b, c, d, e);
}
}   // namespace f4m_141af1380

// @f4 0x141af1410
// BSXAudio2Audio::PatchVoiceToReverbIndex   bsxaudio2audio.cpp:935
namespace f4m_141af1420 {
extern void* DAT_145b0d6c0;
extern void* DAT_145b0d6c8;

void BSXAudio2Graph_PatchVoiceToReverbIndex(void* object, uint64_t source, uint64_t count, uint64_t index, uint8_t value);

void BSXAudio2Audio_PatchVoiceToReverbIndex(void* object, uint64_t source, uint64_t count, uint64_t index, uint8_t value, uint64_t data, uint8_t flag)
{
    void** target;
    if (flag != 0 && DAT_145b0d6c8 != 0)
        target = &DAT_145b0d6c8;
    else
        target = &DAT_145b0d6c0;
    BSXAudio2Graph_PatchVoiceToReverbIndex(*target, source, count, index, value);
}
}   // namespace f4m_141af1420

// @f4 0x141af1450
// BSXAudio2Audio::SetReverbSendOnVoice   bsxaudio2audio.cpp:947
namespace f4m_141af1460 {
extern void* DAT_145b0d6c8;
extern void* DAT_145b0d6c0;

void BSXAudio2Graph_SetReverbSendOnVoice(void* target, void* a, void* b, void* c, uint8_t flag);

void BSXAudio2Audio_SetReverbSendOnVoice(void* unused, void* a, void* b, void* c, uint8_t flag, bool useOverride)
{
    void** slot;
    if (useOverride && DAT_145b0d6c8)
        slot = &DAT_145b0d6c8;
    else
        slot = &DAT_145b0d6c0;
    BSXAudio2Graph_SetReverbSendOnVoice(*slot, a, b, c, flag);
}
}   // namespace f4m_141af1460

// @f4 0x141af1490
// BSXAudio2Audio::SetMonitorSendOnVoice   bsxaudio2audio.cpp:959
namespace f4m_141af14a0 {
extern void* DAT_145b0d6c0;
extern void* DAT_145b0d6c8;
void* BSXAudio2Graph_SetMonitorSendOnVoice(void* a, void* b, void* c, void* d);

void* BSXAudio2Audio_SetMonitorSendOnVoice(void* a, void* b, void* c, void* d, void* e, bool flag)
{
    void** slot;
    if (flag && DAT_145b0d6c8 != 0)
        slot = &DAT_145b0d6c8;
    else
        slot = &DAT_145b0d6c0;
    return BSXAudio2Graph_SetMonitorSendOnVoice(*slot, b, c, d);
}
}   // namespace f4m_141af14a0

// @f4 0x141af1810
// BSXAudio2Audio::ApplyReverbType   bsxaudio2audio.cpp:969
namespace f4m_141af1820 {
struct EffectDispatcher;
struct TimedEffect;
struct EffectManager;

extern EffectDispatcher* DAT_145b0d6c0;
extern EffectDispatcher* DAT_145b0d6c8;

void BSXAudio2Graph_ApplyReverbType(EffectDispatcher* dispatcher, uint8_t channel, const TimedEffect* effect, uint64_t duration);

void BSXAudio2Audio_ApplyReverbType(EffectManager*, uint8_t channel, const TimedEffect* effect, uint64_t duration)
{
    if (DAT_145b0d6c0)
        BSXAudio2Graph_ApplyReverbType(DAT_145b0d6c0, channel, effect, duration);

    if (DAT_145b0d6c8)
        BSXAudio2Graph_ApplyReverbType(DAT_145b0d6c0, channel, effect, duration);
}
}   // namespace f4m_141af1820

// @f4 0x141af1d10
// BSXAudio2Audio::GetReceiver   bsxaudio2audio.cpp:1067
namespace f4m_141af1d20 {
// BSSpinLock::Lock
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

// Holds a BSSpinLock for the lifetime of the scope (BSSpinLock::Unlock inlined in the destructor).
struct SpinLockGuard141af1d20 {
    explicit SpinLockGuard141af1d20(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    ~SpinLockGuard141af1d20()
    {
        uint32_t previous = lock->lockCount;
        uint32_t count = previous - 1;
        if (count == 0)
        {
            lock->owningThread = count;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, count, previous);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    BSSpinLock* lock;
};

// A sound entry: the sound and its data (the name lives at data + 0x34).
struct SoundEntry141af1d20 {
    char* data;
    void* sound;
};

// BSTSmallArray<SoundEntry, 8>.
struct SoundArray141af1d20 {
    uint32_t capacity;   // 00 (top bit: inline storage)
    char pad04[4];
    union {
        SoundEntry141af1d20* heap;           // 08
        SoundEntry141af1d20 local[8];
    };
    uint32_t size;       // 88

    SoundEntry141af1d20* Items() { return (capacity >> 31) ? local : heap; }
};

extern BSSpinLock DAT_145b0d6b8;
extern SoundArray141af1d20 DAT_143842870;
// The empty name.
extern const char* BSAudioMonitor_Receiver_NoMonitor;

struct SoundName141af1d20 {
    explicit SoundName141af1d20(const char* text) : text(text) {}
    const char* text;
};

// Stand-in for BSXAudio2Audio.
struct Audio141af1d20 {
    SoundName141af1d20 BSXAudio2Audio_GetReceiver(uint32_t id);
};

// src: RTTI - BSXAudio2Audio, virtual function slot 11: the name of sound `id` (empty when unknown).
SoundName141af1d20 Audio141af1d20::BSXAudio2Audio_GetReceiver(uint32_t id)
{
    SpinLockGuard141af1d20 guard(&DAT_145b0d6b8);
    if (id < DAT_143842870.size && DAT_143842870.Items()[id].data != NULL && DAT_143842870.Items()[id].sound != NULL)
    {
        return SoundName141af1d20(DAT_143842870.Items()[id].data + 0x34);
    }
    return SoundName141af1d20(BSAudioMonitor_Receiver_NoMonitor);
}
}   // namespace f4m_141af1d20

// @f4 0x141af1e10
// BSXAudio2Audio::SetSpeedOfSound   bsxaudio2audio.cpp:1078
namespace f4m_141af1e20 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

extern "C" __declspec(dllimport) long __stdcall X3DAudioInitialize(unsigned int speakerChannelMask, float speedOfSound, unsigned char* instance);

// src: reasoned layout: the X3DAudio instance handle at +0x18
struct Listener_141af1e20 {
    char unk00[0x18];
    unsigned char handle[20];  // 18
};

// src: XAudio2 import (X3DAudioInitialize); initializes the 3D audio handle for the global channel mask. Name unknown.
long BSXAudio2Audio_SetSpeedOfSound(Listener_141af1e20* listener, float speedOfSound)
{
    return X3DAudioInitialize(DAT_145b0d6c0->channelMask, speedOfSound, listener->handle);
}
}   // namespace f4m_141af1e20

// @f4 0x141af1e30
// BSXAudio2Audio::GetDeviceInfo   bsxaudio2audio.cpp:1086
namespace f4m_141af1e40 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

void BSXAudio2Graph_GetDeviceInfo(Audio_145b0d6c0* audio);

// src: reasoned; BSXAudio2Graph_GetDeviceInfo on the global audio object when there is one. Name unknown.
void BSXAudio2Audio_GetDeviceInfo()
{
    Audio_145b0d6c0* audio = DAT_145b0d6c0;
    if (audio) {
        BSXAudio2Graph_GetDeviceInfo(audio);
    }
}
}   // namespace f4m_141af1e40

// @f4 0x141af1f80
// BSXAudio2Audio::KillSDM   bsxaudio2audio.cpp:787
namespace f4m_141af1f90 {
class Object_145b0d6a0 {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

extern Object_145b0d6a0* registerBSXAudio2Audio;

void BSXAudio2DataSrc_KillSDM();

// src: reasoned; BSXAudio2DataSrc_KillSDM, then deletes the global object and clears it. Name unknown.
void BSXAudio2Audio_KillSDM()
{
    BSXAudio2DataSrc_KillSDM();
    if (registerBSXAudio2Audio) {
        registerBSXAudio2Audio->DeletingDestructor(1);
    }
    registerBSXAudio2Audio = 0;
}
}   // namespace f4m_141af1f90

// @f4 0x141af1fd0
// `anonymous namespace'::CreateGraphs   bsxaudio2audio.cpp:757
namespace f4m_141af1fe0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

struct AudioEngine_141af1fe0
{
    char pad000[0x131];
    bool ready;     // 0x131
    char pad132[6];

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

AudioEngine_141af1fe0* BSXAudio2Graph_ctor(void* self, int arg) throw();
void BSXAudio2Graph_scalar_deleting_destructor(AudioEngine_141af1fe0*, unsigned) throw();

extern AudioEngine_141af1fe0* DAT_145b0d6c0;
extern AudioEngine_141af1fe0* DAT_145b0d6c8;

static void Reset(AudioEngine_141af1fe0*& slot, AudioEngine_141af1fe0* value) throw()
{
    if (value != slot)
    {
        AudioEngine_141af1fe0* old = slot;
        slot = value;
        if (old)
            BSXAudio2Graph_scalar_deleting_destructor(old, 1);
    }
}

bool CreateGraphs_f() throw()
{
    void* memory = AudioEngine_141af1fe0::operator new(0x138);
    AudioEngine_141af1fe0* created = memory ? BSXAudio2Graph_ctor(memory, 0) : 0;
    Reset(DAT_145b0d6c0, created);
    return DAT_145b0d6c0 && DAT_145b0d6c0->ready && (!DAT_145b0d6c8 || DAT_145b0d6c8->ready);
}
}   // namespace f4m_141af1fe0

// @f4 0x141af2130
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::ForEach<`anonymous namespace'::MonitorReleaser>   bstarray.h:676
namespace f4m_141af2140 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<Size>: local storage while bit 31 of the first word is set)
template <unsigned int Size>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiFlags & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiFlags;    // 0x00
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[Size];
    };                       // 0x08
};

// src: modding community (BSTArray over an allocator; the element count follows the allocator)
template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiSize); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);

    unsigned int uiSize;
};

// src: XAudio2 (IXAudio2Voice: DestroyVoice is slot 18)
class IXAudio2Voice
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void DestroyVoice();
};

// src: PC_PDB_2019 (the monitor's effect object: its destructor is slot 14)
class XAudio2MonitorEffect
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual ~XAudio2MonitorEffect();
};

namespace
{
    // src: PC_PDB_2019 (anonymous XAudio2Monitor: an effect and the voice it watches)
    struct XAudio2Monitor
    {
        XAudio2MonitorEffect* pEffect;   // 0x00
        IXAudio2Voice* pVoice;           // 0x08
    };

    // Destroys each monitor's voice and deletes its effect.
    // src: PC_PDB_2019 (anonymous MonitorReleaser)
    struct MonitorReleaser
    {
        BSContainer::ForEachResult operator()(XAudio2Monitor& arMonitor)
        {
            if (arMonitor.pVoice)
                arMonitor.pVoice->DestroyVoice();
            delete arMonitor.pEffect;
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x141af2140
template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor& functor)
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128> >::ForEach<MonitorReleaser>(MonitorReleaser& functor);
}   // namespace f4m_141af2140

// @f4 0x141af21d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:438
namespace f4m_141af21e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141af21e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141af21e0* m_next;     // 10

	ScatterEntry_141af21e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141af21e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141af21e0* a_entry, ScatterEntry_141af21e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141af21e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141af21e0* m_eolPtr;   // 10

	ScatterEntry_141af21e0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_141af21e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141af21e0* Find(ScatterEntry_141af21e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141af21e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_141af21e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141af21e0::BSTScatterTableKernel_SetAt(ScatterEntry_141af21e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141af21e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141af21e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141af21e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141af21e0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141af21e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141af21e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141af21e0), entry, sizeof(ScatterEntry_141af21e0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141af21e0

// @f4 0x141af2340
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,   bstscattertable.h:1058
namespace f4m_141af2350 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash(void* self);
}

struct EntryOwner_141af2350
{
    char pad_0[0xd8];
    void* entryList_d8;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_141af2350(EntryOwner_141af2350* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt(self, self->entryList_d8, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->entryList_d8, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_141af2350

// @f4 0x141af23e0
// AutoRegisterCreator<BSXAudio2Audio,BSTCreateFactoryManager<BSFixedString,BSAudio,4> >::AutoRegisterCreator<BSXAudio2Audio,BSTCreateFactoryManager<BSFixedString,BSAudio,4> >   bstcreatefactory.h:124
namespace f4m_141af23f0 {
class BSAudio;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BSXAudio2Audio;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<BSAudio>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > : public BSTDerivedCreator<BSXAudio2Audio, BSAudio > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BSAudio>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > : public AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >(key)
{
}
}   // namespace f4m_141af23f0

// @f4 0x141af2430
// AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio,BSAudio>,BSTCreateFactoryManager<BSFixedString,BSAudio,4> >::AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio,BSAudio>,BSTCreateFactoryManager<   bstfactory.h:205
namespace f4m_141af2440 {
class BSAudio;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BSXAudio2Audio;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<BSAudio>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAudio>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141af2440

// @f4 0x141af2480
// BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>::BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>   bsscraparray.inl:23
namespace f4m_141af2490 {
struct InitializedOwner141af2490 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141af2490* BSScrapArray_ctor(InitializedOwner141af2490* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141af2490

// @f4 0x141af24b0
// BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>::BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141af24c0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141af24c0

// @f4 0x141af24e0
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:43
namespace f4m_141af24f0 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint32_t unk_field_17;
};

TargetObject* BSTArray_ctor_2(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x88);
    return self;
}
}   // namespace f4m_141af24f0

// @f4 0x141af2540
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<BSAudio> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<BSAudio> const *>   bstscattertable.h:1611
namespace f4m_141af2550 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141af2550

// @f4 0x141af2570
// BSTScatterTableEntry<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141af2580 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141af2580

// @f4 0x141af25b0
// BSTSmallArray<`anonymous namespace'::XAudio2Monitor,8>::BSTSmallArray<`anonymous namespace'::XAudio2Monitor,8>   bstsmallarray.inl:129
namespace f4m_141af25c0 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint32_t unk_field_17;
};

TargetObject* BSTSmallArray_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x88);
    return self;
}
}   // namespace f4m_141af25c0

// @f4 0x141af2600
// `anonymous namespace'::BSXAudio2Graph::BSXAudio2Graph   bsxaudio2audio.cpp:467
namespace f4m_141af2610 {
// The default reverb parameters of a graph entry (the I3DL2 default preset).
static const XAUDIO2FX_REVERB_I3DL2_PARAMETERS DefaultReverbParamsC = XAUDIO2FX_I3DL2_PRESET_DEFAULT;
enum XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER { AllProcessors = XAUDIO2_ANY_PROCESSOR };
long XAudio2Create(IXAudio2**, unsigned int, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER);

namespace
{
    // Entry and graph field names are inferred from audio setup and monitor use.
    struct ReverbEntry
    {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS startParams;
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        UINT64 startTime;
        UINT64 endTime;
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback
    {
    public:
        BSXAudio2Graph(bool aProtected);
        STDMETHOD_(void, OnProcessingPassStart)();
        STDMETHOD_(void, OnProcessingPassEnd)();
        STDMETHOD_(void, OnCriticalError)(HRESULT);
    private:
        IXAudio2* engine;
        IXAudio2MasteringVoice* masteringVoice;
        ReverbEntry entries[2];
        DWORD channelMask;
        UINT32 channels;
        bool callbacksRegistered;
        bool valid;
        bool monitorEnabled;
    };
}

bool BSXAudio2Graph_SetupMasteringVoice(BSXAudio2Graph*, bool);
bool BSXAudio2Graph_SetupReverb(BSXAudio2Graph*);

// src: PC_PDB_2019 0x141af2610
BSXAudio2Graph::BSXAudio2Graph(bool aProtected)
    : engine(NULL), masteringVoice(NULL)
{
    for (unsigned i = 0; i < _countof(entries); ++i)
    {
        entries[i].startParams = DefaultReverbParamsC;
        entries[i].targetParams = DefaultReverbParamsC;
        entries[i].effect = NULL;
        entries[i].voice = NULL;
        entries[i].startTime = 0;
        entries[i].endTime = 0;
    }

    channelMask = 0;
    channels = 0;
    callbacksRegistered = false;
    valid = false;
    monitorEnabled = !aProtected;

    valid = XAudio2Create(&engine, 0, AllProcessors) >= 0
        && BSXAudio2Graph_SetupMasteringVoice(this, aProtected) && BSXAudio2Graph_SetupReverb(this);
}
}   // namespace f4m_141af2610

// @f4 0x141af27b0
// `anonymous namespace'::MonitorAPO::MonitorAPO   bsxaudio2audio.cpp:121
namespace f4m_141af27c0 {
class MonitorAPO;
class AudioEffectRegistration;

struct MonitorAPOState {
    void* buffer;
    uint32_t sampleCount;
    float interval;
};

extern const void* const DAT_142e09a48[];
extern const AudioEffectRegistration MonitorRegC_f;
extern const float DAT_142c4b194;

void CXAPOBase_ctor(MonitorAPO* monitor, const AudioEffectRegistration* registration);

// src: RTTI (MonitorAPO dispatch table) and the setup of its monitoring state.
MonitorAPO* InitializeAudioMonitor(MonitorAPO* monitor, float interval)
{
    CXAPOBase_ctor(monitor, &MonitorRegC_f);
    unsigned char* storage = reinterpret_cast<unsigned char*>(monitor);
    const float minimumInterval = DAT_142c4b194;
    *reinterpret_cast<const void* const**>(storage) = DAT_142e09a48;

    MonitorAPOState* state = reinterpret_cast<MonitorAPOState*>(storage + 0x30);
    state->buffer = nullptr;
    state->sampleCount = 0;

    if (interval > minimumInterval) {
        state->interval = interval;
    } else {
        state->interval = minimumInterval;
    }
    return monitor;
}
}   // namespace f4m_141af27c0

// @f4 0x141af2810
// `anonymous namespace'::ReverbSendData::ReverbSendData   bsxaudio2audio.cpp:66
namespace f4m_141af2820 {
// XAudio2 2.7 (DirectX SDK June 2010) I3DL2 reverb parameters, xaudio2fx.h
#pragma pack(push, 1)
struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS {
    float WetDryMix;
    int Room;
    int RoomHF;
    float RoomRolloffFactor;
    float DecayTime;
    float DecayHFRatio;
    int Reflections;
    float ReflectionsDelay;
    int Reverb;
    float ReverbDelay;
    float Diffusion;
    float Density;
    float HFReference;
};
#pragma pack(pop)

namespace {

class ReverbSendData {
public:
    ReverbSendData();

    XAUDIO2FX_REVERB_I3DL2_PARAMETERS params[2];   // 0x00
    void* first;     // 0x68
    void* second;    // 0x70
    void* third;     // 0x78
    void* fourth;    // 0x80
};

// Both parameter sets start from the defaults.
// src: PC_PDB_2019 0x141af2820
ReverbSendData::ReverbSendData()
{
    // XAUDIO2FX_I3DL2_PRESET_DEFAULT
    static const XAUDIO2FX_REVERB_I3DL2_PARAMETERS defaults = { 100, -10000, 0, 0.0f, 1.00f, 0.50f, -10000, 0.020f, -10000, 0.040f, 100.0f, 100.0f, 5000.0f };
    for (int i = 0; i < 2; ++i) {
        params[i] = defaults;
    }
    first = 0;
    second = 0;
    third = 0;
    fourth = 0;
}

}  // namespace
}   // namespace f4m_141af2820

// @f4 0x141af28c0
// BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>::~BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>
namespace f4m_141af28d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141af28d0

// @f4 0x141af28f0
// BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>::~BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141af2900 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141af2900

// @f4 0x141af2920
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::~BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:155
namespace f4m_141af2930 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af2930 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af2930 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_141af2930 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141af2930::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141af2930

// @f4 0x141af2990
// BSTSmallArray<`anonymous namespace'::XAudio2Monitor,8>::~BSTSmallArray<`anonymous namespace'::XAudio2Monitor,8>
namespace f4m_141af29a0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af29a0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af29a0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141af29a0 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141af29a0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141af29a0

// @f4 0x141af2a00
// `anonymous namespace'::BSXAudio2Graph::~BSXAudio2Graph   bsxaudio2audio.cpp:477
namespace f4m_141af2a10 {
// The engine-callback interface the graph implements: the three slots of its
// vtable.  src: RTTI (??_7BSXAudio2Graph@?A0x10161111@@6B@ lists exactly these)
class IXAudio2EngineCallback {
public:
    virtual void OnProcessingPassStart() = 0;
    virtual void OnProcessingPassEnd() = 0;
    virtual void OnCriticalError(long error) = 0;
};

// The voice interface the graph destroys; DestroyVoice is its last slot.
// src: modding community (XAudio2)
class IXAudio2Voice {
public:
    virtual unsigned int GetVoiceDetails(void* details) = 0;
    virtual void SetOutputVoices(const void* sendList) = 0;
    virtual void SetEffectChain(const void* effectChain) = 0;
    virtual void EnableEffect(unsigned int effectIndex) = 0;
    virtual void DisableEffect(unsigned int effectIndex) = 0;
    virtual bool GetEffectState(unsigned int effectIndex) = 0;
    virtual void SetEffectParameters(unsigned int effectIndex, const void* parameters) = 0;
    virtual void GetEffectParameters(unsigned int effectIndex, void* parameters) = 0;
    virtual void SetFilterParameters(const void* parameters) = 0;
    virtual void GetFilterParameters(void* parameters) = 0;
    virtual void SetOutputFilterParameters(IXAudio2Voice* destination, const void* parameters) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice* destination, void* parameters) = 0;
    virtual void SetVolume(float volume) = 0;
    virtual float GetVolume() = 0;
    virtual void SetChannelVolumes(unsigned int channels, const float* volumes) = 0;
    virtual void GetChannelVolumes(unsigned int channels, float* volumes) = 0;
    virtual void SetOutputMatrix(IXAudio2Voice* destination, unsigned int sourceChannels, unsigned int destinationChannels, const float* levelMatrix) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice* destination, unsigned int sourceChannels, unsigned int destinationChannels, float* levelMatrix) = 0;
    virtual void DestroyVoice() = 0;
};

// The engine interface the graph drives: Initialize, the callback registration
// and COM reference counting.  src: modding community (XAudio2)
class IXAudio2 {
public:
    virtual long QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual unsigned int GetDeviceCount() = 0;
    virtual long GetDeviceDetails(unsigned int index, void* details) = 0;
    virtual long Initialize(unsigned int flags, unsigned int processor) = 0;
    virtual long RegisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
};

// One rendering-format block of the graph: thirteen 32-bit words, the last of
// which is the sample rate.  src: reasoned (layout the constructor fills)
struct AudioFormatDesc {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t sampleRate;
};

// One XAudio2 graph: the engine, its mastering voice and the rendering formats.
// src: RTTI (??_R0?AVBSXAudio2Graph@?A0x10161111@@@8)
class BSXAudio2Graph {
public:
    ~BSXAudio2Graph();

    void* vtable;                   // +0x00 ??_7BSXAudio2Graph@?A0x10161111@@6B@
    IXAudio2* engine;               // +0x08 the engine, driven through its own vtable
    IXAudio2Voice* masteringVoice;  // +0x10 destroyed before the engine is released
    AudioFormatDesc formatsA[2];    // +0x18
    void* unk80;                    // +0x80
    void* unk88;                    // +0x88
    void* unk90;                    // +0x90
    void* unk98;                    // +0x98
    AudioFormatDesc formatsB[2];    // +0xa0
    void* unk108;                   // +0x108
    void* unk110;                   // +0x110
    void* unk118;                   // +0x118
    void* unk120;                   // +0x120
    void* unk128;                   // +0x128
    bool callbacksRegistered;       // +0x130 the callbacks are still registered
    bool ready;                     // +0x131
    bool initialised;               // +0x132
};

// The graph's vtable, kept as data because the class is not re-created here.
extern char DAT_142e09ac8;

// Tears the graph down: destroys the mastering voice, unregisters the engine
// callbacks when they are still registered and releases the engine.
BSXAudio2Graph::~BSXAudio2Graph()
{
    vtable = &DAT_142e09ac8;

    if (masteringVoice) {
        masteringVoice->DestroyVoice();
        masteringVoice = 0;
    }

    if (engine) {
        if (callbacksRegistered)
            engine->UnregisterForCallbacks(reinterpret_cast<IXAudio2EngineCallback*>(this));
        engine->Release();
        engine = 0;
    }
}
}   // namespace f4m_141af2a10

// @f4 0x141af2a70
// BSTSmartPointer<`anonymous namespace'::BSXAudio2Graph,BSTSmartPointerAutoPtr>::operator=   bstsmartpointer.h:175
namespace f4m_141af2a80 {
void BSXAudio2Graph_scalar_deleting_destructor(void* object, unsigned int flags);

struct Owner_141af2a80 {
    void* object;  // 00
};

// src: reasoned; takes the new object and deletes the old one (BSXAudio2Graph_scalar_deleting_destructor with 1); returns the holder. Name unknown.
Owner_141af2a80* BSTSmartPointer_op_assign(Owner_141af2a80* owner, void* object)
{
    void* old = owner->object;
    if (object != old) {
        owner->object = object;
        if (old) {
            BSXAudio2Graph_scalar_deleting_destructor(old, 1);
        }
    }
    return owner;
}
}   // namespace f4m_141af2a80

// @f4 0x141af2b60
// `anonymous namespace'::MonitorReleaser::operator()   bsxaudio2audio.cpp:191
namespace f4m_141af2b70 {
struct VirtualObject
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
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(int value);
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
};

struct ObjectHolder
{
    VirtualObject* unknown000;
    VirtualObject* unknown008;
};

int MonitorReleaser_op_call(void* self, ObjectHolder* holder)
{
    if (holder->unknown008 != NULL)
        holder->unknown008->unknown090();
    if (holder->unknown000 != NULL)
        holder->unknown000->unknown070(1);
    return 1;
}
}   // namespace f4m_141af2b70

// @f4 0x141af2ba0
// AutoRegisterCreator<BSXAudio2Audio,BSTCreateFactoryManager<BSFixedString,BSAudio,4> >::`scalar deleting destructor'
namespace f4m_141af2bb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

class BSFixedString;

class BSXAudio2Audio;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public BSTDerivedCreator<BSXAudio2Audio, BSAudio> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSXAudio2Audio@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
struct AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2bb0

// @f4 0x141af2bf0
// AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio,BSAudio>,BSTCreateFactoryManager<BSFixedString,BSAudio,4> >::`scalar deleting destructor'
namespace f4m_141af2c00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

class BSFixedString;

class BSXAudio2Audio;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public BSTDerivedCreator<BSXAudio2Audio, BSAudio> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2c00

// @f4 0x141af2c40
// BSTDerivedCreator<BSXAudio2Audio,BSAudio>::`scalar deleting destructor'
namespace f4m_141af2c50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

class BSXAudio2Audio;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSXAudio2Audio, BSAudio>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSXAudio2Audio, BSAudio>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSXAudio2Audio, BSAudio>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2c50

// @f4 0x141af2c90
// IBSTCreator<BSAudio>::`scalar deleting destructor'
namespace f4m_141af2ca0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<BSAudio>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<BSAudio>* object, unsigned int flags)
{
    object->IBSTCreator<BSAudio>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2ca0

// @f4 0x141af2ce0
// BSXAudio2Audio::`scalar deleting destructor'
namespace f4m_141af2cf0 {
// BSXAudio2Audio::`scalar deleting destructor' // src: PDB 1.10.155

extern const unsigned char DAT_142e09978[];  // BSXAudio2Audio::`vftable' // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void __fastcall BSXAudio2GameSound_ClearDefaultOutputMatrices();                                  // BSXAudio2GameSound::ClearDefaultOutputMatrices // src: PDB 1.10.155
void __fastcall BSAudio_dtor(void* thisptr);                     // BSAudio::~BSAudio // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uinitFence);
void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);

struct BSAudioListener;  // src: PDB 1.10.155

struct BSAudioListenerVtbl  // src: PDB 1.10.155
{
    void (__fastcall* dtor)(BSAudioListener*, int);  // dtr_BSAudioListener // src: PDB 1.10.155
};

struct BSAudioListener  // src: PDB 1.10.155
{
    const BSAudioListenerVtbl* vftable;  // src: PDB 1.10.155
};

struct BSXAudio2Audio  // src: PDB 1.10.155
{
    const unsigned char* vftable;
    BSAudioListener* pListener;  // src: PDB 1.10.155
};

BSXAudio2Audio* __fastcall BSXAudio2Audio_scalar_deleting_destructor(BSXAudio2Audio* thisptr, int deallocate)
{
    thisptr->vftable = DAT_142e09978;
    BSAudioListener* pListener = thisptr->pListener;
    if (pListener != nullptr)
        pListener->vftable->dtor(pListener, 1);
    thisptr->pListener = nullptr;
    BSXAudio2GameSound_ClearDefaultOutputMatrices();
    BSAudio_dtor(thisptr);
    if (deallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisptr, 0);
    }
    return thisptr;
}
}   // namespace f4m_141af2cf0

// @f4 0x141af2d70
// `anonymous namespace'::BSXAudio2Graph::`scalar deleting destructor'
namespace f4m_141af2d80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
    uint8_t pad18[0x118];
    unsigned char m130; // +0x130
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf18(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e09ac8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSXAudio2Graph_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e09ac8;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf18(apArg2);
        apArg1->m10 = 0;
    }
    if (apArg1->m8 != 0)
    {
        if (apArg1->m130 != 0)
        {
            apArg1->m8->vf7(apArg1);
        }
        apArg1->m8->vf2();
        apArg1->m8 = 0;
    }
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
}   // namespace f4m_141af2d80

// @f4 0x141af2e20
// `anonymous namespace'::MonitorAPO::`scalar deleting destructor'
namespace f4m_141af2e30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CXAPOBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MonitorAPO_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CXAPOBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_141af2e30

// @f4 0x141af2e90
// BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141af2ea0 {
struct IXAudio2Voice;

#pragma pack(push, 1)
struct XAUDIO2_SEND_DESCRIPTOR
{
    uint32_t Flags;
    IXAudio2Voice* pOutputVoice;
};
#pragma pack(pop)

class BSScrapArrayAllocator
{
public:
    void* heap;
    XAUDIO2_SEND_DESCRIPTOR* data;
    uint32_t capacity;
};

class ScrapArray_141af2ea0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;

    uint32_t Add(const XAUDIO2_SEND_DESCRIPTOR& aValue);
};

uint32_t ScrapArray_141af2ea0::Add(const XAUDIO2_SEND_DESCRIPTOR& aValue)
{
    uint32_t capacity = this->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(XAUDIO2_SEND_DESCRIPTOR));
    if (index != 0xffffffff)
        new (data + index) XAUDIO2_SEND_DESCRIPTOR(aValue);
    return index;
}
}   // namespace f4m_141af2ea0

// @f4 0x141af2f00
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::Add   bstarray.inl:584
namespace f4m_141af2f10 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element_141af2f10
{
    uint64_t a;
    uint64_t b;
};

struct ElementArray_141af2f10 : public BSTSmallArrayHeapAllocator<0x80>
{
    BSTArrayBase base;          // 0x88

    uint32_t BSTArray_Add(const Element_141af2f10* source);
};

uint32_t ElementArray_141af2f10::BSTArray_Add(const Element_141af2f10* source)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(Element_141af2f10));
    if (index != 0xFFFFFFFF)
    {
        Element_141af2f10* element = &((Element_141af2f10*)GetData())[index];
        if (element)
        {
            element->a = source->a;
            element->b = source->b;
        }
    }
    return index;
}
}   // namespace f4m_141af2f10

// @f4 0x141af2f90
// CXAPOBase::AddRef   xapobase.h:179
namespace f4m_141af2fa0 {
// src: reasoned layout: a reference count at +0x2c
struct Counted_141af2fa0 {
    char unk00[0x2c];
    volatile long refCount;  // 2c
};

// src: reasoned; atomically increments the reference count and returns the new value. Name unknown.
long CXAPOBase_AddRef(Counted_141af2fa0* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141af2fa0

// @f4 0x141af2fa0
// BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141af2fb0 {
struct XAUDIO2_SEND_DESCRIPTOR;  // XAUDIO2_SEND_DESCRIPTOR
class ScrapHeap;

// BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>
struct XAUDIO2_SEND_DESCRIPTORArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t XAUDIO2_SEND_DESCRIPTORArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(XAUDIO2_SEND_DESCRIPTOR) */);
}
}   // namespace f4m_141af2fb0

// @f4 0x141af2fe0
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::AddUninitialized   bstarray.inl:731
namespace f4m_141af2ff0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_141af2ff0

// @f4 0x141af3030
// `anonymous namespace'::BSXAudio2Graph::ApplyReverbType   bsxaudio2audio.cpp:593
namespace f4m_141af3040 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

struct Provider {
    virtual int Get00();
    virtual int Get08();
    virtual float Get10();
    virtual float Get18();
    virtual int Get20();
    virtual float Get28();
    virtual int Get30();
    virtual float Get38();
    virtual float Get40();
    virtual float Get48();
    virtual float Get50();
};

struct Channel {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    float level;
    int32_t valueA;
    int32_t valueB;
    uint32_t zero;
    float valueC;
    float valueD;
    int32_t valueE;
    float valueF;
    int32_t valueG;
    float valueH;
    float valueJ;
    float valueI;
    float valueK;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t startTick;
    uint64_t endTick;
};

struct ChannelSet {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Channel channels[2];

    void BSXAudio2Graph_ApplyReverbType(uint8_t index, Provider* source, uint64_t duration);
};

void ChannelSet::BSXAudio2Graph_ApplyReverbType(uint8_t index, Provider* source, uint64_t duration)
{
    if (!source)
        return;
    if (index >= 2)
        return;
    Channel* c = &channels[index];
    uint64_t now = GetTickCount64();
    c->level = 100.0f;
    c->startTick = now;
    c->zero = 0;
    c->endTick = now + duration;
    c->valueA = source->Get00();
    c->valueB = source->Get08();
    c->valueC = source->Get10();
    c->valueD = source->Get18();
    c->valueE = source->Get20();
    c->valueF = source->Get28();
    c->valueG = source->Get30();
    c->valueH = source->Get38();
    c->valueI = source->Get48();
    c->valueJ = source->Get40();
    c->valueK = source->Get50();
}
}   // namespace f4m_141af3040

// @f4 0x141af33f0
// CXAPOBase::CalcInputFrames   xapobase.h:234
namespace f4m_141af3400 {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int CXAPOBase_CalcInputFrames(int value);
};

}

// Hands back the value it was given.
int MonitorAPO::CXAPOBase_CalcInputFrames(int value)
{
    return value;
}
}   // namespace f4m_141af3400

// @f4 0x141af3400
// CXAPOBase::CalcOutputFrames   xapobase.h:238
namespace f4m_141af3410 {
// Returns the second argument unchanged.
int CXAPOBase_CalcOutputFrames(int, int value) { return value; }
}   // namespace f4m_141af3410

// @f4 0x141af3410
// BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141af3420 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141af3420

// @f4 0x141af3440
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::Clear   bstarray.inl:1188
namespace f4m_141af3450 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af3450 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

struct SmallArray_141af3450 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_141af3450 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141af3450::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141af3450

// @f4 0x141af34a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:209
namespace f4m_141af34b0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141af34b0

// @f4 0x141af34f0
// BSTDerivedCreator<BSXAudio2Audio,BSAudio>::Create   bstcreatefactory.h:110
namespace f4m_141af3500 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e09978[];
void MemoryManager_UpdateInitState(void*, void*);
void BSAudio_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	BSAudio_ctor(r1);
	r1->pVtable = DAT_142e09978;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141af3500

// @f4 0x141af3560
// `anonymous namespace'::BSXAudio2Graph::CreateMonitorSubmix   bsxaudio2audio.cpp:509
namespace f4m_141af3570 {
struct Handler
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
    virtual int32_t unknown048(uint64_t first, uint64_t second, uint64_t third, uint32_t fourth, uint32_t fifth, uint64_t sixth, uint64_t seventh);
};

struct Source
{
    uint8_t unknown000[8];
    Handler* handler;
};

bool BSXAudio2Graph_CreateMonitorSubmix(Source* source, uint64_t first, uint64_t second, uint64_t third, uint64_t value)
{
    Handler* target = source->handler;
    return target->unknown048(first, second, third, 0, 0xffffffff, 0, value) >= 0;
}
}   // namespace f4m_141af3570

// @f4 0x141af35a0
// BSTDerivedCreator<BSXAudio2Audio,BSAudio>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSAudio_DESTRUCTOR_DECLARED")
namespace f4m_141af35b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAudio_DESTRUCTOR_DECLARED
#define BSAudio_DESTRUCTOR_DECLARED
class BSAudio {
public:
    virtual ~BSAudio();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSAudio* product)
{
    delete product;
}
}   // namespace f4m_141af35b0
#pragma pop_macro("BSAudio_DESTRUCTOR_DECLARED")

// @f4 0x141af35c0
// BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141af35d0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141af35d0

// @f4 0x141af35d0
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::DestructItems   bstarray.inl:1452
namespace f4m_141af35e0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141af35e0

// @f4 0x141af3830
// `anonymous namespace'::BSXAudio2Graph::GetDeviceInfo   bsxaudio2audio.cpp:659
namespace f4m_141af3840 {
extern const char DAT_142c4bb83[];
extern const char DAT_142e09ae0[];
extern const char DAT_142e09b48[];

void BSStringT_Set(void* output, const char* text, uint32_t flags);
void BSStringT_op_add(void* output, const char* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct DeviceData_141af3840
{
    char name[0x200];                      
    union {
        uint32_t flags;                    
        uint8_t flagBits;                  
    };                                     
    uint8_t unk204[2];                     
    uint16_t unk206;                       
    uint32_t unk208;                       
    uint8_t unk20c[6];                     
    uint16_t unk212;                       
    uint8_t unk214[4];                     
    uint32_t unk218;                       
    uint8_t unk21c[0x10];                  
};

struct DeviceInfo_141af3840
{
    uint16_t unk00;                        
    uint8_t unk02[0x1fe];                  
    DeviceData_141af3840 data;             
};

struct DeviceList_141af3840
{
    virtual void unk00() = 0;              
    virtual void unk08() = 0;              
    virtual void unk10() = 0;              
    virtual void unk18(uint32_t* count) = 0;                                  
    virtual void unk20(uint32_t index, DeviceInfo_141af3840* info) = 0;        
};

struct Context_141af3840
{
    void* unk00;                           
    DeviceList_141af3840* devices;         
};

void BSXAudio2Graph_GetDeviceInfo(Context_141af3840* context, void* output)
{
    BSStringT_Set(output, DAT_142c4bb83, 0);

    DeviceInfo_141af3840 info;
    char buffer[0x400];
    int selected = -1;
    uint32_t count = 0;
    context->devices->unk18(&count);

    for (uint32_t index = 0; index < count; ++index)
    {
        info.unk00 = 0;
        memset(info.unk02, 0, sizeof(info.unk02));
        memset(&info.data, 0, sizeof(info.data));

        context->devices->unk20(index, &info);

        if (selected == -1 && (info.data.flagBits & 8))
            selected = (int)index;

        FormatTextBuffer(buffer, 0x400, DAT_142e09ae0, index, info.data.name,
                         info.data.unk206, info.data.unk218, info.data.unk208,
                         info.data.unk212, info.data.flags);
        BSStringT_op_add(output, buffer);
    }

    if (selected == -1)
        selected = 0;

    FormatTextBuffer(buffer, 0x400, DAT_142e09b48, selected);
    BSStringT_op_add(output, buffer);
}
}   // namespace f4m_141af3840

// @f4 0x141af39d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:236
namespace f4m_141af39e0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorBSAudioEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorBSAudioEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<BSAudio>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorBSAudioEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorBSAudioEntry* GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorBSAudioEntry* BSFixedStringIBSTCreatorBSAudioEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries)
{
    BSFixedStringIBSTCreatorBSAudioEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141af39e0

// @f4 0x141af3b10
// CXAPOBase::Initialize   xapobase.h:212
namespace f4m_141af3b20 {
class BSCXAPOWrapper;

int CXAPOBase_Initialize(const BSCXAPOWrapper*)
{
    return 0;
}
}   // namespace f4m_141af3b20

// @f4 0x141af3b20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:701
namespace f4m_141af3b30 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_141af3b30

// @f4 0x141af3b40
// `anonymous namespace'::MonitorAPO::LockForProcess   bsxaudio2audio.cpp:161
namespace f4m_141af3b50 {
// src: PC_PDB_2019 0x141af3b50  (`anonymous namespace'::MonitorAPO::LockForProcess)
long MonitorAPO_LockForProcess(CXAPOBase* pThis, unsigned int auiInputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
                   unsigned int auiOutputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
{
    if (auiInputParamCount && apInputParams)
    {
        float ratio = 1.0f;
        const WAVEFORMATEX* pFormat = apInputParams[0].pFormat;
        *(unsigned int*)((char*)pThis + 0x30) = pFormat->nChannels;
        ratio /= (float)apInputParams[0].pFormat->nSamplesPerSec * *(float*)((char*)pThis + 0x3c);
        float r = powf(0.5f, ratio);
        *(float*)((char*)pThis + 0x38) = powf(r, (float)apInputParams[0].MaxFrameCount);
    }
    else
    {
        *(unsigned int*)((char*)pThis + 0x30) = 0;
        *(unsigned int*)((char*)pThis + 0x38) = 0;
    }
    // Qualified member call suppresses virtual dispatch -> direct tail call to
    // the decorated CXAPOBase::LockForProcess symbol, as in the original.
    return pThis->CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
}
}   // namespace f4m_141af3b50

// @f4 0x141af3bf0
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::MoveItems   bstarray.inl:1478
namespace f4m_141af3c00 {
// Stand-in for the container this move request runs on.  src: layout from the call site —
// a flag dword, an 8-byte item-buffer slot, and the BSTArrayBase part at +0x88.
struct ItemContainer {
    unsigned int flags;        // bit 31 set: use the buffer slot's address as-is
    unsigned int pad04;
    void* items;               // inline buffer start; read as a block pointer when bit 31 is clear
    unsigned char pad10[0x78];
    BSTArrayBase base;         // +0x88: the part that receives the MoveItems call
};

// Forwards a move request to the container's base part: the item buffer (its address, or the
// block pointer stored in the slot when flag bit 31 is clear) plus a fixed 16-byte item size.
void BSTArray_MoveItems(ItemContainer* container, unsigned int destIndex, unsigned int srcIndex, unsigned int count)
{
    void* items;
    if ((container->flags & 0x80000000u) != 0) {
        items = &container->items;
    } else {
        items = container->items;
    }
    container->base.MoveItems(items, destIndex, srcIndex, count, 0x10);
}
}   // namespace f4m_141af3c00

// @f4 0x141af3c30
// `anonymous namespace'::BSXAudio2Graph::OnCriticalError   bsxaudio2audio.cpp:747
namespace f4m_141af3c40 {
// Does nothing (an empty override or callback).
void BSXAudio2Graph_OnCriticalError()
{
}
}   // namespace f4m_141af3c40

// @f4 0x141af3c40
// `anonymous namespace'::BSXAudio2Graph::OnProcessingPassEnd   bsxaudio2audio.cpp:702
namespace f4m_141af3c50 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

struct I3DL2Reverb {
  float wetDryMix;
  int room, roomHF;
  float roomRolloffFactor, decayTime, decayHFRatio;
  int reflections;
  float reflectionsDelay;
  int reverb;
  float reverbDelay, diffusion, density, hfReference;
};
struct NativeReverb {
  float wetDryMix;
  unsigned reflectionsDelay;
  unsigned char reverbDelay, rearDelay, positionLeft, positionRight;
  unsigned char positionMatrixLeft, positionMatrixRight, earlyDiffusion,
      lateDiffusion;
  unsigned char lowEQGain, lowEQCutoff, highEQGain, highEQCutoff;
  float roomFilterFrequency, roomFilterMain, roomFilterHF;
  float reflectionsGain, reverbGain, decayTime, density, roomSize;
};
extern void ReverbConvertI3DL2ToNative_f(const I3DL2Reverb *, NativeReverb *);
struct AudioVoice;
struct VoiceMethods {
  void *voiceMethods[6];
  long (*setEffectParameters)(AudioVoice *, unsigned, const void *, unsigned,
                              unsigned);
};
struct AudioVoice {
  VoiceMethods *methods;
};
template <class T> static inline T mix(T start, T end, float t) {
  float a = float(start);
  float b = float(end);
  return static_cast<T>(a + (b - a) * t);
}
struct ReverbTransition {
  I3DL2Reverb start, target;
  void *effect;
  AudioVoice *voice;
  unsigned __int64 startTime, endTime;
};
struct BSXAudio2Graph {
  char graphState[0x18];
  ReverbTransition reverbs[2];
  void UpdateReverb();
};
// src: BSXAudio2Graph virtual slot and its two reverb transitions
void BSXAudio2Graph::UpdateReverb() {
  for (ReverbTransition &reverb : reverbs) {
    if (!reverb.voice || reverb.endTime <= 0)
      continue;
    unsigned __int64 now = GetTickCount64();
    I3DL2Reverb blend;
    NativeReverb native;
    if (now < reverb.endTime) {
      float t = float(now - reverb.startTime) /
                float(reverb.endTime - reverb.startTime);

      blend.wetDryMix = 100.0f;
      blend.room = mix(reverb.start.room, reverb.target.room, t);
      blend.roomHF = mix(reverb.start.roomHF, reverb.target.roomHF, t);
      blend.roomRolloffFactor = 0.0f;
      blend.decayTime = mix(reverb.start.decayTime, reverb.target.decayTime, t);
      blend.decayHFRatio =
          mix(reverb.start.decayHFRatio, reverb.target.decayHFRatio, t);
      blend.reflections =
          mix(reverb.start.reflections, reverb.target.reflections, t);
      blend.reflectionsDelay =
          mix(reverb.start.reflectionsDelay, reverb.target.reflectionsDelay, t);
      blend.reverb = mix(reverb.start.reverb, reverb.target.reverb, t);
      blend.reverbDelay =
          mix(reverb.start.reverbDelay, reverb.target.reverbDelay, t);
      blend.diffusion = mix(reverb.start.diffusion, reverb.target.diffusion, t);
      blend.density = mix(reverb.start.density, reverb.target.density, t);
      blend.hfReference =
          mix(reverb.start.hfReference, reverb.target.hfReference, t);
      ReverbConvertI3DL2ToNative_f(&blend, &native);
    } else {
      reverb.startTime = reverb.endTime = 0;
      memcpy_s(&reverb.start, sizeof(reverb.start), &reverb.target,
               sizeof(reverb.target));
      ReverbConvertI3DL2ToNative_f(&reverb.start, &native);
    }

    reverb.voice->methods->setEffectParameters(reverb.voice, 0, &native,
                                               sizeof(native), 0);
  }
}
}   // namespace f4m_141af3c50

// @f4 0x141af3eb0
// `anonymous namespace'::BSXAudio2Graph::OnProcessingPassStart   bsxaudio2audio.cpp:746
namespace f4m_141af3ec0 {
// Does nothing (an empty override or callback).
void BSXAudio2Graph_OnProcessingPassStart()
{
}
}   // namespace f4m_141af3ec0

// @f4 0x141af41e0
// `anonymous namespace'::BSXAudio2Graph::QChannelMask   bsxaudio2audio.cpp:495
namespace f4m_141af41f0 {
struct Obj {
    char m_pad[0x128];
    int m_value;
};

int BSXAudio2Graph_QChannelMask(Obj* self) { return self->m_value; }
}   // namespace f4m_141af41f0

// @f4 0x141af41f0
// BSAudioMonitor::Request::QID   bsaudio.h:70
namespace f4m_141af4200 {
struct UnkObject {
    uint32_t unk00;
    uint16_t unk04;
};

unsigned int BSAudioMonitor_Request_QID(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_141af4200

// @f4 0x141af4200
// `anonymous namespace'::BSXAudio2Graph::QMasteringVoice   bsxaudio2audio.cpp:494
namespace f4m_141af4210 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSXAudio2Graph_QMasteringVoice(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141af4210

// @f4 0x141af4210
// `anonymous namespace'::QMonitorVoice   bsxaudio2audio.cpp:213
namespace f4m_141af4220 {
extern int32_t DAT_143842870;
extern void* DAT_143842878;
static __forceinline bool Cond_1(uint32_t sign)
{
    return sign == 0;
}

void* QMonitorVoice_f(uint32_t auiID)
{
    void* ret_p2;
    uint32_t sign = (uint32_t)DAT_143842870 >> 0x1f;
    void* monitor = DAT_143842878;
    void** table = &DAT_143842878;
    uint64_t index = auiID;

    void** current = table;
    if (sign == 0)
        current = (void**)monitor;
    if (((void**)current)[index + index] != 0)
    {
        current = table;
        if (sign == 0)
            current = (void**)monitor;
        if (((void**)current)[index + index + 1] != 0)
        {
            if (Cond_1(sign))
                table = (void**)monitor;
            { ret_p2 = (((void**)table))[index + index + 1]; goto exit_p2;
        }
    }
    return 0;
}
    ret_p2 = (void*)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141af4220

// @f4 0x141af4270
// BSAudio::QOutputChannels   bsaudio.h:101
namespace f4m_141af4280 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSAudio_QOutputChannels(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141af4280

// @f4 0x141af4280
// `anonymous namespace'::BSXAudio2Graph::QOutputChannels   bsxaudio2audio.cpp:496
namespace f4m_141af4290 {
struct Obj {
    char m_pad[0x12c];
    int m_value;
};

int BSXAudio2Graph_QOutputChannels(Obj* self) { return self->m_value; }
}   // namespace f4m_141af4290

// @f4 0x141af4290
// `anonymous namespace'::QPreferredProcessor   bsxaudio2audio.cpp:223
namespace f4m_141af42a0 {
int QPreferredProcessor_f()
{
    return -1;
}
}   // namespace f4m_141af42a0

// @f4 0x141af42a0
// `anonymous namespace'::BSXAudio2Graph::QReverbVoiceForIndex   bsxaudio2audio.cpp:415
namespace f4m_141af42b0 {
// name: 0x88-byte entry table

// src: reasoned name (indexes a table of 0x88-byte entries by a small type code, clamping codes >= 2 to 0)
void* GetTypedTableEntry_141af42b0(void* base, uint8_t type)
{
    uint8_t index = type;
    if (type >= 2)
        index = 0;
    return *(void**)((char*)base + (static_cast<uint64_t>(index) + 1) * 0x88);
}
}   // namespace f4m_141af42b0

// @f4 0x141af42c0
// BSAudioMonitor::Request::QSendLevel   bsaudio.h:69
namespace f4m_141af42d0 {
struct UnkObject {
    float unk00;
};

float BSAudioMonitor_Request_QSendLevel(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_141af42d0

// @f4 0x141af42d0
// `anonymous namespace'::QSourceVoiceFlags   bsxaudio2audio.cpp:254
namespace f4m_141af42e0 {
// Small stub that returns zero; purpose in this block not identified yet.
int QSourceVoiceFlags_f()
{
    return 0;
}
}   // namespace f4m_141af42e0

// @f4 0x141af42e0
// `anonymous namespace'::BSXAudio2Graph::QValid   bsxaudio2audio.cpp:497
namespace f4m_141af42f0 {
// movzx eax, byte ptr [rcx + 0x131]. // src: reasoned name

unsigned char BSXAudio2Graph_QValid(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x131);
}
}   // namespace f4m_141af42f0

// @f4 0x141af42f0
// `anonymous namespace'::QXAudio2InitFlags   bsxaudio2audio.cpp:234
namespace f4m_141af4300 {
// QXAudio2InitFlags_f: returns zero.
int QXAudio2InitFlags_f()
{
    return 0;
}
}   // namespace f4m_141af4300

// @f4 0x141af4300
// `anonymous namespace'::BSXAudio2Graph::QXAudio2Instance   bsxaudio2audio.cpp:493
namespace f4m_141af4310 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSXAudio2Graph_QXAudio2Instance(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141af4310

// @f4 0x141af4310
// CXAPOBase::QueryInterface   xapobase.h:159
namespace f4m_141af4320 {
extern const GUID GUID_a90bc001_e897_e897_55e4_9e4700000000;
extern const GUID GUID_00000000_0000_0000_c000_000000000046;

class CXAPOBase : public IXAPO {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppInterface);
    ULONG STDMETHODCALLTYPE AddRef();
};

// src: PC_PDB_2019 0x141af4320
HRESULT CXAPOBase::QueryInterface(REFIID riid, void** ppInterface)
{
    HRESULT result = S_OK;
    if (riid == GUID_a90bc001_e897_e897_55e4_9e4700000000) {
        *ppInterface = static_cast<IXAPO*>(this);
        AddRef();
    } else if (riid == GUID_00000000_0000_0000_c000_000000000046) {
        *ppInterface = static_cast<IUnknown*>(this);
        AddRef();
    } else {
        *ppInterface = NULL;
        result = E_NOINTERFACE;
    }
    return result;
}
}   // namespace f4m_141af4320

// @f4 0x141af4380
// BSTFactoryManager<BSFixedString,IBSTCreator<BSAudio>,4,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_141af4390 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl(&member, first, &second);
    return true;
}
}   // namespace f4m_141af4390

// @f4 0x141af43a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,   bstscattertable.h:916
namespace f4m_141af43b0 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// One slot of the hash map; a slot is free while its chain link is null.
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    HashEntry inlineEntries[8];
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_2(HashEntry* table, uint32_t hash, HashEntry* source);
    void BSTScatterTableBase_Rehash();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashMap::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = inlineEntries;
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_141af43b0

// @f4 0x141af4470
// CXAPOBase::Release   xapobase.h:185
namespace f4m_141af4480 {
class Counted_141af4480 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void DeletingDestructor(unsigned int flags);
    char unk08[0x24];
    volatile long refCount;  // 2c
};

// src: reasoned; drops a reference, deleting the object (slot 14) at zero; returns the new count. Name unknown.
long CXAPOBase_Release(Counted_141af4480* object)
{
    long count = _InterlockedDecrement(&object->refCount);
    if (count == 0 && object) {
        object->DeletingDestructor(1);
    }
    return count;
}
}   // namespace f4m_141af4480

// @f4 0x141af44a0
// BSTArray<`anonymous namespace'::XAudio2Monitor,BSTSmallArrayHeapAllocator<128> >::RemoveFast   bstarray.inl:1146
namespace f4m_141af44b0 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10_141af44b0(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x88);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}
}   // namespace f4m_141af44b0

// @f4 0x141af4510
// CXAPOBase::Reset   xapobase.h:220
namespace f4m_141af4520 {
class BSCXAPOWrapper;

void CXAPOBase_Reset(BSCXAPOWrapper*)
{
}
}   // namespace f4m_141af4520

// @f4 0x141af4520
// `anonymous namespace'::MonitorAPO::Reset   bsxaudio2audio.cpp:126
namespace f4m_141af4530 {
struct Fade_141af4530 {
    char unk00[0x30];
    void* unk30;     // 30
    unsigned int unk38; // 38
    float duration;  // 3c
};

// src: reasoned; resets the fade and stores its duration (at least 0.001). Name unknown.
void MonitorAPO_Reset(Fade_141af4530* fade, float duration)
{
    fade->unk30 = 0;
    fade->unk38 = 0;
    fade->duration = duration > 0.001f ? duration : 0.001f;
}
}   // namespace f4m_141af4530

// @f4 0x141af4710
// BSTArray<XAUDIO2_SEND_DESCRIPTOR,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141af4720 {
struct ScrapArray_141af4720 : public BSScrapArrayAllocator, public BSTArrayBase
{
    void BSTArray_SetAllocSize(uint32_t newCapacity);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

void ScrapArray_141af4720::BSTArray_SetAllocSize(uint32_t newCapacity)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, cap, newCapacity, 0xc);
}
}   // namespace f4m_141af4720

// @f4 0x141af4790
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:370
namespace f4m_141af47a0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141af47a0

// @f4 0x141af48e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,   bstscattertable.h:1077
namespace f4m_141af48f0 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC(Hash* out, void* value, int flag);
extern bool BSTScatterTableKernel_SetAt(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void BSTScatterTableBase_Rehash(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool BSTScatterTableBase_SetAtImpl(Container* self, void** key, void* extra)
{
    Hash hashed;
    Result result;
    BSCRC32_GenerateCRC(&hashed, *key, 0);
    unsigned int hash = hashed.value;
    bool found = BSTScatterTableKernel_SetAt(self, self->field_d8, hash, key, extra, &result);
    while (!found) {
        BSTScatterTableBase_Rehash(self);
        found = BSTScatterTableKernel_SetAt(self, self->field_d8, hash, key, extra, &result);
    }
    return found;
}
}   // namespace f4m_141af48f0

// @f4 0x141af4980
// `anonymous namespace'::BSXAudio2Graph::SetMonitorSendOnVoice   bsxaudio2audio.cpp:639
namespace f4m_141af4990 {
template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const {
        return (capacity >> 31) ? localBuffer : pHeapBuffer;
    }
private:
    unsigned int capacity;
    union {
        void* pHeapBuffer;
        unsigned char localBuffer[Bytes]; // Inline element storage.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->QBuffer())[index];
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

namespace {
    class MonitorAPO;

    // Entry and graph field names inferred from monitor creation and reverb setup.
    struct MonitorEntry {
        MonitorAPO* effect;
        IXAudio2SubmixVoice* voice;
    };
}

extern BSTSmallArray<MonitorEntry, 8> DAT_143842870; // ActiveMonitorsA

namespace {
    struct ReverbEntry {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS kUnknownParams00; // meaning unknown
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        UINT64 uiUnknown78; // meaning unknown
        UINT64 uiUnknown80; // meaning unknown
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback {
        IXAudio2* engine;
        IXAudio2MasteringVoice* masteringVoice;
        ReverbEntry entries[2];
        DWORD channelMask;
        UINT32 channels;
        bool callbacksRegistered;
        bool uiUnknown131; // meaning unknown
        bool monitorEnabled;
    public:
        void SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, unsigned int auiInChannels,
                                   unsigned int auiMonitorID, float afSendLevel);
    };

    // src: PC_PDB_2019 0x141af4990
    void BSXAudio2Graph::SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, unsigned int auiInChannels,
                                               unsigned int auiMonitorID, float afSendLevel) {
        if (monitorEnabled && apVoice && DAT_143842870[auiMonitorID].effect && DAT_143842870[auiMonitorID].voice) {
            if (auiInChannels == 1) {
                IXAudio2SubmixVoice* pMonitorVoice = DAT_143842870[auiMonitorID].effect && DAT_143842870[auiMonitorID].voice ? DAT_143842870[auiMonitorID].voice : NULL;
                apVoice->SetOutputMatrix(pMonitorVoice, 1, 1, &afSendLevel);
            } else if (auiInChannels == 2) {
                float fmonLevelA[2] = {afSendLevel * 0.5011872f, afSendLevel * 0.5011872f};
                IXAudio2SubmixVoice* pMonitorVoice = DAT_143842870[auiMonitorID].effect && DAT_143842870[auiMonitorID].voice ? DAT_143842870[auiMonitorID].voice : NULL;
                apVoice->SetOutputMatrix(pMonitorVoice, 2, 1, fmonLevelA);
            }
        }
    }
}
}   // namespace f4m_141af4990

// @f4 0x141af4ac0
// `anonymous namespace'::BSXAudio2Graph::SetReverbSendOnVoice   bsxaudio2audio.cpp:623
namespace f4m_141af4ad0 {
struct EffectRecord_141af4ad0
{
    void* object;         
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
    uint64_t unk40;       
    uint64_t unk48;       
    uint64_t unk50;       
    uint64_t unk58;       
    uint64_t unk60;       
    uint64_t unk68;       
    uint64_t unk70;       
    uint64_t unk78;       
    uint64_t unk80;       
};

struct Object_141af4ad0
{
    float x;              
    float y;              
    float z;              
    float w;              
};

struct Receiver_141af4ad0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80(void* object, uint32_t type, uint32_t count, const Object_141af4ad0& value, uint32_t flags) = 0;
};

void BSXAudio2Graph_SetReverbSendOnVoice(EffectRecord_141af4ad0* table, Receiver_141af4ad0* receiver,
                   uint32_t type, float value, uint8_t index)
{
    uint8_t slot = index >= 2 ? 0 : index;
    void* object = table[slot + 1].object;

    if (receiver != 0 && object != 0 && type <= 2)
    {
        Object_141af4ad0 vec;
        vec.x = value;
        vec.y = value;
        vec.z = value;
        vec.w = value;
        receiver->unk80(object, type, 2, vec, 0);
    }
}
}   // namespace f4m_141af4ad0

// @f4 0x141af4b80
// `anonymous namespace'::BSXAudio2Graph::SetupMasteringVoice   bsxaudio2audio.cpp:317
namespace f4m_141af4b90 {
// The engine uses the device-index interface of XAudio2 2.7.
enum XAUDIO2_DEVICE_ROLE
{
    DefaultGameDevice = 8
};

struct XAUDIO2_DEVICE_DETAILS
{
    WCHAR DeviceID[256];
    WCHAR DisplayName[256];
    XAUDIO2_DEVICE_ROLE Role;
    WAVEFORMATEXTENSIBLE OutputFormat;
};

struct IXAudio2_7 : IUnknown
{
    virtual HRESULT GetDeviceCount(UINT32*) = 0;
    virtual HRESULT GetDeviceDetails(UINT32, XAUDIO2_DEVICE_DETAILS*) = 0;
    virtual HRESULT Initialize(UINT32, XAUDIO2_PROCESSOR) = 0;
    virtual HRESULT RegisterForCallbacks(IXAudio2EngineCallback*) = 0;
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback*) = 0;
    virtual HRESULT CreateSourceVoice(IXAudio2SourceVoice**, const WAVEFORMATEX*, UINT32,
        float, IXAudio2VoiceCallback*, const XAUDIO2_VOICE_SENDS*, const XAUDIO2_EFFECT_CHAIN*) = 0;
    virtual HRESULT CreateSubmixVoice(IXAudio2SubmixVoice**, UINT32, UINT32, UINT32,
        UINT32, const XAUDIO2_VOICE_SENDS*, const XAUDIO2_EFFECT_CHAIN*) = 0;
    virtual HRESULT CreateMasteringVoice(IXAudio2MasteringVoice**, UINT32, UINT32,
        UINT32, UINT32, const XAUDIO2_EFFECT_CHAIN*) = 0;
};

namespace
{
    // Field names inferred from reverb setup and interpolation.
    struct ReverbEntry
    {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS startParams;
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        UINT64 startTime;
        UINT64 endTime;
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback
    {
    public:
        bool SetupMasteringVoice(bool aProtected);
    private:
        IXAudio2_7* engine;
        IXAudio2MasteringVoice* masteringVoice;
        ReverbEntry entries[2];
        DWORD channelMask;
        UINT32 channels;
    };

    // src: PC_PDB_2019 0x141af4b90
    bool BSXAudio2Graph::SetupMasteringVoice(bool aProtected)
    {
        UINT32 uidevices = 0;
        engine->GetDeviceCount(&uidevices);
        UINT32 deviceIndex = 0;
        bool success = uidevices != 0;
        if (success)
        {
            bool found = false;
            for (UINT32 i = 0; !found && i < uidevices; ++i)
            {
                XAUDIO2_DEVICE_DETAILS deviceDetails = {0};
                engine->GetDeviceDetails(i, &deviceDetails);
                if (deviceDetails.Role & DefaultGameDevice)
                {
                    deviceIndex = i;
                    found = true;
                    channelMask = deviceDetails.OutputFormat.dwChannelMask;
                    channels = deviceDetails.OutputFormat.Format.nChannels;
                }
            }
            if (!found)
            {
                XAUDIO2_DEVICE_DETAILS deviceDetails = {0};
                engine->GetDeviceDetails(0, &deviceDetails);
                channelMask = deviceDetails.OutputFormat.dwChannelMask;
                channels = deviceDetails.OutputFormat.Format.nChannels;
            }
        }
        if (success && SUCCEEDED(engine->CreateMasteringVoice(&masteringVoice, channels,
            48000, 0, deviceIndex, NULL)))
            return true;
        return false;
    }
}
}   // namespace f4m_141af4b90

// @f4 0x141af4d10
// `anonymous namespace'::BSXAudio2Graph::SetupReverb   bsxaudio2audio.cpp:380
namespace f4m_141af4d20 {
// XAudio2 2.7 layouts (DirectX SDK): the Windows 8 SDK headers have the 2.8 forms (0x38-byte native reverb
// parameters, different IXAudio2 slots), the game uses the 0x34-byte 2.7 form.
struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS
{
    float WetDryMix;
    int Room, RoomHF;
    float RoomRolloffFactor, DecayTime, DecayHFRatio;
    int Reflections;
    float ReflectionsDelay;
    int Reverb;
    float ReverbDelay, Diffusion, Density, HFReference;
};

struct XAUDIO2FX_REVERB_PARAMETERS
{
    float WetDryMix;
    UINT32 ReflectionsDelay;
    BYTE ReverbDelay, RearDelay, PositionLeft, PositionRight;
    BYTE PositionMatrixLeft, PositionMatrixRight, EarlyDiffusion, LateDiffusion;
    BYTE LowEQGain, LowEQCutoff, HighEQGain, HighEQCutoff;
    float RoomFilterFreq, RoomFilterMain, RoomFilterHF;
    float ReflectionsGain, ReverbGain, DecayTime, Density, RoomSize;
};

extern void ReverbConvertI3DL2ToNative(const XAUDIO2FX_REVERB_I3DL2_PARAMETERS*,
                                      XAUDIO2FX_REVERB_PARAMETERS*);
extern const GUID GUID_6a93130e_1d53_41d1_a9cf_e758800bb179;
extern const GUID GUID_00000000_0000_0000_c000_000000000046;

struct XAUDIO2_DEVICE_DETAILS;
struct IXAudio2_7 : IUnknown
{
    virtual HRESULT GetDeviceCount(UINT32*) = 0;
    virtual HRESULT GetDeviceDetails(UINT32, XAUDIO2_DEVICE_DETAILS*) = 0;
    virtual HRESULT Initialize(UINT32, XAUDIO2_PROCESSOR) = 0;
    virtual HRESULT RegisterForCallbacks(IXAudio2EngineCallback*) = 0;
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback*) = 0;
    virtual HRESULT CreateSourceVoice(IXAudio2SourceVoice**, const WAVEFORMATEX*, UINT32,
        float, IXAudio2VoiceCallback*, const XAUDIO2_VOICE_SENDS*, const XAUDIO2_EFFECT_CHAIN*) = 0;
    virtual HRESULT CreateSubmixVoice(IXAudio2SubmixVoice**, UINT32, UINT32, UINT32,
        UINT32, const XAUDIO2_VOICE_SENDS*, const XAUDIO2_EFFECT_CHAIN*) = 0;
};

namespace
{
    // Field names of the used fields are inferred from their uses.
    struct ReverbEntry
    {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS kUnknownParams00;   // meaning unknown
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;   // the set converted and applied
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback
    {
    public:
        bool SetupReverb();
    private:
        IXAudio2_7* engine;
        void* pUnknown10;   // meaning unknown
        ReverbEntry entries[2];
        uint32_t uiUnknown128;   // meaning unknown
        uint32_t uiUnknown12C;   // meaning unknown
        bool callbacksRegistered;
    };

    // src: PC_PDB_2019 0x141af4d20
    bool BSXAudio2Graph::SetupReverb()
    {
        bool created = false;
        for (ReverbEntry& entry : entries)
        {
            if (SUCCEEDED(CoCreateInstance(GUID_6a93130e_1d53_41d1_a9cf_e758800bb179, NULL, CLSCTX_INPROC_SERVER,
                                           GUID_00000000_0000_0000_c000_000000000046, reinterpret_cast<void**>(&entry.effect))))
            {
                XAUDIO2_EFFECT_DESCRIPTOR effectsA[] = {{ entry.effect, TRUE, 2 }};
                XAUDIO2_EFFECT_CHAIN effectChainC = { 1, effectsA };
                if (SUCCEEDED(engine->CreateSubmixVoice(&entry.voice, 2, 48000, 0, UINT32(-1),
                                                        NULL, &effectChainC)))
                {
                    XAUDIO2FX_REVERB_PARAMETERS nativeParams;
                    ReverbConvertI3DL2ToNative(&entry.targetParams, &nativeParams);
                    entry.voice->SetEffectParameters(0, &nativeParams, sizeof(nativeParams));
                    created = true;
                }
            }
        }
        if (created)
        {
            engine->RegisterForCallbacks(this);
            callbacksRegistered = true;
        }
        return created;
    }
}
}   // namespace f4m_141af4d20

// @f4 0x142aebdb0
// `anonymous namespace'::`dynamic initializer for 'ActiveMonitorsA''   bsxaudio2audio.cpp:202
namespace f4m_142aebdc0 {
struct GlobalObject;
extern GlobalObject DAT_1438428f8;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_ActiveMonitorsA();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ActiveMonitorsA()
{
    BSTArrayBase_ctor(&DAT_1438428f8);
    return atexit_f(destroy_ActiveMonitorsA);
}
}   // namespace f4m_142aebdc0

// @f4 0x142aebdd0
// `anonymous namespace'::`dynamic initializer for 'InactiveMonitorsA''   bsxaudio2audio.cpp:203
namespace f4m_142aebde0 {
struct GlobalObject;
extern GlobalObject DAT_143842988;
void BSTArrayBase_ctor(GlobalObject* object);
void destroy_InactiveMonitorsA();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_InactiveMonitorsA()
{
    BSTArrayBase_ctor(&DAT_143842988);
    return atexit_f(destroy_InactiveMonitorsA);
}
}   // namespace f4m_142aebde0

// @f4 0x142aebdf0
// `anonymous namespace'::`dynamic initializer for 'MonitorLock''   bsxaudio2audio.cpp:201
namespace f4m_142aebe00 {
extern uint32_t DAT_145b0d6bc;

void init_MonitorLock()
{
    DAT_145b0d6bc = 0;
}
}   // namespace f4m_142aebe00

// @f4 0x142aebe00
// `anonymous namespace'::`dynamic initializer for 'MonitorRegC''   bsxaudio2audio.cpp:88
namespace f4m_142aebe10 {
extern char DAT_143842460[0x1f0];
extern __declspec(align(16)) char DAT_143842650[0x5e];
extern const __declspec(align(16)) char DAT_142e099e0[0x5e];
extern char DAT_1438426ae[0x1a2];
extern uint64_t DAT_143842850;
extern uint32_t DAT_143842858;
extern uint32_t DAT_14384285c;
extern uint32_t DAT_143842860;
extern uint32_t DAT_143842864;
extern uint32_t DAT_143842868;

void init_MonitorRegC()
{
    memset(DAT_143842460, 0, sizeof(DAT_143842460));
    memcpy(DAT_143842650, DAT_142e099e0, sizeof(DAT_143842650));
    memset(DAT_1438426ae, 0, sizeof(DAT_1438426ae));
    DAT_143842850 = 1;
    DAT_143842858 = 0x3f;
    DAT_14384285c = 1;
    DAT_143842860 = 1;
    DAT_143842864 = 1;
    DAT_143842868 = 1;
}
}   // namespace f4m_142aebe10

// @f4 0x142aebee0
// `anonymous namespace'::`dynamic initializer for 'XAudio2Name''   bsxaudio2audio.cpp:43
namespace f4m_142aebef0 {
class BSFixedString;

extern BSFixedString DAT_145b0d6b0;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_XAudio2Name();

// src: The initializer's string literal supplies the name.
void InitializeXAudio2FixedString()
{
    BSFixedString_ctor_2(&DAT_145b0d6b0, "XAudio2");
    atexit_f(destroy_XAudio2Name);
}
}   // namespace f4m_142aebef0

// @f4 0x142aebf10
// `anonymous namespace'::`dynamic initializer for 'spMainGraph''   bsxaudio2audio.cpp:751
namespace f4m_142aebf20 {
void destroy_spMainGraph();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spMainGraph()
{
    atexit_f(destroy_spMainGraph);
}
}   // namespace f4m_142aebf20

// @f4 0x142aebf20
// `anonymous namespace'::`dynamic initializer for 'spProtectedGraph''   bsxaudio2audio.cpp:752
namespace f4m_142aebf30 {
void destroy_spProtectedGraph();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spProtectedGraph()
{
    atexit_f(destroy_spProtectedGraph);
}
}   // namespace f4m_142aebf30

// @f4 0x142bfcdf0
// `anonymous namespace'::`dynamic atexit destructor for 'ActiveMonitorsA''
namespace f4m_142bfce00 {
extern uint32_t DAT_143842870;
extern uint64_t DAT_143842878;
extern uint32_t DAT_1438428f8;

void BSTArray_DestructItems_2(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_ActiveMonitorsA()
{
    if ((DAT_143842870 & 0x80000000u) != 0 || DAT_143842878 != 0)
    {
        BSTArray_DestructItems_2(&DAT_143842870, 0, DAT_1438428f8);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_143842870);
        DAT_1438428f8 = 0;
    }
    BSTArrayBase_dtor(&DAT_1438428f8);
}
}   // namespace f4m_142bfce00

// @f4 0x142bfce50
// `anonymous namespace'::`dynamic atexit destructor for 'InactiveMonitorsA''
namespace f4m_142bfce60 {
extern uint32_t DAT_143842900;
extern uint64_t DAT_143842908;
extern uint32_t DAT_143842988;

void BSTArray_DestructItems_2(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_InactiveMonitorsA()
{
    if ((DAT_143842900 & 0x80000000u) != 0 || DAT_143842908 != 0)
    {
        BSTArray_DestructItems_2(&DAT_143842900, 0, DAT_143842988);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_143842900);
        DAT_143842988 = 0;
    }
    BSTArrayBase_dtor(&DAT_143842988);
}
}   // namespace f4m_142bfce60

// @f4 0x142bfceb0
// `anonymous namespace'::`dynamic atexit destructor for 'XAudio2Name''
namespace f4m_142bfcec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d6b0;
void BSFixedString_dtor(void *object);

void destroy_XAudio2Name() { BSFixedString_dtor(&DAT_145b0d6b0); }
}   // namespace f4m_142bfcec0

// @f4 0x142bfcec0
// `anonymous namespace'::`dynamic atexit destructor for 'spMainGraph''
namespace f4m_142bfced0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* DAT_145b0d6c0;
void BSXAudio2Graph_scalar_deleting_destructor(void*, int);

void destroy_spMainGraph()
{
    if (DAT_145b0d6c0 != 0)
    {
        BSXAudio2Graph_scalar_deleting_destructor(DAT_145b0d6c0, 1);
        return;
    }
}
}   // namespace f4m_142bfced0

// @f4 0x142bfcee0
// `anonymous namespace'::`dynamic atexit destructor for 'spProtectedGraph''
namespace f4m_142bfcef0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* DAT_145b0d6c8;
void BSXAudio2Graph_scalar_deleting_destructor(void*, int);

void destroy_spProtectedGraph()
{
    if (DAT_145b0d6c8 != 0)
    {
        BSXAudio2Graph_scalar_deleting_destructor(DAT_145b0d6c8, 1);
        return;
    }
}
}   // namespace f4m_142bfcef0
