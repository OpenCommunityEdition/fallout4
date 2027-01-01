#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTEventSource.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x140c3ad90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c3ada0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3ada0

// @f4 0x140c3ade0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c3adf0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c3adf0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c3adf0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c3adf0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c3adf0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c3adf0** item)
{
    EntryManager140c3adf0* manager = DAT_1458cd0a0;
    Entry140c3adf0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c3adf0

// @f4 0x140c3ae30
// PipboyPlayerInfoData::PipboyPlayerInfoData   pipboyplayerinfodata.cpp:76
namespace f4m_140c3ae40 {
struct PipboyObject;
struct PipboyDataGroupArg_FUN_140c05010;

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct ActorValueEvents { struct ActorValueChangedEvent; };
struct BGSInventoryListEvent { struct Event; };
struct ActorEquipManagerEvent { struct Event; };
struct LevelIncrease { struct Event; };
struct PerkPointIncreaseEvent;
struct PerkValueEvents { struct PerkEntryUpdatedEvent; };
struct HourPassed { struct Event; };
struct SPECIALMenuEvent { struct NameChangedEvent; };
struct PlayerUpdateEvent;
struct BGSInventoryItemEvent { struct Event; };
struct PlayerActiveEffectChanged { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct PlayerDifficultySettingChanged { struct Event; };

// src: RTTI (PipboyPlayerInfoData and its event sink vtables)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    PipboyPlayerInfoData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyPlayerInfoData();
    PipboyObject* playerInfoObject;
};

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), playerInfoObject(parent)
{
}
}   // namespace f4m_140c3ae40

// @f4 0x140c3bb30
// PipboyPlayerInfoData::DoClearData   pipboyplayerinfodata.cpp:83
namespace f4m_140c3bb40 {
// PipboyPlayerInfoData_DoClearData: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140c3bb40 {
    uint64_t unk00;  // 00

    void PipboyObject_Clear();
};

struct Object_140c3bb40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140c3bb40* inner;  // 100

    void PipboyPlayerInfoData_DoClearData();
};

void Object_140c3bb40::PipboyPlayerInfoData_DoClearData()
{
    inner->PipboyObject_Clear();
}
}   // namespace f4m_140c3bb40

// @f4 0x140c3bb50
// PipboyPlayerInfoData::DoClearSink   pipboyplayerinfodata.cpp:91
namespace f4m_140c3bb60 {
class PipboyThrottleManager;
class PipboyObject;
class TESObjectREFR;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// src: RTTI (class key and template parameter)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: PC_PDB_2019 (BSTEventSource<T>::UnregisterSink)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorEquipManagerEvent
{
    struct Event;
}
namespace LevelIncrease
{
    struct Event;
}
struct PerkPointIncreaseEvent;
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
}
namespace HourPassed
{
    struct Event;
}
namespace SPECIALMenuEvent
{
    struct NameChangedEvent;
}
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent
{
    struct Event;
}
namespace PlayerActiveEffectChanged
{
    struct Event;
}
namespace PlayerCharacterQuestEvent
{
    struct Event;
}
namespace PlayerDifficultySettingChanged
{
    struct Event;
}

// src: PC_PDB_2019 (class name)
class TESObjectREFR
{
public:
    // src: PC_PDB_2019 (TESObjectREFR::UnregisterInventoryEventSink)
    void UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event>* sink);

    uint64_t unk00;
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
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueChangedEventSource; // 60  src: RTTI (base class)
};

// The player reference: its perk entry event source and a second reference that also reports inventory changes.
// src: reasoned name
struct PlayerReference_140c3bb60 : public TESObjectREFR
{
    uint64_t unk0x68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> perkEntryUpdatedEventSource; // 220  src: reasoned name
    uint64_t unk0x228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    TESObjectREFR* inventoryRef; // D80  src: reasoned name
};

// src: reasoned name
struct EquipManager_140c3bb60
{
    uint64_t unk00;
    BSTEventSource<ActorEquipManagerEvent::Event> equipEventSource; // 08  src: reasoned name
};

// src: reasoned name
struct PerkPointEventSourceHolder_140c3bb60
{
    uint64_t unk00;
    uint64_t unk08;
    BSTEventSource<PerkPointIncreaseEvent> perkPointIncreaseEventSource; // 10  src: reasoned name
};

// src: reasoned name
struct PlayerUpdateEventSourceHolder_140c3bb60
{
    uint64_t unk00;
    uint64_t unk08;
    BSTEventSource<PlayerUpdateEvent> playerUpdateEventSource; // 10  src: reasoned name
};

extern PlayerReference_140c3bb60* pPlayer_f;
extern EquipManager_140c3bb60* DAT_1459d75c8;
extern PerkPointEventSourceHolder_140c3bb60* DAT_145a69a68;
extern PlayerUpdateEventSourceHolder_140c3bb60* DAT_145a697b0;

void PlayerCharacterQuestEvent_UnregisterSink(BSTEventSink<PlayerCharacterQuestEvent::Event>* sink);
void SPECIALMenuEvent_UnregisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* sink);
void LevelIncrease_UnregisterSink(BSTEventSink<LevelIncrease::Event>* sink);
void HourPassed_UnregisterSink(BSTEventSink<HourPassed::Event>* sink);
void BGSInventoryItemEvent_UnregisterSink(BSTEventSink<BGSInventoryItemEvent::Event>* sink);
void PlayerActiveEffectChanged_UnregisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* sink);
void PlayerDifficultySettingChanged_UnregisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);

// src: PC_PDB_2019 (class name)
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool force);
    virtual void DoClearSink();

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
    uint64_t unk88;
    uint64_t unk90;
};

// src: PC_PDB_2019 (class name)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
public:
    // src: PC_PDB_2019 0x140c3bb60
    virtual void DoClearSink();
};

// Unregisters the data group from every event source it listens to.
// src: PC_PDB_2019 0x140c3bb60
void PipboyPlayerInfoData::DoClearSink()
{
    if (pPlayer_f)
    {
        pPlayer_f->actorValueChangedEventSource.UnregisterSink(this);
        pPlayer_f->perkEntryUpdatedEventSource.UnregisterSink(this);
        pPlayer_f->UnregisterInventoryEventSink(this);
        if (pPlayer_f->inventoryRef)
        {
            pPlayer_f->inventoryRef->UnregisterInventoryEventSink(this);
        }
    }
    PlayerCharacterQuestEvent_UnregisterSink(this);
    SPECIALMenuEvent_UnregisterSink(this);
    DAT_1459d75c8->equipEventSource.UnregisterSink(this);
    BSTEventSink<PerkPointIncreaseEvent>* perkPointSink = this;
    if (DAT_145a69a68)
    {
        DAT_145a69a68->perkPointIncreaseEventSource.UnregisterSink(perkPointSink);
    }
    LevelIncrease_UnregisterSink(this);
    HourPassed_UnregisterSink(this);
    BSTEventSink<PlayerUpdateEvent>* playerUpdateSink = this;
    if (DAT_145a697b0)
    {
        DAT_145a697b0->playerUpdateEventSource.UnregisterSink(playerUpdateSink);
    }
    BGSInventoryItemEvent_UnregisterSink(this);
    PlayerActiveEffectChanged_UnregisterSink(this);
    PlayerDifficultySettingChanged_UnregisterSink(this);
}
}   // namespace f4m_140c3bb60

// @f4 0x140c3bcf0
// PipboyPlayerInfoData::QDataObject   pipboyplayerinfodata.cpp:117
namespace f4m_140c3bd00 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void* PipboyPlayerInfoData_QDataObject(Obj* self) { return self->m_value; }
}   // namespace f4m_140c3bd00

