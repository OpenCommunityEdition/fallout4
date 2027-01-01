#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x14006cea0
// EffectItem::Copy   effectitem.cpp:313
namespace f4m_14006cea0 {
// src: PC_PDB_2019 0x14006cea0

class TESForm;

class TESCondition
{
public:
    TESCondition();
    ~TESCondition();
    void Copy(const TESCondition* apCopy, TESForm* apForm);

    unsigned long long unk00;
};

struct EffectSettingFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int noDuration : 1;
    unsigned int noMagnitude : 1;
    unsigned int noArea : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

class EffectSetting
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    EffectSettingFlags flags;
};

struct EffectItemData
{
    float fMagnitude;
    int iArea;
    int iDuration;
};

class EffectItem
{
public:
    void Copy(const EffectItem* apCopy);

    EffectItemData data;
    EffectSetting* pEffectSetting;
    float fRawCost;
    TESCondition Conditions;

private:
    void RecalculateRawCost();
};

void EffectItem::Copy(const EffectItem* apCopy)
{
    pEffectSetting = apCopy->pEffectSetting;
    RecalculateRawCost();

    bool noMagnitude = apCopy->pEffectSetting->flags.noMagnitude;
    float magnitude = noMagnitude ? 0.0f : apCopy->data.fMagnitude;
    bool thisNoMagnitude = pEffectSetting->flags.noMagnitude;
    if (!thisNoMagnitude && magnitude >= 0.0f)
    {
        data.fMagnitude = magnitude;
        RecalculateRawCost();
    }

    bool noArea = apCopy->pEffectSetting->flags.noArea;
    int area = noArea ? 0 : apCopy->data.iArea;
    bool thisNoArea = pEffectSetting->flags.noArea;
    if (!thisNoArea && area >= 0)
    {
        data.iArea = area;
        RecalculateRawCost();
    }

    bool noDuration = apCopy->pEffectSetting->flags.noDuration;
    int duration = noDuration ? 0 : apCopy->data.iDuration;
    bool thisNoDuration = pEffectSetting->flags.noDuration;
    if (!thisNoDuration && duration >= 0)
    {
        data.iDuration = duration;
        RecalculateRawCost();
    }

    if (&apCopy->Conditions)
        Conditions.Copy(&apCopy->Conditions, 0);
    else
    {
        TESCondition condition;
        Conditions.Copy(&condition, 0);
    }
    RecalculateRawCost();
}
}   // namespace f4m_14006cea0

// @f4 0x1429a39d0
// `dynamic initializer for 'sMagicDeliveryStrike''   effectitem.cpp:59
namespace f4m_1429a39e0 {
// src: PC_PDB_2019 0x1429a39e0: sMagicDeliveryStrike. One definition, two functions: its dynamic initializer 0x1429a39e0 and its atexit
// destructor 0x142b52c00.
SettingT<GameSettingCollection> sMagicDeliveryStrike("sMagicDeliveryStrike", "Strike");
}   // namespace f4m_1429a39e0

// @f4 0x1429a3a30
// `dynamic initializer for 'sMagicEffectItemAbsorb''   effectitem.cpp:57
namespace f4m_1429a3a40 {
// src: PC_PDB_2019 0x1429a3a40: sMagicEffectItemAbsorb. One definition, two functions: its dynamic initializer 0x1429a3a40 and its atexit
// destructor 0x142b52c40.
SettingT<GameSettingCollection> sMagicEffectItemAbsorb("sMagicEffectItemAbsorb", "Absorb");
}   // namespace f4m_1429a3a40

// @f4 0x1429a3a90
// `dynamic initializer for 'sMagicEffectItemCreateLock''   effectitem.cpp:51
namespace f4m_1429a3aa0 {
// src: PC_PDB_2019 0x1429a3aa0: sMagicEffectItemCreateLock. One definition, two functions: its dynamic initializer 0x1429a3aa0 and its atexit
// destructor 0x142b52c80.
SettingT<GameSettingCollection> sMagicEffectItemCreateLock("sMagicEffectItemCreateLock", "Create");
}   // namespace f4m_1429a3aa0

