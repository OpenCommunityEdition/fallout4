#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x142aa03e0
// `dynamic initializer for 'bPauseOnAltTab''   main.cpp:1432
namespace f4m_142aa03f0 {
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
extern Setting bPauseOnAltTab_f;   // INISetting "bPauseOnAltTab:General"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bPauseOnAltTab();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPauseOnAltTab:General": registers it with the INISettingCollection.
// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab_f)
void InitINISetting_bPauseOnAltTab_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&bPauseOnAltTab_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bPauseOnAltTab);
}
}   // namespace f4m_142aa03f0

// @f4 0x142aa1920
// `dynamic initializer for 'iFileLogging''   main.cpp:1642
namespace f4m_142aa1930 {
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
extern Setting iFileLogging_f;   // INISetting "iFileLogging:MESSAGES"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_iFileLogging();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFileLogging:MESSAGES": registers it with the INISettingCollection.
// src: STRING "iFileLogging:MESSAGES" (the key of the setting at iFileLogging_f)
void InitINISetting_iFileLogging_MESSAGES()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&iFileLogging_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_iFileLogging);
}
}   // namespace f4m_142aa1930

// @f4 0x142aa2100
// `dynamic initializer for 'sBasePathS''   main.cpp:1713
namespace f4m_142aa2110 {
struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Register(Setting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern SettingCollection* SettingT_pCollection_3;
extern Setting sBasePathS_f;

void SettingT_InitCollection();
void destroy_sBasePathS();
int atexit_f(void (*cleanup)());

int init_sBasePathS()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection_3->Register(&sBasePathS_f);
    *context = previous;
    return atexit_f(destroy_sBasePathS);
}
}   // namespace f4m_142aa2110

// @f4 0x142aa2280
// `anonymous namespace'::`dynamic initializer for 'sCellResourceIndexFileList''   main.cpp:1471
namespace f4m_142aa2290 {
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
extern Setting DAT_14378e778;   // INISetting "sCellResourceIndexFileList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sCellResourceIndexFileList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sCellResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sCellResourceIndexFileList:Archive" (the key of the setting at DAT_14378e778)
void InitINISetting_sCellResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e778);
    etMemContextS = uiSaved;
    atexit_f(destroy_sCellResourceIndexFileList);
}
}   // namespace f4m_142aa2290

// @f4 0x142aa25b0
// `anonymous namespace'::`dynamic initializer for 'sGeometryPackageList''   main.cpp:1470
namespace f4m_142aa25c0 {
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
extern Setting DAT_14378e760;   // INISetting "sGeometryPackageList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sGeometryPackageList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sGeometryPackageList:Archive": registers it with the INISettingCollection.
// src: STRING "sGeometryPackageList:Archive" (the key of the setting at DAT_14378e760)
void InitINISetting_sGeometryPackageList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e760);
    etMemContextS = uiSaved;
    atexit_f(destroy_sGeometryPackageList);
}
}   // namespace f4m_142aa25c0

// @f4 0x142aa2730
// `anonymous namespace'::`dynamic initializer for 'sResourceArchive2List''   main.cpp:1456
namespace f4m_142aa2740 {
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
extern Setting DAT_14378e700;   // INISetting "sResourceArchive2List:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchive2List();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchive2List:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchive2List:Archive" (the key of the setting at DAT_14378e700)
void InitINISetting_sResourceArchive2List_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e700);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchive2List);
}
}   // namespace f4m_142aa2740

// @f4 0x142aa2790
// `anonymous namespace'::`dynamic initializer for 'sResourceArchiveList2''   main.cpp:1461
namespace f4m_142aa27a0 {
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
extern Setting DAT_14378e730;   // INISetting "sResourceArchiveList2:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveList2();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList2:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList2:Archive" (the key of the setting at DAT_14378e730)
void InitINISetting_sResourceArchiveList2_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e730);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveList2);
}
}   // namespace f4m_142aa27a0

