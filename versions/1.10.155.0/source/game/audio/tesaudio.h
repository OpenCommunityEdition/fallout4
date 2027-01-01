#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"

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
    static void LockRegionUpdates() { BSAtomicIncrement(iDisablerCount); }
    static void ReleaseRegionUpdates() { BSAtomicDecrement(iDisablerCount); }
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

class ScriptedMusicState : public BSTSingletonSDM<TESAudio::ScriptedMusicState, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<TESLoadGameEvent> {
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
