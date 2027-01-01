#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"

class BSAnimationGraphManager;
class BSFixedString;
class LipSynchAnim;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationSystemUtils { template <class T> struct SetGraphVariableFunctor; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace LipSynchAnimDB { struct DBTraits; }
namespace NonMorphFaceManagement { struct InstanceData; }

namespace `anonymous-namespace' {

struct NMFM_InternalInstanceData {
    NMFM_InternalInstanceData(unsigned int);
    ~NMFM_InternalInstanceData();
    `anonymous-namespace'::NMFM_InternalInstanceData * pNext;  // 0x0
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spGraphManager;  // 0x8
    float * pChannelData;  // 0x10
    BSFixedString * pChannelNames;  // 0x18
    BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hAnim;  // 0x20
    BSSoundHandle hSound;  // 0x28
    unsigned int uiNumChannels;  // 0x30
    float fLipTime;  // 0x34
};

struct EachGraphMgrFunctor {
    EachGraphMgrFunctor(const `anonymous-namespace'::EachGraphMgrFunctor &);
    EachGraphMgrFunctor(AnimationSystemUtils::SetGraphVariableFunctor<float> &);
    BSContainer::ForEachResult operator()(BSAnimationGraphManager &);
    `anonymous-namespace'::EachGraphMgrFunctor & operator=(const `anonymous-namespace'::EachGraphMgrFunctor &);
    AnimationSystemUtils::SetGraphVariableFunctor<float> & rFunctor;  // 0x0
};

}  // namespace `anonymous-namespace'

namespace NonMorphFaceManagement {

struct InternalManagement {
    static `anonymous-namespace'::NMFM_InternalInstanceData * GetRawData(const NonMorphFaceManagement::InstanceData & arData);
    static void SetRawData(NonMorphFaceManagement::InstanceData & arData, `anonymous-namespace'::NMFM_InternalInstanceData * apData);
};

}  // namespace NonMorphFaceManagement