// @f4 0x140c3bd00
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:352
namespace f4m_140c3bd10 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140c3bd10Entry {
    const char* key;
    PipboyValue* value;
    Unknown140c3bd10Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140c3bd10Iterator {
    explicit Unknown140c3bd10Iterator(Unknown140c3bd10Entry* entry) : entry(entry) {}

    Unknown140c3bd10Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140c3bd10MemberMap {
    Unknown140c3bd10Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140c3bd10Entry* found = nullptr;
        if (entries) {
            Unknown140c3bd10Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c3bd10Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c3bd10Entry* sentinel;
    void* unk20;
    Unknown140c3bd10Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown140c3bd10MemberMap MemberMap;
};

// Sent when the player gains perk points.  src: PC_PDB_2019 (PerkPointIncreaseEvent)
struct PerkPointIncreaseEvent {
    uint8_t _PerkCount;
};

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {

// Sent when the player levels up.  src: PC_PDB_2019 (LevelIncrease::Event)
struct Event {
    uint32_t uiNewLevel;
};

}
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class PlayerUpdateEvent;
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}
namespace PlayerCharacterQuestEvent {
struct Event;
}
namespace PlayerDifficultySettingChanged {
struct Event;
}

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    // LockDataGroup and UnlockDataGroup.  src: PC_PDB_2019 0x140c05110, 0x140c05130
    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();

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
    uint64_t unk88;
    uint64_t unk90;
};

// The player info data's level key.
extern const BSFixedString PipboyPlayerInfoData_LevelKeySC;

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event& rEvent, BSTEventSource<LevelIncrease::Event>*);

private:
    PipboyObject& rPlayerInfoObject;
};

// Stores the player's new level in the player info data.
// src: PC_PDB_2019 0x140c3bd10
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const LevelIncrease::Event& rEvent, BSTEventSource<LevelIncrease::Event>*)
{
    PipboyDataGroup_LockDataGroup();
    *rPlayerInfoObject.GetPrimitiveMember<uint32_t>(PipboyPlayerInfoData_LevelKeySC) = rEvent.uiNewLevel;
    PipboyDataGroup_UnlockDataGroup();
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c3bd10

// @f4 0x140c3bdd0
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:363
namespace f4m_140c3bde0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140c3bde0Entry {
    const char* key;
    PipboyValue* value;
    Unknown140c3bde0Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140c3bde0Iterator {
    explicit Unknown140c3bde0Iterator(Unknown140c3bde0Entry* entry) : entry(entry) {}

    Unknown140c3bde0Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140c3bde0MemberMap {
    Unknown140c3bde0Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140c3bde0Entry* found = nullptr;
        if (entries) {
            Unknown140c3bde0Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c3bde0Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c3bde0Entry* sentinel;
    void* unk20;
    Unknown140c3bde0Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown140c3bde0MemberMap MemberMap;
};

// Sent when the player gains perk points.  src: PC_PDB_2019 (PerkPointIncreaseEvent)
struct PerkPointIncreaseEvent {
    uint8_t _PerkCount;
};

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {
struct Event;
}
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class PlayerUpdateEvent;
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}
namespace PlayerCharacterQuestEvent {
struct Event;
}
namespace PlayerDifficultySettingChanged {
struct Event;
}

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    // LockDataGroup and UnlockDataGroup.  src: PC_PDB_2019 0x140c05110, 0x140c05130
    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();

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
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyPlayerInfoData::PerkPointsKeySC.
extern const BSFixedString PipboyPlayerInfoData_PerkPointsKeySC;

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PerkPointIncreaseEvent& arEvent, BSTEventSource<PerkPointIncreaseEvent>*);

private:
    PipboyObject& rPlayerInfoObject;
};

// Stores the player's new perk point count in the player info data.
// src: PC_PDB_2019 0x140c3bde0
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PerkPointIncreaseEvent& arEvent, BSTEventSource<PerkPointIncreaseEvent>*)
{
    PipboyDataGroup_LockDataGroup();
    *rPlayerInfoObject.GetPrimitiveMember<uint32_t>(PipboyPlayerInfoData_PerkPointsKeySC) = arEvent._PerkCount;
    PipboyDataGroup_UnlockDataGroup();
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c3bde0

// @f4 0x140c3c120
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:255
namespace f4m_140c3c130 {
template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
protected:
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& rhs) const { return this->handle == rhs.handle; }
};

typedef BSPointerHandle<class TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class PlayerCharacter : public TESObjectREFR {
    unsigned char playerState[0xd80];

public:
    TESObjectREFR* linkedInventory;
};

extern "C" PlayerCharacter* pPlayer_f;
extern "C" ObjectRefHandle hPlayer;

class TESObject {
    unsigned char formState[0x1a];

public:
    enum FormType : unsigned char { kArmor = 0x1d, kWeapon = 0x2b };
    FormType formType;
};

class TESContainer {
public:
    static bool IsGold(const TESObject* object);
};

namespace BGSInventoryListEvent {
struct Event {
    enum Type : unsigned short {
        kInventoryChangeA = 0,
        kInventoryChangeB = 1,
        kInventoryChangeC = 2,
        kObjectChange = 3,
        kWeightChange = 5
    };
    Type type;
    ObjectRefHandle owner;
    TESObject* object;
};
}

enum BSEventNotifyControl { kContinue, kStop };

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*);
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

private:
    unsigned char groupState[0x90];
};

class PipboyPlayerInfoData : public PipboyDataGroup,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>, public BSTEventSink<BGSInventoryListEvent::Event> {
protected:
    BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& event,
        BSTEventSource<BGSInventoryListEvent::Event>* source) override;

private:
    void UpdateCarryWeightData();
    void UpdateGoldData();
    void FillWeaponData();
    void FillArmorData();
};

// src: PC_PDB_2019 0x140c3c130
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const BGSInventoryListEvent::Event& event,
    BSTEventSource<BGSInventoryListEvent::Event>*)
{
    typedef BGSInventoryListEvent::Event Event;
    if (event.owner == hPlayer) {
        if (event.type >= Event::kObjectChange) {
            if (event.type == Event::kObjectChange) {
                UpdateCarryWeightData();
                if (TESContainer::IsGold(event.object))
                    UpdateGoldData();
                else if (event.object->formType == TESObject::kWeapon)
                    FillWeaponData();
                else if (event.object->formType == TESObject::kArmor)
                    FillArmorData();
            } else if (event.type == Event::kWeightChange) {
                UpdateCarryWeightData();
            }
        } else {
            if (TESContainer::IsGold(event.object))
                UpdateGoldData();
            UpdateCarryWeightData();
        }
    } else if (pPlayer_f->linkedInventory && event.owner == pPlayer_f->linkedInventory->GetHandle() &&
        event.type == Event::kObjectChange) {
        UpdateCarryWeightData();
    }
    return kContinue;
}
}   // namespace f4m_140c3c130

// @f4 0x140c3c250
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:331
namespace f4m_140c3c260 {
uint64_t PipboyPlayerInfoData_FillArmorData(uint64_t, uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyPlayerInfoData_FillWeaponData(uint64_t, uint64_t);

extern uint64_t pPlayer_f;

uint32_t PipboyPlayerInfoData_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    uint32_t result;
    const uint64_t value41 = pPlayer_f;
    const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value111 != value41)) {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(value171);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value211 + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value241)) != 0x2b)) {
            PipboyPlayerInfoData_FillWeaponData((arg1 + 0xffffffffffffff58ULL), value211);
        } else {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value241)) != 0x1d)) {
                PipboyPlayerInfoData_FillArmorData(arg1 - 0xa8, value211);
                PipboyPlayerInfoData_UpdateCarryWeightData(arg1 - 0xa8);
            }
        }
    }
    result = 0;
    return result;
}
}   // namespace f4m_140c3c260

