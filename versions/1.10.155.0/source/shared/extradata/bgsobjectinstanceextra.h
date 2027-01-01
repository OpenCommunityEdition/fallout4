#pragma once
#include "bsmain/bsmodeldb.h"
#include "shared/extradata/extradatalist.h"

class Actor;
class ActorValueInfo;
class BGSAttachParentArray;
class BGSLoadFormBuffer;
class BGSObjectInstanceExtra;
class BGSSaveFormBuffer;
class BSDataBufferHeapAllocator;
class BSFadeNode;
class NiNode;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
struct INSTANCE_FILTER;
struct QueueData;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, class U> class BSTDataBuffer;
namespace BGSMod { struct ObjectIndexData; }
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSMod { namespace Template { class Item; }}
namespace BSModelDB { class HandleListHead; }
namespace TESModelDB { class TESQueuedHandles; }

class BGSObjectInstanceExtra : public BSExtraData {
public:
    typedef BSTDataBuffer<1, BSDataBufferHeapAllocator> ModValues;
    typedef BGSMod::ObjectIndexData ModIndexData;
    typedef BGSMod::Template::Item TemplateItem;
    BGSObjectInstanceExtra(const BGSObjectInstanceExtra & arCopy);
    BGSObjectInstanceExtra(const BGSMod::Template::Item * apItem, TESForm * apParentForm, const INSTANCE_FILTER * apFilter);
    BGSObjectInstanceExtra();
    virtual ~BGSObjectInstanceExtra();
    unsigned short QItemIndex() const;
    const BGSMod::Template::Item * GetItem(const TESBoundObject & arObject) const;
    unsigned int GetNumMods(bool abIgnoreCollections) const;
    unsigned int Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> & arQueue, BSModelDB::DBTraits::ArgsType & arArgs, bool aForPlayer);
    unsigned int Queue(const QueueData & arData) const;
    unsigned int Queue(TESModelDB::TESQueuedHandles & arQueue, BSModelDB::DBTraits::ArgsType & arArgs, bool aForPlayer) const;
    unsigned int Attach3D(QueueData & arData) const;
    unsigned int LoadAndAttach3D(NiNode * apParent, const BSModelDB::DBTraits::ArgsType & arArgs, TESObjectREFR * apOwnerRef, BSModelDB::HandleListHead * apHandleList, bool abFirstPerson, const TBO_InstanceData * apOverrideInstanceData, bool aForceHiResLOD) const;
    void AddMod(const BGSMod::Attachment::Mod & arNewMod, unsigned char ucAttachIndex, unsigned char aucRank, bool abRemoveInvalidMods);
    bool HasMod(const BGSMod::Attachment::Mod & arSearchMod);
    unsigned int RemoveMod(const BGSMod::Attachment::Mod * apMod, unsigned char aucAttachIndex);
    unsigned int RemoveInvalidMods(const BGSAttachParentArray * apBaseObjectParentA);
    static unsigned int TryQueue(const QueueData & arData);
    static unsigned int TryAttach3D(QueueData & arData);
    static BGSObjectInstanceExtra * MakeCopy(const BSExtraData & arCopy);
    static BGSMod::Attachment::Mod * GetModFromID(unsigned int auiID);
    static bool AttachModToReference(TESObjectREFR & arRef, BGSMod::Attachment::Mod & arNewMod, unsigned int uiAttachIndex, unsigned int auiRank);
    static bool AlreadyAttached(const BSFadeNode & arRoot, const BGSMod::Attachment::Mod & arMod, const char * apSuffix);
    bool GenerateName(const TESBoundObject & arObject, TBO_InstanceData * apInstanceData, BSStringT<char, -1, DynamicMemoryManagementPol> & arOut);
    bool RemoveModsOnLimb(Actor & arActor, const ActorValueInfo & arActorValue, unsigned int & arModsRemaining, BSScrapArray<const BGSMod::Attachment::Mod *> * apModsRemoved);
    bool UpdateLimbSubsegmentDamage(Actor & arActor, const ActorValueInfo & arActorValue, float aOriginalCondition, float aNewCondition);
    void RecreateSubsegmentDamage(const TESObjectREFR & arRef, bool abForce) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void CreateBaseInstanceData(const TESBoundObject * apObject, BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> & arpInstanceData) const;
    virtual bool CompareForUI(const BSExtraData * apCompare) const;
private:
    virtual bool CompareImpl(const BSExtraData & arCompare) const;
    const BSTDataBuffer<1, BSDataBufferHeapAllocator> * pValues;  // 0x18
    unsigned short usItemIndex;  // 0x20
};
