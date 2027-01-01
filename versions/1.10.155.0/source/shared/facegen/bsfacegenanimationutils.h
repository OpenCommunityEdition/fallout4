#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesnpcdef.h"

class LipSynchAnim;
namespace BSFaceGenAnimationUtils { struct UpdateChannelsFromLipFile; }
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSFaceGenAnimationUtils {

struct UpdateChannelsFromLipFile {
private:
    UpdateChannelsFromLipFile(const BSFaceGenAnimationUtils::UpdateChannelsFromLipFile &);
public:
    UpdateChannelsFromLipFile(const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > & arhLip, BSSoundHandle ahSound, float * apSpeechChannelData, unsigned int auiNumChannels, float afCurrentSpeechTime, float * apEmotionalData, SEX aeSex);
    UpdateChannelsFromLipFile(const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > & arhLip, BSSoundHandle ahSound, float * apSpeechChannelData, unsigned int auiNumChannels, float afCurrentSpeechTime);
private:
    BSFaceGenAnimationUtils::UpdateChannelsFromLipFile & operator=(const BSFaceGenAnimationUtils::UpdateChannelsFromLipFile &);
public:
    const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > & hLip;  // 0x0
    BSSoundHandle hSound;  // 0x8
    float * pSpeechChannelData;  // 0x10
    float * pEmotionalData;  // 0x18
    unsigned int uiNumChannels;  // 0x20
    float fCurrentTime;  // 0x24
    const float fBlendInTime;  // 0x28
    const float fBlendOutTime;  // 0x2c
    SEX eSex;  // 0x30
};

enum UpdateFromLipResult {
    ChannelsChanged,
    ChannelsUnchanged,
    LipFileNotAvailable = -1,
};

}  // namespace BSFaceGenAnimationUtils
