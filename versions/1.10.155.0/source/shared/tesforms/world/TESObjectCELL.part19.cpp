#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x1429cc030
// `dynamic initializer for 'TESObjectCELL::fSeenDataUpdateRadius''   tesobjectcell.cpp:238
namespace f4m_1429cc040 {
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

extern Setting TESObjectCELL_fSeenDataUpdateRadius;
void SettingDestructor_fSeenDataUpdateRadius();
int atexit_f(void (*apFunc)());

// src: STRING "fSeenDataUpdateRadius"
void InitGameSetting_fSeenDataUpdateRadius()
{
    GameSettingCollection::Register(&TESObjectCELL_fSeenDataUpdateRadius, 1024.0f);
    atexit_f(SettingDestructor_fSeenDataUpdateRadius);
}
}   // namespace f4m_1429cc040

// @f4 0x1429cc0a0
// `dynamic initializer for 'TESObjectCELL::fSkyCellRefProcessDistanceMult''   tesobjectcell.cpp:242
namespace f4m_1429cc0b0 {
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

extern Setting TESObjectCELL_fSkyCellRefProcessDistanceMult;
void SettingDestructor_fSkyCellRefProcessDistanceMult();
int atexit_f(void (*apFunc)());

// src: STRING "fSkyCellRefProcessDistanceMult"
void InitGameSetting_fSkyCellRefProcessDistanceMult()
{
    GameSettingCollection::Register(&TESObjectCELL_fSkyCellRefProcessDistanceMult, 10.0f);
    atexit_f(SettingDestructor_fSkyCellRefProcessDistanceMult);
}
}   // namespace f4m_1429cc0b0

// @f4 0x1429cc110
// `dynamic initializer for 'TESObjectCELL::iHoursToClearCorpses''   tesobjectcell.cpp:239
namespace f4m_1429cc120 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_iHoursToClearCorpses[];
void SettingT_InitCollection();
void destroy_iHoursToClearCorpses();
int atexit_f(void (*callback)());

// src: string iHoursToClearCorpses; registers the game setting and its exit handler.
int RegisterIHoursToClearCorpses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_iHoursToClearCorpses);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iHoursToClearCorpses);
}
}   // namespace f4m_1429cc120

// @f4 0x1429cc170
// `dynamic initializer for 'TESObjectCELL::iHoursToRespawnCell''   tesobjectcell.cpp:240
namespace f4m_1429cc180 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_iHoursToRespawnCell[];
void SettingT_InitCollection();
void destroy_iHoursToRespawnCell();
int atexit_f(void (*callback)());

// src: string iHoursToRespawnCell; registers the game setting and its exit handler.
int RegisterIHoursToRespawnCell() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_iHoursToRespawnCell);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iHoursToRespawnCell);
}
}   // namespace f4m_1429cc180

// @f4 0x1429cc1d0
// `dynamic initializer for 'TESObjectCELL::iHoursToRespawnCellCleared''   tesobjectcell.cpp:241
namespace f4m_1429cc1e0 {
struct GameSetting;

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSettings* SettingT_pCollection;
extern GameSetting TESObjectCELL_iHoursToRespawnCellCleared;

void SettingT_InitCollection();
void destroy_iHoursToRespawnCellCleared();
int atexit_f(void (*cleanup)());

int init_iHoursToRespawnCellCleared()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESObjectCELL_iHoursToRespawnCellCleared);
    *context = previous;

    return atexit_f(destroy_iHoursToRespawnCellCleared);
}
}   // namespace f4m_1429cc1e0

// @f4 0x1429cc230
// `dynamic initializer for 'TESObjectCELL::sDefaultCellName''   tesobjectcell.cpp:237
namespace f4m_1429cc240 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_sDefaultCellName[];
void SettingT_InitCollection();
void destroy_sDefaultCellName();
int atexit_f(void (*callback)());

// src: string sDefaultCellName; registers the game setting and its exit handler.
int RegisterSDefaultCellName() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_sDefaultCellName);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sDefaultCellName);
}
}   // namespace f4m_1429cc240

// @f4 0x1429cc290
// `dynamic initializer for 'TESObjectCELL::sDefaultInteriorCubeMapName''   tesobjectcell.cpp:243
namespace f4m_1429cc2a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_sDefaultInteriorCubeMapName[];
void SettingT_InitCollection();
void destroy_sDefaultInteriorCubeMapName();
int atexit_f(void (*callback)());

