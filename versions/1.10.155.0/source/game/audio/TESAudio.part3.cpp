#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <cstdint>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"

// @f4 0x140c8be80
// TESAudio::InitSDM   tesaudio.cpp:929
namespace f4m_140c8be90 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned n):old(etMemContextS){etMemContextS=n;}~Tag(){etMemContextS=old;}};
struct Events{void BSTEventSource_RegisterSink(void*);};extern Events* DAT_145a6b098;extern char DAT_143787f78[];
struct Audio{void BSAudioManager_SetAudioThreadSleepTime(unsigned);};Audio* BSAudioManager_QInstance();extern unsigned DAT_143787e48;
struct Singleton{void** vtable;unsigned long long unk08;unsigned capacity,unk14;unsigned long long local18,local20;BSTArrayBase base;};extern Singleton DAT_145a6bb00;extern Singleton* DAT_1459da110;extern void* DAT_142d33eb8[];void BSTArrayBase_ctor(BSTArrayBase*);
void BGSSoundDescriptorForm_InitSDM();void MainStatus_RegisterForStageEvents(void*);void BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(void*,bool);extern char DAT_143787f90[],DAT_143787f88[];
void SettingHandlerMap_InstallSettingHandler(const char*,void(*)());
extern char DAT_143787d68[];void HandleWeatherFadeOutIniChange();
extern char DAT_143787d80[];void HandleWeatherFadeInIniChange();
extern char TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs[];void TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI();
extern char TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs[];void TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI();
extern char TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs[];void TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI();
extern char TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs[];void TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI();
extern char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut[];void TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange();
extern char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn[];void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange();
struct Settings{void DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();};extern Settings TESAudio_DuckingMgmt_DialogueAttenSettings,TESAudio_DuckingMgmt_InterestingAttenSettings,TESAudio_DuckingMgmt_HolotapeAttenSettings,TESAudio_DuckingMgmt_HighlightAttenSettings;
// src: PC_PDB_2019 0x140c8be90
void TESAudio_InitSDM(Events* events){DAT_145a6b098=events;Tag tag(0x2f);events->BSTEventSource_RegisterSink(DAT_143787f78);BSAudioManager_QInstance()->BSAudioManager_SetAudioThreadSleepTime(DAT_143787e48);if(!DAT_1459da110){DAT_1459da110=&DAT_145a6bb00;DAT_145a6bb00.capacity=0x80000000;DAT_145a6bb00.vtable=DAT_142d33eb8;BSTArrayBase_ctor(&DAT_145a6bb00.base);DAT_1459da110=&DAT_145a6bb00;}BGSSoundDescriptorForm_InitSDM();MainStatus_RegisterForStageEvents(DAT_143787f90);BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(DAT_143787f88,true);
SettingHandlerMap_InstallSettingHandler(DAT_143787d68,HandleWeatherFadeOutIniChange);
SettingHandlerMap_InstallSettingHandler(DAT_143787d80,HandleWeatherFadeInIniChange);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs,TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs,TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs,TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs,TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI);
SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut,TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange);
SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn,TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange);
TESAudio_DuckingMgmt_DialogueAttenSettings.DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();TESAudio_DuckingMgmt_InterestingAttenSettings.DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();TESAudio_DuckingMgmt_HolotapeAttenSettings.DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();TESAudio_DuckingMgmt_HighlightAttenSettings.DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers();}
}   // namespace f4m_140c8be90

// @f4 0x140c8c020
// TESAudio::KillSDM   tesaudio.cpp:950
namespace f4m_140c8c030 {
extern __declspec(thread) int etMemContextS;  // thread-local allocation tag  // src: PDB 1.10.155

extern void* DAT_145a6b098;          // BSTEventSource<BGSActorCellEvent> pPlayerEventSource
extern void* DAT_1458cf080;          // TESDataHandler singleton
extern void* DAT_1458d0898;          // UI singleton
extern void* DAT_1459da110;          // ScriptedMusicState singleton
extern unsigned char DAT_143787f78[];  // CellSpaceListener
extern unsigned char DAT_143787f70[];  // PlayerOPMMgr::TheHotloadRefresher
extern unsigned char DAT_143787ea8[];  // MenuModeHandler::MenuListener
extern unsigned char DAT_143787f88[];  // CatPrefApplier
extern unsigned char DAT_1438cc980[];  // MemoryManager buffer
extern unsigned int DAT_1438cce00;     // MemoryManager init fence
extern void* DAT_143787cb8;            // CurrentRegionSounds table
extern unsigned int DAT_143787c9c;     // CurrentRegionSounds size
extern unsigned int DAT_143787ca0;     // CurrentRegionSounds free count
extern unsigned int DAT_143787ca4;     // CurrentRegionSounds last free count

extern "C" void BSTEventSource_UnregisterSink(void* self, void* sink);
extern "C" void BSTEventSource_UnregisterSink_2(void* self, void* sink);
extern "C" void BSTEventSource_UnregisterSink_3(void* self, void* sink);
extern "C" void TESObjectREFR_Events_UnregisterForLoadGame(void* self);
extern "C" void BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(void* sink, bool add);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool flag);

// One slot of the region-sound scatter table.  // src: PDB 1.10.155
struct RegionSoundEntry
{
    void* reserved;   // 0x00
    void* sound;      // 0x08
    void* pNext;      // 0x10
};

// The UI singleton's event-source block; the menu-mode source sits at +0xc8.  // src: PDB 1.10.155
struct UIMenuModeEvents
{
    char pad[0xc8];
    void* source;
};

// Saves the thread-local allocation tag on entry and restores it on exit.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = saved; }
};

// The scripted-music state object; vtable slot 0 releases the load-game sink.  // src: PDB 1.10.155
struct MusicStateSink
{
    virtual void Release(unsigned __int64);   // 0x00
};

namespace TESAudio {

// src: PC_PDB_2019 0x140c8c030
void KillSDM()
{
    AllocationTagScope tagScope(0x2f);

    BSTEventSource_UnregisterSink(DAT_145a6b098, DAT_143787f78);
    BSTEventSource_UnregisterSink_2(DAT_1458cf080, DAT_143787f70);

    RegionSoundEntry* table = (RegionSoundEntry*)DAT_143787cb8;
    unsigned int uiSize;
    if (table != nullptr)
    {
        uiSize = DAT_143787c9c;
        if (uiSize != 0)
        {
            void** cursor = &table->pNext;
            do
            {
                --uiSize;
                if (*cursor != nullptr)
                {
                    void* sound = cursor[-1];
                    if (sound != nullptr)
                    {
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(DAT_1438cc980, sound, false);
                    }
                    *cursor = nullptr;
                }
                cursor += 3;
            } while (uiSize != 0);
            uiSize = DAT_143787c9c;
        }
    }
    else
    {
        uiSize = 0;
        DAT_143787c9c = 0;
    }
    DAT_143787ca0 = uiSize;
    DAT_143787ca4 = uiSize;

    BSTEventSource_UnregisterSink_3(&((UIMenuModeEvents*)DAT_1458d0898)->source, DAT_143787ea8);

    TESObjectREFR_Events_UnregisterForLoadGame(DAT_1459da110);
    void* musicState = DAT_1459da110;
    if (musicState != nullptr)
    {
        ((MusicStateSink*)musicState)->Release(0);
        DAT_1459da110 = nullptr;
    }

    BGSSoundCategoryUtils_AddRemoveVolumeChangedSink(DAT_143787f88, false);
}

}
}   // namespace f4m_140c8c030