// @f4 0x142aa27f0
// `anonymous namespace'::`dynamic initializer for 'sResourceArchiveList''   main.cpp:1455
namespace f4m_142aa2800 {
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
extern Setting DAT_14378e6e8;   // INISetting "sResourceArchiveList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList:Archive" (the key of the setting at DAT_14378e6e8)
void InitINISetting_sResourceArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e6e8);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveList);
}
}   // namespace f4m_142aa2800

// @f4 0x142aa2850
// `anonymous namespace'::`dynamic initializer for 'sResourceArchiveMemoryCacheList''   main.cpp:1457
namespace f4m_142aa2860 {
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
extern Setting DAT_14378e718;   // INISetting "sResourceArchiveMemoryCacheList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveMemoryCacheList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveMemoryCacheList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveMemoryCacheList:Archive" (the key of the setting at DAT_14378e718)
void InitINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e718);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveMemoryCacheList);
}
}   // namespace f4m_142aa2860

// @f4 0x142aa28b0
// `dynamic initializer for 'sResourceArchiveRetainFileNameList''   main.cpp:1473
namespace f4m_142aa28c0 {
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
extern Setting sResourceArchiveRetainFileNameList_f;   // INISetting "sResourceArchiveRetainFileNameList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceArchiveRetainFileNameList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveRetainFileNameList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveRetainFileNameList:Archive" (the key of the setting at sResourceArchiveRetainFileNameList_f)
void InitINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&sResourceArchiveRetainFileNameList_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceArchiveRetainFileNameList);
}
}   // namespace f4m_142aa28c0

// @f4 0x142aa2910
// `anonymous namespace'::`dynamic initializer for 'sResourceDataDirsFinal''   main.cpp:1466
namespace f4m_142aa2920 {
struct Registration;
struct Registry
{
    virtual void Reset();
    virtual void Register(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_pCollection;
extern Registration DAT_14378e748;

void SettingT_InitCollection_2();
void destroy_sResourceDataDirsFinal();
void atexit_f(void (*cleanup)());

void init_sResourceDataDirsFinal()
{
    
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Register(&DAT_14378e748);
    etMemContextS = previousContext;
    atexit_f(destroy_sResourceDataDirsFinal);
}
}   // namespace f4m_142aa2920

// @f4 0x142aa2970
// `anonymous namespace'::`dynamic initializer for 'sResourceIndexFileList''   main.cpp:1445
namespace f4m_142aa2980 {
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
extern Setting DAT_14378e6b8;   // INISetting "sResourceIndexFileList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceIndexFileList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceIndexFileList:Archive" (the key of the setting at DAT_14378e6b8)
void InitINISetting_sResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e6b8);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceIndexFileList);
}
}   // namespace f4m_142aa2980

// @f4 0x142aa29d0
// `anonymous namespace'::`dynamic initializer for 'sResourceStartUpArchiveList''   main.cpp:1451
namespace f4m_142aa29e0 {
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
extern Setting DAT_14378e6d0;   // INISetting "sResourceStartUpArchiveList:Archive"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_sResourceStartUpArchiveList();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceStartUpArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceStartUpArchiveList:Archive" (the key of the setting at DAT_14378e6d0)
void InitINISetting_sResourceStartUpArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection->Add(&DAT_14378e6d0);
    etMemContextS = uiSaved;
    atexit_f(destroy_sResourceStartUpArchiveList);
}
}   // namespace f4m_142aa29e0

// @f4 0x142bda2d0
// `dynamic atexit destructor for 'bPauseOnAltTab''
namespace f4m_142bda2e0 {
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
extern void* bPauseOnAltTab_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab_f)
void DestroyINISetting_bPauseOnAltTab_General()
{
	bPauseOnAltTab_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bPauseOnAltTab_f));
	Setting_dtor(&bPauseOnAltTab_f);
}
}   // namespace f4m_142bda2e0