// @f4 0x140c3c2c0
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:402
namespace f4m_140c3c2d0 {
uint64_t PipboyDataGroup_LockDataGroup(uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyPlayerInfoData_FillArmorData(uint64_t);
uint64_t PipboyPlayerInfoData_FillWeaponData(uint64_t);
uint64_t PipboyDataGroup_UnlockDataGroup(uint64_t);

extern uint32_t hPlayer;

uint32_t PipboyPlayerInfoData_ProcessEvent_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value41 = hPlayer;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2);
    if (!(value101 != value41)) {
        PipboyDataGroup_LockDataGroup(arg1 - 0xc0);
        PipboyPlayerInfoData_UpdateCarryWeightData(arg1 - 0xc0);
        PipboyPlayerInfoData_FillArmorData(arg1 - 0xc0);
        PipboyPlayerInfoData_FillWeaponData(arg1 - 0xc0);
        PipboyDataGroup_UnlockDataGroup(arg1 - 0xc0);
    }
    return 0;
}
}   // namespace f4m_140c3c2d0

// @f4 0x140c3c570
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:611
namespace f4m_140c3c580 {
// addr: 0x140c3c580
// src: PC_PDB_2019 0x140c3c580
// src: public symbol name, PC_PDB_2019 0x140c3c580

// PipboyPlayerInfoData::ProcessEvent

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiHash, uint64_t auiKey, uint32_t auiSeed) throw();
}

// BSFixedStringCS
class BSFixedStringCS_140c3c580
{
public:
    const char* pData;
    BSFixedStringCS_140c3c580* BSFixedStringCS_ctor(const char* apString) throw();                 // constructor
    void BSFixedStringCS_dtor() throw();                                                            // destructor
    BSFixedStringCS_140c3c580* BSFixedStringCS_op_assign(const BSFixedStringCS_140c3c580& arRhs) throw(); // assignment
};

// TESObjectREFR
struct TESObjectREFR_140c3c580
{
    const char* TESObjectREFR_GetBaseFullName() const throw();  // GetBaseFullName
};

struct PipboyValue_140c3c580
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetDirty_140c3c580() throw();  // +0x28
    char pad08[0x18 - 0x08];
    BSFixedStringCS_140c3c580 kValue;           // +0x18

    void SetString_140c3c580(const BSFixedStringCS_140c3c580& arValue) throw()
    {
        if (kValue.pData != arValue.pData)
        {
            kValue.BSFixedStringCS_op_assign(arValue);
            SetDirty_140c3c580();
        }
    }
};

// PipboyObject member map entry
struct Key_140c3c580
{
    uint64_t uiData;
    bool operator==(const Key_140c3c580& arRhs) const throw() { return uiData == arRhs.uiData; }
};

struct Entry_140c3c580
{
    Key_140c3c580 kKey;
    PipboyValue_140c3c580* pValue;
    Entry_140c3c580* pNext;
};

struct PipboyObject_140c3c580
{
    char pad00[0x24];
    uint32_t uiCapacity;              // +0x24
    char pad28[0x8];
    Entry_140c3c580* pSentinel;       // +0x30
    char pad38[0x8];
    Entry_140c3c580* pEntries;        // +0x40

    Entry_140c3c580* Find(const Key_140c3c580& arKey) throw()
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiData, 0);
        Entry_140c3c580* pResult = 0;
        if (pEntries)
        {
            Entry_140c3c580* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }
};

// PipboyPlayerInfoData, seen through its event sink base
struct PipboyPlayerInfoData_140c3c580
{
    char pad00[0x30];
    PipboyObject_140c3c580* pPlayerInfoObject;  // +0x30

    int PipboyPlayerInfoData_ProcessEvent_3(const void* apEvent, void* apSource);
};

extern Key_140c3c580 PipboyPlayerInfoData_PlayerNameKeySC;
extern TESObjectREFR_140c3c580* pPlayer_f;

int PipboyPlayerInfoData_140c3c580::PipboyPlayerInfoData_ProcessEvent_3(const void* apEvent, void* apSource)
{
    PipboyObject_140c3c580* pObject = pPlayerInfoObject;
    TESObjectREFR_140c3c580* pPlayer = pPlayer_f;
    PipboyValue_140c3c580* pValue = 0;
    Entry_140c3c580* pEntry = pObject->Find(PipboyPlayerInfoData_PlayerNameKeySC);
    if (pEntry)
        pValue = pEntry->pValue;
    BSFixedStringCS_140c3c580 kStorage;
    BSFixedStringCS_140c3c580& kName = *kStorage.BSFixedStringCS_ctor(pPlayer->TESObjectREFR_GetBaseFullName());
    pValue->SetString_140c3c580(kName);
    kName.BSFixedStringCS_dtor();
    return 0;
}
}   // namespace f4m_140c3c580

// @f4 0x140c3c650
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:620
namespace f4m_140c3c660 {
void PipboyDataGroup_LockDataGroup(char*);
void PipboyDataGroup_UnlockDataGroup(char*);
void PipboyPlayerInfoData_UpdateHPGain(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyPlayerInfoData_ProcessEvent_4(char* arg0)
{
    PipboyDataGroup_LockDataGroup((arg0 - 0xD8));
    PipboyPlayerInfoData_UpdateHPGain((arg0 - 0xD8));
    PipboyDataGroup_UnlockDataGroup((arg0 - 0xD8));
    return 0;
}
}   // namespace f4m_140c3c660

// @f4 0x140c3c690
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:302
namespace f4m_140c3c6a0 {
class PipboyPlayerInfoData;
class PipboyFormList;

// src: reasoned layout from this function: a form (its type byte at +0x1A)
struct PipboyInfoForm {
    uint8_t unk00[0x1a];
    uint8_t formType;   // 1A
};

// src: reasoned layout from this function: the inventory entry BGSInventoryInterface_RequestInventoryItem finds (its form first)
struct PipboyInfoEntry {
    PipboyInfoForm* form;   // 00
};

// src: reasoned layout from this function: the event (the owner's form ID, then the item's key)
struct PipboyInfoEvent {
    uint32_t ownerID;    // 00
    uint8_t key[4];      // 04
};

extern uint32_t hPlayer;              // the player's form ID
extern PipboyFormList* DAT_1458d4980;       // the list the entry is looked up in
PipboyInfoEntry* BGSInventoryInterface_RequestInventoryItem(PipboyFormList* list, const void* key);    // finds the entry
bool TESContainer_IsGold(PipboyInfoForm* form);                                 // whether the form is a special item
void PipboyPlayerInfoData_UpdateGoldData(PipboyPlayerInfoData* data);                           // updates for a special item
void PipboyPlayerInfoData_FillWeaponData(PipboyPlayerInfoData* data);                           // updates for type 0x2B
void PipboyPlayerInfoData_FillArmorData(PipboyPlayerInfoData* data);                           // updates for type 0x1D
void PipboyPlayerInfoData_UpdateCarryWeightData(PipboyPlayerInfoData* data);                           // the common update

// src: RTTI (slot 1 of PipboyPlayerInfoData's vtable for its event sink at +0xE0); the function's name is not known.
// For the player's events, runs the update for the entry's kind, then the common update. Continues the chain (0).
uint32_t PipboyPlayerInfoData_ProcessEvent_5(void* sink, const PipboyInfoEvent* event)
{
    if (event->ownerID == hPlayer) {
        PipboyInfoEntry* entry = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, event->key);
        if (entry) {
            if (TESContainer_IsGold(entry->form)) {
                PipboyPlayerInfoData_UpdateGoldData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
            } else {
                uint8_t type = entry->form->formType;
                if (type == 0x2b) {
                    PipboyPlayerInfoData_FillWeaponData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
                } else if (type == 0x1d) {
                    PipboyPlayerInfoData_FillArmorData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
                }
            }
        }
        PipboyPlayerInfoData_UpdateCarryWeightData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
    }
    return 0;
}
}   // namespace f4m_140c3c6a0