// @f4 0x140c8c3a0
// TESAudio::UpdateVoiceCategories   tesaudio.cpp:2238
namespace f4m_140c8c3b0 {
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
class PlayerCamera;
class BGSScene {
public:
    float CalcClosestActorDistSq() const;
};
class TESObjectREFR {
public:
    char pad[0xd0];
    NiPoint3 data;
    virtual BGSScene* GetCurrentScene() const;
};
struct SpeechPtr;

extern BSAudio& BSAudioManager_QInstance();
extern const NiPoint3& BSAudioManager_GetListenerPosition(const BSAudioManager* self);
extern bool PlayerCamera_QCameraEquals(const PlayerCamera* self, unsigned int auiState);

extern PlayerCamera* DAT_1458ceb28;
extern float DAT_143788060;
extern float DAT_143788048;
extern unsigned int DAT_145a6b070;
extern bool DAT_145a6b062;
extern BSSpinLock TESAudio_VoiceCategoryMgmt_SpeechLock;
struct SpeechArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class F> void ForEach_FUN_140c93000(const F& aFunctor, bool abAllowRemove);
};
extern SpeechArray TESAudio_VoiceCategoryMgmt_SpeakingA;

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator {
public:
    void* pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef A Allocator;
};
template <class Traits> class BSTScatterTableBase : public Traits::Allocator {
protected:
    BSTScatterTableBase(unsigned int auiCount);
    ~BSTScatterTableBase();
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    void* pTable;
    template <class T> friend class BSTScrapHashMap;
public:
    bool GetAt(const BGSScene* const& key, float& value) const;
    void SetAt(const BGSScene* const& key, const float& value);
};
template <class T> class BSTScrapHashMap {
public:
    typedef BSTScatterTableEntry<const BGSScene*, float, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<const BGSScene*, float, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<const BGSScene*>, BSTScatterTableScrapAllocator<Entry>, 8> > Table;
    explicit BSTScrapHashMap(unsigned int auiCount) : table(auiCount) {}
    void* policy;
    Table table;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
class DuckingModeManager {
public:
    void Update(unsigned int aVoiceCount);
    char pad[0x18];
};
}
}
extern TESAudio::VoiceCategoryMgmt::DuckingModeManager TESAudio_VoiceCategoryMgmt_DialogueCtrlr, TESAudio_VoiceCategoryMgmt_InterestingCtrlr, TESAudio_VoiceCategoryMgmt_HighlightCtrlr, TESAudio_VoiceCategoryMgmt_DialogueCamCtrlr;

namespace TESAudio {
// src: PC_PDB_2019 0x140c8c3b0
void UpdateVoiceCategories() {
    if (DAT_145a6b070 > 0 || !DAT_145a6b062)
        return;
    const NiPoint3& listenerFront = BSAudioManager_GetListenerPosition(&BSAudioManager_QInstance());
    float voiceHighlightRadSq = DAT_143788060 * DAT_143788060;
    float sceneHighlightRadSq = DAT_143788048 * DAT_143788048;
    bool isDialogueCamActive = PlayerCamera_QCameraEquals(DAT_1458ceb28, 12);
    unsigned int playerCount = 0;
    unsigned int semiDialogueCount = 0;
    unsigned int interestingCount = 0;
    unsigned int highlightCount = 0;
    BSAutoLock<BSSpinLock> lock(TESAudio_VoiceCategoryMgmt_SpeechLock);
    BSTScrapHashMap<float> sceneDistMap(TESAudio_VoiceCategoryMgmt_SpeakingA.size);
    auto getSceneDistSq = [&sceneDistMap](const BGSScene* apScene) -> float {
        float distSq;
        if (!sceneDistMap.table.GetAt(apScene, distSq)) {
            distSq = apScene->CalcClosestActorDistSq();
            sceneDistMap.table.SetAt(apScene, distSq);
        }
        return distSq;
    };
    auto interestingSceneCloseEnough = [&getSceneDistSq, &listenerFront, &sceneHighlightRadSq](TESObjectREFR* apRef) -> bool {
        const BGSScene* scene = apRef->GetCurrentScene();
        if (scene)
            return getSceneDistSq(scene) <= sceneHighlightRadSq;
        float dx = listenerFront.x - apRef->data.x, dy = listenerFront.y - apRef->data.y, dz = listenerFront.z - apRef->data.z;
        return dx * dx + dy * dy + dz * dz <= sceneHighlightRadSq;
    };
    TESAudio_VoiceCategoryMgmt_SpeakingA.ForEach_FUN_140c93000([&playerCount, &semiDialogueCount, &listenerFront, &voiceHighlightRadSq, &highlightCount,
                         &interestingSceneCloseEnough, &interestingCount, &getSceneDistSq, &isDialogueCamActive](TESObjectREFR* apRef, bool abSemiDialogue) -> int {
        if (abSemiDialogue) {
            ++semiDialogueCount;
            return 1;
        }
        float dx = listenerFront.x - apRef->data.x, dy = listenerFront.y - apRef->data.y, dz = listenerFront.z - apRef->data.z;
        if (dx * dx + dy * dy + dz * dz <= voiceHighlightRadSq)
            ++highlightCount;
        else if (interestingSceneCloseEnough(apRef))
            ++interestingCount;
        else if (getSceneDistSq(apRef->GetCurrentScene()) < 0.0f)
            ++playerCount;
        return isDialogueCamActive ? 1 : 0;
    }, true);
    TESAudio_VoiceCategoryMgmt_DialogueCtrlr.Update(semiDialogueCount);
    TESAudio_VoiceCategoryMgmt_DialogueCamCtrlr.Update(isDialogueCamActive ? 1 : 0);
    TESAudio_VoiceCategoryMgmt_InterestingCtrlr.Update(interestingCount + playerCount);
    TESAudio_VoiceCategoryMgmt_HighlightCtrlr.Update(highlightCount);
}
}
}   // namespace f4m_140c8c3b0

