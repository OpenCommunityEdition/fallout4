#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140161e70
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140161e80 {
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
}   // namespace f4m_140161e80

// @f4 0x140161ed0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140161ee0 {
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
}   // namespace f4m_140161ee0

// @f4 0x1429acaf0
// `anonymous namespace'::`dynamic initializer for 'iFloraEmptyAlpha''   tesproduceform.cpp:38
namespace f4m_1429acb00 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436d7ad0[];
void SettingT_InitCollection();
void destroy_iFloraEmptyAlpha();
int atexit_f(void (*callback)());

// src: string iFloraEmptyAlpha; registers the game setting and its exit handler.
int RegisterIFloraEmptyAlpha() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436d7ad0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iFloraEmptyAlpha);
}
}   // namespace f4m_1429acb00

// @f4 0x1429acb50
// `anonymous namespace'::`dynamic initializer for 'iFloraFullAlpha''   tesproduceform.cpp:39
namespace f4m_1429acb60 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436d7ae8[];
void SettingT_InitCollection();
void destroy_iFloraFullAlpha();
int atexit_f(void (*callback)());

// src: string iFloraFullAlpha; registers the game setting and its exit handler.
int RegisterIFloraFullAlpha() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436d7ae8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iFloraFullAlpha);
}
}   // namespace f4m_1429acb60

// @f4 0x142b58360
// `anonymous namespace'::`dynamic atexit destructor for 'iFloraEmptyAlpha''
namespace f4m_142b58370 {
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

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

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

// The game setting "iFloraEmptyAlpha".
extern SettingT<GameSettingCollection> DAT_1436d7ad0;

// Exit-time destructor of the game setting "iFloraEmptyAlpha".  src: STRING "iFloraEmptyAlpha" (the setting's key)
void DestroyGameSetting_iFloraEmptyAlpha()
{
    DAT_1436d7ad0.~SettingT();
}
}   // namespace f4m_142b58370

// @f4 0x142b583a0
// `anonymous namespace'::`dynamic atexit destructor for 'iFloraFullAlpha''
namespace f4m_142b583b0 {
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

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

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

// The game setting "iFloraFullAlpha".
extern SettingT<GameSettingCollection> DAT_1436d7ae8;

// Exit-time destructor of the game setting "iFloraFullAlpha".  src: STRING "iFloraFullAlpha" (the setting's key)
void DestroyGameSetting_iFloraFullAlpha()
{
    DAT_1436d7ae8.~SettingT();
}
}   // namespace f4m_142b583b0