// @f4 0x140c3c7e0
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:631
namespace f4m_140c3c7f0 {
uint64_t PipboyDataGroup_LockDataGroup(uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyDataGroup_UnlockDataGroup(uint64_t);

uint32_t PipboyPlayerInfoData_ProcessEvent_6(uint64_t arg1)
{
    PipboyDataGroup_LockDataGroup(arg1 - 0xf0);
    PipboyPlayerInfoData_UpdateCarryWeightData(arg1 - 0xf0);
    PipboyDataGroup_UnlockDataGroup(arg1 - 0xf0);
    return 0;
}
}   // namespace f4m_140c3c7f0

// @f4 0x140c3c820
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:433
namespace f4m_140c3c830 {
uint64_t PipboyDataGroup_LockDataGroup(uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyDataGroup_UnlockDataGroup(uint64_t);

uint32_t PipboyPlayerInfoData_ProcessEvent_7(uint64_t arg1)
{
    PipboyDataGroup_LockDataGroup(arg1 - 0xf8);
    PipboyPlayerInfoData_UpdateCarryWeightData(arg1 - 0xf8);
    PipboyDataGroup_UnlockDataGroup(arg1 - 0xf8);
    return 0;
}
}   // namespace f4m_140c3c830

// @f4 0x140c3d440
// PipboyPlayerInfoData::UpdateGoldData   pipboyplayerinfodata.cpp:586
namespace f4m_140c3d450 {
namespace BSCRC32 { void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed); }

struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& o) const { return data == o.data; }
};
extern BSFixedString PipboyPlayerInfoData_GoldKeySC;

class TESObjectREFR { public: unsigned int GetGoldAmount() const; };
extern TESObjectREFR* pPlayer_f;

struct PipboyValue {
    virtual ~PipboyValue();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void SetDirty();
    char pad[0x10];
    unsigned int value;
};

struct Entry { BSFixedString key; PipboyValue* value; Entry* next; };

struct Map {
    char pad0[0xc];
    unsigned int capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    __forceinline Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        Entry* pResult = 0;
        if (entries) {
            Entry* e = &entries[crc & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { pResult = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }
};

struct PipboyObject { char pad[0x18]; Map members; };

class PipboyPlayerInfoData {
public:
    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();
    void UpdateGoldData();
    char pad[0x100];
    PipboyObject& rPlayerInfoObject;
};

// src: PC_PDB_2019 0x140c3d450
void PipboyPlayerInfoData::UpdateGoldData()
{
    PipboyDataGroup_LockDataGroup();
    TESObjectREFR* player = pPlayer_f;
    PipboyValue* v = 0;
    Entry* e = rPlayerInfoObject.members.Find(PipboyPlayerInfoData_GoldKeySC);
    if (e) v = e->value;
    const unsigned int gold = player->GetGoldAmount();
    if (v->value != gold) {
        v->value = gold;
        v->SetDirty();
    }
    PipboyDataGroup_UnlockDataGroup();
}
}   // namespace f4m_140c3d450

// @f4 0x140c3d5f0
// <lambda_f660576b5ebea5e87e1331fefea895a5>::operator()   pipboyplayerinfodata.cpp:461
namespace f4m_140c3d600 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSScrapArray: 0x20 bytes)
template <class T>
class BSScrapArray
{
public:
    char cData[0x20];
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cData00[0x1a];
    unsigned char cFormType;   // 0x1a
};

class TESObjectARMO : public TESForm
{
};

enum
{
    FORM_TYPE_ARMO = 0x1d,
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class Stack;

    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESForm* pObject;
    Stack* pStackData;
};

namespace PipboyInventoryUtils
{
    unsigned int GetNumSlotMatches(const TESObjectARMO* apArmor);
    bool MatchesSlot(const TESObjectARMO* apArmor, unsigned int auiSlot);
    void FillResistTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack,
        BSScrapArray<BSTTuple<unsigned int, float> >& arResists, float afScale);
}

// The lambda in PipboyPlayerInfoData.cpp that adds each equipped armor's resistances to the per-slot lists, shared among the slots it covers.
class lambda_f660576b5ebea5e87e1331fefea895a5
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;

    BSScrapArray<BSTTuple<unsigned int, float> >* pSlotResists;   // nine lists, one per slot
};

