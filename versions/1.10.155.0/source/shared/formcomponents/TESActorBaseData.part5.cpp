#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include <stdlib.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140147df0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140147e00 {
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
}   // namespace f4m_140147e00

// @f4 0x140147e50
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140147e60 {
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
}   // namespace f4m_140147e60

// @f4 0x1429ab2d0
// `dynamic initializer for 'TESActorBaseData::fAlignEvilMaxKarma''   tesactorbasedata.cpp:90
namespace f4m_1429ab2e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignEvilMaxKarma;
void DestroyGameSetting_fAlignEvilMaxKarma();
int atexit_f(void (*apFunc)());

// src: STRING "fAlignEvilMaxKarma"
void InitGameSetting_fAlignEvilMaxKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignEvilMaxKarma, -250.0f);
    atexit_f(DestroyGameSetting_fAlignEvilMaxKarma);
}
}   // namespace f4m_1429ab2e0

// @f4 0x1429ab3b0
// `dynamic initializer for 'TESActorBaseData::fAlignVeryEvilMaxKarma''   tesactorbasedata.cpp:92
namespace f4m_1429ab3c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignVeryEvilMaxKarma;
void DestroyGameSetting_fAlignVeryEvilMaxKarma();
int atexit_f(void (*apFunc)());

// src: STRING "fAlignVeryEvilMaxKarma"
void InitGameSetting_fAlignVeryEvilMaxKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignVeryEvilMaxKarma, -750.0f);
    atexit_f(DestroyGameSetting_fAlignVeryEvilMaxKarma);
}
}   // namespace f4m_1429ab3c0

// @f4 0x1429ab420
// `dynamic initializer for 'TESActorBaseData::fAlignVeryGoodMinKarma''   tesactorbasedata.cpp:93
namespace f4m_1429ab430 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignVeryGoodMinKarma;
void DestroyGameSetting_fAlignVeryGoodMinKarma();
int atexit_f(void (*apFunc)());

// src: STRING "fAlignVeryGoodMinKarma"
void InitGameSetting_fAlignVeryGoodMinKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignVeryGoodMinKarma, 750.0f);
    atexit_f(DestroyGameSetting_fAlignVeryGoodMinKarma);
}
}   // namespace f4m_1429ab430

// @f4 0x1429ab490
// `dynamic initializer for 'TESActorBaseData::iBaseDisposition''   tesactorbasedata.cpp:88
namespace f4m_1429ab4a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESActorBaseData_iBaseDisposition[];
void SettingT_InitCollection();
void destroy_iBaseDisposition();
int atexit_f(void (*callback)());

// src: string iBaseDisposition; registers the game setting and its exit handler.
int RegisterIBaseDisposition() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESActorBaseData_iBaseDisposition);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iBaseDisposition);
}
}   // namespace f4m_1429ab4a0

// @f4 0x142b57620
// `dynamic atexit destructor for 'TESActorBaseData::fAlignEvilMaxKarma''
namespace f4m_142b57630 {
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

// The game setting "fAlignEvilMaxKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignEvilMaxKarma;

// Exit-time destructor of the game setting "fAlignEvilMaxKarma".  src: STRING "fAlignEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignEvilMaxKarma()
{
    TESActorBaseData_fAlignEvilMaxKarma.~SettingT();
}
}   // namespace f4m_142b57630

// @f4 0x142b57660
// `dynamic atexit destructor for 'TESActorBaseData::fAlignGoodMinKarma''
namespace f4m_142b57670 {
class GameSettingCollection {};

template <class T>
struct SettingT {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
};

struct SettingRegistrar {
    virtual void slot0();
    virtual void slot1();
    virtual void registerSetting(SettingT<GameSettingCollection>*);
};

extern SettingT<GameSettingCollection> TESActorBaseData_fAlignGoodMinKarma;
extern SettingRegistrar* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(SettingT<GameSettingCollection>*);

void destroy_fAlignGoodMinKarma()
{
    TESActorBaseData_fAlignGoodMinKarma.SettingT<GameSettingCollection>::SettingT();
    SettingT_InitCollection();
    SettingT_pCollection->registerSetting(&TESActorBaseData_fAlignGoodMinKarma);
    Setting_dtor(&TESActorBaseData_fAlignGoodMinKarma);
}
}   // namespace f4m_142b57670

// @f4 0x142b576a0
// `dynamic atexit destructor for 'TESActorBaseData::fAlignVeryEvilMaxKarma''
namespace f4m_142b576b0 {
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

// The game setting "fAlignVeryEvilMaxKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignVeryEvilMaxKarma;

// Exit-time destructor of the game setting "fAlignVeryEvilMaxKarma".  src: STRING "fAlignVeryEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryEvilMaxKarma()
{
    TESActorBaseData_fAlignVeryEvilMaxKarma.~SettingT();
}
}   // namespace f4m_142b576b0

// @f4 0x142b576e0
// `dynamic atexit destructor for 'TESActorBaseData::fAlignVeryGoodMinKarma''
namespace f4m_142b576f0 {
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

// The game setting "fAlignVeryGoodMinKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignVeryGoodMinKarma;

// Exit-time destructor of the game setting "fAlignVeryGoodMinKarma".  src: STRING "fAlignVeryGoodMinKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryGoodMinKarma()
{
    TESActorBaseData_fAlignVeryGoodMinKarma.~SettingT();
}
}   // namespace f4m_142b576f0

// @f4 0x142b57720
// `dynamic atexit destructor for 'TESActorBaseData::iBaseDisposition''
namespace f4m_142b57730 {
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

// The game setting "iBaseDisposition".
extern SettingT<GameSettingCollection> TESActorBaseData_iBaseDisposition;

// Exit-time destructor of the game setting "iBaseDisposition".  src: STRING "iBaseDisposition" (the setting's key)
void DestroyGameSetting_iBaseDisposition()
{
    TESActorBaseData_iBaseDisposition.~SettingT();
}
}   // namespace f4m_142b57730