// @f4 0x140c8dcb0
// TESAudio::RemoveCategorySnapshot   tesaudio.cpp:1874
namespace f4m_140c8dcc0 {
class BGSSoundCategorySnapshot;

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* scratch, unsigned int itemSize);
}

struct SnapshotEntry {
    const BGSSoundCategorySnapshot* snapshot;
    float transitionSeconds;
};

class SnapshotEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SnapshotEntry& operator[](unsigned int index) {
        return static_cast<SnapshotEntry*>(data)[index];
    }

    unsigned int BSTBinaryHeap_MoveDown(unsigned int index);

    void Remove(unsigned int index) {
        if (index == size - 1) {
            --size;
        } else {
            SnapshotEntry scratch;
            BSTArrayInternal::SwapElements(&(*this)[index], &(*this)[size - 1], &scratch, sizeof(scratch));
            --size;
            BSTBinaryHeap_MoveDown(index);
        }
    }
};

extern BSSpinLock DAT_145a6b3c0;
extern SnapshotEntryArray DAT_145a6b3c8;

namespace TESAudio {
    // src: PC_PDB_2019 0x140c8dcc0
    void RemoveCategorySnapshot(const BGSSoundCategorySnapshot* snapshot) {
        BSAutoLock<BSSpinLock> lock(DAT_145a6b3c0);
        for (unsigned int index = 0; index < DAT_145a6b3c8.size; ++index) {
            if (DAT_145a6b3c8[index].snapshot == snapshot) {
                DAT_145a6b3c8.Remove(index);
                index = DAT_145a6b3c8.size;
            }
        }
    }
}
}   // namespace f4m_140c8dcc0

// @f4 0x140c8ed60
// TESAudio::PauseUnpauseAllAudio   tesaudio.cpp:984
namespace f4m_140c8ed70 {
class BSISoundCategory;

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abImmediate, uint16_t aFadeMS);
    void Unpause(bool abImmediate, uint16_t aFadeMS);

    uint32_t handle;
    uint32_t pad;
};

namespace BSAudioUtil { uint16_t ClampFadeTimeMS(uint32_t aFadeMS); }

extern bool DAT_145a6b062;       // ESMLoaded
extern int DAT_145a6b0d0;        // AllAudioPauseCount
extern BSSpinLock DAT_145a6b3b0; // AllAudioPauseLock

char* BGSAudio_QMasterSoundCategory() throw();

class TESAudio
{
public:
    static void PauseUnpauseAllAudio(bool abPause, unsigned int aFadeMS);
};

// src: PC_PDB_2019 0x140c8ed70
void TESAudio::PauseUnpauseAllAudio(bool abPause, unsigned int aFadeMS)
{
    uint16_t fade = BSAudioUtil::ClampFadeTimeMS(aFadeMS);
    BSAutoLock<BSSpinLock> guard(&DAT_145a6b3b0);
    int oldCount = DAT_145a6b0d0;
    DAT_145a6b0d0 += abPause ? 1 : -1;
    if (DAT_145a6b062)
    {
        if (oldCount == 1)
        {
            if (DAT_145a6b0d0 == 0)
            {
                char* owner = BGSAudio_QMasterSoundCategory();
                if (owner)
                {
                    BSISoundCategory* cat = (BSISoundCategory*)(owner + 0x30);
                    if (cat)
                    {
                        BSSoundCategoryHandle h(cat);
                        h.Unpause(false, fade);
                    }
                }
            }
        }
        else if (oldCount == 0 && DAT_145a6b0d0 == 1)
        {
            char* owner = BGSAudio_QMasterSoundCategory();
            if (owner)
            {
                BSISoundCategory* cat = (BSISoundCategory*)(owner + 0x30);
                if (cat)
                {
                    BSSoundCategoryHandle h(cat);
                    h.Pause(false, fade);
                }
            }
        }
    }
}
}   // namespace f4m_140c8ed70

// @f4 0x140c8eec0
// TESAudio::ScriptedMusicState::~ScriptedMusicState   tesaudio.cpp:1690
namespace f4m_140c8eed0 {
struct TESLoadGameEvent {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t inlineData[0x10];
    };

    void* GetData() {
        return (capacity & 0x80000000) ? static_cast<void*>(inlineData) : heapData;
    }
};

extern "C" void BSTArrayBase_dtor(void*);

struct SmallArrBase {
    BSTSmallArrayHeapAllocatorCore alloc;
    BSTArrayBase base;

    void Clear() {
        if (alloc.GetData()) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
    ~SmallArrBase() {
        Clear();
        BSTArrayBase_dtor(&base);
    }
};

extern void* DAT_1459da110;

struct SingletonClear {
    ~SingletonClear() {
        DAT_1459da110 = nullptr;
    }
};

namespace TESAudio {
    class ScriptedMusicState : public SingletonClear, public BSTEventSink<TESLoadGameEvent> {
    public:
        virtual ~ScriptedMusicState();

        uint64_t pad08;
        SmallArrBase arr10;
    };

    ScriptedMusicState::~ScriptedMusicState() {
        arr10.Clear();
    }
}
}   // namespace f4m_140c8eed0

// @f4 0x140c8f5a0
// `anonymous namespace'::MenuModeHandler::MenuModeCounterListener::ProcessEvent   tesaudio.cpp:615
namespace f4m_140c8f5b0 {
// src: PC_PDB_2019 0x140c8f5b0 (function name, parameters aEvt and __formal)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and template argument names, the layouts of
// the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

class BGSSoundCategory;
class BSISoundCategory;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name)
    static void BSTScatterTableKernel_NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of ProcessEvent)
struct PauseUICatsVisit
{
    bool bIsRadioPaused;

    BSContainer::ForEachResult operator()(BGSSoundCategory* apCategory) const;
};

// src: PDB 1.10.155 (the set's shim functor: the functor it carries)
template <class TFunctor>
struct SetForEachConstShimFunctor
{
    const TFunctor& rFunctor;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    // BSTScatterTableBase<...>::ForEachImpl over the set's shim functor for PauseUICatsVisit (src: PDB 1.10.155): the one
    // instance this unit calls; the shared map has no name for it.
    void BSTScatterTableBase_ForEachImpl(const SetForEachConstShimFunctor<PauseUICatsVisit>& arFunctor) const;

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases, GetIsElement and ForEach)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    // src: PC_PDB_2019 0x140bc0830 (the instance for BSFixedString)
    bool GetIsElement(const LookupType& arElem) const;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor)
    {
        SetForEachConstShimFunctor<TFunctor> shim = { arFunctor };
        this->BSTScatterTableBase_ForEachImpl(shim);
    }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PC_PDB_2019 0x141aee0e0 (the constructor), 0x141aee0f0 (Pause), 0x141aee160 (Unpause); src: PDB 1.10.155 (its member)
class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeTime);
    void Unpause(bool abPause, unsigned short ausFadeTime);

    BSISoundCategory* pCategory;
};

