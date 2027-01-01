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

// @f4 0x140d3b5b0
// Main::RequestQuitGame   main.cpp:11057
namespace f4m_140d3b5c0 {
// An object with a byte flag at +0x24.  src: reasoned name
struct Object {
    char unknown000[0x24];
    uint8_t flag;

    void Main_RequestQuitGame();
};

void InitGameDataThread_WaitFinished(Object* object);

// Runs the shared step, then sets the flag to 1.
void Object::Main_RequestQuitGame()
{
    InitGameDataThread_WaitFinished(this);
    flag = 1;
}
}   // namespace f4m_140d3b5c0

// @f4 0x140d3c310
// Main::StartLoadGameData   main.cpp:9252
namespace f4m_140d3c320 {
void InitGameDataThread_Start();

void Main_StartLoadGameData(void)
{
    InitGameDataThread_Start();
    return;
}
}   // namespace f4m_140d3c320

// @f4 0x140d3e550
// MainStatus::RegisterForStageEvents   main.cpp:1335
namespace f4m_140d3e560 {
void* BSTSingletonImplicit_QInstance(void*);
void BSTEventSource_RegisterSink(void*, void*);

void MainStatus_RegisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_RegisterSink(BSTSingletonImplicit_QInstance(object), object);
    }
}
}   // namespace f4m_140d3e560

// @f4 0x140d3e580
// MainStatus::UnregisterForStageEvents   main.cpp:1341
namespace f4m_140d3e590 {
void* BSTSingletonImplicit_QInstance(void*);
void BSTEventSource_UnregisterSink(void*, void*);

void MainStatus_UnregisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_UnregisterSink(BSTSingletonImplicit_QInstance(object), object);
    }
}
}   // namespace f4m_140d3e590

// @f4 0x140d3e5d0
// `anonymous namespace'::WaitOnUIUpdate   main.cpp:997
namespace f4m_140d3e5e0 {
extern unsigned char BSGraphics_gRenderer[];
void BSThreadStagesManager_WaitOnThreadStage(int, int);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);

void WaitOnUIUpdate_f()
{
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    BSThreadStagesManager_WaitOnThreadStage(0, 1);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
}
}   // namespace f4m_140d3e5e0

// @f4 0x140d3ede0
// `anonymous namespace'::Main_InitResourceSystem   main.cpp:7475
namespace f4m_140d3edf0 {
void BSResource_InitSDM(int);
void BSResource_RegisterGlobalPath(const char*);

void Main_InitResourceSystem_f()
{
    BSResource_InitSDM(0);
    BSResource_RegisterGlobalPath("DATA");
}
}   // namespace f4m_140d3edf0

