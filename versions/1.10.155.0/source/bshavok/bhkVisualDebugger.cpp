#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dc92a0
// bhkVisualDebugger::KillSDM   bhkvisualdebugger.cpp:707
namespace f4m_141dc92b0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_KillSDM()
{
}
}   // namespace f4m_141dc92b0

// @f4 0x141dc92b0
// bhkVisualDebugger::AddWorld   bhkvisualdebugger.cpp:732
namespace f4m_141dc92c0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddWorld()
{
}
}   // namespace f4m_141dc92c0

// @f4 0x141dc92c0
// bhkVisualDebugger::RemoveWorld   bhkvisualdebugger.cpp:748
namespace f4m_141dc92d0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveWorld()
{
}
}   // namespace f4m_141dc92d0

// @f4 0x141dc92d0
// bhkVisualDebugger::Step   bhkvisualdebugger.cpp:762
namespace f4m_141dc92e0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_Step()
{
}
}   // namespace f4m_141dc92e0

// @f4 0x141dc92e0
// bhkVisualDebugger::SetObjectColor   bhkvisualdebugger.cpp:932
namespace f4m_141dc92f0 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void bhkVisualDebugger_SetObjectColor()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_141dc92f0

// @f4 0x141dc9310
// bhkVisualDebugger::UpdateCamera   bhkvisualdebugger.cpp:953
namespace f4m_141dc9320 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateCamera()
{
}
}   // namespace f4m_141dc9320

// @f4 0x141dc9320
// bhkVisualDebugger::CaptureMovie   bhkvisualdebugger.cpp:972
namespace f4m_141dc9330 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_CaptureMovie()
{
}
}   // namespace f4m_141dc9330

// @f4 0x141dc9330
// bhkVisualDebugger::EndCurrentCapture   bhkvisualdebugger.cpp:995
namespace f4m_141dc9340 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_EndCurrentCapture()
{
}
}   // namespace f4m_141dc9340

// @f4 0x141dc9340
// bhkVisualDebugger::SetPortNumber   bhkvisualdebugger.cpp:629
namespace f4m_141dc9350 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_SetPortNumber()
{
}
}   // namespace f4m_141dc9350

// @f4 0x141dc9350
// bhkVisualDebugger::QPortNumber   bhkvisualdebugger.cpp:638
namespace f4m_141dc9360 {
// Always returns -1.
int32_t bhkVisualDebugger_QPortNumber()
{
    return -1;
}
}   // namespace f4m_141dc9360

// @f4 0x141dc9360
// bhkVisualDebugger::SetColorQuery   bhkvisualdebugger.cpp:726
namespace f4m_141dc9370 {
extern void* DAT_146565420;

void bhkVisualDebugger_SetColorQuery(void* rcx)
{
    DAT_146565420 = rcx;
}
}   // namespace f4m_141dc9370

// @f4 0x141dc9370
// bhkVisualDebugger::QIsActive   bhkvisualdebugger.cpp:647
namespace f4m_141dc9380 {
// Always false (a trivial override).
bool bhkVisualDebugger_QIsActive()
{
    return false;
}
}   // namespace f4m_141dc9380

// @f4 0x141dc9380
// bhkVisualDebugger::QShowDisabledAsserts   bhkvisualdebugger.cpp:656
namespace f4m_141dc9390 {
// Always false (a trivial override).
bool bhkVisualDebugger_QShowDisabledAsserts()
{
    return false;
}
}   // namespace f4m_141dc9390

// @f4 0x141dc9390
// bhkVisualDebugger::DrawFootIKGeometry   bhkvisualdebugger.cpp:1007
namespace f4m_141dc93a0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_DrawFootIKGeometry()
{
}
}   // namespace f4m_141dc93a0

// @f4 0x141dc93a0
// bhkVisualDebugger::SetDebugDisplayNode   bhkvisualdebugger.cpp:1047
namespace f4m_141dc93b0 {
void bhkVisualDebugger_SetDebugDisplayNode()
{
}
}   // namespace f4m_141dc93b0

// @f4 0x141dc93b0
// bhkVisualDebugger::UpdateDebugDisplay   bhkvisualdebugger.cpp:1088
namespace f4m_141dc93c0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateDebugDisplay()
{
}
}   // namespace f4m_141dc93c0

