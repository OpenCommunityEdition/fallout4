#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1401e2820
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e2830 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e2830

// @f4 0x1401e2870
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e2880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401e2880

// @f4 0x1401e28e0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401e28f0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401e28f0

// @f4 0x1401e2940
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1401e2950 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401e2950;

class Checker_1401e2950 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401e2950* a_item);  // 20
};

struct Callback_1401e2950 {
    bool*              result;   // 00
    Checker_1401e2950* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1401e2950* a_item);
};

uint32_t Callback_1401e2950::lambda_8070c6ed_op_call(void* a_key, Item_1401e2950* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401e2950

// @f4 0x1401e2980
// PowerArmor::GetLinkedFurnitureKeyword   powerarmor_shared.cpp:78
namespace f4m_1401e2990 {
extern char* DAT_1458de8b0;

char* PowerArmor_GetLinkedFurnitureKeyword()
{
	char* pObject = DAT_1458de8b0;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2990

// @f4 0x1401e29a0
// PowerArmor::GetBatteryKeyword   powerarmor_shared.cpp:84
namespace f4m_1401e29b0 {
extern char* DAT_1458de8e8;

char* PowerArmor_GetBatteryKeyword()
{
	char* pObject = DAT_1458de8e8;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e29b0

// @f4 0x1401e29c0
// PowerArmor::GetFurnitureKeyword   powerarmor_shared.cpp:90
namespace f4m_1401e29d0 {
extern char* DAT_1458de920;

char* PowerArmor_GetFurnitureKeyword()
{
	char* pObject = DAT_1458de920;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e29d0

// @f4 0x1401e29e0
// PowerArmor::GetPipboyLightOverrideKeyword   powerarmor_shared.cpp:96
namespace f4m_1401e29f0 {
extern char* DAT_1458de958;

char* PowerArmor_GetPipboyLightOverrideKeyword()
{
	char* pObject = DAT_1458de958;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e29f0

// @f4 0x1401e2a00
// PowerArmor::GetArmorKeyword   powerarmor_shared.cpp:102
namespace f4m_1401e2a10 {
extern char* DAT_1458de990;

char* PowerArmor_GetArmorKeyword()
{
	char* pObject = DAT_1458de990;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a10

// @f4 0x1401e2a20
// PowerArmor::GetFrameKeyword   powerarmor_shared.cpp:108
namespace f4m_1401e2a30 {
extern char* DAT_1458de9c8;

char* PowerArmor_GetFrameKeyword()
{
	char* pObject = DAT_1458de9c8;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a30

// @f4 0x1401e2a40
// PowerArmor::GetPreventCoreStealingKeyword   powerarmor_shared.cpp:114
namespace f4m_1401e2a50 {
extern char* DAT_1458dea00;

char* PowerArmor_GetPreventCoreStealingKeyword()
{
	char* pObject = DAT_1458dea00;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a50

// @f4 0x1401e2a60
// PowerArmor::GetPreventArmorDamageKeyword   powerarmor_shared.cpp:120
namespace f4m_1401e2a70 {
extern char* DAT_1458dea38;

char* PowerArmor_GetPreventArmorDamageKeyword()
{
	char* pObject = DAT_1458dea38;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1401e2a70

// @f4 0x1401e2a80
// PowerArmor::GetPreventExitTriggerKeyword   powerarmor_shared.cpp:126
namespace f4m_1401e2a90 {
struct Object1401e2a90 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

extern Object1401e2a90* DAT_1458dea70;

// Returns the global object when it is of type 4, otherwise nothing.
Object1401e2a90* PowerArmor_GetPreventExitTriggerKeyword()
{
    Object1401e2a90* object = DAT_1458dea70;
    if (object && object->type == 4)
        return object;
    return nullptr;
}
}   // namespace f4m_1401e2a90

// @f4 0x1401e2aa0
// PowerArmor::GetCoreEjectCountdownStartSound   powerarmor_shared.cpp:132
namespace f4m_1401e2ab0 {
extern char* DAT_1458deaa8;

char* PowerArmor_GetCoreEjectCountdownStartSound()
{
	char* pForm = DAT_1458deaa8;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2ab0

// @f4 0x1401e2ac0
// PowerArmor::GetCoreEjectCountdownSound   powerarmor_shared.cpp:138
namespace f4m_1401e2ad0 {
extern char* DAT_1458deae0;

char* PowerArmor_GetCoreEjectCountdownSound()
{
	char* pForm = DAT_1458deae0;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2ad0

// @f4 0x1401e2ae0
// PowerArmor::GetCoreEjectSound   powerarmor_shared.cpp:144
namespace f4m_1401e2af0 {
extern char* DAT_1458deb18;

char* PowerArmor_GetCoreEjectSound()
{
	char* pForm = DAT_1458deb18;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2af0

// @f4 0x1401e2b00
// PowerArmor::GetPowerDownSoundSound   powerarmor_shared.cpp:150
namespace f4m_1401e2b10 {
extern char* DAT_1458deb50;

char* PowerArmor_GetPowerDownSoundSound()
{
	char* pForm = DAT_1458deb50;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b10

// @f4 0x1401e2b20
// PowerArmor::GetBatteryCriticalSound   powerarmor_shared.cpp:156
namespace f4m_1401e2b30 {
extern char* DAT_1458deb88;

char* PowerArmor_GetBatteryCriticalSound()
{
	char* pForm = DAT_1458deb88;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b30

// @f4 0x1401e2b40
// PowerArmor::GetBatteryRechargeSound   powerarmor_shared.cpp:162
namespace f4m_1401e2b50 {
extern char* DAT_1458debc0;

char* PowerArmor_GetBatteryRechargeSound()
{
	char* pForm = DAT_1458debc0;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b50

// @f4 0x1401e2b60
// PowerArmor::GetBatteryDrainSound   powerarmor_shared.cpp:168
namespace f4m_1401e2b70 {
extern char* DAT_1458debf8;

char* PowerArmor_GetBatteryDrainSound()
{
	char* pForm = DAT_1458debf8;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b70

// @f4 0x1401e2b80
// PowerArmor::GetBatteryMaximumSound   powerarmor_shared.cpp:174
namespace f4m_1401e2b90 {
extern char* DAT_1458dec30;

char* PowerArmor_GetBatteryMaximumSound()
{
	char* pForm = DAT_1458dec30;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2b90

// @f4 0x1401e2ba0
// PowerArmor::GetBatteryDepletedSound   powerarmor_shared.cpp:180
namespace f4m_1401e2bb0 {
extern char* DAT_1458dec68;

char* PowerArmor_GetBatteryDepletedSound()
{
	char* pForm = DAT_1458dec68;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2bb0

// @f4 0x1401e2bc0
// PowerArmor::GetInteriorHumSound   powerarmor_shared.cpp:186
namespace f4m_1401e2bd0 {
extern char* DAT_1458deca0;

char* PowerArmor_GetInteriorHumSound()
{
	char* pForm = DAT_1458deca0;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2bd0

// @f4 0x1401e2be0
// PowerArmor::GetBatteryAutoLoadSound   powerarmor_shared.cpp:192
namespace f4m_1401e2bf0 {
extern char* DAT_1458decd8;

char* PowerArmor_GetBatteryAutoLoadSound()
{
	char* pForm = DAT_1458decd8;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}
}   // namespace f4m_1401e2bf0

// @f4 0x1401e2c00
// PowerArmor::GetPowerArmorRace   powerarmor_shared.cpp:198
namespace f4m_1401e2c10 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 17)
class TESRace;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458ded10;

namespace PowerArmor {

// The default object's form when it is a TESRace, else null.  src: modding community (Buffout 4 PDB)
TESRace* GetPowerArmorRace()
{
    TESForm* form = DAT_1458ded10;
    if (form && form->formType == 17) {
        return reinterpret_cast<TESRace*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c10

// @f4 0x1401e2c20
// PowerArmor::GetPipboyLightOverride   powerarmor_shared.cpp:204
namespace f4m_1401e2c30 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 34)
class TESObjectLIGH;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dedf0;

namespace PowerArmor {

// The default object's form when it is a TESObjectLIGH, else null.  src: modding community (Buffout 4 PDB)
TESObjectLIGH* GetPipboyLightOverride()
{
    TESForm* form = DAT_1458dedf0;
    if (form && form->formType == 34) {
        return reinterpret_cast<TESObjectLIGH*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c30

// @f4 0x1401e2c40
// PowerArmor::GetDefaultFrame   powerarmor_shared.cpp:210
namespace f4m_1401e2c50 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 29)
class TESObjectARMO;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458ded48;

namespace PowerArmor {

// The default object's form when it is a TESObjectARMO, else null.  src: modding community (Buffout 4 PDB)
TESObjectARMO* GetDefaultFrame()
{
    TESForm* form = DAT_1458ded48;
    if (form && form->formType == 29) {
        return reinterpret_cast<TESObjectARMO*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c50

// @f4 0x1401e2c60
// PowerArmor::GetDefaultFrameFurniture   powerarmor_shared.cpp:216
namespace f4m_1401e2c70 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 42)
class TESFurniture;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458ded80;

namespace PowerArmor {

// The default object's form when it is a TESFurniture, else null.  src: modding community (Buffout 4 PDB)
TESFurniture* GetDefaultFrameFurniture()
{
    TESForm* form = DAT_1458ded80;
    if (form && form->formType == 42) {
        return reinterpret_cast<TESFurniture*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c70

// @f4 0x1401e2c80
// PowerArmor::GetBatteryDamageRateValue   powerarmor_shared.cpp:222
namespace f4m_1401e2c90 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 98)
class ActorValueInfo;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dedb8;

namespace PowerArmor {

// The default object's form when it is a ActorValueInfo, else null.  src: modding community (Buffout 4 PDB)
ActorValueInfo* GetBatteryDamageRateValue()
{
    TESForm* form = DAT_1458dedb8;
    if (form && form->formType == 98) {
        return reinterpret_cast<ActorValueInfo*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2c90

// @f4 0x1401e2ca0
// PowerArmor::GetCombatStyle   powerarmor_shared.cpp:228
namespace f4m_1401e2cb0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 83)
class TESCombatStyle;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dee28;

namespace PowerArmor {

// The default object's form when it is a TESCombatStyle, else null.  src: modding community (Buffout 4 PDB)
TESCombatStyle* GetCombatStyle()
{
    TESForm* form = DAT_1458dee28;
    if (form && form->formType == 83) {
        return reinterpret_cast<TESCombatStyle*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2cb0

// @f4 0x1401e2cc0
// PowerArmor::GetDefaultBatteryObject   powerarmor_shared.cpp:234
namespace f4m_1401e2cd0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 44)
class TESAmmo;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dee60;

namespace PowerArmor {

// The default object's form when it is a TESAmmo, else null.  src: modding community (Buffout 4 PDB)
TESAmmo* GetDefaultBatteryObject()
{
    TESForm* form = DAT_1458dee60;
    if (form && form->formType == 44) {
        return reinterpret_cast<TESAmmo*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2cd0

// @f4 0x1401e2ce0
// PowerArmor::GetInteriorSoundCategorySnapshot   powerarmor_shared.cpp:240
namespace f4m_1401e2cf0 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 152)
class BGSSoundCategorySnapshot;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458dee98;

namespace PowerArmor {

// The default object's form when it is a BGSSoundCategorySnapshot, else null.  src: modding community (Buffout 4 PDB)
BGSSoundCategorySnapshot* GetInteriorSoundCategorySnapshot()
{
    TESForm* form = DAT_1458dee98;
    if (form && form->formType == 152) {
        return reinterpret_cast<BGSSoundCategorySnapshot*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2cf0

// @f4 0x1401e2d00
// PowerArmor::GetFusionCoreLaunchPerk   powerarmor_shared.cpp:246
namespace f4m_1401e2d10 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 95)
class BGSPerk;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458deed0;

namespace PowerArmor {

// The default object's form when it is a BGSPerk, else null.  src: modding community (Buffout 4 PDB)
BGSPerk* GetFusionCoreLaunchPerk()
{
    TESForm* form = DAT_1458deed0;
    if (form && form->formType == 95) {
        return reinterpret_cast<BGSPerk*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2d10

// @f4 0x1401e2d20
// PowerArmor::GetFusionCoreLaunchWeapon   powerarmor_shared.cpp:252
namespace f4m_1401e2d30 {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 43)
class TESObjectWEAP;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* DAT_1458def08;

namespace PowerArmor {

// The default object's form when it is a TESObjectWEAP, else null.  src: modding community (Buffout 4 PDB)
TESObjectWEAP* GetFusionCoreLaunchWeapon()
{
    TESForm* form = DAT_1458def08;
    if (form && form->formType == 43) {
        return reinterpret_cast<TESObjectWEAP*>(form);
    }
    return 0;
}
}
}   // namespace f4m_1401e2d30

// @f4 0x1401e2d40
// <lambda_892eecda87bc4d070cc300d94a80ba55>::<lambda_892eecda87bc4d070cc300d94a80ba55>   bsqueuedresourcecollection.h:216
namespace f4m_1401e2d50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_892eecda_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401e2d50

// @f4 0x1401e2d50
// <lambda_892eecda87bc4d070cc300d94a80ba55>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e2d60 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_892eecda_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e2d60

// @f4 0x1401e2dd0
// <lambda_3d655005f345ae33bbfbe818e4b3a1ed>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e2de0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3d655005_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e2de0

// @f4 0x1401e2e60
// <lambda_3c715dfcffe00754028eabb1a7ff01a1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e2e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c715dfc_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e2e70

// @f4 0x1401e2eb0
// <lambda_3c715dfcffe00754028eabb1a7ff01a1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e2ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c715dfc(ManagedObject* const& object)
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
}   // namespace f4m_1401e2ec0

// @f4 0x1401e2f30
// <lambda_a6a072232e6352791dd8758927ad599d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e2f40 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a6a07223_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e2f40

// @f4 0x1401e2f50
// <lambda_a6a072232e6352791dd8758927ad599d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e2f60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a6a07223(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e2f60

// @f4 0x1429b2ed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429b2ee0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429b2ee0

// @f4 0x1429b2ee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429b2ef0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429b2ef0

// @f4 0x1429b2ef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429b2f00 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429b2f00

// @f4 0x1429b2f00
// PowerArmor::`dynamic initializer for 'ArmorKeywordDO_SC''   powerarmor_shared.cpp:34
namespace f4m_1429b2f10 {
extern unsigned char PowerArmor_ArmorKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_ArmorKeywordDO_SC();

void PowerArmor_init_ArmorKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_ArmorKeywordDO_SC, "PowerArmorArmorKeyword_DO", 4, "Keyword found on armor made to be worn over the power armor frame");
    atexit_f(PowerArmor_destroy_ArmorKeywordDO_SC);
}
}   // namespace f4m_1429b2f10

// @f4 0x1429b2f40
// PowerArmor::`dynamic initializer for 'BatteryAutoLoadSoundDO_SC''   powerarmor_shared.cpp:50
namespace f4m_1429b2f50 {
extern unsigned char PowerArmor_BatteryAutoLoadSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryAutoLoadSoundDO_SC();

void PowerArmor_init_BatteryAutoLoadSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryAutoLoadSoundDO_SC, "PowerArmorBatteryAutoLoadSound_DO", 0x84, "Sound that plays when a fusion core is automatically inserted after one is completely drained while the user is in power armor");
    atexit_f(PowerArmor_destroy_BatteryAutoLoadSoundDO_SC);
}
}   // namespace f4m_1429b2f50

// @f4 0x1429b2f80
// PowerArmor::`dynamic initializer for 'BatteryCritcalSoundDO_SC''   powerarmor_shared.cpp:44
namespace f4m_1429b2f90 {
extern unsigned char PowerArmor_BatteryCritcalSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryCritcalSoundDO_SC();

void PowerArmor_init_BatteryCritcalSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryCritcalSoundDO_SC, "PowerArmorBatteryCriticalSound_DO", 0x84, "Sound played when the battery health becomes critically low");
    atexit_f(PowerArmor_destroy_BatteryCritcalSoundDO_SC);
}
}   // namespace f4m_1429b2f90

// @f4 0x1429b2fc0
// PowerArmor::`dynamic initializer for 'BatteryDamageRateValueDO_SC''   powerarmor_shared.cpp:58
namespace f4m_1429b2fd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t count, void* data);
int atexit_f(void* destructor);

extern unsigned char PowerArmor_BatteryDamageRateValueDO_SC[];
extern unsigned char DAT_142c60920[];
extern unsigned char PowerArmor_destroy_BatteryDamageRateValueDO_SC[];

void PowerArmor_init_BatteryDamageRateValueDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDamageRateValueDO_SC, "PowerArmorBatteryDamageRateValue_DO", 0x62, DAT_142c60920);
    atexit_f(PowerArmor_destroy_BatteryDamageRateValueDO_SC);
}
}   // namespace f4m_1429b2fd0

// @f4 0x1429b3000
// PowerArmor::`dynamic initializer for 'BatteryDepletedSoundDO_SC''   powerarmor_shared.cpp:48
namespace f4m_1429b3010 {
extern unsigned char PowerArmor_BatteryDepletedSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryDepletedSoundDO_SC();

void PowerArmor_init_BatteryDepletedSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDepletedSoundDO_SC, "PowerArmorBatteryLevelDepleted_DO", 0x84, "Sound played when the battery charge is completely depleted");
    atexit_f(PowerArmor_destroy_BatteryDepletedSoundDO_SC);
}
}   // namespace f4m_1429b3010

// @f4 0x1429b3040
// PowerArmor::`dynamic initializer for 'BatteryDrainSoundDO_SC''   powerarmor_shared.cpp:46
namespace f4m_1429b3050 {
extern unsigned char PowerArmor_BatteryDrainSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryDrainSoundDO_SC();

void PowerArmor_init_BatteryDrainSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDrainSoundDO_SC, "PowerArmorBatteryDrainSound_DO", 0x84, "Sound played when the battery charge begins to drain");
    atexit_f(PowerArmor_destroy_BatteryDrainSoundDO_SC);
}
}   // namespace f4m_1429b3050

// @f4 0x1429b3080
// PowerArmor::`dynamic initializer for 'BatteryKeywordDO_SC''   powerarmor_shared.cpp:31
namespace f4m_1429b3090 {
extern unsigned char PowerArmor_BatteryKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryKeywordDO_SC();

void PowerArmor_init_BatteryKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryKeywordDO_SC, "PowerArmorBatteryKeyword_DO", 4, "Keyword used to identify power armor battery misc objects");
    atexit_f(PowerArmor_destroy_BatteryKeywordDO_SC);
}
}   // namespace f4m_1429b3090

// @f4 0x1429b30c0
// PowerArmor::`dynamic initializer for 'BatteryMaximumSoundDO_SC''   powerarmor_shared.cpp:47
namespace f4m_1429b30d0 {
extern unsigned char PowerArmor_BatteryMaximumSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryMaximumSoundDO_SC();

void PowerArmor_init_BatteryMaximumSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryMaximumSoundDO_SC, "PowerArmorBatteryLevelMaximumSound_DO", 0x84, "Sound played when the battery charge reaches its maximum");
    atexit_f(PowerArmor_destroy_BatteryMaximumSoundDO_SC);
}
}   // namespace f4m_1429b30d0

// @f4 0x1429b3100
// PowerArmor::`dynamic initializer for 'BatteryRechargeSoundDO_SC''   powerarmor_shared.cpp:45
namespace f4m_1429b3110 {
extern unsigned char PowerArmor_BatteryRechargeSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_BatteryRechargeSoundDO_SC();

void PowerArmor_init_BatteryRechargeSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryRechargeSoundDO_SC, "PowerArmorBatteryRechargeSound_DO", 0x84, "Sound played when the battery charge begins to recharge");
    atexit_f(PowerArmor_destroy_BatteryRechargeSoundDO_SC);
}
}   // namespace f4m_1429b3110

// @f4 0x1429b3140
// PowerArmor::`dynamic initializer for 'CombatStyleDO_SC''   powerarmor_shared.cpp:63
namespace f4m_1429b3150 {
extern unsigned char PowerArmor_CombatStyleDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CombatStyleDO_SC();

void PowerArmor_init_CombatStyleDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CombatStyleDO_SC, "PowerArmorCombatStyle_DO", 0x53, "Combat style used by all actors while they are inside power armor");
    atexit_f(PowerArmor_destroy_CombatStyleDO_SC);
}
}   // namespace f4m_1429b3150

// @f4 0x1429b3180
// PowerArmor::`dynamic initializer for 'CoreEjectCountdownSoundDO_SC''   powerarmor_shared.cpp:41
namespace f4m_1429b3190 {
extern unsigned char PowerArmor_CoreEjectCountdownSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CoreEjectCountdownSoundDO_SC();

void PowerArmor_init_CoreEjectCountdownSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectCountdownSoundDO_SC, "PowerArmorCoreCountdownSound_DO", 0x84, "Sound played with each passing second of the core ejection sequence countdown");
    atexit_f(PowerArmor_destroy_CoreEjectCountdownSoundDO_SC);
}
}   // namespace f4m_1429b3190

// @f4 0x1429b31c0
// PowerArmor::`dynamic initializer for 'CoreEjectCountdownStartSoundDO_SC''   powerarmor_shared.cpp:40
namespace f4m_1429b31d0 {
extern unsigned char PowerArmor_CoreEjectCountdownStartSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CoreEjectCountdownStartSoundDO_SC();

void PowerArmor_init_CoreEjectCountdownStartSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectCountdownStartSoundDO_SC, "PowerArmorCoreEjectCountdownStartSound_DO", 0x84, "Sound played when battery health has reached zero and the core ejection sequence has started");
    atexit_f(PowerArmor_destroy_CoreEjectCountdownStartSoundDO_SC);
}
}   // namespace f4m_1429b31d0

// @f4 0x1429b3200
// PowerArmor::`dynamic initializer for 'CoreEjectSoundDO_SC''   powerarmor_shared.cpp:42
namespace f4m_1429b3210 {
extern unsigned char PowerArmor_CoreEjectSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_CoreEjectSoundDO_SC();

void PowerArmor_init_CoreEjectSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectSoundDO_SC, "PowerArmorCoreEjectSound_DO", 0x84, "Sound played when fusion core is actually ejected");
    atexit_f(PowerArmor_destroy_CoreEjectSoundDO_SC);
}
}   // namespace f4m_1429b3210

// @f4 0x1429b3240
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429b3250 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429b3250

// @f4 0x1429b3260
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429b3270 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429b3270

// @f4 0x1429b3280
// PowerArmor::`dynamic initializer for 'DefaultBatteryObject_SC''   powerarmor_shared.cpp:65
namespace f4m_1429b3290 {
extern unsigned char PowerArmor_DefaultBatteryObject_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_DefaultBatteryObject_SC();

void PowerArmor_init_DefaultBatteryObject_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultBatteryObject_SC, "PowerArmorDefaultBatteryObject_DO", 0x2c, "Default power armor battery object");
    atexit_f(PowerArmor_destroy_DefaultBatteryObject_SC);
}
}   // namespace f4m_1429b3290

// @f4 0x1429b32c0
// PowerArmor::`dynamic initializer for 'DefaultFrameDO_SC''   powerarmor_shared.cpp:54
namespace f4m_1429b32d0 {
extern unsigned char PowerArmor_DefaultFrameDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_DefaultFrameDO_SC();

void PowerArmor_init_DefaultFrameDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultFrameDO_SC, "PowerArmorDefaultFrameArmor_DO", 0x1d, "Default power armor frame armor object");
    atexit_f(PowerArmor_destroy_DefaultFrameDO_SC);
}
}   // namespace f4m_1429b32d0

// @f4 0x1429b3300
// PowerArmor::`dynamic initializer for 'DefaultFrameFurnitureDO_SC''   powerarmor_shared.cpp:56
namespace f4m_1429b3310 {
extern unsigned char PowerArmor_DefaultFrameFurnitureDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_DefaultFrameFurnitureDO_SC();

void PowerArmor_init_DefaultFrameFurnitureDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultFrameFurnitureDO_SC, "PowerArmorDefaultFrameFurniture_DO", 0x2a, "default empty frame furniture");
    atexit_f(PowerArmor_destroy_DefaultFrameFurnitureDO_SC);
}
}   // namespace f4m_1429b3310

// @f4 0x1429b3340
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b3350 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b3350

// @f4 0x1429b3350
// PowerArmor::`dynamic initializer for 'FrameKeywordDO_SC''   powerarmor_shared.cpp:35
namespace f4m_1429b3360 {
extern unsigned char PowerArmor_FrameKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FrameKeywordDO_SC();

void PowerArmor_init_FrameKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FrameKeywordDO_SC, "PowerArmorFrameKeyword_DO", 4, "Keyword necessary on base power armor frame armor objects");
    atexit_f(PowerArmor_destroy_FrameKeywordDO_SC);
}
}   // namespace f4m_1429b3360

// @f4 0x1429b3390
// PowerArmor::`dynamic initializer for 'FurnitureKeywordDO_SC''   powerarmor_shared.cpp:32
namespace f4m_1429b33a0 {
extern unsigned char PowerArmor_FurnitureKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FurnitureKeywordDO_SC();

void PowerArmor_init_FurnitureKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FurnitureKeywordDO_SC, "PowerArmorKeyword_DO", 4, "Keyword present on furniture that when activated causes a special race swap to occur on the activator");
    atexit_f(PowerArmor_destroy_FurnitureKeywordDO_SC);
}
}   // namespace f4m_1429b33a0

// @f4 0x1429b33d0
// PowerArmor::`dynamic initializer for 'FusionCoreLaunchPerkDO_SC''   powerarmor_shared.cpp:69
namespace f4m_1429b33e0 {
extern unsigned char PowerArmor_FusionCoreLaunchPerkDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FusionCoreLaunchPerkDO_SC();

void PowerArmor_init_FusionCoreLaunchPerkDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FusionCoreLaunchPerkDO_SC, "PowerArmorFusionCoreLaunchPerk_DO", 0x5f, "Perk that allows the player to fire the fusion core out the back of his power armor like a weapon");
    atexit_f(PowerArmor_destroy_FusionCoreLaunchPerkDO_SC);
}
}   // namespace f4m_1429b33e0

// @f4 0x1429b3410
// PowerArmor::`dynamic initializer for 'FusionCoreLaunchWeaponDO_SC''   powerarmor_shared.cpp:71
namespace f4m_1429b3420 {
extern unsigned char PowerArmor_FusionCoreLaunchWeaponDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_FusionCoreLaunchWeaponDO_SC();

void PowerArmor_init_FusionCoreLaunchWeaponDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FusionCoreLaunchWeaponDO_SC, "PowerArmorFusionCoreLaunchWeapon_DO", 0x2b, "Weapon used to fire the fusion core out of the back of the power armor");
    atexit_f(PowerArmor_destroy_FusionCoreLaunchWeaponDO_SC);
}
}   // namespace f4m_1429b3420

// @f4 0x1429b3450
// PowerArmor::`dynamic initializer for 'InteriorHumSoundDO_SC''   powerarmor_shared.cpp:49
namespace f4m_1429b3460 {
extern unsigned char PowerArmor_InteriorHumSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_InteriorHumSoundDO_SC();

void PowerArmor_init_InteriorHumSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_InteriorHumSoundDO_SC, "PowerArmorInteriorHumSound_DO", 0x84, "Looping sound played while in 1st person in power armor");
    atexit_f(PowerArmor_destroy_InteriorHumSoundDO_SC);
}
}   // namespace f4m_1429b3460

// @f4 0x1429b3490
// PowerArmor::`dynamic initializer for 'InteriorSoundCategorySnapshot''   powerarmor_shared.cpp:67
namespace f4m_1429b34a0 {
extern unsigned char PowerArmor_InteriorSoundCategorySnapshot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_InteriorSoundCategorySnapshot();

void PowerArmor_init_InteriorSoundCategorySnapshot()
{
    BGSDefaultObject_ctor(PowerArmor_InteriorSoundCategorySnapshot, "PowerArmorInteriorSoundCategorySnapshot_DO", 0x98, "Sound category snapshot applied when in 1st person in power armor");
    atexit_f(PowerArmor_destroy_InteriorSoundCategorySnapshot);
}
}   // namespace f4m_1429b34a0

// @f4 0x1429b34d0
// PowerArmor::`dynamic initializer for 'PipboyLightOverrideDO_SC''   powerarmor_shared.cpp:61
namespace f4m_1429b34e0 {
extern unsigned char PowerArmor_PipboyLightOverrideDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PipboyLightOverrideDO_SC();

void PowerArmor_init_PipboyLightOverrideDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PipboyLightOverrideDO_SC, "PipboyLightOverride_DO", 0x22, "Light used instead of the pipboy light if the PipboyLightOverrideKeyword is present. Used for power armor helmet light");
    atexit_f(PowerArmor_destroy_PipboyLightOverrideDO_SC);
}
}   // namespace f4m_1429b34e0

// @f4 0x1429b3510
// PowerArmor::`dynamic initializer for 'PipboyLightOverrideKeywordDO_SC''   powerarmor_shared.cpp:33
namespace f4m_1429b3520 {
extern unsigned char PowerArmor_PipboyLightOverrideKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PipboyLightOverrideKeywordDO_SC();

void PowerArmor_init_PipboyLightOverrideKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PipboyLightOverrideKeywordDO_SC, "PipboyLightOverrideKeyword_DO", 4, "Keyword that if present on an actor specifies the actor uses the pipboy override light");
    atexit_f(PowerArmor_destroy_PipboyLightOverrideKeywordDO_SC);
}
}   // namespace f4m_1429b3520

// @f4 0x1429b3550
// PowerArmor::`dynamic initializer for 'PowerArmorLinkedFurnitureKeywordDO_SC''   powerarmor_shared.cpp:30
namespace f4m_1429b3560 {
extern unsigned char PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PowerArmorLinkedFurnitureKeywordDO_SC();

void PowerArmor_init_PowerArmorLinkedFurnitureKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC, "PowerArmorLinkedFurnitureKeyword_DO", 4, "Keyword that marks the link from an actor to the power armor furniture they are using or will use");
    atexit_f(PowerArmor_destroy_PowerArmorLinkedFurnitureKeywordDO_SC);
}
}   // namespace f4m_1429b3560

// @f4 0x1429b3590
// PowerArmor::`dynamic initializer for 'PowerArmorRaceDO_SC''   powerarmor_shared.cpp:52
namespace f4m_1429b35a0 {
extern unsigned char PowerArmor_PowerArmorRaceDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PowerArmorRaceDO_SC();

void PowerArmor_init_PowerArmorRaceDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerArmorRaceDO_SC, "PowerArmorRace_DO", 0x11, "Race used for visuals for actors when they are in power armor");
    atexit_f(PowerArmor_destroy_PowerArmorRaceDO_SC);
}
}   // namespace f4m_1429b35a0

// @f4 0x1429b35d0
// PowerArmor::`dynamic initializer for 'PowerDownSoundDO_SC''   powerarmor_shared.cpp:43
namespace f4m_1429b35e0 {
extern unsigned char PowerArmor_PowerDownSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PowerDownSoundDO_SC();

void PowerArmor_init_PowerDownSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerDownSoundDO_SC, "PowerArmorPowerDownSound_DO", 0x84, "Sound played after the core has ejected as the armor begins to grind to a halt");
    atexit_f(PowerArmor_destroy_PowerDownSoundDO_SC);
}
}   // namespace f4m_1429b35e0