// @f4 0x1429a3af0
// `dynamic initializer for 'sMagicEffectItemDamage''   effectitem.cpp:56
namespace f4m_1429a3b00 {
// src: PC_PDB_2019 0x1429a3b00: sMagicEffectItemDamage. One definition, two functions: its dynamic initializer 0x1429a3b00 and its atexit
// destructor 0x142b52cc0.
SettingT<GameSettingCollection> sMagicEffectItemDamage("sMagicEffectItemDamage", "Damage");
}   // namespace f4m_1429a3b00

// @f4 0x1429a3b50
// `dynamic initializer for 'sMagicEffectItemDrain''   effectitem.cpp:55
namespace f4m_1429a3b60 {
// src: PC_PDB_2019 0x1429a3b60: sMagicEffectItemDrain. One definition, two functions: its dynamic initializer 0x1429a3b60 and its atexit
// destructor 0x142b52d00.
SettingT<GameSettingCollection> sMagicEffectItemDrain("sMagicEffectItemDrain", "Drain");
}   // namespace f4m_1429a3b60

// @f4 0x1429a3bb0
// `dynamic initializer for 'sMagicEffectItemFeet''   effectitem.cpp:49
namespace f4m_1429a3bc0 {
// src: PC_PDB_2019 0x1429a3bc0: sMagicEffectItemFeet. One definition, two functions: its dynamic initializer 0x1429a3bc0 and its atexit
// destructor 0x142b52d40.
SettingT<GameSettingCollection> sMagicEffectItemFeet("sMagicEffectItemFeet", "ft");
}   // namespace f4m_1429a3bc0

// @f4 0x1429a3c10
// `dynamic initializer for 'sMagicEffectItemFor''   effectitem.cpp:41
namespace f4m_1429a3c20 {
// src: PC_PDB_2019 0x1429a3c20: sMagicEffectItemFor. One definition, two functions: its dynamic initializer 0x1429a3c20 and its atexit
// destructor 0x142b52d80.
SettingT<GameSettingCollection> sMagicEffectItemFor("sMagicEffectItemFor", "for");
}   // namespace f4m_1429a3c20

// @f4 0x1429a3c70
// `dynamic initializer for 'sMagicEffectItemFortify''   effectitem.cpp:53
namespace f4m_1429a3c80 {
// src: PC_PDB_2019 0x1429a3c80: sMagicEffectItemFortify. One definition, two functions: its dynamic initializer 0x1429a3c80 and its atexit
// destructor 0x142b52dc0.
SettingT<GameSettingCollection> sMagicEffectItemFortify("sMagicEffectItemFortify", "Fortify");
}   // namespace f4m_1429a3c80

// @f4 0x1429a3cd0
// `dynamic initializer for 'sMagicEffectItemIn''   effectitem.cpp:43
namespace f4m_1429a3ce0 {
// src: PC_PDB_2019 0x1429a3ce0: sMagicEffectItemIn. One definition, two functions: its dynamic initializer 0x1429a3ce0 and its atexit
// destructor 0x142b52e00.
SettingT<GameSettingCollection> sMagicEffectItemIn("sMagicEffectItemIn", "in");
}   // namespace f4m_1429a3ce0

// @f4 0x1429a3d30
// `dynamic initializer for 'sMagicEffectItemLock''   effectitem.cpp:50
namespace f4m_1429a3d40 {
// src: PC_PDB_2019 0x1429a3d40: sMagicEffectItemLock. One definition, two functions: its dynamic initializer 0x1429a3d40 and its atexit
// destructor 0x142b52e40.
SettingT<GameSettingCollection> sMagicEffectItemLock("sMagicEffectItemLock", "Lock");
}   // namespace f4m_1429a3d40

// @f4 0x1429a3d90
// `dynamic initializer for 'sMagicEffectItemOn''   effectitem.cpp:42
namespace f4m_1429a3da0 {
// src: PC_PDB_2019 0x1429a3da0: sMagicEffectItemOn. One definition, two functions: its dynamic initializer 0x1429a3da0 and its atexit
// destructor 0x142b52e80.
SettingT<GameSettingCollection> sMagicEffectItemOn("sMagicEffectItemOn", "on");
}   // namespace f4m_1429a3da0