// @f4 0x141dc93c0
// bhkVisualDebugger::RefreshBody   bhkvisualdebugger.cpp:1108
namespace f4m_141dc93d0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RefreshBody()
{
}
}   // namespace f4m_141dc93d0

// @f4 0x141dc93d0
// bhkVisualDebugger::ToggleLocalProcess   bhkvisualdebugger.cpp:1133
namespace f4m_141dc93e0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_ToggleLocalProcess()
{
}
}   // namespace f4m_141dc93e0

// @f4 0x141dc93e0
// bhkVisualDebugger::AddThread   bhkvisualdebugger.cpp:902
namespace f4m_141dc93f0 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddThread()
{
}
}   // namespace f4m_141dc93f0

// @f4 0x141dc93f0
// bhkVisualDebugger::RemoveThread   bhkvisualdebugger.cpp:918
namespace f4m_141dc9400 {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveThread()
{
}
}   // namespace f4m_141dc9400

// @f4 0x141dc9400
// `anonymous namespace'::UpdateDebugColor   bhkvisualdebugger.cpp:145
namespace f4m_141dc9410 {
// Does nothing (an empty override or callback).
void UpdateDebugColor_f()
{
}
}   // namespace f4m_141dc9410

// @f4 0x141dc9760
// `anonymous namespace'::GetLocalShapeViewer   bhkvisualdebugger.cpp:219
namespace f4m_141dc9770 {
class Node_141dc9770
{
public:
    virtual void Dummy();
    virtual int GetId();
};

struct Result_141dc9770
{
    char pad[0x10];
    Node_141dc9770 node;
};

extern Node_141dc9770** DAT_1438551e0;
extern int DAT_1438551e8;
extern void* hkSingleton_s_instance;

int hkProcessFactory_getProcessId(void* table, const char* name);

extern const char DAT_142e44018[];  // "NP Shapes (All)"
extern const char DAT_142dd1b60[];  // "NP Shapes"

inline bool HasShapeId_141dc9770(int i, const char* name)
{
    Node_141dc9770* node = DAT_1438551e0[i];
    int id = hkProcessFactory_getProcessId(hkSingleton_s_instance, name);
    return node->GetId() == id;
}

Result_141dc9770* GetLocalShapeViewer_f()
{
    Result_141dc9770* result = 0;
    int i = 0;
    do
    {
        if (i >= DAT_1438551e8)
            break;
        if (HasShapeId_141dc9770(i, DAT_142e44018) || HasShapeId_141dc9770(i, DAT_142dd1b60))
        {
            Node_141dc9770* n = DAT_1438551e0[i];
            result = n ? (Result_141dc9770*)((char*)n - 0x10) : 0;
        }
        ++i;
    } while (!result);
    return result;
}
}   // namespace f4m_141dc9770

// @f4 0x141dc9840
// <lambda_c91468132bc73de1078835e19681cd75>::operator()   bhkvisualdebugger.cpp:245
namespace f4m_141dc9850 {
struct Target_141dc9850 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Apply(void* value, bool flag);
};

// Applies the value the second holder points to on the target the first holder points to (its virtual function 58,
// flag set); returns 1.
uint32_t lambda_c9146813_op_call(Target_141dc9850** target, void** value)
{
    (*target)->Apply(*value, true);
    return 1;
}
}   // namespace f4m_141dc9850

// @f4 0x142af8c80
// `anonymous namespace'::`dynamic initializer for 'ColorLock''   bhkvisualdebugger.cpp:84
namespace f4m_142af8c90 {
extern int DAT_146565444;

void init_ColorLock()
{
    DAT_146565444 = 0;
}
}   // namespace f4m_142af8c90

// @f4 0x142af8c90
// `anonymous namespace'::`dynamic initializer for 'LocalProcessA''   bhkvisualdebugger.cpp:75
namespace f4m_142af8ca0 {
void destroy_LocalProcessA();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LocalProcessA()
{
    atexit_f(destroy_LocalProcessA);
}
}   // namespace f4m_142af8ca0

// @f4 0x142af8ca0
// `anonymous namespace'::`dynamic initializer for 'WorldLock''   bhkvisualdebugger.cpp:87
namespace f4m_142af8cb0 {
extern int DAT_14656544c;

void init_WorldLock()
{
    DAT_14656544c = 0;
}
}   // namespace f4m_142af8cb0