// @f4 0x1429b3610
// PowerArmor::`dynamic initializer for 'PreventArmorDamage_SC''   powerarmor_shared.cpp:37
namespace f4m_1429b3620 {
extern unsigned char PowerArmor_PreventArmorDamage_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PreventArmorDamage_SC();

void PowerArmor_init_PreventArmorDamage_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventArmorDamage_SC, "PowerArmorPreventArmorDamageKeyword_DO", 4, "If this keyword is present on an actor, power armor they wear will never take damage");
    atexit_f(PowerArmor_destroy_PreventArmorDamage_SC);
}
}   // namespace f4m_1429b3620

// @f4 0x1429b3650
// PowerArmor::`dynamic initializer for 'PreventCoreStealingKeywordDO_SC''   powerarmor_shared.cpp:36
namespace f4m_1429b3660 {
extern unsigned char PowerArmor_PreventCoreStealingKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PreventCoreStealingKeywordDO_SC();

void PowerArmor_init_PreventCoreStealingKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventCoreStealingKeywordDO_SC, "PowerArmorPreventCoreStealingKeyword_DO", 4, "If this keyword is present on an actor's armor the player will be unable to steal their fusion core");
    atexit_f(PowerArmor_destroy_PreventCoreStealingKeywordDO_SC);
}
}   // namespace f4m_1429b3660

