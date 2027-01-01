#pragma once
#include "bssystem/bsfixedstring.h"

class BSISoundDescriptor;
namespace BSExternalAudioIO { class ExternalIOInterface; }

struct BSAudioCallbacks {
    static void DoNothingPostProcessFunc() {}
    BSAudioCallbacks() : pfnIDCallback(0), pfnNameCallback(0), pPostProcessCallback(DoNothingPostProcessFunc) {}
    bool (*pfnIDCallback)(unsigned int, const BSISoundDescriptor *&);  // 0x0
    bool (*pfnNameCallback)(const char *, const BSISoundDescriptor *&);  // 0x8
    void (*pPostProcessCallback)();  // 0x10
};

struct BSAudioInit {
    BSAudioInit() :
        pExtIOInterface(nullptr), uiInitialCacheSize(0), uiMaxAudioCacheSize(0), uiMaxSizeForCachedSound(0), uiAudioHWThread(0),
        uiStreamingThreshold(0xFFFFFFFF), fDefaultMasterVolume(1.0f), bRunDisabled(false), bEnableAudioCache(false), bEnableAsyncLoads(false) {}
    BSAudioCallbacks AudioCallbacks;  // 0x0
    BSFixedString SystemName;  // 0x18
    BSFixedString MissingAssetSoundFile;  // 0x20
    const BSExternalAudioIO::ExternalIOInterface * pExtIOInterface;  // 0x28
    unsigned int uiInitialCacheSize;  // 0x30
    unsigned int uiMaxAudioCacheSize;  // 0x34
    unsigned int uiMaxSizeForCachedSound;  // 0x38
    unsigned int uiAudioHWThread;  // 0x3c
    unsigned int uiStreamingThreshold;  // 0x40
    float fDefaultMasterVolume;  // 0x44
    bool bRunDisabled;  // 0x48
    bool bEnableAudioCache;  // 0x49
    bool bEnableAsyncLoads;  // 0x4a
};

enum SOUND_MSG {
    MINVALID_MSG,
    MINITIALIZE_PLATFORM,
    MTERMINATE_THREAD,
    MEND_INITIALIZATION_MESSAGES,
    MBEGIN_VALID_CATEGORY_MESSAGES = 3,
    MCATEGORY_FREQUENCY_MULT,
    MEND_VALID_CATEGORY_MESSAGES,
    MMUTE,
    MUNMUTE,
    MPLAY,
    MPAUSE,
    MUNPAUSE,
    MSTOP,
    MPLAY_AFTER,
    MSET_VOLUME,
    MFADE_VOLUME,
    MSET_FREQUENCY,
    MSET_FREQUENCY_VARIANCE,
    MVOLUME_LEVELS_CHANGED,
    MFADE_TO,
    MSET_POS,
    MSET_BEAM_END,
    MSET_STATIC_ATTENUATION,
    MADD_SOUND_TO_LIST,
    MADD_SYNCED_PLAYBACK_SOUND,
    MRELEASE_SOUND_ID,
    MNON_FORWARDING_RELEASE_ID,
    MRELEASE_ALL,
    MRELEASE_GAMESOUND,
    MREGISTER_MOVING_SOUND,
    MUNREGISTER_MOVING_SOUND,
    MSTOP_MOVING_SOUNDS_ON_TARGET,
    MSWAP_MOVING_SOUND_TARGET,
    MSUSPEND_THREAD,
    MSET_LISTENER_POSITION,
    MSET_LISTENER_ORIENTATION_FRONT,
    MSET_LISTENER_ORIENTATION_TOP,
    MSET_COMPLETION_CALLBACK,
    MSEEK,
    MSET_AT_LISTENER,
    MSET_PRIORITY,
    MINVALIDATE_SOURCE,
    MSET_SPEED_OF_SOUND,
#ifdef BETAVERSION
    MDEBUG_ENABLE,
    MDEBUG_COLLECT,
    MDEBUG_DISABLE,
    MDUMP_SOUND_MAP,
#endif
    MSET_CATEGORY,
    MSET_OUTPUT_MODEL,
    MSET_EFFECT_CHAIN,
    MSET_REVERB_INDEX,
    MCATEGORY_MESSAGE,
    MCATEGORY_FADE,
    MCLONE_SOUND,
    MSET_OPM_FREQUENCY_OVERRIDE,
    MSET_LOCATION_OVERRIDE,
    MCLEAR_LOCATION_OVERRIDE,
    MMESSAGE_TOTAL,
};

namespace BSAudioDebug {

enum DATA_COLLECT_TYPE {
    PLAYING,
    CACHED,
    COUNT,
};

}  // namespace BSAudioDebug