// @f4 0x142af8cb0
// `dynamic initializer for 'bhavokDebugS''   bhkvisualdebugger.cpp:621
namespace f4m_142af8cc0 {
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
extern Setting bhavokDebugS_f;   // INISetting "bHavokDebug:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bhavokDebugS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHavokDebug:HAVOK": registers it with the INISettingCollection.
// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS_f)
void InitINISetting_bHavokDebug_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bhavokDebugS_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bhavokDebugS);
}
}   // namespace f4m_142af8cc0

// @f4 0x142af8d10
// `anonymous namespace'::`dynamic initializer for 'bregisterAllVDBViewersS''   bhkvisualdebugger.cpp:78
namespace f4m_142af8d20 {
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
extern Setting DAT_1438551f0;   // INISetting "bRegisterAllVDBViewers:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bregisterAllVDBViewersS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegisterAllVDBViewers:HAVOK": registers it with the INISettingCollection.
// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at DAT_1438551f0)
void InitINISetting_bRegisterAllVDBViewers_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438551f0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bregisterAllVDBViewersS);
}
}   // namespace f4m_142af8d20

// @f4 0x142af8d70
// `dynamic initializer for 'bshowDisabledAsserts''   bhkvisualdebugger.cpp:622
namespace f4m_142af8d80 {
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
extern Setting bshowDisabledAsserts_f;   // INISetting "bshowDisabledAsserts:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bshowDisabledAsserts();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bshowDisabledAsserts:HAVOK": registers it with the INISettingCollection.
// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts_f)
void InitINISetting_bshowDisabledAsserts_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bshowDisabledAsserts_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bshowDisabledAsserts);
}
}   // namespace f4m_142af8d80

// @f4 0x142af8dd0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af8de0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af8de0

// @f4 0x142af8df0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af8e00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146565464;
extern float DAT_146565468;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146565464 = fBS2HkScaleSC_f;
	DAT_146565468 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af8e00

// @f4 0x142af8e20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142af8e30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146565454;
extern float DAT_146565458;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146565454 = fHk2BSScaleSC;
	DAT_146565458 = fHk2BSScaleSC;
}
}   // namespace f4m_142af8e30

// @f4 0x142c00750
// `anonymous namespace'::`dynamic atexit destructor for 'LocalProcessA''
namespace f4m_142c00760 {
// Stand-in (Q5 flagged until include/ has the class).
class Obj142c00760 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*, uint32_t);
};

extern Obj142c00760 hkContainerHeapAllocator_s_alloc;
extern void* DAT_1438551e0;
extern uint32_t DAT_1438551e8;
extern uint32_t DAT_1438551ec;

void destroy_LocalProcessA()
{
    uint32_t v = DAT_1438551ec;
    DAT_1438551e8 = 0;
    if ((int)v >= 0) {
        Obj142c00760* gp = &hkContainerHeapAllocator_s_alloc;
        gp->Slot4(DAT_1438551e0, (v & 0x3fffffff) * 8);
    }
    DAT_1438551e0 = 0;
    DAT_1438551ec = 0x80000000u;
}
}   // namespace f4m_142c00760

// @f4 0x142c007b0
// `dynamic atexit destructor for 'bhavokDebugS''
namespace f4m_142c007c0 {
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
extern void* bhavokDebugS_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS_f)
void DestroyINISetting_bHavokDebug_HAVOK()
{
	bhavokDebugS_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhavokDebugS_f));
	Setting_dtor(&bhavokDebugS_f);
}
}   // namespace f4m_142c007c0

// @f4 0x142c007f0
// `anonymous namespace'::`dynamic atexit destructor for 'bregisterAllVDBViewersS''
namespace f4m_142c00800 {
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
extern void* DAT_1438551f0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at DAT_1438551f0)
void DestroyINISetting_bRegisterAllVDBViewers_HAVOK()
{
	DAT_1438551f0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438551f0));
	Setting_dtor(&DAT_1438551f0);
}
}   // namespace f4m_142c00800

// @f4 0x142c00830
// `dynamic atexit destructor for 'bshowDisabledAsserts''
namespace f4m_142c00840 {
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
extern void* bshowDisabledAsserts_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts_f)
void DestroyINISetting_bshowDisabledAsserts_HAVOK()
{
	bshowDisabledAsserts_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bshowDisabledAsserts_f));
	Setting_dtor(&bshowDisabledAsserts_f);
}
}   // namespace f4m_142c00840