// @f4 0x142bda7e0
// `anonymous namespace'::`dynamic atexit destructor for 'fAudioRumblePowerAttackAdj''
namespace f4m_142bda7f0 {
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
extern void* DAT_14378e5e0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "fAudioRumblePowerAttackAdj:audio" (the key of the setting at DAT_14378e5e0)
void DestroyINISetting_fAudioRumblePowerAttackAdj_audio()
{
	DAT_14378e5e0 = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14378e5e0));
	Setting_dtor(&DAT_14378e5e0);
}
}   // namespace f4m_142bda7f0

// @f4 0x142bda860
// `dynamic atexit destructor for 'fHavokTauRatio''
namespace f4m_142bda870 {
class Setting;

void SettingT_InitCollection_4();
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

extern GameSettingCollection* SettingT_pCollection_4;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_4();
        SettingT_pCollection_4->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fHavokTauRatio".
extern SettingT<GameSettingCollection> fHavokTauRatio_f;

// Exit-time destructor of the game setting "fHavokTauRatio".  src: STRING "fHavokTauRatio" (the setting's key)
void DestroyGameSetting_fHavokTauRatio()
{
    fHavokTauRatio_f.~SettingT();
}
}   // namespace f4m_142bda870

// @f4 0x142bdabe0
// `dynamic atexit destructor for 'fMaxActorVegetationCollisionDistance''
namespace f4m_142bdabf0 {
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
extern void* fMaxActorVegetationCollisionDistance_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxActorVegetationCollisionDistance:General" (the key of the setting at fMaxActorVegetationCollisionDistance_f)
void DestroyINISetting_fMaxActorVegetationCollisionDistance_General()
{
	fMaxActorVegetationCollisionDistance_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxActorVegetationCollisionDistance_f));
	Setting_dtor(&fMaxActorVegetationCollisionDistance_f);
}
}   // namespace f4m_142bdabf0

// @f4 0x142bdaf60
// `dynamic atexit destructor for 'iFileLogging''
namespace f4m_142bdaf70 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iFileLogging:MESSAGES".
extern SettingT<INISettingCollection> iFileLogging_f;

// Exit-time destructor of the INI setting "iFileLogging:MESSAGES".  src: STRING "iFileLogging:MESSAGES" (the setting's key)
void DestroyINISetting_iFileLogging_MESSAGES()
{
    iFileLogging_f.~SettingT();
}
}   // namespace f4m_142bdaf70

// @f4 0x142bdb510
// `dynamic atexit destructor for 'sBasePathS''
namespace f4m_142bdb520 {
class Setting;

// src: RTTI (RegSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class RegSettingCollection
{
public:
	virtual ~RegSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern RegSettingCollection* SettingT_pCollection_3;
extern void* sBasePathS_f;
extern unsigned char DAT_142d3d260[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sBasePath" (the key of the setting at sBasePathS_f)
void DestroyRegSetting_sBasePath()
{
	sBasePathS_f = DAT_142d3d260;
	SettingT_InitCollection();
	SettingT_pCollection_3->Remove(reinterpret_cast<Setting*>(&sBasePathS_f));
	Setting_dtor(&sBasePathS_f);
}
}   // namespace f4m_142bdb520

// @f4 0x142bdb610
// `anonymous namespace'::`dynamic atexit destructor for 'sCellResourceIndexFileList''
namespace f4m_142bdb620 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sCellResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> DAT_14378e778;

// Exit-time destructor of the INI setting "sCellResourceIndexFileList:Archive".  src: STRING "sCellResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sCellResourceIndexFileList_Archive()
{
    DAT_14378e778.~SettingT();
}
}   // namespace f4m_142bdb620

// @f4 0x142bdb820
// `anonymous namespace'::`dynamic atexit destructor for 'sGeometryPackageList''
namespace f4m_142bdb830 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sGeometryPackageList:Archive".
extern SettingT<INISettingCollection> DAT_14378e760;

// Exit-time destructor of the INI setting "sGeometryPackageList:Archive".  src: STRING "sGeometryPackageList:Archive" (the setting's key)
void DestroyINISetting_sGeometryPackageList_Archive()
{
    DAT_14378e760.~SettingT();
}
}   // namespace f4m_142bdb830

