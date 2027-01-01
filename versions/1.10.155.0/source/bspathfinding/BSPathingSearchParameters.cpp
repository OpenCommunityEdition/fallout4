#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x142562410
// BSPathingSearchParameters::BSPathingSearchParameters   bspathingsearchparameters.cpp:39
namespace f4m_142562420 {
// The two floats and the word below come from shared game data; the trailing
// word is a fixed discriminator value of eight.
extern float DAT_1438ad448;
extern float DAT_1438ad460;
extern uint16_t DAT_1438ad430;

struct InitRecord {
    float first;
    float second;
    uint16_t tag;
    uint16_t discriminator;
};

InitRecord* BSPathingSearchParameters_ctor(InitRecord* record) {
    record->first = DAT_1438ad448;
    record->second = DAT_1438ad460;
    record->tag = DAT_1438ad430;
    record->discriminator = 8;
    return record;
}
}   // namespace f4m_142562420

// @f4 0x142562450
// BSPathingSearchParameters::Write   bspathingsearchparameters.cpp:45
namespace f4m_142562460 {
struct Cls_142562460 {
    float f00;
    float f04;
    uint16_t u08;
    uint16_t u0a;
};

extern "C" void BSPathingSearchParameters_Write(Cls_142562460* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn8)(void*, float);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f00);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f04);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn30)(void*, uint16_t);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u08);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u0a);
}
}   // namespace f4m_142562460

// @f4 0x1425624b0
// BSPathingSearchParameters::Read   bspathingsearchparameters.cpp:56
namespace f4m_1425624c0 {
struct Cls_1425624c0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void BSPathingSearchParameters_Read(Cls_1425624c0* self, void* reader)
{
    void** vtable = *reinterpret_cast<void***>(reader);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    reinterpret_cast<Fn8>(vtable[1])(reader, self);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtable[1])(reader, &self->unk04);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk08);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk0a);
}
}   // namespace f4m_1425624c0

// @f4 0x142b404e0
// `anonymous namespace'::`dynamic initializer for 'iDefaultRetryCountC''   bspathingsearchparameters.cpp:23
namespace f4m_142b404f0 {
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
extern Setting DAT_1438ad428;   // INISetting "iDefaultRetryCount:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iDefaultRetryCountC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iDefaultRetryCount:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at DAT_1438ad428)
void InitINISetting_iDefaultRetryCount_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438ad428);
    etMemContextS = uiSaved;
    atexit_f(destroy_iDefaultRetryCountC);
}
}   // namespace f4m_142b404f0

// @f4 0x142c03ff0
// `anonymous namespace'::`dynamic atexit destructor for 'fDefaultPreferredFactorC''
namespace f4m_142c04000 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438ad440;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultPreferredFactor:Pathfinding" (the key of the setting at DAT_1438ad440)
void DestroyINISetting_fDefaultPreferredFactor_Pathfinding()
{
	DAT_1438ad440 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ad440));
	Setting_dtor(&DAT_1438ad440);
}
}   // namespace f4m_142c04000

// @f4 0x142c04070
// `anonymous namespace'::`dynamic atexit destructor for 'iDefaultRetryCountC''
namespace f4m_142c04080 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438ad428;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at DAT_1438ad428)
void DestroyINISetting_iDefaultRetryCount_Pathfinding()
{
	DAT_1438ad428 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ad428));
	Setting_dtor(&DAT_1438ad428);
}
}   // namespace f4m_142c04080
