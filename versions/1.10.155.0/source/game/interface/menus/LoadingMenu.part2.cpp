#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1412999c0
// LoadingMenu::ToggleHoloMode   loadingmenu.cpp:783
namespace f4m_1412999d0 {
// src: PC_PDB_2019 0x1412999d0

class BGSLocation;
class TESLoadScreen;
class NiAVObject;
class BGSModelMaterialSwap;

extern "C" bool VatsEffectControl_bAlwaysRenderMask;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct BSIntrusiveRefCounted {
    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
    }
    uint32_t DecRefCount() {
        return static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)));
    }

    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObj) {
        apObj->IncRefCount();
    }
    template <class T>
    static void Release(T* apObj) {
        if (apObj->DecRefCount() == 0) {
            typedef T ElementType;
            apObj->~ElementType();
            MemoryManager::Instance().Deallocate(apObj, false);
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObj) : pPtr(apObj) {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }

    T* pPtr;
};

template <class T>
class NiPointer {
public:
    operator T*() const {
        return m_pObject;
    }

    T* m_pObject;
};

class NiAVObject {
public:
    uint64_t unk00[2];
};

class NiNode : public NiAVObject {
};

class VatsEffectTarget : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
    static void operator delete(void* apPtr) {
        MemoryManager::Instance().Deallocate(apPtr, false);
    }

    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    uint32_t unk04;
    uint64_t unk08[20];
};

class VatsEffectControl {
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
    static void Disable(bool abDisable);
};

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

namespace BSResource {
class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT>
struct Entry : public EntryBase {
    Entry* pNext;
    DataT Data;
};

template <class EntryT>
class RHandleType {
public:
    EntryT* operator->() const {
        return pEntry;
    }

    EntryT* pEntry;
};
}

class GameMenuBase {
public:
    uint64_t unk00[28];
};

struct ProcessObjectsCheck {
    uint64_t unk00[2];
};

struct ImageSpaceLUTData {
    uint64_t unk00[14];
};

struct NiMatrix3 {
    float m[3][4];
};

struct NiPoint2 {
    float x;
    float y;
};

struct BSSoundHandle {
    uint64_t handle;
};

class LoadingMenu : public GameMenuBase {
protected:
    void ToggleHoloMode();

public:
    BGSLocation* pLoadLocation;
    TESLoadScreen* pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen*> ValidScreensA;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode> > > hForegroundModel;
    NiAVObject* pZoomTarget;
    ImageSpaceLUTData LUT;
    uint32_t uiNumNonDefaultScreens;
    float fModelAggregateRotation;
    float fModelMinAggregateRotation;
    float fModelMaxAggregateRotation;
    float fFrameTimeDelta;
    float CurrentZoom;
    float MinZoom;
    float MaxZoom;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
    float unk452;
    float unk456;
    float unk460;
    NiMatrix3 InitialRotation;
    NiPoint2 CalcedPanMaxima;
    NiPoint2 CalcedPanMinima;
    uint64_t LastAdvanceMovieTime;
    uint64_t LastUserInteractTime;
    uint64_t LastPanTime;
    uint64_t LastRotationTime;
    uint64_t LastZoomTime;
    BSSoundHandle hRotationSoundLoop;
    BSSoundHandle hZoomSoundLoop;
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation;
    NiPoint3 ModelTranslationOffset;
    float ModelScale;
    uint32_t NumFrames;
    bool bLoadingIntoInterior;
    bool bMenuAdded;
    bool LeftButtonDown;
    bool RightButtonDown;
    bool AllowRotation;
    bool AutoRotate;
    bool AutoRotateInvert;
    bool HoloMode;
    bool bLoadScreenShown;
    bool LeftStickReady;
    bool RightStickReady;
    bool LeftStickWasPreviouslyActive;
    bool RightStickWasPreviouslyActive;
    bool ModelRequested;
    bool PCKeysDebounced;
};

void LoadingMenu::ToggleHoloMode() {
    if (hForegroundModel.pEntry) {
        uint32_t uiState = hForegroundModel->Ctrl & 0x70000000U;
        if (uiState == 0x30000000U || uiState == 0x40000000U) {
            HoloMode = !HoloMode;
            if (HoloMode) {
                BSTSmartPointer<VatsEffectTarget> spvatsTarget(new VatsEffectTarget(hForegroundModel->Data));
                VatsEffectControl::AddTarget(spvatsTarget);
                VatsEffectControl_bAlwaysRenderMask = true;
                UIUtils::PlayMenuSound("UILoadScreenShaderEnter");
            } else {
                VatsEffectControl::Disable(true);
                VatsEffectControl_bAlwaysRenderMask = false;
                UIUtils::PlayMenuSound("UILoadScreenShaderExit");
            }
        }
    }
}
}   // namespace f4m_1412999d0

