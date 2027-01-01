#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"

#undef BS_FILE
#ifdef BS_ALT_TESAUDIO   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\misc\\../Audio/TESAudio.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\audio\\TESAudio.h"
#endif

class BGSLoadGameBuffer;
class BGSMusicType;
class BGSSaveGameBuffer;
struct TESLoadGameEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace TESAudio { class ScriptedMusicState; struct RegionSoundUpdateDisabler; }

namespace TESAudio {

struct RegionSoundUpdateDisabler {
private:
    RegionSoundUpdateDisabler(const TESAudio::RegionSoundUpdateDisabler &);
public:
    RegionSoundUpdateDisabler();
    ~RegionSoundUpdateDisabler();

    static void LockRegionUpdates() {
        BSAtomicIncrement(iDisablerCount);
        BSASSERT(60, iDisablerCount > 0, "Bad instance count.");
    }

    static void ReleaseRegionUpdates() {
        int iCount = BSAtomicDecrement(iDisablerCount);
        BSASSERT(61, iCount >= 0, "Bad instance count.");
    }

    static bool QRegionUpdatesDisabled() { return iDisablerCount > 0; }
private:
    const TESAudio::RegionSoundUpdateDisabler &operator=(const TESAudio::RegionSoundUpdateDisabler &);
public:
    static int iDisablerCount;
};

enum CategoryDuckingType {
    HOLOTAPE_PROGRAM,
    HOLOTAPE_SCENE,
    DIALOGUE_MENU,
    SEMIDIALOGUE,
    DIALOGUE_CAM,
    INTERESTING_NONDIALOGUE,
    HIGHLIGHT_NEARBY,
};

// Each type makes the other sound categories quieter while it is active.
void InitCategoryDucking();
void UpdateCategoryDucking();
void ActivateCategoryDucking(CategoryDuckingType);
void DisableCategoryDucking(CategoryDuckingType);

class ScriptedMusicState : public BSTSingletonSDM<TESAudio::ScriptedMusicState, BSTSingletonSDMOpStaticBuffer>,
        public BSTEventSink<TESLoadGameEvent> {
public:
    ScriptedMusicState();
    virtual ~ScriptedMusicState();
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent &, BSTEventSource<TESLoadGameEvent> *);
    void Add(BGSMusicType *apToAdd);
    void Remove(BGSMusicType *apToRemove);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void Revert();
private:
    BSTSmallArray<BGSMusicType *, 2> CurrentTypesA;
};

}  // namespace TESAudio