// src: PC_PDB_2019 0x140c3d600
BSContainer::ForEachResult lambda_f660576b5ebea5e87e1331fefea895a5::operator()(const BGSInventoryItem& arItem) const
{
    if (arItem.pObject->cFormType == FORM_TYPE_ARMO)
    {
        const unsigned int uiStackID = arItem.GetEquippedStackID();
        const TESObjectARMO* pArmor = static_cast<const TESObjectARMO*>(arItem.pObject);
        const unsigned int uiMatches = PipboyInventoryUtils::GetNumSlotMatches(pArmor);
        for (unsigned int uiSlot = 0; uiMatches && uiSlot < 9; ++uiSlot)
        {
            if (PipboyInventoryUtils::MatchesSlot(static_cast<const TESObjectARMO*>(arItem.pObject), uiSlot))
                PipboyInventoryUtils::FillResistTypeInfo(arItem, arItem.GetStackAt(uiStackID), pSlotResists[uiSlot],
                    1.0f / uiMatches);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140c3d600

// @f4 0x140c3d880
// <lambda_5cbc311f6db46cf0e1082df88d23c292>::operator()   pipboyplayerinfodata.cpp:531
namespace f4m_140c3d890 {
struct Handle {
    void* entry;
};

int BGSInventoryItem_GetEquippedStackID(void* h);
void* BGSInventoryItem_GetStackAt(void* h, int x);
int PipboyInventoryData_GetItemIconID(void* e, void* y);
void PipboyInventoryUtils_FillDamageTypeInfo(void* h, void* y, void* arr);

int lambda_5cbc311f_op_call(void** a, void* b)
{
    Handle* hb = (Handle*)b;
    int x = BGSInventoryItem_GetEquippedStackID(b);
    void* y = BGSInventoryItem_GetStackAt(b, x);
    int r = PipboyInventoryData_GetItemIconID(hb->entry, y);
    __annotation(L"");
    unsigned char kind = ((const unsigned char*)hb->entry)[0x1a];
    unsigned char isPlus = (kind == 0x2b);
    unsigned char* pIsPlus = &isPlus;
    unsigned int rangeVal = (unsigned int)(r - 0x1e);
    if (rangeVal > 0xa && *pIsPlus)
    {
        PipboyInventoryUtils_FillDamageTypeInfo(b, y, *a);
    }
    return 1;
}
}   // namespace f4m_140c3d890

// @f4 0x140c3d910
// <lambda_5e6b698f9f36e6caa5b915728c14b9ba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c3d920 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5e6b698f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3d920

// @f4 0x140c3d990
// <lambda_0ff3f17854195d40cf573b57553f63bf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c3d9a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0ff3f178_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3d9a0

// @f4 0x140c3da20
// <lambda_031465138dd738ee078344fe81469133>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c3da30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_03146513_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c3da30

// @f4 0x140c3da40
// <lambda_031465138dd738ee078344fe81469133>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c3da50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_03146513(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c3da50

// @f4 0x140c3da90
// <lambda_ff2012ea6e62bb248a3e932fdef94ea5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c3daa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c3daa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c3daa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c3daa0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c3daa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ff2012ea_op_call(void* context, Entry140c3daa0** item)
{
    EntryManager140c3daa0* manager = DAT_1438ccfd0;
    Entry140c3daa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c3daa0

// @f4 0x140c3dae0
// <lambda_ff2012ea6e62bb248a3e932fdef94ea5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c3daf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ff2012ea(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c3daf0

// @f4 0x140c3db50
// <lambda_091428dacee7d7ba5f4f8cd0b7489d93>::operator()   tesobjectrefr.h:1072
namespace f4m_140c3db60 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_f660576b_op_call(void*, void*);
int lambda_091428da_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_f660576b_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140c3db60

// @f4 0x140c3dc10
// <lambda_b416b61af59275f9bd35b413821e2d93>::operator()   tesobjectrefr.h:1072
namespace f4m_140c3dc20 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_5cbc311f_op_call(void*, void*);
int lambda_b416b61a_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_5cbc311f_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140c3dc20

// @f4 0x140c3dc60
// BSTArray<BSTTuple<unsigned int,float>,BSScrapArrayAllocator>::Add<int,float>   bstarray.inl:641
namespace f4m_140c3dc70 {
struct Entry_140c3dc70
{
    Entry_140c3dc70(uint32_t i, float v) : id(i), value(v) {}

    uint32_t id;
    float value;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Entry_140c3dc70* data;      // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140c3dc70 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t BSTArray_Add(ScrapArray_140c3dc70* array, uint32_t id, float value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Entry_140c3dc70));
    if (index != 0xffffffff)
    {
        new (&array->data[index]) Entry_140c3dc70(id, value);
    }
    return index;
}
}   // namespace f4m_140c3dc70

// @f4 0x140c3dd40
// PipboyArray::CreateElement<PipboyArray>   pipboyarray.h:125
namespace f4m_140c3dd50 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 PipboyArray_ctor(unsigned __int64, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, unsigned __int64);

unsigned __int64 PipboyArray_CreateElement(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x80, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = PipboyArray_ctor(r1, auiArg0);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace f4m_140c3dd50

// @f4 0x140c3ddb0
// PipboyObject::CreateMember<char>   pipboyobject.h:163
namespace f4m_140c3ddc0 {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned char u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2c060[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, Result1*);

Result1* PipboyObject_CreateMember(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned char v0 = apArg2->u0;
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned char)v0;
	r1->pVtable = DAT_142d2c060;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	PipboyObject_AddMember(auiArg0, auiArg1, v1);
	return v1;
}
}   // namespace f4m_140c3ddc0

// @f4 0x140c3de50
// Find<BSTEventSink<PerkPointIncreaseEvent> *,ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent> *,BSTEventSink<PerkPointIncreaseEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PerkPointIncreaseEvent>    bstarrayalg.h:197
namespace f4m_140c3de60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c3de60

// @f4 0x140c3dea0
// Find<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator,BSTEventSink<PerkPointIncreaseEvent> *>   bstarrayalg.h:220
namespace f4m_140c3deb0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c3deb0

// @f4 0x140c3def0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_091428dacee7d7ba5f4f8cd0b7489d93> >   bstarray.h:712
namespace f4m_140c3df00 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped(Element* element, int flags);
extern int lambda_f660576b_op_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped(element, 0)) {
        return lambda_f660576b_op_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_ForEach(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c3df00

// @f4 0x140c3df80
// BGSInventoryList::ForEach<<lambda_091428dacee7d7ba5f4f8cd0b7489d93> >   bgsinventorylist.h:151
namespace f4m_140c3df90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c3df90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140c3df90* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140c3df90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c3df90 {
    explicit ReadLockGuard140c3df90(ReadWriteLock140c3df90* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140c3df90() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140c3df90* lock;
};

struct Collection140c3df90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c3df90 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection140c3df90::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140c3df90 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_140c3df90

// @f4 0x140c3dfd0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_b416b61af59275f9bd35b413821e2d93> >   bstarray.h:712
namespace f4m_140c3dfe0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

class BGSInventoryItem
{
public:
    class Stack;

    bool IsEquipped(unsigned int auiStackIndex) const;
    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiStackID) const;

    TESForm* pObject;
    void* pStackData;
};

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ICON_AMMO_FIRST = 30,
        ICON_AMMO_LAST = 40
    };

    static ITEM_ICON_ID GetItemIconID(TESForm* apForm, const BGSInventoryItem::Stack* apStack);
};

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<BSTTuple<unsigned int, float> >& arDamageTypes);
}

typedef BSScrapArray<BSTTuple<unsigned int, float> > DamageTypeArray;

// The lambda in PipboyPlayerInfoData: adds the damage types of each equipped weapon (not ammo) to the list.
struct CollectEquippedWeaponDamageFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.IsEquipped(0))
        {
            DamageTypeArray*& rpArray = rpDamageTypes;
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            PipboyInventoryData::ITEM_ICON_ID eIcon = PipboyInventoryData::GetItemIconID(arItem.pObject, pStack);
            bool bIsWeapon = arItem.pObject->formType == 0x2b;
            if ((eIcon < PipboyInventoryData::ICON_AMMO_FIRST || eIcon > PipboyInventoryData::ICON_AMMO_LAST) && bIsWeapon)
                PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, *rpArray);
        }
        return BSContainer::kContinue;
    }

    DamageTypeArray*& rpDamageTypes;
};

// src: PC_PDB_2019 0x140c3dfe0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<CollectEquippedWeaponDamageFunctor>(const CollectEquippedWeaponDamageFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140c3dfe0