// @f4 0x1429b3690
// PowerArmor::`dynamic initializer for 'PreventExitTriggerKeywordDO_SC''   powerarmor_shared.cpp:38
namespace f4m_1429b36a0 {
extern unsigned char PowerArmor_PreventExitTriggerKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerArmor_destroy_PreventExitTriggerKeywordDO_SC();

void PowerArmor_init_PreventExitTriggerKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventExitTriggerKeywordDO_SC, "PowerArmorPreventExitTriggerKeyword_DO", 4, "If this keyword is present on a trigger, nobody will be able to exit power armor inside the trigger");
    atexit_f(PowerArmor_destroy_PreventExitTriggerKeywordDO_SC);
}
}   // namespace f4m_1429b36a0

// @f4 0x1429b36d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429b36e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429b36e0

// @f4 0x1429b36f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429b3700 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429b3700

// @f4 0x1429b3710
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429b3720 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429b3720

// @f4 0x142b5b000
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b5b010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b5b010

// @f4 0x142b5b010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b5b020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b5b020

// @f4 0x142b5b020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b5b030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b5b030

// @f4 0x142b5b030
// PowerArmor::`dynamic atexit destructor for 'ArmorKeywordDO_SC''
namespace f4m_142b5b040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_ArmorKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_ArmorKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_ArmorKeywordDO_SC); }
}   // namespace f4m_142b5b040