// src: PDB 1.10.155 (the sound category interface: the virtual destructor)
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

// src: PDB 1.10.155 (class BGSLocalizedString: its string member)
class BSFixedStringCS
{
public:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (class BGSLocalizedString: its string member)
class BGSLocalizedString
{
public:
    BSFixedStringCS StringData;
};

// src: PDB 1.10.155 (the full-name component: its base and its member)
class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString strFullName;
};

// src: PDB 1.10.155 (bases; the size, 0x78)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    uint8_t unknown038[0x40];
};

namespace BGSAudio
{
    // BGSAudio::QPauseDuringLoadingMenuCategory (src: PDB 1.10.155): the shared map has no name at this address.
    BGSSoundCategory* BGSAudio_QPauseDuringLoadingMenuCategory();
    // src: PC_PDB_2019 0x14082fb70
    BGSSoundCategory* QPlayerVoiceSoundCategory();
}

// src: PC_PDB_2019 0x14204b6d0
namespace InterfaceStrings
{
    const BSFixedString& QLoadingMenu();
}

// src: PC_PDB_2019 0x141aca390 (SetAudioThreadSleepTime)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& BSAudioManager_QInstance();

    void SetAudioThreadSleepTime(unsigned int auiSleepTime);
};

// Globals with no shared-map names, each read through its placeholder (src: PDB 1.10.155 for their names and types).
extern unsigned short DAT_145a6b078;                                     // MenuModeHandler::MenuFadeInMS
extern unsigned short DAT_145a6b074;                                     // MenuModeHandler::MenuFadeOutMS
extern unsigned int DAT_145a6b070;                                       // MenuModeHandler::RadioPauseCounter
extern unsigned int DAT_145a6b06c;                                       // MenuModeHandler::PlayerPauseCounter
extern unsigned int DAT_145a6b068;                                       // MenuModeHandler::SFXPauseCounter
extern int TESAudio_RegionSoundUpdateDisabler_iDisablerCount;                                                // TESAudio::RegionSoundUpdateDisabler::iDisablerCount
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787eb0;  // MenuModeHandler::PausesRadio
extern BSTSet<BGSSoundCategory*, BSTScatterTableDefaultHashPolicy> DAT_143787f40;  // MenuModeHandler::PausableUICats
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787f10;  // MenuModeHandler::AudioIgnoresMenu
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787ee0;  // MenuModeHandler::PlayerIgnoresMenu
extern unsigned int DAT_143787e48;                                       // uAudioThreadSleepTimeGameMode's value
extern unsigned int DAT_143787e30;                                       // uAudioThreadSleepTimeMenuMode's value

namespace TESAudio
{
    // src: PDB 1.10.155 (struct, the count, LockRegionUpdates and ReleaseRegionUpdates): the count is read at its use
    // through its placeholder, because the checker binds only placeholders.
    struct RegionSoundUpdateDisabler
    {
        static void LockRegionUpdates() { _InterlockedIncrement(reinterpret_cast<long*>(&TESAudio_RegionSoundUpdateDisabler_iDisablerCount)); }
        static void ReleaseRegionUpdates() { _InterlockedDecrement(reinterpret_cast<long*>(&TESAudio_RegionSoundUpdateDisabler_iDisablerCount)); }

        static int iDisablerCount;
    };
}

template <class TEvent> class BSTEventSource;

// src: PDB 1.10.155 (members, the constructor)
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) : MenuName(arMenuName), Incrementing(abIncrementing) {}

    BSFixedString MenuName;
    bool Incrementing;
};

namespace
{
    // src: PC_PDB_2019 0x140c8f540
    void PauseUnpauseCategory(bool abPause, BSISoundCategory* apCategory, bool abFade, unsigned short ausFadeTime);

    namespace MenuModeHandler
    {
        // src: PC_PDB_2019 0x140c900d0
        void PauseUnpauseSFXCategories(bool abPause, unsigned short ausFadeTime);

        // src: PDB 1.10.155 (base; the size, 0x8)
        class MenuModeCounterListener : public BSTEventSink<MenuModeCounterChangedEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                      BSTEventSource<MenuModeCounterChangedEvent>* __formal);
        };
    }

    // src: PC_PDB_2019 0x140c8f5b0
    BSEventNotifyControl MenuModeHandler::MenuModeCounterListener::ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                                                BSTEventSource<MenuModeCounterChangedEvent>* __formal)
    {
        AutoMemContext memContext(MC_AUDIO_SOUND, false, __FILE__, __LINE__);

        if (aEvt.MenuName.pData == InterfaceStrings::QLoadingMenu().pData)
        {
            unsigned short ausFadeTime = aEvt.Incrementing ? DAT_145a6b074 : DAT_145a6b078;
            BGSSoundCategory* pCategory = BGSAudio::BGSAudio_QPauseDuringLoadingMenuCategory();
            BSISoundCategory* pSoundCategory = pCategory ? static_cast<BSISoundCategory*>(pCategory) : 0;
            // Q14: the event's incrementing flag, read before the category's null test, kept for the bytes (the PDB lists no such local)
            bool bIncrementing = aEvt.Incrementing;
            if (pSoundCategory)
            {
                BSSoundCategoryHandle categoryHandle(pSoundCategory);
                if (bIncrementing)
                    categoryHandle.Pause(false, ausFadeTime);
                else
                    categoryHandle.Unpause(false, ausFadeTime);
            }
            return Continue;
        }

        int iIncrement = aEvt.Incrementing ? 1 : -1;

        if (DAT_143787eb0.GetIsElement(aEvt.MenuName))
        {
            bool bWasRadioPaused = DAT_145a6b070 != 0;
            DAT_145a6b070 += iIncrement;
            bool bIsRadioPaused = DAT_145a6b070 != 0;
            if (bWasRadioPaused != bIsRadioPaused)
            {
                const PauseUICatsVisit itemVisit = { bIsRadioPaused };
                DAT_143787f40.ForEach(itemVisit);
            }
        }

        if (DAT_143787f10.GetIsElement(aEvt.MenuName))
        {
            return Continue;
        }

        if (!DAT_143787ee0.GetIsElement(aEvt.MenuName))
        {
            bool bWasPlayerPaused = DAT_145a6b06c != 0;
            DAT_145a6b06c += iIncrement;
            bool bIsPlayerPaused = DAT_145a6b06c != 0;
            if (bWasPlayerPaused != bIsPlayerPaused)
            {
                BGSSoundCategory* pCategory = BGSAudio::QPlayerVoiceSoundCategory();
                PauseUnpauseCategory(bIsPlayerPaused, pCategory ? static_cast<BSISoundCategory*>(pCategory) : 0, true, 0);
            }
        }

        bool bWasSFXPaused = DAT_145a6b068 != 0;
        DAT_145a6b068 += iIncrement;
        bool bIsSFXPaused = DAT_145a6b068 != 0;
        if (bWasSFXPaused != bIsSFXPaused)
        {
            PauseUnpauseSFXCategories(bIsSFXPaused, aEvt.Incrementing ? DAT_145a6b074 : DAT_145a6b078);
            BSAudioManager::BSAudioManager_QInstance().SetAudioThreadSleepTime(bIsSFXPaused ? DAT_143787e30 : DAT_143787e48);
            if (bIsSFXPaused)
                TESAudio::RegionSoundUpdateDisabler::LockRegionUpdates();
            else
                TESAudio::RegionSoundUpdateDisabler::ReleaseRegionUpdates();
        }

        return Continue;
    }
}
}   // namespace f4m_140c8f5b0

