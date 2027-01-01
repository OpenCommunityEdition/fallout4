#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14031c620
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::<lambda_b4f61d57904c0ffecd01dc78c216c0cd>   setting.h:704
namespace f4m_14031c630 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14031c630

// @f4 0x14031c640
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14031c650 {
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
}   // namespace f4m_14031c650

// @f4 0x14031c6a0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14031c6b0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14031c6b0;

class Checker_14031c6b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14031c6b0* a_item);  // 20
};

struct Callback_14031c6b0 {
    bool*              result;   // 00
    Checker_14031c6b0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_14031c6b0* a_item);
};

uint32_t Callback_14031c6b0::lambda_8070c6ed_op_call(void* a_key, Item_14031c6b0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14031c6b0

// @f4 0x1429c3fb0
// `dynamic initializer for 'TESLevItem::iLevItemLevelDifferenceMax''   teslevitem.cpp:28
namespace f4m_1429c3fc0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESLevItem_iLevItemLevelDifferenceMax[];
void SettingT_InitCollection();
void destroy_iLevItemLevelDifferenceMax();
int atexit_f(void (*callback)());

// src: string iLevItemLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevItemLevelDifferenceMax() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESLevItem_iLevItemLevelDifferenceMax);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLevItemLevelDifferenceMax);
}
}   // namespace f4m_1429c3fc0

// @f4 0x142b641c0
// `dynamic atexit destructor for 'TESLevItem::iLevItemLevelDifferenceMax''
namespace f4m_142b641d0 {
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

// src: STRING "iLevItemLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESLevItem_iLevItemLevelDifferenceMax;

void SettingDestructor_iLevItemLevelDifferenceMax()
{
    TESLevItem_iLevItemLevelDifferenceMax = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESLevItem_iLevItemLevelDifferenceMax);

    Setting_dtor(&TESLevItem_iLevItemLevelDifferenceMax);
}
}   // namespace f4m_142b641d0
