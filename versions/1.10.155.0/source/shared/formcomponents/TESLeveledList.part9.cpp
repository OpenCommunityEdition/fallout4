#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14015b220
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14015b230 {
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
}   // namespace f4m_14015b230

// @f4 0x14015b280
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14015b290 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14015b290

// @f4 0x1429ac270
// `anonymous namespace'::`dynamic initializer for 'bShowLLRandomRolls''   tesleveledlist.cpp:53
namespace f4m_1429ac280 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1436d7a30;   // INISetting "bShowLLRandomRolls:Debug"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bShowLLRandomRolls();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowLLRandomRolls:Debug": registers it with the INISettingCollection.
// src: STRING "bShowLLRandomRolls:Debug" (the key of the setting at DAT_1436d7a30)
void InitINISetting_bShowLLRandomRolls_Debug()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436d7a30);
    etMemContextS = uiSaved;
    atexit_f(destroy_bShowLLRandomRolls);
}
}   // namespace f4m_1429ac280

// @f4 0x142b57e30
// `anonymous namespace'::`dynamic atexit destructor for 'bShowLLRandomRolls''
namespace f4m_142b57e40 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bShowLLRandomRolls:Debug".
extern SettingT<INISettingCollection> DAT_1436d7a30;

// Exit-time destructor of the INI setting "bShowLLRandomRolls:Debug".  src: STRING "bShowLLRandomRolls:Debug" (the setting's key)
void DestroyINISetting_bShowLLRandomRolls_Debug()
{
    DAT_1436d7a30.~SettingT();
}
}   // namespace f4m_142b57e40