// @f4 0x140c3e090
// BGSInventoryList::ForEach<<lambda_b416b61af59275f9bd35b413821e2d93> >   bgsinventorylist.h:151
namespace f4m_140c3e0a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c3e0a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140c3e0a0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140c3e0a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c3e0a0 {
    explicit ReadLockGuard140c3e0a0(ReadWriteLock140c3e0a0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140c3e0a0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140c3e0a0* lock;
};

struct Collection140c3e0a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c3e0a0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140c3e0a0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140c3e0a0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140c3e0a0

// @f4 0x140c3e0e0
// ActorValue::ForEachActorValue<<lambda_bb1b755a867d9392595fdaf7942e5cdd> >   actorvalue.h:330
namespace f4m_140c3e0f0 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& BSTSingletonImplicit_QInstance();
// lambda operator()
int lambda_bb1b755a_op_call(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void ActorValue_ForEachActorValue(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = BSTSingletonImplicit_QInstance().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!lambda_bb1b755a_op_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!lambda_bb1b755a_op_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140c3e0f0

// @f4 0x140c3e210
// TESObjectREFR::ForEachEquippedItem<<lambda_f660576b5ebea5e87e1331fefea895a5> >   tesobjectrefr.h:1068
namespace f4m_140c3e220 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140c3e220 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock140c3e220* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock140c3e220* lock) throw();

struct ReadLockGuard140c3e220 {
    EntryLock140c3e220* lock;
    ReadLockGuard140c3e220(EntryLock140c3e220* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140c3e220()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140c3e220 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140c3e220 {
    uint8_t unk00[0x58];
    Entry140c3e220* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140c3e220 lock;

    inline Entry140c3e220* Begin() { return !count ? 0 : entries; }
    inline Entry140c3e220* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140c3e220 {
    uint8_t unk00[0xf8];
    EntryList140c3e220* list;
};

struct EntryVisitor140c3e220;

bool BGSInventoryItem_IsEquipped(Entry140c3e220* entry, void* filter) throw();
uint32_t lambda_f660576b_op_call(EntryVisitor140c3e220* visitor, Entry140c3e220* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140c3e220(EntryOwner140c3e220* owner, EntryVisitor140c3e220* visitor)
{
    EntryList140c3e220* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140c3e220 guard(&list->lock);
    struct { Entry140c3e220* p; } it;
    it.p = list->Begin();
    Entry140c3e220* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_f660576b_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140c3e220

// @f4 0x140c3e2c0
// TESDataHandler::ForEachFormOfType<<lambda_29995e81c701c19253d1e526a9bd8502> >   tesdatahandler.h:413
namespace f4m_140c3e2d0 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_bb1b755a_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_bb1b755a_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140c3e2d0

// @f4 0x140c3e350
// PipboyObject::GetMember<PipboyPrimitiveValue<char> >   pipboyobject.h:102
namespace f4m_140c3e360 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c3e360 { uint64_t key; void* value; ScatterEntry_140c3e360* next; };

struct ScatterTable_140c3e360 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c3e360* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c3e360* entries;

    __forceinline ScatterEntry_140c3e360* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140c3e360* result = 0;
        if (entries) {
            ScatterEntry_140c3e360* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c3e360 {
    uint8_t pad0[0x20];
    ScatterTable_140c3e360 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c3e360(Owner_140c3e360* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c3e360* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c3e360

// @f4 0x140c3e3e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140c3e3f0 {
extern unsigned char DAT_145a69a70[];
extern void* DAT_145a69a68;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a69a68 == 0)
    {
        DAT_145a69a68 = BSTGlobalEvent_EventSource_ctor(DAT_145a69a70, apArg1);
    }
}
}   // namespace f4m_140c3e3f0

// @f4 0x140c3e410
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> > > >::InitSDM<BSTGlobalEvent::Ki   bstsingleton.h:111
namespace f4m_140c3e420 {
extern unsigned char DAT_145a69a70[];
extern void* DAT_145a69a68;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a69a68 == 0)
    {
        DAT_145a69a68 = BSTGlobalEvent_EventSource_ctor(DAT_145a69a70, apArg1);
    }
}
}   // namespace f4m_140c3e420

// @f4 0x140c3e440
// IsInArray<BSTEventSink<PerkPointIncreaseEvent> *,ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent> *,BSTEventSink<PerkPointIncreaseEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PerkPointIncreaseEv   bstarrayalg.h:305
namespace f4m_140c3e450 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent>*, BSTEventSink<PerkPointIncreaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkPerkPointIncreaseEventEqualFunctor {
    bool operator()(const BSTEventSinkPerkPointIncreaseEvent* a, const BSTEventSinkPerkPointIncreaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& array, BSTEventSinkPerkPointIncreaseEvent*& key, BSTEventSinkPerkPointIncreaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPerkPointIncreaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c3e450

// @f4 0x140c3e4a0
// IsInArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator,BSTEventSink<PerkPointIncreaseEvent> *>   bstarrayalg.h:310
namespace f4m_140c3e4b0 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& array, BSTEventSinkPerkPointIncreaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPerkPointIncreaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c3e4b0

// @f4 0x140c3e550
// BSBinarySerializer::Serialize<char>   bsbinaryserializer.h:46
namespace f4m_140c3e560 {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c3e560

// @f4 0x140c3e590
// BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c3e5a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c3e5a0

// @f4 0x140c3e5f0
// BSTEventSource<PerkPointIncreaseEvent>::BSTEventSource<PerkPointIncreaseEvent>   bstevent.h:126
namespace f4m_140c3e600 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140C3E600 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C3E600();
};

// Starts unlocked with empty lists.
LockedLists140C3E600::LockedLists140C3E600() : flag(false)
{
}
}   // namespace f4m_140c3e600

// @f4 0x140c3e780
// PipboyPrimitiveValue<char>::PipboyPrimitiveValue<char>   pipboyprimitivevalue.h:72
namespace f4m_140c3e790 {
void PipboyValue_ctor(char*, void*);
extern char DAT_142d2c060[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_ctor(char* arg0, uint8_t arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = DAT_142d2c060;
    return arg0;
}
}   // namespace f4m_140c3e790

// @f4 0x140c3e7c0
// BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c3e7d0 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkPointIncreaseEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c3e7d0

// @f4 0x140c3e800
// BSTEventSource<PerkPointIncreaseEvent>::~BSTEventSource<PerkPointIncreaseEvent>
namespace f4m_140c3e810 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140c3e810

// @f4 0x140c3e8d0
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::~EventSource<PerkPointIncreaseEvent>
namespace f4m_140c3e8e0 {
struct RegisteredObject140c3e8e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a69a68;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140c3e8e0* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a69a68 = nullptr;
}
}   // namespace f4m_140c3e8e0

// @f4 0x140c3e910
// PipboyPrimitiveValue<char>::operator=   pipboyprimitivevalue.h:87
namespace f4m_140c3e920 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_op_assign(char* arg0, uint8_t arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c3e920

// @f4 0x140c3e9f0
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::`scalar deleting destructor'
namespace f4m_140c3ea00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a69a68;

struct EventSource140c3ea00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140c3ea00* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140c3ea00* EventSource140c3ea00::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a69a68 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140c3ea00

// @f4 0x140c3ea60
// PipboyPrimitiveValue<char>::`scalar deleting destructor'
namespace f4m_140c3ea70 {
extern const void* const DAT_142d2c060[];
void PipboyValue_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueChar; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2c060;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c3ea70

// @f4 0x140c3eac0
// PipboyPlayerInfoData::`scalar deleting destructor'
namespace f4m_140c3ead0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyPlayerInfoData;

void PipboyPlayerInfoData_dtor(PipboyPlayerInfoData* object);  // PipboyPlayerInfoData's destructor

// src: RTTI (slot 0 of PipboyPlayerInfoData's vtable, .?AVPipboyPlayerInfoData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPlayerInfoData* object, unsigned int flags)
{
    PipboyPlayerInfoData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c3ead0

// @f4 0x140c3eb20
// BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c3eb30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c3eb30

// @f4 0x140c3eb80
// BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c3eb90 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkPointIncreaseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace f4m_140c3eb90

// @f4 0x140c3ebc0
// BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c3ebd0 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkPointIncreaseEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c3ebd0

// @f4 0x140c3ec10
// PipboyPrimitiveValue<char>::GetType   pipboyprimitivevalue.h:232
namespace f4m_140c3ec20 {
template <class T>
class PipboyPrimitiveValue;

template <>
class PipboyPrimitiveValue<char> {
public:
    virtual bool PipboyPrimitiveValue_GetType() const;
};

bool PipboyPrimitiveValue<char>::PipboyPrimitiveValue_GetType() const
{
    return true;
}
}   // namespace f4m_140c3ec20

// @f4 0x140c3ec20
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140c3ec30 {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* g_145a69a68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM::KillSDM()
{
    if (g_145a69a68) {
        g_145a69a68->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        g_145a69a68 = nullptr;
    }
}
}   // namespace f4m_140c3ec30

// @f4 0x140c3ec50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140c3ec60 {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* g_145a69a68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase::KillSDM()
{
    if (g_145a69a68) {
        g_145a69a68->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        g_145a69a68 = nullptr;
    }
}
}   // namespace f4m_140c3ec60

// @f4 0x140c3ec80
// BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c3ec90 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkPointIncreaseEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace f4m_140c3ec90

// @f4 0x140c3ecb0
// PipboyPrimitiveValue<char>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c3ecc0 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c3ecc0

// @f4 0x140c3ecc0
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140c3ecd0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PerkPointIncreaseEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >* g_145a69a68;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a69a68) {
        g_145a69a68->~EventSource();
        g_145a69a68 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140c3ecd0

// @f4 0x140c3ed50
// BSTEventSource<PerkPointIncreaseEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c3ed60 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140c3ed60

// @f4 0x140c3ef00
// BSTArray<BSTEventSink<PerkPointIncreaseEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c3ef10 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140c3ef10

// @f4 0x140c3ef80
// PipboyPrimitiveValue<char>::Serialize   pipboyprimitivevalue.h:119
namespace f4m_140c3ef90 {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x18];
	signed char u18;
};

struct Localm38
{
	char pad00[0x30];
};

unsigned __int64 Json_Value_ctor(void*, unsigned int);
void Json_Value_op_assign(unsigned __int64, unsigned __int64);

void PipboyPrimitiveValue_Serialize(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = Json_Value_ctor(&kLocalm38, apThis->u18);
	Json_Value_op_assign(auiArg1, r0);
}
}   // namespace f4m_140c3ef90

// @f4 0x140c3efb0
// PipboyPrimitiveValue<char>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c3efc0 {
void PipboyValue_SerializeChanges(char*);
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_SerializeChanges(char* arg0, char* arg1)
{
    PipboyValue_SerializeChanges(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    BSByteBuffer_Write(value2, (arg0 + 0x18), 1);
}
}   // namespace f4m_140c3efc0

// @f4 0x140c3eff0
// BSTEventSource<PerkPointIncreaseEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c3f000 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c3f000

// @f4 0x142a924e0
// `dynamic initializer for 'PipboyPlayerInfoData::ActionPointKeySC''   pipboyplayerinfodata.cpp:51
namespace f4m_142a924f0 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_ActionPointKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ActionPointKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrAPFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_ActionPointKeySC, "CurrAP");
    atexit_f(destroy_ActionPointKeySC);
}
}   // namespace f4m_142a924f0

// @f4 0x142a92510
// `dynamic initializer for 'PipboyPlayerInfoData::CurrentHPGainKeySC''   pipboyplayerinfodata.cpp:65
namespace f4m_142a92520 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_CurrentHPGainKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_CurrentHPGainKeySC();
extern int atexit_f(void (*cleanup)());

void init_CurrentHPGainKeySC()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_CurrentHPGainKeySC, "CurrentHPGain");
    atexit_f(destroy_CurrentHPGainKeySC);
}
}   // namespace f4m_142a92520