// @f4 0x140c90bd0
// `anonymous namespace'::RegisterAcousticChildMarker   tesaudio.cpp:1274
namespace f4m_140c90be0 {
// src: PC_PDB_2019 0x140c90be0

class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }
    operator unsigned int() const { return handle; }

    unsigned int handle;
};

extern unsigned int BSUntypedPointerHandle_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

extern char DAT_143784f0c[];
extern BSSpinLock DAT_145a6b3b8;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

struct BSTSetKeyValuePolicy {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel() {}
    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140c95bf0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class T>
class BSTSet;

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_143784f0c)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

protected:
    friend class BSTSet<typename Kernel::Key>;
    ~BSTScatterTableBase();
    bool SetAtImpl(const typename Kernel::Key& key, const typename Kernel::Value& value);

private:
    void Rehash();
};

template <class T>
class BSTSet {
public:
    bool Insert(const T& key) { return table.SetAtImpl(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<T>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace {

class ChildMarkerSet : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSet<BSPointerHandle<TESObjectREFR> > markers;
};

}  // namespace

typedef BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> > AcousticChildMapTable;

extern AcousticChildMapTable DAT_143787fb8;

namespace {

void RegisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef)
{
    BSTSmartPointer<ChildMarkerSet> spset;
    if (aSpaceRef == BSUntypedPointerHandle_hNull || aMarkerRef == BSUntypedPointerHandle_hNull)
        return;

    {
        BSAutoLock<BSSpinLock> lock(DAT_145a6b3b8);
        if (!DAT_143787fb8.GetAtImpl(aSpaceRef, spset)) {
            spset = new ChildMarkerSet();
            DAT_143787fb8.SetAt(aSpaceRef, spset);
        }
        spset->markers.Insert(aMarkerRef);
    }
}

}  // namespace
}   // namespace f4m_140c90be0

// @f4 0x140c90e30
// `anonymous namespace'::UnregisterAcousticChildMarker   tesaudio.cpp:1292
namespace f4m_140c90e40 {
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, BSUntypedPointerHandle<21,5>>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed) throw();
}

struct AlwaysMatchFunctor
{
};

namespace
{
    // src: PC_PDB_2019 (BSTSet<BSPointerHandle<TESObjectREFR>>: its capacity at 0x4, the free count at 0x8, the entries at 0x20)
    class ChildMarkerHandleSet
    {
    public:
        struct Entry;

        bool Remove(const BSPointerHandle<TESObjectREFR>& akKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            AlwaysMatchFunctor kFunctor;
            return BSTScatterTableKernel_ConditionalRemoveAt(pEntries, uiHash, akKey, kFunctor);
        }

        unsigned int size() const { return uiCapacity - uiFree; }

        bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const BSPointerHandle<TESObjectREFR>& akKey, AlwaysMatchFunctor& arFunctor) throw();   // ConditionalRemoveAt<AlwaysMatchFunctor>

        unsigned int uiPad00;      // 0x00
        unsigned int uiCapacity;   // 0x04
        unsigned int uiFree;       // 0x08
        unsigned int uiGood;       // 0x0c
        const void* pSentinel;     // 0x10
        unsigned __int64 uiPad18;  // 0x18
        Entry* pEntries;           // 0x20
    };

    // The child markers of one acoustic parent marker: a reference count, then the set of child references.
    class ChildMarkerSet
    {
    public:
        ~ChildMarkerSet() { BSTScatterTableBase_dtor(&kChildren); }

        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        static void BSTScatterTableBase_dtor(void* apSet) throw();   // ~BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>>>

        volatile long iRefCount;   // 0x00
        char cPad04[0x10 - 0x04];
        ChildMarkerHandleSet kChildren;   // 0x10: BSTSet<BSPointerHandle<TESObjectREFR>>
    };

    // src: PC_PDB_2019 (BSTSmartPointer<ChildMarkerSet, BSTSmartPointerIntrusiveRefCount>)
    class ChildMarkerSetPointer
    {
    public:
        ChildMarkerSetPointer() : pObject(0) {}
        ~ChildMarkerSetPointer()
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }

        ChildMarkerSetPointer& operator=(const ChildMarkerSetPointer& arPointer)
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld != arPointer.pObject)
            {
                ChildMarkerSet* pNew = arPointer.pObject;
                if (pNew)
                    _InterlockedIncrement(&pNew->iRefCount);
                pObject = pNew;
                if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                    delete pOld;
            }
            return *this;
        }

        ChildMarkerSet* pObject;
    };

    // src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>>: its capacity at
    // 0x0c, the end marker at 0x18, the entries at 0x28)
    class ChildMarkerMap
    {
    public:
        struct Entry
        {
            BSPointerHandle<TESObjectREFR> kKey;   // 0x00
            ChildMarkerSetPointer spValue;         // 0x08
            Entry* pNext;                          // 0x10
        };

        // Copies the parent's value out; false when the parent has none.
        bool GetAt(const BSPointerHandle<TESObjectREFR>& akKey, ChildMarkerSetPointer& arValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            const Entry* pEntry = Find(akKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arValue = pEntry->spValue;
            return bFound;
        }

        bool Remove(const BSPointerHandle<TESObjectREFR>& akKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            AlwaysMatchFunctor kFunctor;
            return kTable.BSTScatterTableKernel_ConditionalRemoveAt_2(kTable.pEntries, uiHash, akKey, kFunctor);
        }

    private:
        const Entry* Find(const BSPointerHandle<TESObjectREFR>& akKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (kTable.pEntries)
            {
                const Entry* pEntry = &kTable.pEntries[auiHash & (kTable.uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey.iBits == akKey.iBits)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != kTable.pEndMarker);
                }
            }
            return pFound;
        }

        // src: PC_PDB_2019 (BSTScatterTableKernel: its capacity at 0x4, the end marker at 0x10, the entries at 0x20)
        class Kernel
        {
        public:
            bool BSTScatterTableKernel_ConditionalRemoveAt_2(Entry* apEntries, unsigned int auiHash, const BSPointerHandle<TESObjectREFR>& akKey, AlwaysMatchFunctor& arFunctor) throw();   // ConditionalRemoveAt<AlwaysMatchFunctor>

            unsigned int uiPad00;      // 0x00
            unsigned int uiCapacity;   // 0x04
            unsigned int uiFree;       // 0x08
            unsigned int uiGood;       // 0x0c
            Entry* pEndMarker;         // 0x10
            unsigned __int64 uiPad18;  // 0x18
            Entry* pEntries;           // 0x20
        };

        void* pUnknown00;
        Kernel kTable;   // 0x08
    };
}

