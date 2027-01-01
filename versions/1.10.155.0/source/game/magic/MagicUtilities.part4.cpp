#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include "Setting.h"
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include <utility>

// @f4 0x140c73640
// MagicUtilities::GetAssociatedResource   magicutilities.cpp:90
namespace f4m_140c73650 {
struct Object_140c73650 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual int  unk338();
    virtual void unk340();
    virtual int  unk348();
};

struct Global_140c73650 {
    uint8_t unk00[0x120];
    void*   unk120;
    uint8_t unk128[0xd8];
    void*   unk200;
};

Global_140c73650* BSTSingletonImplicit_QInstance();

void* MagicUtilities_GetAssociatedResource(Object_140c73650* object, int index)
{
    if (object != 0)
    {
        int type = object->unk338();
        if (type != 0)
        {
            type -= 3;
            if (type != 0)
            {
                type -= 2;
                if (type != 0)
                {
                    type -= 1;
                    if (type == 0 || type == 6)
                    {
                        if (object->unk348() != 0)
                        {
                            Global_140c73650* global = BSTSingletonImplicit_QInstance();
                            if (index == 0)
                                return global->unk120;
                            return global->unk200;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_140c73650

// @f4 0x140c736d0
// MagicUtilities::GetAssociatedResourceReason   magicutilities.cpp:96
namespace f4m_140c736e0 {
uint64_t MagicUtilities_GetAssociatedResource();
uint64_t BSTSingletonImplicit_QInstance();

uint64_t MagicUtilities_GetAssociatedResourceReason(void)



{

  int64_t value1;

  int64_t value2;

  

  value1 = MagicUtilities_GetAssociatedResource();

  value2 = BSTSingletonImplicit_QInstance();

  if (value1 != *(int64_t *)(value2 + 0x200)) {

    value2 = BSTSingletonImplicit_QInstance();

    if (value1 != *(int64_t *)(value2 + 0x120)) {

      return 0;

    }

  }

  return 5;

}
}   // namespace f4m_140c736e0

// @f4 0x140c737d0
// MagicUtilities::UsesResourceWhileCasting   magicutilities.cpp:115
namespace f4m_140c737e0 {
class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0x120];
    ActorValueInfo* LeftItemCharge;     // 0x120
    char pad128[0x200 - 0x128];
    ActorValueInfo* RightItemCharge;    // 0x200
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace MagicSystem
{
    enum SpellType
    {
        SPELL_TYPE_SPELL = 0,
        SPELL_TYPE_POWER = 3,
        SPELL_TYPE_ADDICTION = 5,
        SPELL_TYPE_ENCHANTMENT = 6,
        SPELL_TYPE_STAFF_ENCHANTMENT = 12
    };

    enum CastingType
    {
        CASTING_TYPE_CONSTANT_EFFECT = 0,
        CASTING_TYPE_FIRE_AND_FORGET = 1,
        CASTING_TYPE_CONCENTRATION = 2
    };

    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0,
        CASTING_SOURCE_RIGHT_HAND = 1,
        CASTING_SOURCE_OTHER = 2,
        CASTING_SOURCE_INSTANT = 3
    };
}

class MagicItem
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual MagicSystem::SpellType GetSpellType() const;        // slot 103 (0x338)
    virtual void v104();
    virtual MagicSystem::CastingType GetCastingType() const;    // slot 105 (0x348)
};

namespace MagicUtilities
{
    bool UsesResourceWhileCasting(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

// src: PC_PDB_2019 0x140c737e0
bool MagicUtilities::UsesResourceWhileCasting(const MagicItem* apSpell, MagicSystem::CastingSource aeSource)
{
    if (apSpell)
    {
        switch (apSpell->GetSpellType())
        {
        case MagicSystem::SPELL_TYPE_SPELL:
        case MagicSystem::SPELL_TYPE_POWER:
        case MagicSystem::SPELL_TYPE_ADDICTION:
            return false;
        case MagicSystem::SPELL_TYPE_ENCHANTMENT:
        case MagicSystem::SPELL_TYPE_STAFF_ENCHANTMENT:
            if (apSpell->GetCastingType() != MagicSystem::CASTING_TYPE_CONSTANT_EFFECT && aeSource != MagicSystem::CASTING_SOURCE_INSTANT)
            {
                ActorValueInfo* pChargeAV;
                if (aeSource == MagicSystem::CASTING_SOURCE_LEFT_HAND)
                    pChargeAV = BSTSingletonImplicit<ActorValue>::QInstance().LeftItemCharge;
                else
                    pChargeAV = BSTSingletonImplicit<ActorValue>::QInstance().RightItemCharge;
                if (pChargeAV && apSpell->GetCastingType() == MagicSystem::CASTING_TYPE_CONCENTRATION)
                    return true;
            }
            break;
        }
    }
    return false;
}
}   // namespace f4m_140c737e0

// @f4 0x140c73920
// MagicUtilities::IsValidTelekinesisRef   magicutilities.cpp:127
namespace f4m_140c73930 {
struct NiAVObject;
struct bhkNPCollisionObject;

struct hknpBodyId {
    uint32_t value;
};

struct hknpBody {
    char unknown00[0x40];
    uint8_t flags;              // +0x40
    char unknown41[3];
    uint32_t collisionFilterInfo; // +0x44, low 7 bits are the collision layer
};

struct TESForm {
    char unknown00[0x1a];
    uint8_t formType;           // +0x1a
};

struct TESObjectREFR {
    virtual void Unused000();

    NiAVObject* Get3D() { return ((NiAVObject* (*)(TESObjectREFR*))(*(void***)this)[0x460 / 8])(this); }

    char unknown08[0xe0 - 8];
    TESForm* data_objectReference; // +0xe0
};

extern "C" TESObjectREFR* pcachedREFR;
extern "C" bool bcachedResult;

extern "C" bhkNPCollisionObject* bhkUtilFunctions_FindFirstCollisionObject(NiAVObject* apObject);
// GetBodyId returns its id through a hidden result pointer.
extern "C" hknpBodyId* bhkNPCollisionObject_GetBodyId(const bhkNPCollisionObject* apThis, hknpBodyId* apResult);
extern "C" const hknpBody* bhkNPCollisionObject_GetBody(const bhkNPCollisionObject* apThis);

// src: PC_PDB_2019 0x140c73930
// MagicUtilities::IsValidTelekinesisRef
bool MagicUtilities_IsValidTelekinesisRef(TESObjectREFR* apRef)
{
    bool bValid = false;
    if (apRef == pcachedREFR) {
        return bcachedResult;
    }
    if (apRef) {
        if (apRef->data_objectReference->formType != 0x1f) {
            bhkNPCollisionObject* pCollision = bhkUtilFunctions_FindFirstCollisionObject(apRef->Get3D());
            hknpBodyId bodyId;
            if (pCollision && bhkNPCollisionObject_GetBodyId(pCollision, &bodyId)->value != 0x7fffffff) {
                const hknpBody* pBody = bhkNPCollisionObject_GetBody(pCollision);
                if (pBody && !(pBody->flags & 5)) {
                    uint32_t layer = pBody->collisionFilterInfo & 0x7f;
                    if (layer - 4 <= 1 || layer == 0x1d) {
                        bValid = true;
                    }
                }
            }
        }
        pcachedREFR = apRef;
        bcachedResult = bValid;
    }
    return bValid;
}
}   // namespace f4m_140c73930

// @f4 0x140c739f0
// MagicUtilities::CleanupOrphanedModifiers   magicutilities.cpp:210
namespace f4m_140c73a00 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// An actor.  src: RTTI
class Actor;

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad000[0x16c];
    uint32_t flags;  // src: reasoned (+0x16c; bit 1: skip)

    bool IsSkipped() const { return (flags & 2) != 0; }
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x998];  // src: reasoned (the forms start at +0x998)
    PointerArray<TESForm> forms;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// The check run on each form for the actor (a lambda of the game, called as its own function).  src: reasoned
struct OrphanedModifierCheck {
    // _lambda_676bdbe26358cb721b8ba65552e2eb11_::operator()  // src: modding community (Buffout 4 PDB)
    int32_t lambda_676bdbe2_op_call(TESForm* form);

    Actor& actor;
};

namespace MagicUtilities {
// MagicUtilities::CleanupOrphanedModifiers  // src: modding community (Buffout 4 PDB)
void CleanupOrphanedModifiers(Actor& actor);

// Removes the actor's modifiers that no longer have a source.
void CleanupOrphanedModifiers(Actor& actor)
{
    OrphanedModifierCheck check = { actor };
    for (TESForm* form : DAT_1458cf080->forms) {
        if (form && !form->IsSkipped() && !check.lambda_676bdbe2_op_call(form)) {
            break;
        }
    }
}
}
}   // namespace f4m_140c73a00

// @f4 0x140c73a70
// MagicUtilities::SendSwitchRaceComplete   magicutilities.cpp:228
namespace f4m_140c73a80 {
class Part
{
public:
    virtual void Unused();
    virtual void Destroy();
    uint32_t refCount;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Part part;
};

struct SmartPtr_14000ac90
{
    Target* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void TESObjectREFR_Events_SendSwitchRaceCompleteEvent(SmartPtr_14000ac90* target);

class Owner
{
public:
    const uint32_t* TESObjectREFR_GetHandle(uint32_t* out);
    void MagicUtilities_SendSwitchRaceComplete();

    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unk220;
    uint64_t unk228;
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
    uint8_t flags488;
};

void Owner::MagicUtilities_SendSwitchRaceComplete()
{
    if (flags488 & 1) {
        uint32_t scratch;
        const uint32_t* handle = TESObjectREFR_GetHandle(&scratch);
        SmartPtr_14000ac90 target;
        target.ptr = 0;
        ResolveHandle_14000ac90(handle, target);
        TESObjectREFR_Events_SendSwitchRaceCompleteEvent(&target);
        flags488 &= 0xfe;
        if (target.ptr) {
            Part* part = &target.ptr->part;
            uint32_t n = (uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1;
            if ((n & 0x3ff) == 0)
                part->Destroy();
        }
    }
}
}   // namespace f4m_140c73a80

// @f4 0x140c73c40
// MagicUtilities::GetSpellResistance   magicutilities.cpp:344
namespace f4m_140c73c50 {
extern "C" void* BSTSingletonImplicit_QInstance();

extern "C" void* MagicUtilities_GetSpellResistance(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    typedef bool (*Fn)(void*);
    if (reinterpret_cast<Fn>(vtable[0x3a8 / 8])(self)) {
        uint8_t* p = static_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
        return *reinterpret_cast<void**>(p + 0x188);
    }
    uint8_t* p = static_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    return *reinterpret_cast<void**>(p + 0x2f8);
}
}   // namespace f4m_140c73c50

// @f4 0x140c73c80
// MagicItemDataCollector::MagicItemDataCollector   magicutilities.cpp:295
namespace f4m_140c73c90 {
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:
    void* SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class MagicItem:public TESForm {};
class EffectItem;
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T> class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class MagicItemTraversalFunctor {
public:
    SETTING_VALUE result;
    MagicItemTraversalFunctor(){memset(&result,0,sizeof(result));}
    virtual bool Visit(EffectItem* effect)=0;
};
class MagicItemDataCollector:public MagicItemTraversalFunctor {
public:
    BSTArray<EffectItem*> ProjectileEffectList;
    EffectItem* pCostliestEffect;
    int iHighestCost;
    EffectItem* pLargestAreaEffect;
    float fHighestArea;
    unsigned int uiFlags;
    bool bSummonsExtraLargeCreature;
    MagicItemDataCollector(MagicItem& spell);
    virtual bool Visit(EffectItem* effect);
};
// src: PC_PDB_2019 0x140c73c90
MagicItemDataCollector::MagicItemDataCollector(MagicItem& spell)
    :pCostliestEffect(0),iHighestCost(-1),pLargestAreaEffect(0),fHighestArea(0),uiFlags(0),bSummonsExtraLargeCreature(false) {
    uiFlags=spell.cFormType==0x21?8:0;
}
}   // namespace f4m_140c73c90

// @f4 0x140c73d00
// MagicItemDataCollector::operator()   magicutilities.cpp:257
namespace f4m_140c73d10 {
// src: PC_PDB_2019 0x140c73d10
struct ThirdObject_140c73d10 {
    uint64_t unk0;
    uint64_t unk8;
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
    uint32_t unk1A8;
    uint32_t type1AC;
};

struct SubObject_140c73d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t marker1A;
    uint8_t unk1B;
    uint32_t unk1C;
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
    ThirdObject_140c73d10* linked1B8;
};

struct EffectData_140c73d10 {
    uint64_t unk0;
    uint64_t unk8;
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
    uint32_t flags70;
    uint32_t unk74;
    SubObject_140c73d10* sub78;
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
    uint32_t typeD0;
    uint32_t unkD4;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint32_t unkF0;
    uint32_t typeF4;
};

struct EffectItem {
    uint64_t unk00;
    uint64_t unk08;
    EffectData_140c73d10* data10;
    int GetArea() const;
};

struct ArrayBlock_140c73d10 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct MagicItemDataCollector_140c73d10 {
    void* vtbl;
    uint64_t unk08;
    ArrayBlock_140c73d10 block10;
    EffectItem* pCostliestEffect;
    int iHighestCost;
    uint32_t unk34;
    EffectItem* pLargestAreaEffect;
    float fHighestArea;
    uint32_t uiFlags;
    bool bSummonsExtraLargeCreature;

    bool MagicItemDataCollector_op_call(EffectItem* apItem);
};

void MagicItem_CheckItemCost(EffectItem* item, uint32_t kind, bool flag, EffectItem** cost, int* best);
int EffectItem_GetArea(EffectItem* item);

bool MagicItemDataCollector_140c73d10::MagicItemDataCollector_op_call(EffectItem* apItem)
{
    if (apItem) {
        if (!(uiFlags & 1))
            MagicItem_CheckItemCost(apItem, 5, false, &pCostliestEffect, &iHighestCost);

        uint8_t flag1 = (uint8_t)(uiFlags >> 1);
        if (!(flag1 & 1)) {
            EffectData_140c73d10* data = apItem->data10;
            if (data->typeF4 == 4 && data->unkE0 != 0) {
                ArrayBlock_140c73d10* block = &block10;
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&block->allocator);
                uint32_t index = block->array.AddUninitialized(functor, block->allocator.capacity, 8);
                if (index != 0xFFFFFFFF) {
                    EffectItem** slot = static_cast<EffectItem**>(block->allocator.data) + index;
                    if (slot)
                        *slot = apItem;
                }
            }
        }

        EffectData_140c73d10* data2 = apItem->data10;
        if (data2) {
            if (data2->typeD0 == 0x12) {
                SubObject_140c73d10* sub = data2->sub78;
                if (sub && sub->marker1A == 0x2d) {
                    ThirdObject_140c73d10* third = sub->linked1B8;
                    if (third && third->type1AC == 3)
                        bSummonsExtraLargeCreature = true;
                }
            }
        }

        uint8_t flag2 = (uint8_t)(uiFlags >> 2);
        if (!(flag2 & 1)) {
            if (((uint8_t)~(uint8_t)(apItem->data10->flags70 >> 0x19)) & 1) {
                float area = (float)EffectItem_GetArea(apItem);
                if (area > fHighestArea) {
                    fHighestArea = area;
                    pLargestAreaEffect = apItem;
                }
            }
        }
    }
    uint8_t endFlag = (uint8_t)(uiFlags >> 3);
    return ((uint8_t)~endFlag) & 1;
}
}   // namespace f4m_140c73d10

// @f4 0x140c73e40
// `anonymous namespace'::GetAssociatedResourceHelper   magicutilities.cpp:50
namespace f4m_140c73e50 {
struct Holder_140c73e50 {
    char pad[0x200];
    void* slot200;
};

class Object_140c73e50 {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void Reserved60();
    virtual void Reserved61();
    virtual void Reserved62();
    virtual void Reserved63();
    virtual void Reserved64();
    virtual void Reserved65();
    virtual void Reserved66();
    virtual void Reserved67();
    virtual void Reserved68();
    virtual void Reserved69();
    virtual void Reserved70();
    virtual void Reserved71();
    virtual void Reserved72();
    virtual void Reserved73();
    virtual void Reserved74();
    virtual void Reserved75();
    virtual void Reserved76();
    virtual void Reserved77();
    virtual void Reserved78();
    virtual void Reserved79();
    virtual void Reserved80();
    virtual void Reserved81();
    virtual void Reserved82();
    virtual void Reserved83();
    virtual void Reserved84();
    virtual void Reserved85();
    virtual void Reserved86();
    virtual void Reserved87();
    virtual void Reserved88();
    virtual void Reserved89();
    virtual void Reserved90();
    virtual void Reserved91();
    virtual void Reserved92();
    virtual void Reserved93();
    virtual void Reserved94();
    virtual void Reserved95();
    virtual void Reserved96();
    virtual void Reserved97();
    virtual void Reserved98();
    virtual void Reserved99();
    virtual void Reserved100();
    virtual void Reserved101();
    virtual void Reserved102();
    virtual int GetKind();
    virtual void Reserved104();
    virtual int GetCount();
};

struct Source_140c73e50 {
    char pad[0x120];
    void* slot120;
    char pad128[0x200 - 0x128];
    void* slot200;
};

Source_140c73e50* BSTSingletonImplicit_QInstance();

void* GetAssociatedResourceHelper_f(Object_140c73e50* object, int mode, bool flag)
{
    if (!object)
        return 0;
    switch (object->GetKind()) {
    case 0:
    case 3:
    case 5:
        return 0;
    case 6:
    case 12:
        break;
    default:
        return 0;
    }
    if (!object->GetCount())
        return 0;
    if (flag && mode == 3)
        return 0;
    Source_140c73e50* source = BSTSingletonImplicit_QInstance();
    if (mode == 0)
        return source->slot120;
    return source->slot200;
}
}   // namespace f4m_140c73e50

// @f4 0x140c740e0
// <lambda_727841d731ce8bcc6400eb50b0b0fe5d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c740f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_727841d7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c740f0

// @f4 0x140c74290
// <lambda_fea62d0c84c4730178c32ebe35eb6a0b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c742a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c742a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c742a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c742a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c742a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fea62d0c_op_call(void* context, Entry140c742a0** item)
{
    EntryManager140c742a0* manager = DAT_1458cd0a0;
    Entry140c742a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c742a0

// @f4 0x140c743a0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::CountActorValueEffects>   bstarray.h:676
namespace f4m_140c743b0 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

class ActorValueInfo;

class EffectSetting
{
public:
    enum EffectFlag
    {
        kRecover = 1 << 1  // guess: name from the Skyrim flag at this bit
    };

    struct EffectSettingData
    {
        unsigned int uiFlags;  // EffectFlag bits
        unsigned int uiUnknown04;  // meaning unknown
        unsigned long long uiUnknown08;  // meaning unknown
        unsigned long long uiUnknown10;  // meaning unknown
        unsigned long long uiUnknown18;  // meaning unknown
        unsigned long long uiUnknown20;  // meaning unknown
        unsigned long long uiUnknown28;  // meaning unknown
        unsigned long long uiUnknown30;  // meaning unknown
        unsigned long long uiUnknown38;  // meaning unknown
        unsigned long long uiUnknown40;  // meaning unknown
        unsigned long long uiUnknown48;  // meaning unknown
        unsigned long long uiUnknown50;  // meaning unknown
        unsigned long long uiUnknown58;  // meaning unknown
        unsigned long long uiUnknown60;  // meaning unknown
        ActorValueInfo* pPrimaryActorValue;  // guess: name from use
        unsigned long long uiUnknown70;  // meaning unknown
        unsigned long long uiUnknown78;  // meaning unknown
        unsigned long long uiUnknown80;  // meaning unknown
        ActorValueInfo* pSecondaryActorValue;  // guess: name from use
    };

    unsigned long long uiUnknown00;  // meaning unknown
    unsigned long long uiUnknown08;  // meaning unknown
    unsigned long long uiUnknown10;  // meaning unknown
    unsigned long long uiUnknown18;  // meaning unknown
    unsigned long long uiUnknown20;  // meaning unknown
    unsigned long long uiUnknown28;  // meaning unknown
    unsigned long long uiUnknown30;  // meaning unknown
    unsigned long long uiUnknown38;  // meaning unknown
    unsigned long long uiUnknown40;  // meaning unknown
    unsigned long long uiUnknown48;  // meaning unknown
    unsigned long long uiUnknown50;  // meaning unknown
    unsigned long long uiUnknown58;  // meaning unknown
    unsigned long long uiUnknown60;  // meaning unknown
    unsigned long long uiUnknown68;  // meaning unknown
    EffectSettingData data;

    // guess: accessor name; the flag test is inlined at each use
    bool GetFlag(EffectFlag aeFlag) const { return (data.uiFlags & aeFlag) != 0; }
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit);
};

namespace {
struct CountActorValueEffects {
    ActorValueInfo* pActorValue;
    bool bFound;

    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& aspEffect)
    {
        if (aspEffect && aspEffect->QEffectSetting()
            && aspEffect->QEffectSetting()->GetFlag(EffectSetting::kRecover)
            && (aspEffect->QEffectSetting()->data.pPrimaryActorValue == pActorValue
                || aspEffect->QEffectSetting()->data.pSecondaryActorValue == pActorValue))
            bFound = true;
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140c743b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<CountActorValueEffects>(CountActorValueEffects& functor)
{
    iterator current = begin();
    iterator last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_140c743b0

// @f4 0x140c744d0
// ActorValue::ForEachActorValue<<lambda_676bdbe26358cb721b8ba65552e2eb11> >   actorvalue.h:330
namespace f4m_140c744e0 {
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
int lambda_676bdbe2_op_call(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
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
                if (!lambda_676bdbe2_op_call(&arFunctor, info))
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
                if (!lambda_676bdbe2_op_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140c744e0

// @f4 0x140c745b0
// TESDataHandler::ForEachFormOfType<<lambda_7994efec0b4e4632a08b8ad8b6e3fe9b> >   tesdatahandler.h:413
namespace f4m_140c745c0 {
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

int lambda_676bdbe2_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_676bdbe2_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140c745c0

// @f4 0x140c74650
// `anonymous namespace'::CountActorValueEffects::operator()   magicutilities.cpp:190
namespace f4m_140c74660 {
uint64_t ActiveEffect_QEffectSetting(uint64_t);

bool CountActorValueEffects_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value131 == 0)) {
        const uint64_t callResult241 = ActiveEffect_QEffectSetting(value131);
        if (!(callResult241 == 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult371 = ActiveEffect_QEffectSetting(value341);
            const uint32_t value421 = *reinterpret_cast<const uint32_t*>(callResult371 + 0x70);
            if (!((static_cast<uint8_t>((value421 >> 1)) & 1) == 0)) {
                const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint64_t callResult551 = ActiveEffect_QEffectSetting(value521);
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(callResult551 + 0xd8);
                if (value631 == value601) {
                    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
                } else {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t callResult751 = ActiveEffect_QEffectSetting(value721);
                    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(callResult751 + 0xf8);
                    if (!(value831 != value801)) {
                        *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
                    }
                }
            }
        }
    }
    const uint8_t value981 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    return value981 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140c74660
