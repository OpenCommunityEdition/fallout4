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