// @f4 0x140d3ee10
// `anonymous namespace'::Main_InitSystemUtilities   main.cpp:7489
namespace f4m_140d3ee20 {
void* BSSystemUtility_QInstance();
void BSSystemUtility_Initialize(void*, int, int, int, uint8_t, uint8_t, int64_t, int64_t);

void Main_InitSystemUtilities_f()
{
    BSSystemUtility_Initialize(BSSystemUtility_QInstance(), 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_140d3ee20

// @f4 0x140d3ee50
// `anonymous namespace'::Main_InitFileCache   main.cpp:7495
namespace f4m_140d3ee60 {
extern "C" uint8_t DAT_14378e660;
extern "C" void* DAT_14378e678;
extern "C" void* DAT_14378e690;
extern "C" void Main_EnableTextureUpdate();
extern "C" void AppResourceCaching_Enable(uint8_t flag);
extern "C" void AppResourceCaching_RegisterFileList(void* ptr);

extern "C" void Main_InitFileCache_f()
{
    uint8_t flag = DAT_14378e660;
    if (flag == 0) {
        Main_EnableTextureUpdate();
        flag = DAT_14378e660;
    }
    AppResourceCaching_Enable(flag);
    AppResourceCaching_RegisterFileList(DAT_14378e678);
    AppResourceCaching_RegisterFileList(DAT_14378e690);
}
}   // namespace f4m_140d3ee60

// @f4 0x140d3eea0
// `anonymous namespace'::Main_InstallNewDLC   main.cpp:7532
namespace f4m_140d3eeb0 {
class FUN_140d3eeb0_Manager
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void SetEnabled(bool enabled); // 0x10
};

struct FUN_140d3eeb0_Other;
extern FUN_140d3eeb0_Other* DAT_1458cf080;
FUN_140d3eeb0_Manager* BSGameDataSystemUtility_QInstance();
void TESDataHandler_AddDownloadedContentToFileList(FUN_140d3eeb0_Other* other);

// Reasoned: enables the manager, then refreshes the other singleton.
void Main_InstallNewDLC_f()
{
    BSGameDataSystemUtility_QInstance()->SetEnabled(true);
    TESDataHandler_AddDownloadedContentToFileList(DAT_1458cf080);
}
}   // namespace f4m_140d3eeb0

// @f4 0x140d3eed0
// `anonymous namespace'::Main_InitArchive   main.cpp:7540
namespace f4m_140d3eee0 {
// src: reasoned name

void Main_RegisterResourceArchives_f();
void* BSTextureStreamer_RefreshFromSources();

void* Main_InitArchive_f()
{
    Main_RegisterResourceArchives_f();
    return BSTextureStreamer_RefreshFromSources();
}
}   // namespace f4m_140d3eee0

// @f4 0x140d3fae0
// `anonymous namespace'::Main_InitCompanion   main.cpp:8241
namespace f4m_140d3faf0 {
extern uint8_t DAT_14378e510;
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void BSSocket_InitSDM();

void Main_InitCompanion_f()
{
    if (DAT_14378e510 != 0) {
        BSSocket_InitSDM();
        if (DAT_14378e510 != 0) {
            if (DAT_145aa46f0 == 0) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (DAT_145a5fe10 == 0) {
                PipboyCompanionService_InitSDM();
                return;
            }
        }
    }
}
}   // namespace f4m_140d3faf0

// @f4 0x140d3fb30
// `anonymous namespace'::Main_InitCompanionServices   main.cpp:8265
namespace f4m_140d3fb40 {
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();

void Main_InitCompanionServices_f()
{
    if (DAT_145aa46f0 == 0) {
        BSCompanionAutodiscover_InitSDM();
    }
    if (DAT_145a5fe10 == 0) {
        PipboyCompanionService_InitSDM();
    }
}
}   // namespace f4m_140d3fb40

// @f4 0x140d3fb70
// `anonymous namespace'::Main_ShutdownCompanionServices   main.cpp:8286
namespace f4m_140d3fb80 {
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void PipboyCompanionService_KillSDM();
void BSCompanionAutodiscover_KillSDM();
void BSSocket_KillSDM();

void Main_ShutdownCompanionServices_f()
{
    if (DAT_145aa46f0 != 0) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (DAT_145a5fe10 != 0) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace f4m_140d3fb80

// @f4 0x140d3fbb0
// `anonymous namespace'::Main_OnCompanionEnabledSettingChanged   main.cpp:8312
namespace f4m_140d3fbc0 {
extern "C" void BSCompanionAutodiscover_KillSDM();
extern "C" void BSSocket_KillSDM();
extern "C" void PipboyCompanionService_KillSDM();
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145a5fe10;

extern "C" void Main_OnCompanionEnabledSettingChanged_f(void* self)
{
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 8) != 0) {
        return;
    }
    if (DAT_145aa46f0 != nullptr) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (DAT_145a5fe10 != nullptr) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace f4m_140d3fbc0

// @f4 0x140d40160
// SystemUtilityDialogIdleCallback   main.cpp:2378
namespace f4m_140d40170 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int SystemUtilityDialogIdleCallback_2()
{
    return 0;
}
}   // namespace f4m_140d40170

// @f4 0x140d40bf0
// `anonymous namespace'::NoWin32FaultHandler   main.cpp:3064
namespace f4m_140d40c00 {
// Same code as 0x142302720 (matched). Original name unknown.
int NoWin32FaultHandler_2(void* self) { return 1; }
}   // namespace f4m_140d40c00

// @f4 0x140d40c00
// `anonymous namespace'::ResetScaleformRenderTargets   main.cpp:3069
namespace f4m_140d40c10 {
class BSScaleformRenderer
{
public:
    void ClearRenderTargets();
};
struct ScaleformManagerInstance
{
    uint64_t unk00, unk08, unk10;
    BSScaleformRenderer* renderer;  // 0x18
};
extern ScaleformManagerInstance* DAT_1458de410;     // the Scaleform manager

// Renderer callback installed by Main_InitRenderer: clears the render targets of the interface.
void ResetScaleformRenderTargets_f()
{
    if (DAT_1458de410)
        DAT_1458de410->renderer->ClearRenderTargets();
}
}   // namespace f4m_140d40c10

// @f4 0x140d45690
// `anonymous namespace'::FindStartingWorld::FindStartingWorld   main.cpp:7910
namespace f4m_140d456a0 {
void BSFixedString_ctor_2(void*, void*);

void* FindStartingWorld_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_2(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_140d456a0

// @f4 0x140d48d70
// `anonymous namespace'::MessageMenuCallback::operator()   main.cpp:2910
namespace f4m_140d48d80 {
void MessageMenuManager_DisableCurrentWarningContext(char*);
extern char* DAT_1458d0ae8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MessageMenuCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 2) {
        char* value1 = DAT_1458d0ae8;
        MessageMenuManager_DisableCurrentWarningContext(value1);
    }
}
}   // namespace f4m_140d48d80

// @f4 0x140d48e30
// PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::operator()   main.cpp:2017
namespace f4m_140d48e40 {
void MovementControllerNPC_OnMoveToNotHigh(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_op_call(void* arg0, char* arg1)
{
    MovementControllerNPC_OnMoveToNotHigh(arg1);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x128));
    (*reinterpret_cast<void (***)(char*)>((arg1 + 0x128)))[2]((arg1 + 0x128));
    return 1;
}
}   // namespace f4m_140d48e40

// @f4 0x140d49310
// BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140d49320 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

Object* BSTSmartPointer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (apArg1->m0 != 0 && (BSInputEnableLayer_DecRef(apArg1->m0, apArg2)) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49320

// @f4 0x140d4aa10
// PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor::`scalar deleting destructor'
namespace f4m_140d4aa20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementControllerNPCFunctor_dtor(void* object);

namespace PlayerSleepWaitMovementControllerAdapter
{
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor, vtable slot 0 is its scalar deleting destructor)
	class SwitchToUnloadedSetControllerFunctor
	{
	public:
		virtual ~SwitchToUnloadedSetControllerFunctor() { IMovementControllerNPCFunctor_dtor(this); }

		void* PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_delet(unsigned int flags);
	};

	void* SwitchToUnloadedSetControllerFunctor::PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_delet(unsigned int flags)
	{
		this->SwitchToUnloadedSetControllerFunctor::~SwitchToUnloadedSetControllerFunctor();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_140d4aa20

// @f4 0x140d4b5f0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b600 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern uint32_t BSInputEnableLayer_DecRef(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)
{
  int64_t value1;
  int value2;
  int64_t *value3;
  uint64_t value4;

  value3 = (int64_t *)*argument1;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value3;
        if ((value1 != 0) && (value2 = BSInputEnableLayer_DecRef((uint64_t)(value1)), value2 == 0)) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
        }
        value3 = value3 + 1;
        value4 = value4 - 1;
      } while (value4 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140d4b600

// @f4 0x140d4ccd0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d4cce0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSInputEnableLayer {
public:
    unsigned BSInputEnableLayer_DecRef();

    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->BSInputEnableLayer_DecRef() == 0)
            delete previous;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <class T, class Allocator>
// src: PC_PDB_2019 0x140d4cce0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>,
                       BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_140d4cce0

// @f4 0x140d51800
// MovementAvoidBoxEventAdapter::ProcessEvent   main.cpp:1850
namespace f4m_140d51810 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140d51810
{
    explicit ScopedMemoryContext_140d51810(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140d51810() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Event_140d51810
{
    uint32_t type;
};

struct Manager_140d51810;
extern Manager_140d51810* DAT_145a6bda8;
void MovementAvoidBoxManager_RemoveAllPendingOperations(Manager_140d51810* manager, uint32_t flag) throw();

// src: RTTI (class name)
class MovementAvoidBoxEventAdapter
{
public:
    virtual void Slot0();
    virtual uint32_t MovementAvoidBoxEventAdapter_ProcessEvent(const Event_140d51810* event);
};

uint32_t MovementAvoidBoxEventAdapter::MovementAvoidBoxEventAdapter_ProcessEvent(const Event_140d51810* event)
{
    ScopedMemoryContext_140d51810 scope(0x47);
    if (event->type == 3)
        MovementAvoidBoxManager_RemoveAllPendingOperations(DAT_145a6bda8, 1);
    return 0;
}
}   // namespace f4m_140d51810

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
