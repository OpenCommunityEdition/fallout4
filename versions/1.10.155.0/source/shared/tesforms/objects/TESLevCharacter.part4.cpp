#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"

// @f4 0x14031b690
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14031b6a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14031b6a0

// @f4 0x14031b7c0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14031b7d0 {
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
}   // namespace f4m_14031b7d0

// @f4 0x14031b820
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14031b830 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14031b830;

class Checker_14031b830 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14031b830* a_item);  // 20
};

struct Callback_14031b830 {
    bool*              result;   // 00
    Checker_14031b830* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_14031b830* a_item);
};

uint32_t Callback_14031b830::lambda_8070c6ed_op_call(void* a_key, Item_14031b830* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14031b830

// @f4 0x1429c3e70
// `dynamic initializer for 'TESLevCharacter::iLevCharLevelDifferenceMax''   teslevcharacter.cpp:41
namespace f4m_1429c3e80 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESLevCharacter_iLevCharLevelDifferenceMax[];
void SettingT_InitCollection();
void destroy_iLevCharLevelDifferenceMax();
int atexit_f(void (*callback)());

// src: string iLevCharLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevCharLevelDifferenceMax() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESLevCharacter_iLevCharLevelDifferenceMax);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLevCharLevelDifferenceMax);
}
}   // namespace f4m_1429c3e80

// @f4 0x142b64150
// `dynamic atexit destructor for 'TESLevCharacter::iLevCharLevelDifferenceMax''
namespace f4m_142b64160 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLevCharLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESLevCharacter_iLevCharLevelDifferenceMax;

void SettingDestructor_iLevCharLevelDifferenceMax()
{
    TESLevCharacter_iLevCharLevelDifferenceMax = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESLevCharacter_iLevCharLevelDifferenceMax);

    Setting_dtor(&TESLevCharacter_iLevCharLevelDifferenceMax);
}
}   // namespace f4m_142b64160