// @f4 0x142b5b040
// PowerArmor::`dynamic atexit destructor for 'BatteryAutoLoadSoundDO_SC''
namespace f4m_142b5b050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryAutoLoadSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryAutoLoadSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryAutoLoadSoundDO_SC); }
}   // namespace f4m_142b5b050

// @f4 0x142b5b050
// PowerArmor::`dynamic atexit destructor for 'BatteryCritcalSoundDO_SC''
namespace f4m_142b5b060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryCritcalSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryCritcalSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryCritcalSoundDO_SC); }
}   // namespace f4m_142b5b060

// @f4 0x142b5b060
// PowerArmor::`dynamic atexit destructor for 'BatteryDamageRateValueDO_SC''
namespace f4m_142b5b070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDamageRateValueDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryDamageRateValueDO_SC_2() { BGSDefaultObject_dtor(&PowerArmor_BatteryDamageRateValueDO_SC); }
}   // namespace f4m_142b5b070

// @f4 0x142b5b070
// PowerArmor::`dynamic atexit destructor for 'BatteryDepletedSoundDO_SC''
namespace f4m_142b5b080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDepletedSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryDepletedSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryDepletedSoundDO_SC); }
}   // namespace f4m_142b5b080

// @f4 0x142b5b080
// PowerArmor::`dynamic atexit destructor for 'BatteryDrainSoundDO_SC''
namespace f4m_142b5b090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDrainSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryDrainSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryDrainSoundDO_SC); }
}   // namespace f4m_142b5b090