// @f4 0x1429a3df0
// `dynamic initializer for 'sMagicEffectItemPercent''   effectitem.cpp:45
namespace f4m_1429a3e00 {
// src: PC_PDB_2019 0x1429a3e00: sMagicEffectItemPercent. One definition, two functions: its dynamic initializer 0x1429a3e00 and its atexit
// destructor 0x142b52ec0.
SettingT<GameSettingCollection> sMagicEffectItemPercent("sMagicEffectItemPercent", "%");
}   // namespace f4m_1429a3e00

// @f4 0x1429a3e50
// `dynamic initializer for 'sMagicEffectItemPointsPlural''   effectitem.cpp:48
namespace f4m_1429a3e60 {
// src: PC_PDB_2019 0x1429a3e60: sMagicEffectItemPointsPlural. One definition, two functions: its dynamic initializer 0x1429a3e60 and its atexit
// destructor 0x142b52f00.
SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");
}   // namespace f4m_1429a3e60

// @f4 0x1429a3eb0
// `dynamic initializer for 'sMagicEffectItemPointsSingular''   effectitem.cpp:46
namespace f4m_1429a3ec0 {
// src: PC_PDB_2019 0x1429a3ec0: sMagicEffectItemPointsSingular. One definition, two functions: its dynamic initializer 0x1429a3ec0 and its atexit
// destructor 0x142b52f40.
SettingT<GameSettingCollection> sMagicEffectItemPointsSingular("sMagicEffectItemPointsSingular", "pt");
}   // namespace f4m_1429a3ec0

// @f4 0x1429a3f10
// `dynamic initializer for 'sMagicEffectItemRestore''   effectitem.cpp:54
namespace f4m_1429a3f20 {
// src: PC_PDB_2019 0x1429a3f20: sMagicEffectItemRestore. One definition, two functions: its dynamic initializer 0x1429a3f20 and its atexit
// destructor 0x142b52f80.
SettingT<GameSettingCollection> sMagicEffectItemRestore("sMagicEffectItemRestore", "Restore");
}   // namespace f4m_1429a3f20

// @f4 0x1429a3f70
// `dynamic initializer for 'sMagicEffectItemSecondsPlural''   effectitem.cpp:47
namespace f4m_1429a3f80 {
// src: PC_PDB_2019 0x1429a3f80: sMagicEffectItemSecondsPlural. One definition, two functions: its dynamic initializer 0x1429a3f80 and its atexit
// destructor 0x142b52fc0.
SettingT<GameSettingCollection> sMagicEffectItemSecondsPlural("sMagicEffectItemSecondsPlural", "secs");
}   // namespace f4m_1429a3f80

// @f4 0x1429a3fd0
// `dynamic initializer for 'sMagicEffectItemSecondsSingular''   effectitem.cpp:44
namespace f4m_1429a3fe0 {
// src: PC_PDB_2019 0x1429a3fe0: sMagicEffectItemSecondsSingular. One definition, two functions: its dynamic initializer 0x1429a3fe0 and its atexit
// destructor 0x142b53000.
SettingT<GameSettingCollection> sMagicEffectItemSecondsSingular("sMagicEffectItemSecondsSingular", "sec");
}   // namespace f4m_1429a3fe0

// @f4 0x1429a4030
// `dynamic initializer for 'sMagicEffectItemUpToLevel''   effectitem.cpp:52
namespace f4m_1429a4040 {
// src: PC_PDB_2019 0x1429a4040: sMagicEffectItemUpToLevel. One definition, two functions: its dynamic initializer 0x1429a4040 and its atexit
// destructor 0x142b53040.
SettingT<GameSettingCollection> sMagicEffectItemUpToLevel("sMagicEffectItemUpToLevel", "up to level");
}   // namespace f4m_1429a4040

// @f4 0x142b52bf0
// `dynamic atexit destructor for 'sMagicDeliveryStrike''
namespace f4m_142b52c00 {
// src: PC_PDB_2019 0x1429a39e0: sMagicDeliveryStrike. One definition, two functions: its dynamic initializer 0x1429a39e0 and its atexit
// destructor 0x142b52c00.
SettingT<GameSettingCollection> sMagicDeliveryStrike("sMagicDeliveryStrike", "Strike");
}   // namespace f4m_142b52c00