// @f4 0x142a92540
// `dynamic initializer for 'PipboyPlayerInfoData::CurrentHealthKeySC''   pipboyplayerinfodata.cpp:45
namespace f4m_142a92550 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_CurrentHealthKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CurrentHealthKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrHPFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_CurrentHealthKeySC, "CurrHP");
    atexit_f(destroy_CurrentHealthKeySC);
}
}   // namespace f4m_142a92550

// @f4 0x142a92570
// `dynamic initializer for 'PipboyPlayerInfoData::DateDayKeySC''   pipboyplayerinfodata.cpp:57
namespace f4m_142a92580 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_DateDayKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DateDayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDateDayFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_DateDayKeySC, "DateDay");
    atexit_f(destroy_DateDayKeySC);
}
}   // namespace f4m_142a92580

// @f4 0x142a925a0
// `dynamic initializer for 'PipboyPlayerInfoData::DateMonthKeySC''   pipboyplayerinfodata.cpp:56
namespace f4m_142a925b0 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_DateMonthKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DateMonthKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDateMonthFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_DateMonthKeySC, "DateMonth");
    atexit_f(destroy_DateMonthKeySC);
}
}   // namespace f4m_142a925b0

// @f4 0x142a925d0
// `dynamic initializer for 'PipboyPlayerInfoData::DateYearKeySC''   pipboyplayerinfodata.cpp:58
namespace f4m_142a925e0 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_DateYearKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DateYearKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDateYearFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_DateYearKeySC, "DateYear");
    atexit_f(destroy_DateYearKeySC);
}
}   // namespace f4m_142a925e0

// @f4 0x142a92600
// `dynamic initializer for 'PipboyPlayerInfoData::ExperiencePercentKeySC''   pipboyplayerinfodata.cpp:54
namespace f4m_142a92610 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_ExperiencePercentKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ExperiencePercentKeySC();

// src: The initializer's string literal supplies the name.
void InitializeXPProgressPctFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_ExperiencePercentKeySC, "XPProgressPct");
    atexit_f(destroy_ExperiencePercentKeySC);
}
}   // namespace f4m_142a92610

// @f4 0x142a92630
// `dynamic initializer for 'PipboyPlayerInfoData::GoldKeySC''   pipboyplayerinfodata.cpp:49
namespace f4m_142a92640 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_GoldKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_GoldKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCapsFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_GoldKeySC, "Caps");
    atexit_f(destroy_GoldKeySC);
}
}   // namespace f4m_142a92640

// @f4 0x142a926f0
// `dynamic initializer for 'PipboyPlayerInfoData::InventoryEncumbranceKeySC''   pipboyplayerinfodata.cpp:47
namespace f4m_142a92700 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_InventoryEncumbranceKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_InventoryEncumbranceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrWeightFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_InventoryEncumbranceKeySC, "CurrWeight");
    atexit_f(destroy_InventoryEncumbranceKeySC);
}
}   // namespace f4m_142a92700

// @f4 0x142a92720
// `dynamic initializer for 'PipboyPlayerInfoData::LevelKeySC''   pipboyplayerinfodata.cpp:53
namespace f4m_142a92730 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_LevelKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LevelKeySC();

// src: The initializer's string literal supplies the name.
void InitializeXPLevelFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_LevelKeySC, "XPLevel");
    atexit_f(destroy_LevelKeySC);
}
}   // namespace f4m_142a92730

// @f4 0x142a92750
// `dynamic initializer for 'PipboyPlayerInfoData::MaxActionPointKeySC''   pipboyplayerinfodata.cpp:52
namespace f4m_142a92760 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_MaxActionPointKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MaxActionPointKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxAPFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_MaxActionPointKeySC, "MaxAP");
    atexit_f(destroy_MaxActionPointKeySC);
}
}   // namespace f4m_142a92760

// @f4 0x142a92780
// `dynamic initializer for 'PipboyPlayerInfoData::MaxHealthKeySC''   pipboyplayerinfodata.cpp:46
namespace f4m_142a92790 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_MaxHealthKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MaxHealthKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxHPFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_MaxHealthKeySC, "MaxHP");
    atexit_f(destroy_MaxHealthKeySC);
}
}   // namespace f4m_142a92790

// @f4 0x142a927b0
// `dynamic initializer for 'PipboyPlayerInfoData::MaxInventoryEncumbranceKeySC''   pipboyplayerinfodata.cpp:48
namespace f4m_142a927c0 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MaxInventoryEncumbranceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxWeightFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, "MaxWeight");
    atexit_f(destroy_MaxInventoryEncumbranceKeySC);
}
}   // namespace f4m_142a927c0

// @f4 0x142a92810
// `dynamic initializer for 'PipboyPlayerInfoData::PerkPointsKeySC''   pipboyplayerinfodata.cpp:50
namespace f4m_142a92820 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_PerkPointsKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkPointsKeySC();

// src: The initializer's string literal supplies the name.
void InitializePerkPointsFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_PerkPointsKeySC, "PerkPoints");
    atexit_f(destroy_PerkPointsKeySC);
}
}   // namespace f4m_142a92820

// @f4 0x142a92840
// `dynamic initializer for 'PipboyPlayerInfoData::PlayerNameKeySC''   pipboyplayerinfodata.cpp:55
namespace f4m_142a92850 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_PlayerNameKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PlayerNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializePlayerNameFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_PlayerNameKeySC, "PlayerName");
    atexit_f(destroy_PlayerNameKeySC);
}
}   // namespace f4m_142a92850

// @f4 0x142a92870
// `dynamic initializer for 'PipboyPlayerInfoData::SlotResistKeySC''   pipboyplayerinfodata.cpp:62
namespace f4m_142a92880 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_SlotResistKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SlotResistKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSlotResistsFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_SlotResistKeySC, "SlotResists");
    atexit_f(destroy_SlotResistKeySC);
}
}   // namespace f4m_142a92880

// @f4 0x142a928a0
// `dynamic initializer for 'PipboyPlayerInfoData::TimeHourKeySC''   pipboyplayerinfodata.cpp:59
namespace f4m_142a928b0 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TimeHourKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TimeHourKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTimeHourFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_TimeHourKeySC, "TimeHour");
    atexit_f(destroy_TimeHourKeySC);
}
}   // namespace f4m_142a928b0

// @f4 0x142a928d0
// `dynamic initializer for 'PipboyPlayerInfoData::TotalDamageKeySC''   pipboyplayerinfodata.cpp:60
namespace f4m_142a928e0 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TotalDamageKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TotalDamageKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTotalDamagesFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_TotalDamageKeySC, "TotalDamages");
    atexit_f(destroy_TotalDamageKeySC);
}
}   // namespace f4m_142a928e0

// @f4 0x142a92900
// `dynamic initializer for 'PipboyPlayerInfoData::TotalResistKeySC''   pipboyplayerinfodata.cpp:61
namespace f4m_142a92910 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TotalResistKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TotalResistKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTotalResistsFixedString()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_TotalResistKeySC, "TotalResists");
    atexit_f(destroy_TotalResistKeySC);
}
}   // namespace f4m_142a92910

// @f4 0x142a92930
// `dynamic initializer for 'PipboyPlayerInfoData::TypeKeySC''   pipboyplayerinfodata.cpp:63
namespace f4m_142a92940 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TypeKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeKeySC();
extern int atexit_f(void (*cleanup)());