extern BSSpinLock DAT_145a6b3b8;        // AcousticChildLock
extern ChildMarkerMap DAT_143787fb0;    // the child markers of each acoustic parent marker

namespace
{
    // Unregisters a child marker from its acoustic parent marker, and forgets the parent once it has none left.
    // src: PC_PDB_2019 0x140c90e40
    void UnregisterAcousticChildMarker(BSPointerHandle<TESObjectREFR> aSpaceRef, BSPointerHandle<TESObjectREFR> aMarkerRef)
    {
        ChildMarkerSetPointer spChildren;
        BSAutoLock<BSSpinLock> kLock(DAT_145a6b3b8);
        if (DAT_143787fb0.GetAt(aSpaceRef, spChildren))
        {
            spChildren.pObject->kChildren.Remove(aMarkerRef);
            if (spChildren.pObject->kChildren.size() == 0)
                DAT_143787fb0.Remove(aSpaceRef);
        }
    }
}
}   // namespace f4m_140c90e40

// @f4 0x140c90fe0
// `anonymous namespace'::UpdateAcousticChildMarkers   tesaudio.cpp:1309
namespace f4m_140c90ff0 {
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, BSUntypedPointerHandle<21,5>>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed) throw();
}

namespace
{
    // The child markers of one acoustic parent marker: a reference count, then the set of child references.
    class ChildMarkerSet
    {
    public:
        ~ChildMarkerSet() { BSTScatterTableBase_dtor(&kChildren); }

        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        static void BSTScatterTableBase_dtor(void* apSet) throw();   // ~BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>>>

        volatile long iRefCount;   // 0x00
        char cPad04[0x10 - 0x04];
        char kChildren[0x30];      // 0x10: BSTSet<BSPointerHandle<TESObjectREFR>>
    };

    // The lambda that turns each child marker on or off: it captures the flag by reference.
    struct ActivateChildMarker
    {
        bool* pbActivate;
    };

    // src: PC_PDB_2019 (BSTSetBase<...>::SetForEachConstShimFunctor<lambda>: holds the lambda by pointer)
    struct SetForEachConstShimFunctor
    {
        ActivateChildMarker* pFunctor;
    };

    // BSTScatterTableBase<BSTSet<BSPointerHandle<TESObjectREFR>> traits>::ForEachImpl<SetForEachConstShimFunctor<lambda>>
    void BSTScatterTableBase_ForEachImpl_2(void* apSet, const SetForEachConstShimFunctor& arFunctor) throw();

    // src: PC_PDB_2019 (BSTSmartPointer<ChildMarkerSet, BSTSmartPointerIntrusiveRefCount>)
    class ChildMarkerSetPointer
    {
    public:
        ChildMarkerSetPointer() : pObject(0) {}
        ~ChildMarkerSetPointer()
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }

        ChildMarkerSetPointer& operator=(const ChildMarkerSetPointer& arPointer)
        {
            ChildMarkerSet* pOld = pObject;
            if (pOld != arPointer.pObject)
            {
                ChildMarkerSet* pNew = arPointer.pObject;
                if (pNew)
                    _InterlockedIncrement(&pNew->iRefCount);
                pObject = pNew;
                if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                    delete pOld;
            }
            return *this;
        }

        ChildMarkerSet* pObject;
    };

    // src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<ChildMarkerSet>>: its capacity at
    // 0x0c, the end marker at 0x18, the entries at 0x28)
    class ChildMarkerMap
    {
    public:
        struct Entry
        {
            BSPointerHandle<TESObjectREFR> kKey;   // 0x00
            ChildMarkerSetPointer spValue;         // 0x08
            Entry* pNext;                          // 0x10
        };

        // Copies the parent's value out; false when the parent has none.
        bool GetAt(const BSPointerHandle<TESObjectREFR>& akKey, ChildMarkerSetPointer& arValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
            const Entry* pEntry = Find(akKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arValue = pEntry->spValue;
            return bFound;
        }

    private:
        const Entry* Find(const BSPointerHandle<TESObjectREFR>& akKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey.iBits == akKey.iBits)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
                }
            }
            return pFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };
}

extern BSSpinLock DAT_145a6b3b8;        // AcousticChildLock
extern ChildMarkerMap DAT_143787fb0;    // the child markers of each acoustic parent marker

namespace
{
    // Turns the child markers of an acoustic parent marker on or off.
    // src: PC_PDB_2019 0x140c90ff0
    void UpdateAcousticChildMarkers(BSPointerHandle<TESObjectREFR> aSpaceRef, bool aActivate)
    {
        ChildMarkerSetPointer spChildren;
        BSAutoLock<BSSpinLock> kLock(DAT_145a6b3b8);
        if (DAT_143787fb0.GetAt(aSpaceRef, spChildren))
        {
            ActivateChildMarker kActivate = { &aActivate };
            SetForEachConstShimFunctor kShim = { &kActivate };
            BSTScatterTableBase_ForEachImpl_2(spChildren.pObject->kChildren, kShim);
        }
    }
}
}   // namespace f4m_140c90ff0

// @f4 0x140c92ff0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_26f296d4447897fe0edbd042418c4ea5> >   bstarray.h:614
namespace f4m_140c93000 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTArrayIterator: member, constructors, destructor, operator!=, operator* and operator++)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }

    T* pItem;
};

class lambda_26f296d4447897fe0edbd042418c4ea5;
class TESObjectREFR;
class BGSScene;
class TESTopic;
class BGSSoundOutput;

// src: PDB 1.10.155 (struct, member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: member, the constructors, the destructor and the
// assignment of a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (class BSSoundHandle: members and the default constructor)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