// @f4 0x142b52c30
// `dynamic atexit destructor for 'sMagicEffectItemAbsorb''
namespace f4m_142b52c40 {
// src: PC_PDB_2019 0x1429a3a40: sMagicEffectItemAbsorb. One definition, two functions: its dynamic initializer 0x1429a3a40 and its atexit
// destructor 0x142b52c40.
SettingT<GameSettingCollection> sMagicEffectItemAbsorb("sMagicEffectItemAbsorb", "Absorb");
}   // namespace f4m_142b52c40

// @f4 0x142b52c70
// `dynamic atexit destructor for 'sMagicEffectItemCreateLock''
namespace f4m_142b52c80 {
// src: PC_PDB_2019 0x1429a3aa0: sMagicEffectItemCreateLock. One definition, two functions: its dynamic initializer 0x1429a3aa0 and its atexit
// destructor 0x142b52c80.
SettingT<GameSettingCollection> sMagicEffectItemCreateLock("sMagicEffectItemCreateLock", "Create");
}   // namespace f4m_142b52c80

// @f4 0x142b52cb0
// `dynamic atexit destructor for 'sMagicEffectItemDamage''
namespace f4m_142b52cc0 {
// src: PC_PDB_2019 0x1429a3b00: sMagicEffectItemDamage. One definition, two functions: its dynamic initializer 0x1429a3b00 and its atexit
// destructor 0x142b52cc0.
SettingT<GameSettingCollection> sMagicEffectItemDamage("sMagicEffectItemDamage", "Damage");
}   // namespace f4m_142b52cc0

// @f4 0x142b52cf0
// `dynamic atexit destructor for 'sMagicEffectItemDrain''
namespace f4m_142b52d00 {
// src: PC_PDB_2019 0x1429a3b60: sMagicEffectItemDrain. One definition, two functions: its dynamic initializer 0x1429a3b60 and its atexit
// destructor 0x142b52d00.
SettingT<GameSettingCollection> sMagicEffectItemDrain("sMagicEffectItemDrain", "Drain");
}   // namespace f4m_142b52d00

// @f4 0x142b52d30
// `dynamic atexit destructor for 'sMagicEffectItemFeet''
namespace f4m_142b52d40 {
// src: PC_PDB_2019 0x1429a3bc0: sMagicEffectItemFeet. One definition, two functions: its dynamic initializer 0x1429a3bc0 and its atexit
// destructor 0x142b52d40.
SettingT<GameSettingCollection> sMagicEffectItemFeet("sMagicEffectItemFeet", "ft");
}   // namespace f4m_142b52d40

// @f4 0x142b52d70
// `dynamic atexit destructor for 'sMagicEffectItemFor''
namespace f4m_142b52d80 {
// src: PC_PDB_2019 0x1429a3c20: sMagicEffectItemFor. One definition, two functions: its dynamic initializer 0x1429a3c20 and its atexit
// destructor 0x142b52d80.
SettingT<GameSettingCollection> sMagicEffectItemFor("sMagicEffectItemFor", "for");
}   // namespace f4m_142b52d80

// @f4 0x142b52db0
// `dynamic atexit destructor for 'sMagicEffectItemFortify''
namespace f4m_142b52dc0 {
// src: PC_PDB_2019 0x1429a3c80: sMagicEffectItemFortify. One definition, two functions: its dynamic initializer 0x1429a3c80 and its atexit
// destructor 0x142b52dc0.
SettingT<GameSettingCollection> sMagicEffectItemFortify("sMagicEffectItemFortify", "Fortify");
}   // namespace f4m_142b52dc0

// @f4 0x142b52df0
// `dynamic atexit destructor for 'sMagicEffectItemIn''
namespace f4m_142b52e00 {
// src: PC_PDB_2019 0x1429a3ce0: sMagicEffectItemIn. One definition, two functions: its dynamic initializer 0x1429a3ce0 and its atexit
// destructor 0x142b52e00.
SettingT<GameSettingCollection> sMagicEffectItemIn("sMagicEffectItemIn", "in");
}   // namespace f4m_142b52e00

// @f4 0x142b52e30
// `dynamic atexit destructor for 'sMagicEffectItemLock''
namespace f4m_142b52e40 {
// src: PC_PDB_2019 0x1429a3d40: sMagicEffectItemLock. One definition, two functions: its dynamic initializer 0x1429a3d40 and its atexit
// destructor 0x142b52e40.
SettingT<GameSettingCollection> sMagicEffectItemLock("sMagicEffectItemLock", "Lock");
}   // namespace f4m_142b52e40