void init_TypeKeySC()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_TypeKeySC, "type");
    atexit_f(destroy_TypeKeySC);
}
}   // namespace f4m_142a92940

// @f4 0x142a92960
// `dynamic initializer for 'PipboyPlayerInfoData::ValueKeySC''   pipboyplayerinfodata.cpp:64
namespace f4m_142a92970 {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_ValueKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ValueKeySC();
extern int atexit_f(void (*cleanup)());

void init_ValueKeySC()
{
    BSFixedString_ctor(&PipboyPlayerInfoData_ValueKeySC, "value");
    atexit_f(destroy_ValueKeySC);
}
}   // namespace f4m_142a92970

// @f4 0x142a92990
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a929a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a929a0

// @f4 0x142a929b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a929c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a929c0

// @f4 0x142a929d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a929e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a929e0

// @f4 0x142a929e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a929f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a929f0

// @f4 0x142a92a00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a92a10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a92a10

// @f4 0x142a92a20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a92a30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a92a30

// @f4 0x142a92a40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a92a50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a92a50

// @f4 0x142a92a60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a92a70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69a54;
extern float DAT_145a69a58;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69a54 = fBS2HkScaleSC_f;
	DAT_145a69a58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a92a70

// @f4 0x142a92a90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a92aa0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69a44;
extern float DAT_145a69a48;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69a44 = fHk2BSScaleSC;
	DAT_145a69a48 = fHk2BSScaleSC;
}
}   // namespace f4m_142a92aa0

// @f4 0x142bd3d90
// `dynamic atexit destructor for 'PipboyPlayerInfoData::ActionPointKeySC''
namespace f4m_142bd3da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_ActionPointKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActionPointKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_ActionPointKeySC); }
}   // namespace f4m_142bd3da0

// @f4 0x142bd3da0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::CurrentHPGainKeySC''
namespace f4m_142bd3db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_CurrentHPGainKeySC;
void BSFixedString_dtor(void *object);

void destroy_CurrentHPGainKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_CurrentHPGainKeySC); }
}   // namespace f4m_142bd3db0

// @f4 0x142bd3db0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::CurrentHealthKeySC''
namespace f4m_142bd3dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_CurrentHealthKeySC;
void BSFixedString_dtor(void *object);

void destroy_CurrentHealthKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_CurrentHealthKeySC); }
}   // namespace f4m_142bd3dc0

// @f4 0x142bd3dc0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::DateDayKeySC''
namespace f4m_142bd3dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_DateDayKeySC;
void BSFixedString_dtor(void *object);

void destroy_DateDayKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_DateDayKeySC); }
}   // namespace f4m_142bd3dd0

// @f4 0x142bd3dd0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::DateMonthKeySC''
namespace f4m_142bd3de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_DateMonthKeySC;
void BSFixedString_dtor(void *object);

void destroy_DateMonthKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_DateMonthKeySC); }
}   // namespace f4m_142bd3de0

// @f4 0x142bd3de0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::DateYearKeySC''
namespace f4m_142bd3df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_DateYearKeySC;
void BSFixedString_dtor(void *object);

void destroy_DateYearKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_DateYearKeySC); }
}   // namespace f4m_142bd3df0

// @f4 0x142bd3df0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::ExperiencePercentKeySC''
namespace f4m_142bd3e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_ExperiencePercentKeySC;
void BSFixedString_dtor(void *object);

void destroy_ExperiencePercentKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_ExperiencePercentKeySC); }
}   // namespace f4m_142bd3e00

// @f4 0x142bd3e00
// `dynamic atexit destructor for 'PipboyPlayerInfoData::GoldKeySC''
namespace f4m_142bd3e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_GoldKeySC;
void BSFixedString_dtor(void *object);

void destroy_GoldKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_GoldKeySC); }
}   // namespace f4m_142bd3e10

// @f4 0x142bd3e10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd3e20 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd3e20() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd3e20

// @f4 0x142bd3e70
// `dynamic atexit destructor for 'PipboyPlayerInfoData::InventoryEncumbranceKeySC''
namespace f4m_142bd3e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_InventoryEncumbranceKeySC;
void BSFixedString_dtor(void *object);

void destroy_InventoryEncumbranceKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_InventoryEncumbranceKeySC); }
}   // namespace f4m_142bd3e80

// @f4 0x142bd3e80
// `dynamic atexit destructor for 'PipboyPlayerInfoData::LevelKeySC''
namespace f4m_142bd3e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_LevelKeySC;
void BSFixedString_dtor(void *object);

void destroy_LevelKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_LevelKeySC); }
}   // namespace f4m_142bd3e90

// @f4 0x142bd3e90
// `dynamic atexit destructor for 'PipboyPlayerInfoData::MaxActionPointKeySC''
namespace f4m_142bd3ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_MaxActionPointKeySC;
void BSFixedString_dtor(void *object);

void destroy_MaxActionPointKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_MaxActionPointKeySC); }
}   // namespace f4m_142bd3ea0

// @f4 0x142bd3ea0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::MaxHealthKeySC''
namespace f4m_142bd3eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_MaxHealthKeySC;
void BSFixedString_dtor(void *object);

void destroy_MaxHealthKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_MaxHealthKeySC); }
}   // namespace f4m_142bd3eb0

// @f4 0x142bd3eb0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::MaxInventoryEncumbranceKeySC''
namespace f4m_142bd3ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC;
void BSFixedString_dtor(void *object);

void destroy_MaxInventoryEncumbranceKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC); }
}   // namespace f4m_142bd3ec0

// @f4 0x142bd3ef0
// `dynamic atexit destructor for 'PipboyPlayerInfoData::PerkPointsKeySC''
namespace f4m_142bd3f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_PerkPointsKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkPointsKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_PerkPointsKeySC); }
}   // namespace f4m_142bd3f00

// @f4 0x142bd3f00
// `dynamic atexit destructor for 'PipboyPlayerInfoData::PlayerNameKeySC''
namespace f4m_142bd3f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_PlayerNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_PlayerNameKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_PlayerNameKeySC); }
}   // namespace f4m_142bd3f10

// @f4 0x142bd3f10
// `dynamic atexit destructor for 'PipboyPlayerInfoData::SlotResistKeySC''
namespace f4m_142bd3f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_SlotResistKeySC;
void BSFixedString_dtor(void *object);

void destroy_SlotResistKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_SlotResistKeySC); }
}   // namespace f4m_142bd3f20

// @f4 0x142bd3f20
// `dynamic atexit destructor for 'PipboyPlayerInfoData::TimeHourKeySC''
namespace f4m_142bd3f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TimeHourKeySC;
void BSFixedString_dtor(void *object);

void destroy_TimeHourKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TimeHourKeySC); }
}   // namespace f4m_142bd3f30

// @f4 0x142bd3f30
// `dynamic atexit destructor for 'PipboyPlayerInfoData::TotalDamageKeySC''
namespace f4m_142bd3f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TotalDamageKeySC;
void BSFixedString_dtor(void *object);

void destroy_TotalDamageKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TotalDamageKeySC); }
}   // namespace f4m_142bd3f40

// @f4 0x142bd3f40
// `dynamic atexit destructor for 'PipboyPlayerInfoData::TotalResistKeySC''
namespace f4m_142bd3f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TotalResistKeySC;
void BSFixedString_dtor(void *object);

void destroy_TotalResistKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TotalResistKeySC); }
}   // namespace f4m_142bd3f50

// @f4 0x142bd3f50
// `dynamic atexit destructor for 'PipboyPlayerInfoData::TypeKeySC''
namespace f4m_142bd3f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_TypeKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TypeKeySC); }
}   // namespace f4m_142bd3f60

// @f4 0x142bd3f60
// `dynamic atexit destructor for 'PipboyPlayerInfoData::ValueKeySC''
namespace f4m_142bd3f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_ValueKeySC;
void BSFixedString_dtor(void *object);

void destroy_ValueKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_ValueKeySC); }
}   // namespace f4m_142bd3f70