// @f4 0x14129bb80
// TMenuFactory<LoadingMenu,&g_pLoadingMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_14129bb90 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class LoadingMenu : public IMenu {
public:
    // LoadingMenu::LoadingMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LoadingMenu* LoadingMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLoadingMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LoadingMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LoadingMenu, &g_pLoadingMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x280);  // sizeof(LoadingMenu)
    if (memory) {
        return static_cast<LoadingMenu*>(memory)->LoadingMenu_ctor(message);
    }
    return 0;
}
}   // namespace f4m_14129bb90

// @f4 0x142acb7c0
// `dynamic initializer for 'bDefRenderLoadingMenu''   loadingmenu.cpp:126
namespace f4m_142acb7d0 {
// src: PC_PDB_2019 0x142acb7d0: bDefRenderLoadingMenu. One definition, two functions: its dynamic initializer 0x142acb7d0 and its atexit
// destructor 0x142bf3400.
SettingT<INISettingCollection> bDefRenderLoadingMenu("bDefRenderLoadingMenu:Interface", true);
}   // namespace f4m_142acb7d0

// @f4 0x142acb820
// `dynamic initializer for 'bLoadingModel_PlaySoundLoopDuringAutoSpin''   loadingmenu.cpp:86
namespace f4m_142acb830 {
// src: PC_PDB_2019 0x142acb830: bLoadingModel_PlaySoundLoopDuringAutoSpin. One definition, two functions: its dynamic initializer 0x142acb830 and its atexit
// destructor 0x142bf3440.
SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin("bLoadingModel_PlaySoundLoopDuringAutoSpin:Interface", false);
}   // namespace f4m_142acb830

// @f4 0x142acb880
// `dynamic initializer for 'bUseAllNonDefaultLoadScreensFirst''   loadingmenu.cpp:74
namespace f4m_142acb890 {
// src: PC_PDB_2019 0x142acb890: bUseAllNonDefaultLoadScreensFirst. One definition, two functions: its dynamic initializer 0x142acb890 and its atexit
// destructor 0x142bf3480.
SettingT<INISettingCollection> bUseAllNonDefaultLoadScreensFirst("bUseAllNonDefaultLoadScreensFirst:Interface", false);
}   // namespace f4m_142acb890

// @f4 0x142acc310
// `dynamic initializer for 'fLoadingMenuSceneLightSpotFOV''   loadingmenu.cpp:104
namespace f4m_142acc320 {
// src: PC_PDB_2019 0x142acc320: fLoadingMenuSceneLightSpotFOV. One definition, two functions: its dynamic initializer 0x142acc320 and its atexit
// destructor 0x142bf3a80.
SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV("fLoadingMenuSceneLightSpotFOV:Interface", 10.0f);
}   // namespace f4m_142acc320