// @f4 0x142b52e70
// `dynamic atexit destructor for 'sMagicEffectItemOn''
namespace f4m_142b52e80 {
// src: PC_PDB_2019 0x1429a3da0: sMagicEffectItemOn. One definition, two functions: its dynamic initializer 0x1429a3da0 and its atexit
// destructor 0x142b52e80.
SettingT<GameSettingCollection> sMagicEffectItemOn("sMagicEffectItemOn", "on");
}   // namespace f4m_142b52e80

// @f4 0x142b52eb0
// `dynamic atexit destructor for 'sMagicEffectItemPercent''
namespace f4m_142b52ec0 {
// src: PC_PDB_2019 0x1429a3e00: sMagicEffectItemPercent. One definition, two functions: its dynamic initializer 0x1429a3e00 and its atexit
// destructor 0x142b52ec0.
SettingT<GameSettingCollection> sMagicEffectItemPercent("sMagicEffectItemPercent", "%");
}   // namespace f4m_142b52ec0

// @f4 0x142b52ef0
// `dynamic atexit destructor for 'sMagicEffectItemPointsPlural''
namespace f4m_142b52f00 {
// src: PC_PDB_2019 0x1429a3e60: sMagicEffectItemPointsPlural. One definition, two functions: its dynamic initializer 0x1429a3e60 and its atexit
// destructor 0x142b52f00.
SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");
}   // namespace f4m_142b52f00

// @f4 0x142b52f30
// `dynamic atexit destructor for 'sMagicEffectItemPointsSingular''
namespace f4m_142b52f40 {
// src: PC_PDB_2019 0x1429a3ec0: sMagicEffectItemPointsSingular. One definition, two functions: its dynamic initializer 0x1429a3ec0 and its atexit
// destructor 0x142b52f40.
SettingT<GameSettingCollection> sMagicEffectItemPointsSingular("sMagicEffectItemPointsSingular", "pt");
}   // namespace f4m_142b52f40

// @f4 0x142b52f70
// `dynamic atexit destructor for 'sMagicEffectItemRestore''
namespace f4m_142b52f80 {
// src: PC_PDB_2019 0x1429a3f20: sMagicEffectItemRestore. One definition, two functions: its dynamic initializer 0x1429a3f20 and its atexit
// destructor 0x142b52f80.
SettingT<GameSettingCollection> sMagicEffectItemRestore("sMagicEffectItemRestore", "Restore");
}   // namespace f4m_142b52f80

// @f4 0x142b52fb0
// `dynamic atexit destructor for 'sMagicEffectItemSecondsPlural''
namespace f4m_142b52fc0 {
// src: PC_PDB_2019 0x1429a3f80: sMagicEffectItemSecondsPlural. One definition, two functions: its dynamic initializer 0x1429a3f80 and its atexit
// destructor 0x142b52fc0.
SettingT<GameSettingCollection> sMagicEffectItemSecondsPlural("sMagicEffectItemSecondsPlural", "secs");
}   // namespace f4m_142b52fc0

// @f4 0x142b52ff0
// `dynamic atexit destructor for 'sMagicEffectItemSecondsSingular''
namespace f4m_142b53000 {
// src: PC_PDB_2019 0x1429a3fe0: sMagicEffectItemSecondsSingular. One definition, two functions: its dynamic initializer 0x1429a3fe0 and its atexit
// destructor 0x142b53000.
SettingT<GameSettingCollection> sMagicEffectItemSecondsSingular("sMagicEffectItemSecondsSingular", "sec");
}   // namespace f4m_142b53000

// @f4 0x142b53030
// `dynamic atexit destructor for 'sMagicEffectItemUpToLevel''
namespace f4m_142b53040 {
// src: PC_PDB_2019 0x1429a4040: sMagicEffectItemUpToLevel. One definition, two functions: its dynamic initializer 0x1429a4040 and its atexit
// destructor 0x142b53040.
SettingT<GameSettingCollection> sMagicEffectItemUpToLevel("sMagicEffectItemUpToLevel", "up to level");
}   // namespace f4m_142b53040