// @f4 0x142b5b090
// PowerArmor::`dynamic atexit destructor for 'BatteryKeywordDO_SC''
namespace f4m_142b5b0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryKeywordDO_SC); }
}   // namespace f4m_142b5b0a0

// @f4 0x142b5b0a0
// PowerArmor::`dynamic atexit destructor for 'BatteryMaximumSoundDO_SC''
namespace f4m_142b5b0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryMaximumSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryMaximumSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryMaximumSoundDO_SC); }
}   // namespace f4m_142b5b0b0

// @f4 0x142b5b0b0
// PowerArmor::`dynamic atexit destructor for 'BatteryRechargeSoundDO_SC''
namespace f4m_142b5b0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryRechargeSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_BatteryRechargeSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryRechargeSoundDO_SC); }
}   // namespace f4m_142b5b0c0

// @f4 0x142b5b0c0
// PowerArmor::`dynamic atexit destructor for 'CombatStyleDO_SC''
namespace f4m_142b5b0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CombatStyleDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CombatStyleDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CombatStyleDO_SC); }
}   // namespace f4m_142b5b0d0

// @f4 0x142b5b0d0
// PowerArmor::`dynamic atexit destructor for 'CoreEjectCountdownSoundDO_SC''
namespace f4m_142b5b0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectCountdownSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CoreEjectCountdownSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectCountdownSoundDO_SC); }
}   // namespace f4m_142b5b0e0