namespace TESAudio
{
    class VoiceCategoryMgmt
    {
    public:
        // src: PDB 1.10.155 (base, members and constructor; the size, 0x20)
        class SpeechEntry : public BSIntrusiveRefCounted
        {
        public:
            SpeechEntry(TESObjectREFR& arSpeaker, BSSoundHandle aVoiceSound, BGSScene* apScene, TESTopic* apTopic,
                        const BGSSoundOutput* apOutput);

            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SpeakerRef;  // 04
            BSSoundHandle VoiceSound;     // 08
            unsigned __int64 GraceEndTime;  // 10
            bool TreatAsDialogue;         // 18
            bool SceneInteresting;        // 19
            bool DoNotHighlight;          // 1a
            bool AvoidsDucking;           // 1b
            bool AtListener;              // 1c
        };
    };
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, operator[],
// RemoveAt, RemoveFast, Remove and the member template ConditionalRemove, private GetIndex and DestructItems)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        Remove(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiMove = size - auiIndex - auiCount;
        uiMove = uiMove < auiCount ? uiMove : auiCount;
        DestructItems(auiIndex, auiCount);
        MoveItems(auiIndex, size - uiMove, uiMove);
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        RemoveFast(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);

private:
    void MoveItems(unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount)
    {
        BSTArrayBase::MoveItems(this->QBuffer(), auiDestIndex, auiSrcIndex, auiCount, sizeof(T));
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pItem = &static_cast<T*>(this->QBuffer())[aiStartIndex];
        for (unsigned int uiIndex = 0; uiIndex < aiCount; ++uiIndex)
        {
            pItem->~T();
            ++pItem;
        }
    }

    unsigned int GetIndex(BSTArrayIterator<T> aIter) { return static_cast<unsigned int>(&(*aIter) - static_cast<T*>(this->QBuffer())); }
};

// src: PC_PDB_2019 (the shared map's name for the array element type the lambda takes)
struct SpeechPtr : BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>
{
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is TESAudio::UpdateVoiceCategories.
class lambda_26f296d4447897fe0edbd042418c4ea5
{
public:
    unsigned int& playerCount;
    unsigned int& semiDialogueCount;
    const NiPoint3& rlistnrPos;
    const float& voiceHighlightRadSq;
    unsigned int& highlightCount;
    class lambda_b8ce10882cabfc6ba6079006b52f6bde& interestingSceneCloseEnough;
    unsigned int& interestingCount;
    class lambda_804b1305ec1d678d7ab0e2f96e613f61& getSceneDistSq;
    const bool& isDialogueCamActive;

    int operator()(SpeechPtr& arEntry, bool* arbShouldRemove) const;
};


// src: PDB 1.10.155 0x140c93000 (BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove over the lambda)
void BSTArray_ConditionalRemove(BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>* apArray,
                   const lambda_26f296d4447897fe0edbd042418c4ea5& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> > curr = apArray->begin();
    int eResult = BSContainer::Continue;  // the functor's result, carried across calls to the loop head
    while (curr != apArray->end() && eResult == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(static_cast<SpeechPtr&>(*curr), &bshouldDelete);
        if (bshouldDelete)
        {
            BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> >& rCurr = curr;  // Q14: reference to the loop iterator, kept for the bytes (the PDB lists no such local); 507 B with it (exact), 505 B with the iterator assigned directly
            if (abRemoveFast)
                rCurr = apArray->RemoveFast(curr);
            else
                rCurr = apArray->RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace f4m_140c93000

// @f4 0x140c9bec0
// TESAudio::DuckingMgmt::InstancedIni::HandleINIChange   tesaudio.cpp:2414
namespace f4m_140c9bed0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry {
    bool IsOccupied() const { return pNext != 0; }

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    bool GetValue(const K& akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->IsOccupied()) {
                do {
                    if (pEntry->key == akKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            arValue = pResult->value;
        return bFound;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiCapacity;   // +0x0C
    uint32_t uiFree;       // +0x10
    uint32_t uiGood;       // +0x14
    Entry* pSentinel;      // +0x18
    uint64_t uiPad20;
    Entry* pEntries;       // +0x28
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni {
public:
    virtual void Unknown00(const Setting& arSetting) = 0;  // the only slot; pure in this class

    static void HandleINIChange(const Setting& arSetting);
};
}
}

extern BSTHashMap<const Setting*, TESAudio::DuckingMgmt::InstancedIni*> DuckingMgmt_InstancedIni_IILookupMap;  // instance for each setting
extern BSSpinLock DuckingMgmt_InstancedIni_IILookupLock;  // guards DuckingMgmt_InstancedIni_IILookupMap

// src: PC_PDB_2019 0x140c9bed0
void TESAudio::DuckingMgmt::InstancedIni::HandleINIChange(const Setting& arSetting)
{
    BSAutoLock<BSSpinLock> kAutoLock(DuckingMgmt_InstancedIni_IILookupLock);
    InstancedIni* pIni = 0;
    if (DuckingMgmt_InstancedIni_IILookupMap.GetValue(&arSetting, pIni) && pIni)
        pIni->Unknown00(arSetting);
}
}   // namespace f4m_140c9bed0

// @f4 0x140c9cb70
// `anonymous namespace'::TESAudioInitialLoadListener::ProcessEvent   tesaudio.cpp:868
namespace f4m_140c9cb80 {
// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // Frees the buffer and empties the array.
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSIReverbType, BSISoundCategory: interfaces)
class BSIReverbType
{
public:
    void* pVTable;
};

class BSISoundCategory
{
public:
    void* pVTable;
};

class BSISoundOutputModel;

// src: PC_PDB_2019 (BGSReverbParameters: its BSIReverbType at 0x20)
class BGSReverbParameters
{
public:
    char cFormData[0x20];
    BSIReverbType kReverbType;   // 0x20
};

// src: PC_PDB_2019 (BGSSoundCategory: its BSISoundCategory at 0x30)
class BGSSoundCategory
{
public:
    char cFormData[0x30];
    BSISoundCategory kSoundCategory;   // 0x30
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    void SetSpeedOfSound(float afSpeed);
    void ApplyReverbType(unsigned char aeType, const BSIReverbType* apReverb, unsigned __int64 auiFadeTime);
};

// src: PC_PDB_2019 (BSSoundCategoryHandle)
class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeTime);

    BSISoundCategory* pCategory;
};

// Not in the shared symbol map under their own names: BSAudioManager::QPlatformInstance,
// BGSAudio::QNonDialogVoiceSoundCategory and BGSAudio::QMasterSoundCategory.
BSAudioManager* BSAudioManager_QInstance();
BGSSoundCategory* BGSAudio_QNonDialogVoiceSoundCategory();
BGSSoundCategory* BGSAudio_QMasterSoundCategory();

namespace BGSAudio
{
    float QPipboyRadioMinFrequency();
    BGSReverbParameters* QPlayerVoiceHelmetReverb();
    void RegisterAllKeywordMappings();
}

namespace TESAudio
{
    class ScriptedMusicState;

    void ApplyAllCategoryPrefSettings();
}

// TESObjectREFR_Events::UnregisterForLoadGame (not in the shared symbol map under its own name).
void TESObjectREFR_Events_RegisterForLoadGame(TESAudio::ScriptedMusicState* apListener);

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1,
};

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& akEvent, BSTEventSource<Event>* apSource);
};