// @f4 0x142acc930
// `dynamic initializer for 'fLoadingModel_ThumbstickAxisMin''   loadingmenu.cpp:89
namespace f4m_142acc940 {
// src: PC_PDB_2019 0x142acc940: fLoadingModel_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142acc940 and its atexit
// destructor 0x142bf3e00.
SettingT<INISettingCollection> fLoadingModel_ThumbstickAxisMin("fLoadingModel_ThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142acc940

// @f4 0x142acc9a0
// `dynamic initializer for 'fLoadingModel_ThumbstickToPanSpeed''   loadingmenu.cpp:82
namespace f4m_142acc9b0 {
// src: PC_PDB_2019 0x142acc9b0: fLoadingModel_ThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc9b0 and its atexit
// destructor 0x142bf3e40.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToPanSpeed("fLoadingModel_ThumbstickToPanSpeed:Interface", 0.2f);
}   // namespace f4m_142acc9b0

// @f4 0x142acca80
// `dynamic initializer for 'fLoadingModel_TriggerRepeatRate''   loadingmenu.cpp:90
namespace f4m_142acca90 {
// src: PC_PDB_2019 0x142acca90: fLoadingModel_TriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142acca90 and its atexit
// destructor 0x142bf3ec0.
SettingT<INISettingCollection> fLoadingModel_TriggerRepeatRate("fLoadingModel_TriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142acca90

// @f4 0x142accaf0
// `dynamic initializer for 'fLoadingModel_TriggerZoomSpeed''   loadingmenu.cpp:81
namespace f4m_142accb00 {
// src: PC_PDB_2019 0x142accb00: fLoadingModel_TriggerZoomSpeed. One definition, two functions: its dynamic initializer 0x142accb00 and its atexit
// destructor 0x142bf3f00.
SettingT<INISettingCollection> fLoadingModel_TriggerZoomSpeed("fLoadingModel_TriggerZoomSpeed:Interface", 0.02f);
}   // namespace f4m_142accb00

// @f4 0x142accc00
// `dynamic initializer for 'sForcedLoadScreenEditorID''   loadingmenu.cpp:75
namespace f4m_142accc10 {
// src: PC_PDB_2019 0x142accc10: sForcedLoadScreenEditorID. One definition, two functions: its dynamic initializer 0x142accc10 and its atexit
// destructor 0x142bf3f40.
SettingT<INISettingCollection> sForcedLoadScreenEditorID("sForcedLoadScreenEditorID:Interface", "");
}   // namespace f4m_142accc10

// @f4 0x142accc60
// `dynamic initializer for 'sLoadScreenLUT''   loadingmenu.cpp:128
namespace f4m_142accc70 {
// src: PC_PDB_2019 0x142accc70: sLoadScreenLUT. One definition, two functions: its dynamic initializer 0x142accc70 and its atexit
// destructor 0x142bf3f80.
SettingT<INISettingCollection> sLoadScreenLUT("sLoadScreenLUT:Display", "Textures\\Effects\\LUTs\\LoadingMenuColorLUT.dds");
}   // namespace f4m_142accc70

// @f4 0x142accd60
// `dynamic initializer for 'uLoadingModel_DelayBeforeAutoSpin''   loadingmenu.cpp:84
namespace f4m_142accd70 {
// src: PC_PDB_2019 0x142accd70: uLoadingModel_DelayBeforeAutoSpin. One definition, two functions: its dynamic initializer 0x142accd70 and its atexit
// destructor 0x142bf4010.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeAutoSpin("uLoadingModel_DelayBeforeAutoSpin:Interface", 1000u);
}   // namespace f4m_142accd70

// @f4 0x142accdc0
// `dynamic initializer for 'uLoadingModel_DelayBeforeSoundLoopEnds''   loadingmenu.cpp:85
namespace f4m_142accdd0 {
// src: PC_PDB_2019 0x142accdd0: uLoadingModel_DelayBeforeSoundLoopEnds. One definition, two functions: its dynamic initializer 0x142accdd0 and its atexit
// destructor 0x142bf4050.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds("uLoadingModel_DelayBeforeSoundLoopEnds:Interface", 100u);
}   // namespace f4m_142accdd0

// @f4 0x142bf33f0
// `dynamic atexit destructor for 'bDefRenderLoadingMenu''
namespace f4m_142bf3400 {
// src: PC_PDB_2019 0x142acb7d0: bDefRenderLoadingMenu. One definition, two functions: its dynamic initializer 0x142acb7d0 and its atexit
// destructor 0x142bf3400.
SettingT<INISettingCollection> bDefRenderLoadingMenu("bDefRenderLoadingMenu:Interface", true);
}   // namespace f4m_142bf3400

// @f4 0x142bf3430
// `dynamic atexit destructor for 'bLoadingModel_PlaySoundLoopDuringAutoSpin''
namespace f4m_142bf3440 {
// src: PC_PDB_2019 0x142acb830: bLoadingModel_PlaySoundLoopDuringAutoSpin. One definition, two functions: its dynamic initializer 0x142acb830 and its atexit
// destructor 0x142bf3440.
SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin("bLoadingModel_PlaySoundLoopDuringAutoSpin:Interface", false);
}   // namespace f4m_142bf3440

// @f4 0x142bf3470
// `dynamic atexit destructor for 'bUseAllNonDefaultLoadScreensFirst''
namespace f4m_142bf3480 {
// src: PC_PDB_2019 0x142acb890: bUseAllNonDefaultLoadScreensFirst. One definition, two functions: its dynamic initializer 0x142acb890 and its atexit
// destructor 0x142bf3480.
SettingT<INISettingCollection> bUseAllNonDefaultLoadScreensFirst("bUseAllNonDefaultLoadScreensFirst:Interface", false);
}   // namespace f4m_142bf3480

// @f4 0x142bf34b0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2DiffuseColorB''
namespace f4m_142bf34c0 {
// src: PC_PDB_2019 0x142acb910: fLoadingMenuSceneLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acb910 and its atexit
// destructor 0x142bf34c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorB("fLoadingMenuSceneLight2DiffuseColorB:Interface", 0.74f);
}   // namespace f4m_142bf34c0

// @f4 0x142bf34f0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2DiffuseColorG''
namespace f4m_142bf3500 {
// src: PC_PDB_2019 0x142acb980: fLoadingMenuSceneLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acb980 and its atexit
// destructor 0x142bf3500.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorG("fLoadingMenuSceneLight2DiffuseColorG:Interface", 0.78f);
}   // namespace f4m_142bf3500

// @f4 0x142bf3530
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2DiffuseColorR''
namespace f4m_142bf3540 {
// src: PC_PDB_2019 0x142acb9f0: fLoadingMenuSceneLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acb9f0 and its atexit
// destructor 0x142bf3540.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorR("fLoadingMenuSceneLight2DiffuseColorR:Interface", 0.64f);
}   // namespace f4m_142bf3540

// @f4 0x142bf3570
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2DimmerValue''
namespace f4m_142bf3580 {
// src: PC_PDB_2019 0x142acba60: fLoadingMenuSceneLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acba60 and its atexit
// destructor 0x142bf3580.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DimmerValue("fLoadingMenuSceneLight2DimmerValue:Interface", 12.0f);
}   // namespace f4m_142bf3580

// @f4 0x142bf35b0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2Radius''
namespace f4m_142bf35c0 {
// src: PC_PDB_2019 0x142acbad0: fLoadingMenuSceneLight2Radius. One definition, two functions: its dynamic initializer 0x142acbad0 and its atexit
// destructor 0x142bf35c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Radius("fLoadingMenuSceneLight2Radius:Interface", 4000.0f);
}   // namespace f4m_142bf35c0

// @f4 0x142bf35f0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2SpotFOV''
namespace f4m_142bf3600 {
// src: PC_PDB_2019 0x142acbb40: fLoadingMenuSceneLight2SpotFOV. One definition, two functions: its dynamic initializer 0x142acbb40 and its atexit
// destructor 0x142bf3600.
SettingT<INISettingCollection> fLoadingMenuSceneLight2SpotFOV("fLoadingMenuSceneLight2SpotFOV:Interface", 10.0f);
}   // namespace f4m_142bf3600

// @f4 0x142bf3630
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2X''
namespace f4m_142bf3640 {
// src: PC_PDB_2019 0x142acbbb0: fLoadingMenuSceneLight2X. One definition, two functions: its dynamic initializer 0x142acbbb0 and its atexit
// destructor 0x142bf3640.
SettingT<INISettingCollection> fLoadingMenuSceneLight2X("fLoadingMenuSceneLight2X:Interface", 1450.0f);
}   // namespace f4m_142bf3640

// @f4 0x142bf3670
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2Y''
namespace f4m_142bf3680 {
// src: PC_PDB_2019 0x142acbc20: fLoadingMenuSceneLight2Y. One definition, two functions: its dynamic initializer 0x142acbc20 and its atexit
// destructor 0x142bf3680.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Y("fLoadingMenuSceneLight2Y:Interface", 2400.0f);
}   // namespace f4m_142bf3680

// @f4 0x142bf36b0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight2Z''
namespace f4m_142bf36c0 {
// src: PC_PDB_2019 0x142acbc90: fLoadingMenuSceneLight2Z. One definition, two functions: its dynamic initializer 0x142acbc90 and its atexit
// destructor 0x142bf36c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Z("fLoadingMenuSceneLight2Z:Interface", 1700.0f);
}   // namespace f4m_142bf36c0

// @f4 0x142bf36f0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3DiffuseColorB''
namespace f4m_142bf3700 {
// src: PC_PDB_2019 0x142acbd00: fLoadingMenuSceneLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acbd00 and its atexit
// destructor 0x142bf3700.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorB("fLoadingMenuSceneLight3DiffuseColorB:Interface", 0.74f);
}   // namespace f4m_142bf3700

// @f4 0x142bf3730
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3DiffuseColorG''
namespace f4m_142bf3740 {
// src: PC_PDB_2019 0x142acbd70: fLoadingMenuSceneLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acbd70 and its atexit
// destructor 0x142bf3740.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorG("fLoadingMenuSceneLight3DiffuseColorG:Interface", 0.82f);
}   // namespace f4m_142bf3740

// @f4 0x142bf3770
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3DiffuseColorR''
namespace f4m_142bf3780 {
// src: PC_PDB_2019 0x142acbde0: fLoadingMenuSceneLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acbde0 and its atexit
// destructor 0x142bf3780.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorR("fLoadingMenuSceneLight3DiffuseColorR:Interface", 0.8f);
}   // namespace f4m_142bf3780

// @f4 0x142bf37b0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3DimmerValue''
namespace f4m_142bf37c0 {
// src: PC_PDB_2019 0x142acbe50: fLoadingMenuSceneLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acbe50 and its atexit
// destructor 0x142bf37c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DimmerValue("fLoadingMenuSceneLight3DimmerValue:Interface", 1.2f);
}   // namespace f4m_142bf37c0

// @f4 0x142bf37f0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3Radius''
namespace f4m_142bf3800 {
// src: PC_PDB_2019 0x142acbec0: fLoadingMenuSceneLight3Radius. One definition, two functions: its dynamic initializer 0x142acbec0 and its atexit
// destructor 0x142bf3800.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Radius("fLoadingMenuSceneLight3Radius:Interface", 5000.0f);
}   // namespace f4m_142bf3800

// @f4 0x142bf3830
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3SpotFOV''
namespace f4m_142bf3840 {
// src: PC_PDB_2019 0x142acbf30: fLoadingMenuSceneLight3SpotFOV. One definition, two functions: its dynamic initializer 0x142acbf30 and its atexit
// destructor 0x142bf3840.
SettingT<INISettingCollection> fLoadingMenuSceneLight3SpotFOV("fLoadingMenuSceneLight3SpotFOV:Interface", 10.0f);
}   // namespace f4m_142bf3840

// @f4 0x142bf3870
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3X''
namespace f4m_142bf3880 {
// src: PC_PDB_2019 0x142acbfa0: fLoadingMenuSceneLight3X. One definition, two functions: its dynamic initializer 0x142acbfa0 and its atexit
// destructor 0x142bf3880.
SettingT<INISettingCollection> fLoadingMenuSceneLight3X("fLoadingMenuSceneLight3X:Interface", 400.0f);
}   // namespace f4m_142bf3880

// @f4 0x142bf38b0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3Y''
namespace f4m_142bf38c0 {
// src: PC_PDB_2019 0x142acc010: fLoadingMenuSceneLight3Y. One definition, two functions: its dynamic initializer 0x142acc010 and its atexit
// destructor 0x142bf38c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Y("fLoadingMenuSceneLight3Y:Interface", -800.0f);
}   // namespace f4m_142bf38c0

// @f4 0x142bf38f0
// `dynamic atexit destructor for 'fLoadingMenuSceneLight3Z''
namespace f4m_142bf3900 {
// src: PC_PDB_2019 0x142acc080: fLoadingMenuSceneLight3Z. One definition, two functions: its dynamic initializer 0x142acc080 and its atexit
// destructor 0x142bf3900.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Z("fLoadingMenuSceneLight3Z:Interface", 220.0f);
}   // namespace f4m_142bf3900

// @f4 0x142bf3930
// `dynamic atexit destructor for 'fLoadingMenuSceneLightDiffuseColorB''
namespace f4m_142bf3940 {
// src: PC_PDB_2019 0x142acc0f0: fLoadingMenuSceneLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acc0f0 and its atexit
// destructor 0x142bf3940.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorB("fLoadingMenuSceneLightDiffuseColorB:Interface", 0.9f);
}   // namespace f4m_142bf3940

// @f4 0x142bf3970
// `dynamic atexit destructor for 'fLoadingMenuSceneLightDiffuseColorG''
namespace f4m_142bf3980 {
// src: PC_PDB_2019 0x142acc160: fLoadingMenuSceneLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acc160 and its atexit
// destructor 0x142bf3980.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorG("fLoadingMenuSceneLightDiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142bf3980

// @f4 0x142bf39b0
// `dynamic atexit destructor for 'fLoadingMenuSceneLightDiffuseColorR''
namespace f4m_142bf39c0 {
// src: PC_PDB_2019 0x142acc1d0: fLoadingMenuSceneLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acc1d0 and its atexit
// destructor 0x142bf39c0.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorR("fLoadingMenuSceneLightDiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142bf39c0

// @f4 0x142bf39f0
// `dynamic atexit destructor for 'fLoadingMenuSceneLightDimmerValue''
namespace f4m_142bf3a00 {
// src: PC_PDB_2019 0x142acc240: fLoadingMenuSceneLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acc240 and its atexit
// destructor 0x142bf3a00.
SettingT<INISettingCollection> fLoadingMenuSceneLightDimmerValue("fLoadingMenuSceneLightDimmerValue:Interface", 8.5f);
}   // namespace f4m_142bf3a00

// @f4 0x142bf3a30
// `dynamic atexit destructor for 'fLoadingMenuSceneLightRadius''
namespace f4m_142bf3a40 {
// src: PC_PDB_2019 0x142acc2b0: fLoadingMenuSceneLightRadius. One definition, two functions: its dynamic initializer 0x142acc2b0 and its atexit
// destructor 0x142bf3a40.
SettingT<INISettingCollection> fLoadingMenuSceneLightRadius("fLoadingMenuSceneLightRadius:Interface", 5000.0f);
}   // namespace f4m_142bf3a40

// @f4 0x142bf3a70
// `dynamic atexit destructor for 'fLoadingMenuSceneLightSpotFOV''
namespace f4m_142bf3a80 {
// src: PC_PDB_2019 0x142acc320: fLoadingMenuSceneLightSpotFOV. One definition, two functions: its dynamic initializer 0x142acc320 and its atexit
// destructor 0x142bf3a80.
SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV("fLoadingMenuSceneLightSpotFOV:Interface", 10.0f);
}   // namespace f4m_142bf3a80

// @f4 0x142bf3ab0
// `dynamic atexit destructor for 'fLoadingMenuSceneLightX''
namespace f4m_142bf3ac0 {
// src: PC_PDB_2019 0x142acc390: fLoadingMenuSceneLightX. One definition, two functions: its dynamic initializer 0x142acc390 and its atexit
// destructor 0x142bf3ac0.
SettingT<INISettingCollection> fLoadingMenuSceneLightX("fLoadingMenuSceneLightX:Interface", -1800.0f);
}   // namespace f4m_142bf3ac0

// @f4 0x142bf3af0
// `dynamic atexit destructor for 'fLoadingMenuSceneLightY''
namespace f4m_142bf3b00 {
// src: PC_PDB_2019 0x142acc400: fLoadingMenuSceneLightY. One definition, two functions: its dynamic initializer 0x142acc400 and its atexit
// destructor 0x142bf3b00.
SettingT<INISettingCollection> fLoadingMenuSceneLightY("fLoadingMenuSceneLightY:Interface", 1000.0f);
}   // namespace f4m_142bf3b00

// @f4 0x142bf3b30
// `dynamic atexit destructor for 'fLoadingMenuSceneLightZ''
namespace f4m_142bf3b40 {
// src: PC_PDB_2019 0x142acc470: fLoadingMenuSceneLightZ. One definition, two functions: its dynamic initializer 0x142acc470 and its atexit
// destructor 0x142bf3b40.
SettingT<INISettingCollection> fLoadingMenuSceneLightZ("fLoadingMenuSceneLightZ:Interface", 1500.0f);
}   // namespace f4m_142bf3b40

// @f4 0x142bf3b70
// `dynamic atexit destructor for 'fLoadingModel_DefaultSpinRate''
namespace f4m_142bf3b80 {
// src: PC_PDB_2019 0x142acc4e0: fLoadingModel_DefaultSpinRate. One definition, two functions: its dynamic initializer 0x142acc4e0 and its atexit
// destructor 0x142bf3b80.
SettingT<INISettingCollection> fLoadingModel_DefaultSpinRate("fLoadingModel_DefaultSpinRate:Interface", 0.08f);
}   // namespace f4m_142bf3b80

// @f4 0x142bf3bb0
// `dynamic atexit destructor for 'fLoadingModel_KeyToPanSpeed''
namespace f4m_142bf3bc0 {
// src: PC_PDB_2019 0x142acc550: fLoadingModel_KeyToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc550 and its atexit
// destructor 0x142bf3bc0.
SettingT<INISettingCollection> fLoadingModel_KeyToPanSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.005f);
}   // namespace f4m_142bf3bc0

// @f4 0x142bf3bf0
// `dynamic atexit destructor for 'fLoadingModel_MaxScreenThresholdX''
namespace f4m_142bf3c00 {
// src: PC_PDB_2019 0x142acc5c0: fLoadingModel_MaxScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc5c0 and its atexit
// destructor 0x142bf3c00.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdX("fLoadingModel_MaxScreenThresholdX:Interface", 0.85f);
}   // namespace f4m_142bf3c00

// @f4 0x142bf3c30
// `dynamic atexit destructor for 'fLoadingModel_MaxScreenThresholdY''
namespace f4m_142bf3c40 {
// src: PC_PDB_2019 0x142acc630: fLoadingModel_MaxScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc630 and its atexit
// destructor 0x142bf3c40.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdY("fLoadingModel_MaxScreenThresholdX:Interface", 0.65f);
}   // namespace f4m_142bf3c40

// @f4 0x142bf3c70
// `dynamic atexit destructor for 'fLoadingModel_MaxZoomDistance''
namespace f4m_142bf3c80 {
// src: PC_PDB_2019 0x142acc6a0: fLoadingModel_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142acc6a0 and its atexit
// destructor 0x142bf3c80.
SettingT<INISettingCollection> fLoadingModel_MaxZoomDistance("fLoadingModel_MaxZoomDistance:Interface", 1.0f);
}   // namespace f4m_142bf3c80

// @f4 0x142bf3cb0
// `dynamic atexit destructor for 'fLoadingModel_MinScreenThresholdX''
namespace f4m_142bf3cc0 {
// src: PC_PDB_2019 0x142acc710: fLoadingModel_MinScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc710 and its atexit
// destructor 0x142bf3cc0.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdX("fLoadingModel_MinScreenThresholdX:Interface", 0.15f);
}   // namespace f4m_142bf3cc0

// @f4 0x142bf3cf0
// `dynamic atexit destructor for 'fLoadingModel_MinScreenThresholdY''
namespace f4m_142bf3d00 {
// src: PC_PDB_2019 0x142acc780: fLoadingModel_MinScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc780 and its atexit
// destructor 0x142bf3d00.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdY("fLoadingModel_MinScreenThresholdX:Interface", 0.35f);
}   // namespace f4m_142bf3d00

// @f4 0x142bf3d30
// `dynamic atexit destructor for 'fLoadingModel_MinZoomDistance''
namespace f4m_142bf3d40 {
// src: PC_PDB_2019 0x142acc7f0: fLoadingModel_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142acc7f0 and its atexit
// destructor 0x142bf3d40.
SettingT<INISettingCollection> fLoadingModel_MinZoomDistance("fLoadingModel_MinZoomDistance:Interface", -1.0f);
}   // namespace f4m_142bf3d40

// @f4 0x142bf3d70
// `dynamic atexit destructor for 'fLoadingModel_MouseToRotateSpeed''
namespace f4m_142bf3d80 {
// src: PC_PDB_2019 0x142acc860: fLoadingModel_MouseToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acc860 and its atexit
// destructor 0x142bf3d80.
SettingT<INISettingCollection> fLoadingModel_MouseToRotateSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.1f);
}   // namespace f4m_142bf3d80

// @f4 0x142bf3db0
// `dynamic atexit destructor for 'fLoadingModel_MouseToZoomSpeed''
namespace f4m_142bf3dc0 {
// src: PC_PDB_2019 0x142acc8d0: fLoadingModel_MouseToZoomSpeed. One definition, two functions: its dynamic initializer 0x142acc8d0 and its atexit
// destructor 0x142bf3dc0.
SettingT<INISettingCollection> fLoadingModel_MouseToZoomSpeed("fLoadingModel_MouseToZoomSpeed:Interface", 0.025f);
}   // namespace f4m_142bf3dc0

// @f4 0x142bf3df0
// `dynamic atexit destructor for 'fLoadingModel_ThumbstickAxisMin''
namespace f4m_142bf3e00 {
// src: PC_PDB_2019 0x142acc940: fLoadingModel_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142acc940 and its atexit
// destructor 0x142bf3e00.
SettingT<INISettingCollection> fLoadingModel_ThumbstickAxisMin("fLoadingModel_ThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142bf3e00

// @f4 0x142bf3e30
// `dynamic atexit destructor for 'fLoadingModel_ThumbstickToPanSpeed''
namespace f4m_142bf3e40 {
// src: PC_PDB_2019 0x142acc9b0: fLoadingModel_ThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc9b0 and its atexit
// destructor 0x142bf3e40.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToPanSpeed("fLoadingModel_ThumbstickToPanSpeed:Interface", 0.2f);
}   // namespace f4m_142bf3e40

// @f4 0x142bf3e70
// `dynamic atexit destructor for 'fLoadingModel_ThumbstickToRotateSpeed''
namespace f4m_142bf3e80 {
// src: PC_PDB_2019 0x142acca20: fLoadingModel_ThumbstickToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acca20 and its atexit
// destructor 0x142bf3e80.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToRotateSpeed("fLoadingModel_ThumbstickToRotateSpeed:Interface", 0.6f);
}   // namespace f4m_142bf3e80

// @f4 0x142bf3eb0
// `dynamic atexit destructor for 'fLoadingModel_TriggerRepeatRate''
namespace f4m_142bf3ec0 {
// src: PC_PDB_2019 0x142acca90: fLoadingModel_TriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142acca90 and its atexit
// destructor 0x142bf3ec0.
SettingT<INISettingCollection> fLoadingModel_TriggerRepeatRate("fLoadingModel_TriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142bf3ec0

// @f4 0x142bf3ef0
// `dynamic atexit destructor for 'fLoadingModel_TriggerZoomSpeed''
namespace f4m_142bf3f00 {
// src: PC_PDB_2019 0x142accb00: fLoadingModel_TriggerZoomSpeed. One definition, two functions: its dynamic initializer 0x142accb00 and its atexit
// destructor 0x142bf3f00.
SettingT<INISettingCollection> fLoadingModel_TriggerZoomSpeed("fLoadingModel_TriggerZoomSpeed:Interface", 0.02f);
}   // namespace f4m_142bf3f00

// @f4 0x142bf3f30
// `dynamic atexit destructor for 'sForcedLoadScreenEditorID''
namespace f4m_142bf3f40 {
// src: PC_PDB_2019 0x142accc10: sForcedLoadScreenEditorID. One definition, two functions: its dynamic initializer 0x142accc10 and its atexit
// destructor 0x142bf3f40.
SettingT<INISettingCollection> sForcedLoadScreenEditorID("sForcedLoadScreenEditorID:Interface", "");
}   // namespace f4m_142bf3f40

// @f4 0x142bf3f70
// `dynamic atexit destructor for 'sLoadScreenLUT''
namespace f4m_142bf3f80 {
// src: PC_PDB_2019 0x142accc70: sLoadScreenLUT. One definition, two functions: its dynamic initializer 0x142accc70 and its atexit
// destructor 0x142bf3f80.
SettingT<INISettingCollection> sLoadScreenLUT("sLoadScreenLUT:Display", "Textures\\Effects\\LUTs\\LoadingMenuColorLUT.dds");
}   // namespace f4m_142bf3f80

// @f4 0x142bf4000
// `dynamic atexit destructor for 'uLoadingModel_DelayBeforeAutoSpin''
namespace f4m_142bf4010 {
// src: PC_PDB_2019 0x142accd70: uLoadingModel_DelayBeforeAutoSpin. One definition, two functions: its dynamic initializer 0x142accd70 and its atexit
// destructor 0x142bf4010.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeAutoSpin("uLoadingModel_DelayBeforeAutoSpin:Interface", 1000u);
}   // namespace f4m_142bf4010

// @f4 0x142bf4040
// `dynamic atexit destructor for 'uLoadingModel_DelayBeforeSoundLoopEnds''
namespace f4m_142bf4050 {
// src: PC_PDB_2019 0x142accdd0: uLoadingModel_DelayBeforeSoundLoopEnds. One definition, two functions: its dynamic initializer 0x142accdd0 and its atexit
// destructor 0x142bf4050.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds("uLoadingModel_DelayBeforeSoundLoopEnds:Interface", 100u);
}   // namespace f4m_142bf4050