// @f4 0x142b5b0e0
// PowerArmor::`dynamic atexit destructor for 'CoreEjectCountdownStartSoundDO_SC''
namespace f4m_142b5b0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectCountdownStartSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CoreEjectCountdownStartSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectCountdownStartSoundDO_SC); }
}   // namespace f4m_142b5b0f0

// @f4 0x142b5b0f0
// PowerArmor::`dynamic atexit destructor for 'CoreEjectSoundDO_SC''
namespace f4m_142b5b100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_CoreEjectSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectSoundDO_SC); }
}   // namespace f4m_142b5b100

// @f4 0x142b5b100
// PowerArmor::`dynamic atexit destructor for 'DefaultBatteryObject_SC''
namespace f4m_142b5b110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultBatteryObject_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_DefaultBatteryObject_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultBatteryObject_SC); }
}   // namespace f4m_142b5b110

// @f4 0x142b5b110
// PowerArmor::`dynamic atexit destructor for 'DefaultFrameDO_SC''
namespace f4m_142b5b120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultFrameDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_DefaultFrameDO_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultFrameDO_SC); }
}   // namespace f4m_142b5b120

// @f4 0x142b5b120
// PowerArmor::`dynamic atexit destructor for 'DefaultFrameFurnitureDO_SC''
namespace f4m_142b5b130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultFrameFurnitureDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_DefaultFrameFurnitureDO_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultFrameFurnitureDO_SC); }
}   // namespace f4m_142b5b130