// @f4 0x142bdb920
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchive2List''
namespace f4m_142bdb930 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchive2List:Archive".
extern SettingT<INISettingCollection> DAT_14378e700;

// Exit-time destructor of the INI setting "sResourceArchive2List:Archive".  src: STRING "sResourceArchive2List:Archive" (the setting's key)
void DestroyINISetting_sResourceArchive2List_Archive()
{
    DAT_14378e700.~SettingT();
}
}   // namespace f4m_142bdb930

// @f4 0x142bdb960
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchiveList2''
namespace f4m_142bdb970 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList2:Archive".
extern SettingT<INISettingCollection> DAT_14378e730;

// Exit-time destructor of the INI setting "sResourceArchiveList2:Archive".  src: STRING "sResourceArchiveList2:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList2_Archive()
{
    DAT_14378e730.~SettingT();
}
}   // namespace f4m_142bdb970

// @f4 0x142bdb9a0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchiveList''
namespace f4m_142bdb9b0 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6e8;

// Exit-time destructor of the INI setting "sResourceArchiveList:Archive".  src: STRING "sResourceArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList_Archive()
{
    DAT_14378e6e8.~SettingT();
}
}   // namespace f4m_142bdb9b0

// @f4 0x142bdb9e0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceArchiveMemoryCacheList''
namespace f4m_142bdb9f0 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveMemoryCacheList:Archive".
extern SettingT<INISettingCollection> DAT_14378e718;

// Exit-time destructor of the INI setting "sResourceArchiveMemoryCacheList:Archive".  src: STRING "sResourceArchiveMemoryCacheList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    DAT_14378e718.~SettingT();
}
}   // namespace f4m_142bdb9f0

// @f4 0x142bdba20
// `dynamic atexit destructor for 'sResourceArchiveRetainFileNameList''
namespace f4m_142bdba30 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveRetainFileNameList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveRetainFileNameList_f;

// Exit-time destructor of the INI setting "sResourceArchiveRetainFileNameList:Archive".  src: STRING "sResourceArchiveRetainFileNameList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    sResourceArchiveRetainFileNameList_f.~SettingT();
}
}   // namespace f4m_142bdba30

// @f4 0x142bdba60
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceDataDirsFinal''
namespace f4m_142bdba70 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceDataDirsFinal:Archive".
extern SettingT<INISettingCollection> DAT_14378e748;

// Exit-time destructor of the INI setting "sResourceDataDirsFinal:Archive".  src: STRING "sResourceDataDirsFinal:Archive" (the setting's key)
void DestroyINISetting_sResourceDataDirsFinal_Archive()
{
    DAT_14378e748.~SettingT();
}
}   // namespace f4m_142bdba70

// @f4 0x142bdbaa0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceIndexFileList''
namespace f4m_142bdbab0 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6b8;

// Exit-time destructor of the INI setting "sResourceIndexFileList:Archive".  src: STRING "sResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sResourceIndexFileList_Archive()
{
    DAT_14378e6b8.~SettingT();
}
}   // namespace f4m_142bdbab0

// @f4 0x142bdbae0
// `anonymous namespace'::`dynamic atexit destructor for 'sResourceStartUpArchiveList''
namespace f4m_142bdbaf0 {
class Setting;

void SettingT_InitCollection_2();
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
        SettingT_InitCollection_2();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceStartUpArchiveList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6d0;

// Exit-time destructor of the INI setting "sResourceStartUpArchiveList:Archive".  src: STRING "sResourceStartUpArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceStartUpArchiveList_Archive()
{
    DAT_14378e6d0.~SettingT();
}
}   // namespace f4m_142bdbaf0