template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct BGSHotloadCompletedEvent;

namespace MainStatus
{
    // src: PC_PDB_2019 (MainStatus::StageEvent)
    struct StageEvent
    {
        enum Stage
        {
            STAGE_DATA_LOADED = 2,
        };

        Stage eStage;
    };
}

// The lambda in TESAudio.cpp that handles each sound output model form.
class lambda_4d88665955b24f4419cc9141728c4f9c
{
};

// src: PC_PDB_2019 (TESDataHandler: the hotload event source)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>
{
public:
    // ForEachFormOfType<lambda_4d88665955b24f4419cc9141728c4f9c> (not in the shared symbol map under its own name).
    void TESDataHandler_ForEachFormOfType(unsigned int auiFormType, lambda_4d88665955b24f4419cc9141728c4f9c& arFunctor);
};

extern bool DAT_145a6b062;                                          // ESMLoaded
extern BSISoundCategory* DAT_145a6b0d8;                             // NonDialogSubCategory::pNonDialogVoiceCategory
extern BSTArray<BSISoundOutputModel*> DAT_145a6b118;                // PlayerOPMMgr::OPMArray
extern TESDataHandler* DAT_1458cf080;                               // TESDataHandler::pinstanceS
extern BSTEventSink<BGSHotloadCompletedEvent> DAT_143787f70;        // PlayerOPMMgr::TheHotloadRefresher
extern BSSpinLock DAT_145a6b3b0;                                    // AllAudioPauseLock
extern int DAT_145a6b0d0;                                           // AllAudioPauseCount
extern TESAudio::ScriptedMusicState* DAT_1459da110;                 // TESAudio::ScriptedMusicState::pinstanceS
extern void* DAT_145a6b0c8;                                         // pNoActivationSound

namespace
{
    void ScrubSettings();

    namespace MenuModeHandler
    {
        void InitSDM();
    }

    // src: PC_PDB_2019 (TESAudioInitialLoadListener)
    class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent& akEvent, BSTEventSource<MainStatus::StageEvent>* apSource);
    };

    // Once the data files are loaded: sets up the audio from the default objects (radio speed, helmet reverb, keyword
    // mappings, category settings), gathers the output models, listens for hotloads, unpauses the master category if
    // the audio is paused and drops the music state's load-game registration.
    // src: PC_PDB_2019 0x140c9cb80
    BSEventNotifyControl TESAudioInitialLoadListener::ProcessEvent(const MainStatus::StageEvent& akEvent,
                                                                    BSTEventSource<MainStatus::StageEvent>* apSource)
    {
        ScopedMemoryContext kContext(0x2f);
        if (akEvent.eStage == MainStatus::StageEvent::STAGE_DATA_LOADED)
        {
            DAT_145a6b062 = true;
            BSAudioManager_QInstance()->SetSpeedOfSound(BGSAudio::QPipboyRadioMinFrequency());
            BGSSoundCategory* pNonDialog = BGSAudio_QNonDialogVoiceSoundCategory();
            DAT_145a6b0d8 = pNonDialog ? &pNonDialog->kSoundCategory : 0;
            BGSReverbParameters* pReverb = BGSAudio::QPlayerVoiceHelmetReverb();
            BSAudioManager_QInstance()->ApplyReverbType(1, pReverb ? &pReverb->kReverbType : 0, 0);
            BGSAudio::RegisterAllKeywordMappings();
            ScrubSettings();
            TESAudio::ApplyAllCategoryPrefSettings();
            MenuModeHandler::InitSDM();
            DAT_145a6b118.Clear();
            lambda_4d88665955b24f4419cc9141728c4f9c kAddOutputModel;
            DAT_1458cf080->TESDataHandler_ForEachFormOfType(0x87, kAddOutputModel);
            DAT_1458cf080->RegisterSink(&DAT_143787f70);
            {
                BSAutoLock<BSSpinLock> kLock(DAT_145a6b3b0);
                if (DAT_145a6b0d0 > 0)
                {
                    BGSSoundCategory* pMaster = BGSAudio_QMasterSoundCategory();
                    if (pMaster)
                    {
                        BSISoundCategory* pMasterCategory = &pMaster->kSoundCategory;
                        if (pMasterCategory)
                        {
                            BSSoundCategoryHandle kHandle(pMasterCategory);
                            kHandle.Pause(false, 0);
                        }
                    }
                }
            }
            TESObjectREFR_Events_RegisterForLoadGame(DAT_1459da110);
            DAT_145a6b0c8 = 0;
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace f4m_140c9cb80

// @f4 0x140c9d3a0
// TESAudio::DuckingMgmt::InstancedIni::RegisterII   tesaudio.cpp:2406
namespace f4m_140c9d3b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;

template <class E>
struct BSTScatterTableHeapAllocator;

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;
    typedef typename Traits::entry_type Entry;

    struct NoOpPreviousValueFunctor {
    };

    template <class F>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const K& akKey, const V& akValue, F& arFunctor);

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad18;
    Entry* pEntries;
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni;
}
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;

    static unsigned int CalculateHash(const K& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        return uiHash;
    }

private:
    friend class TESAudio::DuckingMgmt::InstancedIni;
    void Rehash();
};

typedef BSTScatterTableTraits<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const Setting*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTScatterTableDefaultKVStorage> >, 8>
    IniMapTraits;

class IniMap {
public:
    uint64_t uiPad00;
    BSTScatterTableBase<IniMapTraits> kTable;
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni {
public:
    virtual void Unknown00(const Setting& arSetting) = 0;

protected:
    static void RegisterII(const Setting* apINI, InstancedIni* apInstance);
};
}
}

extern IniMap DuckingMgmt_InstancedIni_IILookupMap;      // instance for each setting
extern BSSpinLock DuckingMgmt_InstancedIni_IILookupLock;  // guards DuckingMgmt_InstancedIni_IILookupMap

// src: PC_PDB_2019 0x140c9d3b0
void TESAudio::DuckingMgmt::InstancedIni::RegisterII(const Setting* apINI, InstancedIni* apInstance)
{
    const Setting* pKey = apINI;
    BSAutoLock<BSSpinLock> kAutoLock(DuckingMgmt_InstancedIni_IILookupLock);
    unsigned int uiHash = BSTScatterTableBase<IniMapTraits>::CalculateHash(pKey);
    BSTScatterTableKernel<IniMapTraits>::NoOpPreviousValueFunctor kFunctor;
    while (!DuckingMgmt_InstancedIni_IILookupMap.kTable.SetAt(DuckingMgmt_InstancedIni_IILookupMap.kTable.pEntries, uiHash, apINI, apInstance, kFunctor))
        DuckingMgmt_InstancedIni_IILookupMap.kTable.Rehash();
}
}   // namespace f4m_140c9d3b0