// @f4 0x142b5b130
// PowerArmor::`dynamic atexit destructor for 'FrameKeywordDO_SC''
namespace f4m_142b5b140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FrameKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FrameKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FrameKeywordDO_SC); }
}   // namespace f4m_142b5b140

// @f4 0x142b5b140
// PowerArmor::`dynamic atexit destructor for 'FurnitureKeywordDO_SC''
namespace f4m_142b5b150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FurnitureKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FurnitureKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FurnitureKeywordDO_SC); }
}   // namespace f4m_142b5b150

// @f4 0x142b5b150
// PowerArmor::`dynamic atexit destructor for 'FusionCoreLaunchPerkDO_SC''
namespace f4m_142b5b160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FusionCoreLaunchPerkDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FusionCoreLaunchPerkDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FusionCoreLaunchPerkDO_SC); }
}   // namespace f4m_142b5b160

// @f4 0x142b5b160
// PowerArmor::`dynamic atexit destructor for 'FusionCoreLaunchWeaponDO_SC''
namespace f4m_142b5b170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FusionCoreLaunchWeaponDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_FusionCoreLaunchWeaponDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FusionCoreLaunchWeaponDO_SC); }
}   // namespace f4m_142b5b170

// @f4 0x142b5b170
// PowerArmor::`dynamic atexit destructor for 'InteriorHumSoundDO_SC''
namespace f4m_142b5b180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_InteriorHumSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_InteriorHumSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_InteriorHumSoundDO_SC); }
}   // namespace f4m_142b5b180