// src: string sDefaultCubeMap; registers the game setting and its exit handler.
int RegisterSDefaultCubeMap() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_sDefaultInteriorCubeMapName);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sDefaultInteriorCubeMapName);
}
}   // namespace f4m_1429cc2a0

// @f4 0x142b69090
// `dynamic atexit destructor for 'TESObjectCELL::fSeenDataUpdateRadius''
namespace f4m_142b690a0 {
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

// src: STRING "fSeenDataUpdateRadius" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_fSeenDataUpdateRadius;

void SettingDestructor_fSeenDataUpdateRadius()
{
    TESObjectCELL_fSeenDataUpdateRadius = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_fSeenDataUpdateRadius);

    Setting_dtor(&TESObjectCELL_fSeenDataUpdateRadius);
}
}   // namespace f4m_142b690a0

// @f4 0x142b690d0
// `dynamic atexit destructor for 'TESObjectCELL::fSkyCellRefProcessDistanceMult''
namespace f4m_142b690e0 {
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

// src: STRING "fSkyCellRefProcessDistanceMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_fSkyCellRefProcessDistanceMult;

void SettingDestructor_fSkyCellRefProcessDistanceMult()
{
    TESObjectCELL_fSkyCellRefProcessDistanceMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_fSkyCellRefProcessDistanceMult);

    Setting_dtor(&TESObjectCELL_fSkyCellRefProcessDistanceMult);
}
}   // namespace f4m_142b690e0

// @f4 0x142b69110
// `dynamic atexit destructor for 'TESObjectCELL::iHoursToClearCorpses''
namespace f4m_142b69120 {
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

// src: STRING "iHoursToClearCorpses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToClearCorpses;

void SettingDestructor_iHoursToClearCorpses()
{
    TESObjectCELL_iHoursToClearCorpses = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_iHoursToClearCorpses);

    Setting_dtor(&TESObjectCELL_iHoursToClearCorpses);
}
}   // namespace f4m_142b69120

// @f4 0x142b69150
// `dynamic atexit destructor for 'TESObjectCELL::iHoursToRespawnCell''
namespace f4m_142b69160 {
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

// src: STRING "iHoursToRespawnCell" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToRespawnCell;

void SettingDestructor_iHoursToRespawnCell()
{
    TESObjectCELL_iHoursToRespawnCell = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_iHoursToRespawnCell);

    Setting_dtor(&TESObjectCELL_iHoursToRespawnCell);
}
}   // namespace f4m_142b69160

// @f4 0x142b69190
// `dynamic atexit destructor for 'TESObjectCELL::iHoursToRespawnCellCleared''
namespace f4m_142b691a0 {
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

// src: STRING "iHoursToRespawnCellCleared" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToRespawnCellCleared;

void SettingDestructor_iHoursToRespawnCellCleared()
{
    TESObjectCELL_iHoursToRespawnCellCleared = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_iHoursToRespawnCellCleared);

    Setting_dtor(&TESObjectCELL_iHoursToRespawnCellCleared);
}
}   // namespace f4m_142b691a0

// @f4 0x142b691d0
// `dynamic atexit destructor for 'TESObjectCELL::sDefaultCellName''
namespace f4m_142b691e0 {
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

// src: STRING "sDefaultCellName" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_sDefaultCellName;

void SettingDestructor_sDefaultCellName()
{
    TESObjectCELL_sDefaultCellName = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_sDefaultCellName);

    Setting_dtor(&TESObjectCELL_sDefaultCellName);
}
}   // namespace f4m_142b691e0

// @f4 0x142b69210
// `dynamic atexit destructor for 'TESObjectCELL::sDefaultInteriorCubeMapName''
namespace f4m_142b69220 {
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

// src: STRING "sDefaultCubeMap" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_sDefaultInteriorCubeMapName;

void SettingDestructor_sDefaultCubeMap()
{
    TESObjectCELL_sDefaultInteriorCubeMapName = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_sDefaultInteriorCubeMapName);

    Setting_dtor(&TESObjectCELL_sDefaultInteriorCubeMapName);
}
}   // namespace f4m_142b69220