// @f4 0x142b5b180
// PowerArmor::`dynamic atexit destructor for 'InteriorSoundCategorySnapshot''
namespace f4m_142b5b190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_InteriorSoundCategorySnapshot;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_InteriorSoundCategorySnapshot() { BGSDefaultObject_dtor(&PowerArmor_InteriorSoundCategorySnapshot); }
}   // namespace f4m_142b5b190

// @f4 0x142b5b190
// PowerArmor::`dynamic atexit destructor for 'PipboyLightOverrideDO_SC''
namespace f4m_142b5b1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PipboyLightOverrideDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PipboyLightOverrideDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PipboyLightOverrideDO_SC); }
}   // namespace f4m_142b5b1a0

// @f4 0x142b5b1a0
// PowerArmor::`dynamic atexit destructor for 'PipboyLightOverrideKeywordDO_SC''
namespace f4m_142b5b1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PipboyLightOverrideKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PipboyLightOverrideKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PipboyLightOverrideKeywordDO_SC); }
}   // namespace f4m_142b5b1b0

// @f4 0x142b5b1b0
// PowerArmor::`dynamic atexit destructor for 'PowerArmorLinkedFurnitureKeywordDO_SC''
namespace f4m_142b5b1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PowerArmorLinkedFurnitureKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC); }
}   // namespace f4m_142b5b1c0

// @f4 0x142b5b1c0
// PowerArmor::`dynamic atexit destructor for 'PowerArmorRaceDO_SC''
namespace f4m_142b5b1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerArmorRaceDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PowerArmorRaceDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerArmorRaceDO_SC); }
}   // namespace f4m_142b5b1d0

// @f4 0x142b5b1d0
// PowerArmor::`dynamic atexit destructor for 'PowerDownSoundDO_SC''
namespace f4m_142b5b1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerDownSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PowerDownSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerDownSoundDO_SC); }
}   // namespace f4m_142b5b1e0

// @f4 0x142b5b1e0
// PowerArmor::`dynamic atexit destructor for 'PreventArmorDamage_SC''
namespace f4m_142b5b1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventArmorDamage_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PreventArmorDamage_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventArmorDamage_SC); }
}   // namespace f4m_142b5b1f0

// @f4 0x142b5b1f0
// PowerArmor::`dynamic atexit destructor for 'PreventCoreStealingKeywordDO_SC''
namespace f4m_142b5b200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventCoreStealingKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PreventCoreStealingKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventCoreStealingKeywordDO_SC); }
}   // namespace f4m_142b5b200

// @f4 0x142b5b200
// PowerArmor::`dynamic atexit destructor for 'PreventExitTriggerKeywordDO_SC''
namespace f4m_142b5b210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventExitTriggerKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void PowerArmor_destroy_PreventExitTriggerKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventExitTriggerKeywordDO_SC); }
}   // namespace f4m_142b5b210

// @f4 0x142b5b210
// PowerArmor::`dynamic atexit destructor for 'fWorkbenchMaxPowerArmorDistance''
namespace f4m_142b5b220 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting PowerArmor_fWorkbenchMaxPowerArmorDistance;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void PowerArmor_destroy_fWorkbenchMaxPowerArmorDistance()
{
    PowerArmor_fWorkbenchMaxPowerArmorDistance.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&PowerArmor_fWorkbenchMaxPowerArmorDistance);
    Setting_dtor(&PowerArmor_fWorkbenchMaxPowerArmorDistance);
}
}   // namespace f4m_142b5b220
