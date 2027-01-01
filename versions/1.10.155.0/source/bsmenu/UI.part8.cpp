#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include <new>
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSScrapArray.h"
#include <xmmintrin.h>

// @f4 0x1420419b0
// UI::UI   ui.cpp:88
namespace f4m_1420419c0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct UIArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  UIArray() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
  }
};
struct UILock {
  volatile BSSpinLock lock;
  UILock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
template <class Event> struct MenuEventSource {
  UILock lock;
  UIArray sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  MenuEventSource() : notifying(false) {}
};
class UI;
extern UI *DAT_1458d0898;
struct UISingletonStorage {};
struct UISingletonTraits {};
struct UISingleton : UISingletonTraits, UISingletonStorage {
  UISingleton();
};
struct InputEvent;
class BSInputEventReceiver {
public:
  virtual void PerformInputProcessing(const InputEvent *) = 0;
  unsigned currInputTimeCount;
  BSInputEventReceiver() : currInputTimeCount(~0u) {}
};
struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;
struct MenuMapEntry;
struct MenuAtomicCounter {
  unsigned value;
  MenuAtomicCounter(unsigned n = 0) : value(n) {}
};
extern const char DAT_143865e28;
struct MenuMap {
  unsigned __int64 allocatorState;
  unsigned reserved, capacity, freeCount, lastFree;
  const void *end;
  void *allocator;
  MenuMapEntry *entries;
  MenuMap()
      : capacity(0), freeCount(0), lastFree(0), end(&DAT_143865e28),
        entries(0) {}
};
struct UITimer {
  __int64 highPrecisionInitTime;
  float clamp, clampRemainder, delta, realTimeDelta;
  unsigned __int64 lastTime, firstTime, disabledLastTime, disabledFirstTime;
  unsigned disableCounter;
  bool useGlobalTimeMultiplierTarget;
  UITimer(bool start);
};
extern void BSTimer_Init(UITimer *, bool);
inline UITimer::UITimer(bool start) { BSTimer_Init(this, start); }
struct UIMessageQueue;
extern UIMessageQueue DAT_1465774d0;
extern UIMessageQueue *DAT_1458d0ac8;
extern UIMessageQueue *UIMessageQueue_ctor(UIMessageQueue *);
extern __declspec(thread) unsigned etMemContextS;
struct UIMemoryContext {
  unsigned old;
  UIMemoryContext() : old(etMemContextS) { etMemContextS = 66; }
  void restore() const { etMemContextS = old; }
};
// src: RTTI identifies UI and its input receiver base.
class UI : public UISingleton,
           public BSInputEventReceiver,
           public MenuEventSource<MenuOpenCloseEvent>,
           public MenuEventSource<MenuModeChangeEvent>,
           public MenuEventSource<MenuModeCounterChangedEvent>,
           public MenuEventSource<TutorialEvent> {
public:
  UI();
  virtual void PerformInputProcessing(const InputEvent *);
  virtual ~UI();
  UIArray releasedMovies, menuStack;
  MenuMap menuMap;
  UILock processMessagesLock;
  unsigned menuMode;
  MenuAtomicCounter itemMenuMode, pauseMenuDisableCt;
  unsigned freezeFrameMenuBG, freezeFramePause;
  unsigned savingDisabled, disablesCompanion, largeCacheRenderModeCount,
      movementToDirectionalCount;
  UITimer timer;
  bool menuSystemVisible, closingAllMenus, freezeFrameScreenshotReady;
};
inline UISingleton::UISingleton() { DAT_1458d0898 = static_cast<UI *>(this); }
UI::UI()
    : menuMode(0), itemMenuMode(0), pauseMenuDisableCt(0), freezeFrameMenuBG(0),
      freezeFramePause(0), savingDisabled(0), disablesCompanion(0),
      largeCacheRenderModeCount(0), movementToDirectionalCount(0), timer(false),
      menuSystemVisible(true), closingAllMenus(false),
      freezeFrameScreenshotReady(false) {
  UIMemoryContext context;
  if (!DAT_1458d0ac8)
    DAT_1458d0ac8 = UIMessageQueue_ctor(&DAT_1465774d0);
  context.restore();
}
}   // namespace f4m_1420419c0

// @f4 0x142042040
// UI::OnEnterExitItemMenu   ui.cpp:151
namespace f4m_142042050 {
struct FUN_142042050_Struct
{
    uint8_t unk00[0x1e4];
    volatile long refCount;
};

extern "C" void UI_OnEnterExitItemMenu(FUN_142042050_Struct* self, uint8_t flag)
{
    if (flag != 0)
    {
        _InterlockedIncrement(&self->refCount);
        return;
    }

    _InterlockedDecrement(&self->refCount);
}
}   // namespace f4m_142042050

// @f4 0x142042060
// UI::IsMenuVisible   ui.cpp:1121
namespace f4m_142042070 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiStart);
}

namespace Scaleform {
    class RefCountVImpl {
    public:
        void AddRef();
        void Release();

        void* pVtbl;
        int32_t iRefCount;
    };

}

class IMenu : public Scaleform::RefCountVImpl {
public:
    uint8_t kMovieData[0x48];   // movie view, menu object and depth data
    uint32_t uiMenuFlags;       // 0x58
    uint8_t kInputData[0x5];
    bool bMenuVisible;          // 0x61
};

struct UIMenuEntry {
    IMenu* spMenu;
    void* pCreateFunc;
    void* pUnused;
};

struct UIMenuMapEntry {
    BSFixedString kKey;
    UIMenuEntry kValue;
    UIMenuMapEntry* pNext;
};

class UIMenuMap {
public:
    UIMenuMapEntry* Find(const BSFixedString& arKey, unsigned int auiHash) const
    {
        UIMenuMapEntry* pFound = 0;
        if (pEntries) {
            UIMenuMapEntry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey.pData == arKey.pData) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiCapacity;        // 0x0c
    uint32_t uiPad10;
    uint32_t uiPad14;
    UIMenuMapEntry* pSentinel;  // 0x18
    void* pAllocatorPad;
    UIMenuMapEntry* pEntries;   // 0x28
};

extern BSReadWriteLock DAT_1465774b8;

class UI {
public:
    bool IsMenuVisible(const BSFixedString& aMenuName);

    uint8_t kBaseData[0x1a8];
    UIMenuMap MenuMap;          // 0x1a8
};

// src: PC_PDB_2019 0x142042070
bool UI::IsMenuVisible(const BSFixedString& aMenuName)
{
    IMenu* pMenu = 0;
    DAT_1465774b8.LockForRead();

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aMenuName.pData, 0);

    UIMenuMapEntry* pFound = MenuMap.Find(aMenuName, uiHash);

    if (pFound) {
        if (pFound->kValue.spMenu)
            pFound->kValue.spMenu->AddRef();
        pMenu = pFound->kValue.spMenu;
    }
    DAT_1465774b8.UnlockRead();

    bool bVisible = pMenu && (pMenu->uiMenuFlags & 0x40) > 0 && pMenu->bMenuVisible;
    if (pMenu)
        pMenu->Release();
    return bVisible;
}
}   // namespace f4m_142042070

// @f4 0x142042150
// UI::GetMenuOpen   ui.cpp:1138
namespace f4m_142042160 {
struct Item {
    char pad00[0x58];
    unsigned char flags; // +0x58
};
struct Entry {
    __int64 key;      // +0x00
    Item* value;      // +0x08
    char pad10[0x10];
    Entry* next;      // +0x20
};
struct Owner {
    char pad000[0x1B4];
    unsigned int capacity; // +0x1B4 (power of two)
    char pad1B8[0x08];
    Entry* sentinel;       // +0x1C0 end-of-chain sentinel
    char pad1C8[0x08];
    Entry* entries;        // +0x1D0 bucket array
};
struct It { Entry* e; Entry* end; };

extern unsigned char g_1465774b8[]; // lock guarding the map
void BSCRC32_GenerateCRC(int* outHash, __int64 key, int seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void Scaleform_RefCountImpl_AddRef(Item* item, Entry* entries);
void Scaleform_RefCountImpl_Release(Item* item);

inline It Find(Owner* owner, const __int64* keyPtr, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = owner->entries;
    if (!entries) return r;
    Entry* e = &entries[(owner->capacity - 1) & hash];
    if (!e || !e->next) return r;
    __int64 key = *keyPtr; // Q14: key is re-read here, after the empty-bucket checks
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != owner->sentinel);
    return r;
}

int UI_GetMenuOpen(Owner* ownerArg, __int64* keyArg)
{
    Owner* owner = ownerArg; // Q14: copying the parameters frees their home slots for the hash local
    __int64* keyPtr = keyArg;
    int hash;
    Item* item = 0;

    BSReadWriteLock_LockForRead(g_1465774b8);
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    It it = Find(owner, keyPtr, hash);
    if (it.e) {
        if (it.e->value) Scaleform_RefCountImpl_AddRef(it.e->value, owner->entries);
        item = it.e->value;
    }
    BSReadWriteLock_UnlockRead(g_1465774b8);

    unsigned char result = (item && (unsigned char)(item->flags & 0x40) > 0) ? 1 : 0; // Q14: unsigned byte compare gives the original jbe
    if (item) Scaleform_RefCountImpl_Release(item);
    return result;
}
}   // namespace f4m_142042160

// @f4 0x142042240
// UI::GetMenuOpen   ui.cpp:1154
namespace f4m_142042250 {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void BSTArray_ForEach(void* self, void* args);
extern "C" char DAT_1465774b0;

struct Cls_142042250 {
    uint8_t unk00[0x190];
};

struct Args_142042250 {
    void* unk00;
    void* unk08;
};

extern "C" uint8_t UI_GetMenuOpen_2(Cls_142042250* self, void* arg)
{
    BSReadWriteLock_LockForRead(&DAT_1465774b0);
    uint8_t flag = 0;
    Args_142042250 args;
    args.unk00 = &flag;
    args.unk08 = arg;
    BSTArray_ForEach(&self->unk00[0x190], &args);
    uint8_t result = flag;
    BSReadWriteLock_UnlockRead(&DAT_1465774b0);
    return result;
}
}   // namespace f4m_142042250

// @f4 0x1420437a0
// UI::BeginRender   ui.cpp:1000
namespace f4m_1420437b0 {
struct Menu;
struct MenuRenderer;

struct InterfaceManager
{
    void* vtable;
    void* inputManager;
    void* menuStack;
    MenuRenderer* renderer;
};

struct MenuRefreshVisitor
{
};

extern InterfaceManager* DAT_1458de410;
extern __declspec(thread) int32_t etMemContextS;

void BSScaleformRenderer_BeginFrame(MenuRenderer* renderer);
void UI_RemoveMoviesQueuedForRemoval(Menu* menu);
void UI_EnumerateMenuStack(Menu* menu, const MenuRefreshVisitor& visitor);

void UI_BeginRender(Menu* menu)
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x42;

    BSScaleformRenderer_BeginFrame(DAT_1458de410->renderer);
    UI_RemoveMoviesQueuedForRemoval(menu);
    const MenuRefreshVisitor visitor;
    UI_EnumerateMenuStack(menu, visitor);

    *context = previous;
}
}   // namespace f4m_1420437b0

// @f4 0x142043820
// UI::CustomRendererHasQuads   ui.cpp:905
namespace f4m_142043830 {
void UI_EnumerateMenuStack_2(void* object, void** data);

bool UI_CustomRendererHasQuads(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    UI_EnumerateMenuStack_2(object, data);
    return result;
}
}   // namespace f4m_142043830

// @f4 0x142043860
// UI::CustomRenderHasMenus   ui.cpp:925
namespace f4m_142043870 {
void UI_EnumerateMenuStack_3(void* object, void** data);

bool UI_CustomRenderHasMenus(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    UI_EnumerateMenuStack_3(object, data);
    return result;
}
}   // namespace f4m_142043870

// @f4 0x1420438a0
// UI::CopyQuadsToCustomRenderer   ui.cpp:945
namespace f4m_1420438b0 {
void UI_EnumerateMenuStack_4(void* object, void** data);

bool UI_CopyQuadsToCustomRenderer(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    UI_EnumerateMenuStack_4(object, data);
    return result;
}
}   // namespace f4m_1420438b0

// @f4 0x1420438e0
// UI::ImageSpace_RenderMenus   ui.cpp:970
namespace f4m_1420438f0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Manager_1420438f0 { char pad[0x18]; void* inner; };
extern Manager_1420438f0* DAT_1458de410;

void BSScaleformRenderer_SetCurrentRenderTarget(void* inner) throw();

struct Capture_1420438f0
{
    bool* result;
    bool* flag;
    void* arg;
};

void UI_EnumerateMenuStack_5(void* self, Capture_1420438f0* capture) throw();

struct Owner_1420438f0
{
    bool UI_ImageSpace_RenderMenus(void* arg, bool flag);
};

bool Owner_1420438f0::UI_ImageSpace_RenderMenus(void* arg, bool flag)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x45;
    BSScaleformRenderer_SetCurrentRenderTarget(DAT_1458de410->inner);
    bool result = false;
    Capture_1420438f0 capture = { &result, &flag, arg };
    UI_EnumerateMenuStack_5(this, &capture);
    bool r = result;
    etMemContextS = saved;
    return r;
}
}   // namespace f4m_1420438f0

// @f4 0x142043970
// UI::ScreenSpace_SetRenderTarget   ui.cpp:1025
namespace f4m_142043980 {
namespace BSGraphics {
// src: PC_PDB_2019 0x141d0b770
class Renderer {
public:
    void ResetState();
    void SetClearColor(float red, float green, float blue, float alpha);
    void Flush();
};

// src: Reasoned names for render target setup arguments.
enum SetRenderTargetMode {
    PreserveTarget = 0,
    ClearTarget = 3
};

// src: PC_PDB_2019 0x141d318b0
class RenderTargetManager {
public:
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    int QCurrentRenderTarget() const;
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentViewportForceToRenderTargetDimensions();
};

// src: Reasoned names from the change to the cached blend state.
struct RendererShadowState {
    enum DirtyFlag {
        AlphaBlendDirty = 4
    };

    unsigned int dirtyFlags;
    std::aligned_storage<0xa4, 4>::type otherState;
    unsigned int alphaBlendMode;

    // src: Reasoned name for the cached blend mode update.
    void SetAlphaBlendMode(unsigned int mode)
    {
        if (alphaBlendMode != mode) {
            dirtyFlags |= AlphaBlendDirty;
            alphaBlendMode = mode;
        }
    }
};

// src: Reasoned layout of the per-thread render context.
class Context {
public:
    std::aligned_storage<0x1b70, 16>::type contextData;
    RendererShadowState shadowState;
};
}

// src: Reasoned name for the availability check when picking the default target.
struct ScreenTargetState {
    std::aligned_storage<0x68, 8>::type screenData;
    void* alternateTarget;
};

// src: PC_PDB_2019 0x14204da70
class BSScaleformRenderer {
public:
    void SetCurrentRenderTarget();
};

// src: PC_PDB_2019 0x142110430
class BSScaleformManager {
public:
    std::aligned_storage<0x18, 8>::type managerData;
    BSScaleformRenderer* renderer;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern ScreenTargetState* ImageSpaceManager_pInstance;
extern BSScaleformManager* DAT_1458de410;

// src: PC_PDB_2019 0x142043980
class UI {
public:
    void ScreenSpace_SetRenderTarget();
};

// src: PC_PDB_2019 0x142043980
void UI::ScreenSpace_SetRenderTarget()
{
    BSGraphics_gRenderer.ResetState();
    BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    BSGraphics::Context* context = BSGraphics_pCurContext;
    BSGraphics::RendererShadowState& state =
        context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
    state.SetAlphaBlendMode(0);

    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::ClearTarget, 0, false);
    if (BSGraphics_gRenderTargetManager.QCurrentRenderTarget() == -1) {
        if (ImageSpaceManager_pInstance->alternateTarget)
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 1, BSGraphics::PreserveTarget);
        else
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0, BSGraphics::PreserveTarget);
    }
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();

    BSGraphics_gRenderer.Flush();
    DAT_1458de410->renderer->SetCurrentRenderTarget();
}
}   // namespace f4m_142043980

// @f4 0x142043a70
// UI::ScreenSpace_RenderMenus   ui.cpp:852
namespace f4m_142043a80 {
struct MenuManager;
struct MenuRefreshVisitor {};

extern __declspec(thread) int32_t etMemContextS;

void UI_ScreenSpace_SetRenderTarget(MenuManager* manager);
void UI_EnumerateMenuStack_6(MenuManager* manager, MenuRefreshVisitor* visitor);
void DebugText_ScaleformDisplayDebugText();

struct AllocationContextScope
{
    int32_t* slot;
    int32_t previous;

    void Enter(int32_t context)
    {
        slot = &etMemContextS;
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { *slot = previous; }
};

void UI_ScreenSpace_RenderMenus(MenuManager* manager)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    UI_ScreenSpace_SetRenderTarget(manager);
    MenuRefreshVisitor visitor;
    UI_EnumerateMenuStack_6(manager, &visitor);
    DebugText_ScaleformDisplayDebugText();

    scope.Leave();
}
}   // namespace f4m_142043a80

// @f4 0x142043ae0
// UI::EndRender   ui.cpp:1049
namespace f4m_142043af0 {
struct Local10;
struct Type_1458de410;

struct Local10
{
	char pad00[0x8];
};

struct Type_1458de410
{
	char pad00[0x18];
	unsigned __int64 u18;
};

extern __declspec(thread) unsigned int etMemContextS;
extern Type_1458de410* DAT_1458de410;
void UI_EnumerateMenuStack_7(unsigned __int64, void*);
void UI_EnumerateMenuStack_8(unsigned __int64, void*);
void BSScaleformRenderer_EndFrame(unsigned __int64);

void UI_EndRender(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x42;
	UI_EnumerateMenuStack_7(auiArg0, &kLocal10);
	UI_EnumerateMenuStack_8(auiArg0, &kLocal10);
	BSScaleformRenderer_EndFrame(DAT_1458de410->u18);
	etMemContextS = v0;
}
}   // namespace f4m_142043af0

// @f4 0x142043b60
// UI::BeginMenuStateChange   ui.cpp:686
namespace f4m_142043b70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class IMenu
{
public:
    void SetCaptureThreadID();
};

struct BSReadWriteLock
{
    void LockForRead();
    void UnlockRead();
    uint32_t m_state[2];
};

struct MenuMapEntry
{
    uint64_t m_key;
    IMenu* m_menu;
    uint64_t m_pad10[2];
    MenuMapEntry* m_next;
};

static bool IsEmptySlot(const MenuMapEntry* cur, const MenuMapEntry* last)
{
    return cur < last && cur->m_next == 0;
}

class MenuMapIterator
{
public:
    MenuMapIterator(MenuMapEntry* cur, MenuMapEntry* last) : m_cur(cur), m_last(last) {}
    bool operator!=(const MenuMapIterator& other) const { return m_cur != other.m_cur; }
    MenuMapEntry& operator*() const { return *m_cur; }
    MenuMapIterator& operator++()
    {
        do
        {
            ++m_cur;
        } while (m_cur < m_last && m_cur->m_next == 0);
        return *this;
    }

    MenuMapEntry* m_cur;
    MenuMapEntry* m_last;
};

struct MenuMap
{
    uint8_t m_pad00[0xc];
    uint32_t m_capacity;
    uint8_t m_pad10[0x18];
    MenuMapEntry* m_entries;

    MenuMapIterator begin()
    {
        MenuMapEntry* first = 0;
        MenuMapEntry* last = 0;
        if (m_entries)
        {
            first = m_entries;
            last = m_entries + m_capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return MenuMapIterator(first, last);
    }

    MenuMapIterator end()
    {
        MenuMapEntry* last = 0;
        if (m_entries)
            last = m_entries + m_capacity;
        return MenuMapIterator(last, last);
    }
};

class UI
{
public:
    void BeginMenuStateChange();

    uint8_t m_pad00[0x1a8];
    MenuMap MenuMap;
};

extern BSReadWriteLock DAT_1465774b8;
extern BSSpinLock DAT_1465774c0;
extern uint32_t currCaptureThreadId;

// src: PC_PDB_2019 0x142043b70
void UI::BeginMenuStateChange()
{
    unsigned long threadId = GetCurrentThreadId();
    if (DAT_1465774c0.owningThread == threadId)
    {
        _InterlockedIncrement((long*)&DAT_1465774c0.lockCount);
    }
    else
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&DAT_1465774c0.lockCount, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        DAT_1465774c0.owningThread = threadId;
        _mm_mfence();
    }

    if (currCaptureThreadId != GetCurrentThreadId())
    {
        DAT_1465774b8.LockForRead();

        for (MenuMapEntry& entry : MenuMap)
        {
            if (entry.m_menu)
                entry.m_menu->SetCaptureThreadID();
        }

        currCaptureThreadId = GetCurrentThreadId();
        DAT_1465774b8.UnlockRead();
    }
}
}   // namespace f4m_142043b70

// @f4 0x142043e10
// UI::IsMenuRegistered   ui.cpp:1102
namespace f4m_142043e20 {
// src: PC_PDB_2019 0x142043e20
// bool UI::IsMenuRegistered(const BSFixedString& aMenuName) (BSMenu/UI.cpp): looks the name up in the menu map
// under the map's read lock.

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

namespace Scaleform {

class RefCountVImpl;
void Scaleform_RefCountImpl_AddRef(RefCountVImpl* object);   // reference count increment
void Scaleform_RefCountImpl_Release(RefCountVImpl* object);   // reference count decrement

// src: Scaleform SDK (RefCountVImpl)
class RefCountVImpl
{
public:
    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

// src: Scaleform SDK (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

}

// src: PC_PDB_2019 (IMenu, reduced)
class IMenu : public Scaleform::RefCountVImpl
{
};

// src: PC_PDB_2019 (UIMenuEntry, reduced)
struct UIMenuEntry
{
    Scaleform::Ptr<IMenu> menu;
    void* create;
    void* unk10;

    UIMenuEntry() : create(0), unk10(0) {}
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, UIMenuEntry>)
struct MenuMapEntry
{
    BSFixedString key;      // 00
    UIMenuEntry value;      // 08
    MenuMapEntry* next;     // 20
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable>, reduced)
struct MenuMap
{
    __forceinline MenuMapEntry* find(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pData, 0);
        MenuMapEntry* pResult = 0;
        if (entries) {
            MenuMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key.pData == key.pData) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const BSFixedString& key, UIMenuEntry& arEntry) const
    {
        MenuMapEntry* pEntry = find(key);
        bool bFound = pEntry != 0;
        if (bFound)
            arEntry.menu = pEntry->value.menu;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;       // 0c
    char unk10[0x8];
    MenuMapEntry* sentinel;      // 18
    char unk20[0x8];
    MenuMapEntry* entries;       // 28
};

extern BSReadWriteLock DAT_1465774b8;   // the menu map's lock

// src: PC_PDB_2019 (UI, reduced)
class UI
{
public:
    bool IsMenuRegistered(const BSFixedString& aMenuName) throw();

    char unk000[0x1a8];
    MenuMap MenuMap;             // 1a8
};

bool UI::IsMenuRegistered(const BSFixedString& aMenuName) throw()
{
    UIMenuEntry entry;
    bool bRegistered;
    {
        BSAutoReadLock lock(DAT_1465774b8);
        bRegistered = MenuMap.GetAt(aMenuName, entry);
    }
    return bRegistered;
}
}   // namespace f4m_142043e20

// @f4 0x142043f20
// UI::CloseAllMenus   ui.cpp:1299
namespace f4m_142043f30 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};

extern void* DAT_1458d0ac8;
extern BSReadWriteLock DAT_1465774b0;
extern BSReadWriteLock DAT_1465774b8;

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
const BSFixedString& InterfaceStrings_QButtonBarMenu();
const BSFixedString& InterfaceStrings_QClosingAllMenus();
const BSFixedString& InterfaceStrings_QCursorMenu();
const BSFixedString& InterfaceStrings_QDebugTextMenu();
const BSFixedString& InterfaceStrings_QHUDMenu();
const BSFixedString& InterfaceStrings_QPowerArmorHUDMenu();
bool UIMessageQueue_HasMessage(void* queue, const BSFixedString& menuName, int32_t messageType);
void BSUIMessageData_SendUIStringMessage(const BSFixedString& menuName, int32_t messageType, const BSFixedString& messageData);

struct UIMenuEntry {
    BSFixedString key;
    void* menu;
    void* createFn;
    void* unk18;
    UIMenuEntry* next;
};

struct UIMenuMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t allocator;
    UIMenuEntry* entries;
};

template <class T>
struct UIMenuArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Find(const T& value) const {
        uint32_t result = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && result == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == value) {
                result = i;
            }
        }
        return result;
    }
};

class UI {
public:
    void CloseAllMenus();

    uint64_t base00[50];
    UIMenuArray<void*> menuStack;
    UIMenuMap menuMap;
    BSSpinLock processMessagesLock;
    uint32_t menuMode;
    uint32_t itemMenuMode;
    uint32_t pauseMenuDisableCount;
    uint32_t freezeFrameMenuBG;
    uint32_t freezeFramePause;
    uint32_t savingDisabled;
    uint32_t disablesCompanion;
    uint32_t largeCacheRenderModeCount;
    uint32_t movementToDirectionalCount;
    uint64_t uiTimer[8];
    bool menuSystemVisible;
    bool closingAllMenus;
    bool freezeFrameScreenshotReady;
};

static inline bool IsEmptySlot(const UIMenuEntry* entry, const UIMenuEntry* end) {
    return entry < end && entry->next == nullptr;
}

// src: PC_PDB_2019 0x142043f30
void UI::CloseAllMenus() {
    BSReadWriteLock_LockForRead(&DAT_1465774b0);
    closingAllMenus = true;
    BSReadWriteLock_LockForRead(&DAT_1465774b8);

    UIMenuEntry* entry = nullptr;
    UIMenuEntry* afterLast = nullptr;
    if (menuMap.entries != nullptr) {
        entry = menuMap.entries;
        afterLast = menuMap.entries + menuMap.capacity;
        while (IsEmptySlot(entry, afterLast)) {
            ++entry;
        }
    }

    UIMenuEntry* end = menuMap.entries != nullptr ? (menuMap.entries + menuMap.capacity) : nullptr;
    while (entry != end) {
        if (entry->key.pData != InterfaceStrings_QHUDMenu().pData
            && entry->key.pData != InterfaceStrings_QPowerArmorHUDMenu().pData
            && entry->key.pData != InterfaceStrings_QDebugTextMenu().pData
            && entry->key.pData != InterfaceStrings_QCursorMenu().pData
            && entry->key.pData != InterfaceStrings_QButtonBarMenu().pData) {
            if (menuStack.Find(entry->menu) != 0xFFFFFFFFu
                || UIMessageQueue_HasMessage(DAT_1458d0ac8, entry->key, 1)) {
                const BSFixedString& closing = InterfaceStrings_QClosingAllMenus();
                BSUIMessageData_SendUIStringMessage(entry->key, 3, closing);
            }
        }

        do {
            ++entry;
        } while (entry < afterLast && entry->next == nullptr);
    }

    BSReadWriteLock_UnlockRead(&DAT_1465774b8);
    BSReadWriteLock_UnlockRead(&DAT_1465774b0);
}
}   // namespace f4m_142043f30

// @f4 0x1420440c0
// UI::UpdateMenuMode   ui.cpp:1353
namespace f4m_1420440d0 {
extern "C" {
    signed int __fastcall BSReadWriteLock_LockForRead(__int64 a1);
    void __fastcall BSReadWriteLock_UnlockRead(__int64 a1);
    __int64 __fastcall BSTEventSource_Notify(__int64 a1, __int64 a2);
    __int64 __fastcall BSTEventSource_Notify_2(__int64 a1, __int64 a2);
    void* __fastcall BSFixedString_ctor(void* a1, __int64* a2) throw();
    void __fastcall BSFixedString_dtor(void* a1) throw();
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

// The shared BSFixedString header declares only pData, so equality is a free operator here.
inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// The shared BSReadWriteLock header declares no methods, so LockForRead/UnlockRead are called by FUN_ names above.

namespace Scaleform {
    // src: Scaleform SDK (class and member names)
    class RefCountVImpl {
    public:
        virtual ~RefCountVImpl() throw();

        void AddRef() throw();
        void Release() throw();
    };

    // src: Scaleform SDK (class name)
    template <class T>
    class Ptr {
    public:
        Ptr() : pObject(nullptr) {}
        Ptr(const Ptr& arPtr) throw() : pObject(arPtr.pObject)
        {
            if (pObject) {
                pObject->AddRef();
            }
        }
        ~Ptr() throw()
        {
            if (pObject) {
                pObject->Release();
            }
        }
        Ptr& operator=(const Ptr& arPtr) throw()
        {
            if (arPtr.pObject) {
                arPtr.pObject->AddRef();
            }
            if (pObject) {
                pObject->Release();
            }
            pObject = arPtr.pObject;
            return *this;
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class IMenu : public Scaleform::RefCountVImpl {
public:
    void ReleaseMenu();

    uint8_t unk08[0x58 - 0x08];
    uint32_t uiMenuFlags;  // 58
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
struct UIMenuEntry {
    Scaleform::Ptr<IMenu> spMenu;  // 00
    void* pCreateFunc;             // 08
    void* pStaticUpdateFunc;       // 10
};

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    Entry* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    unsigned int uiSize;      // 00
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0C
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

extern BSReadWriteLock DAT_1465774b8;  // UI's menu map lock

// The shared BSTEventSource header declares no Notify, so Notify is called by FUN_ names above.

// src: PC_PDB_2019 (class and member names)
class MenuModeChangeEvent {
public:
    MenuModeChangeEvent(const BSFixedString& arMenuName, bool abEnteringMenuMode) throw()
    {
        BSFixedString_ctor(&sMenuName, (__int64*)&arMenuName);
        bEnteringMenuMode = abEnteringMenuMode;
    }

    ~MenuModeChangeEvent() throw()
    {
        BSFixedString_dtor(&sMenuName);
    }

    BSFixedString sMenuName;
    bool bEnteringMenuMode;
};

// src: PC_PDB_2019 (class and member names)
class MenuModeCounterChangedEvent {
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) throw()
    {
        BSFixedString_ctor(&sMenuName, (__int64*)&arMenuName);
        bIncrementing = abIncrementing;
    }

    ~MenuModeCounterChangedEvent() throw()
    {
        BSFixedString_dtor(&sMenuName);
    }

    BSFixedString sMenuName;
    bool bIncrementing;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class UI {
public:
    void UpdateMenuMode(const BSFixedString& arName, bool abEnable);

protected:
    void RemoveMenuEntry(const BSFixedString& arName);

public:
    uint8_t unk00[0x70];
    BSTEventSource<MenuModeChangeEvent> kMenuModeChangeSource;               // 070
    BSTEventSource<MenuModeCounterChangedEvent> kMenuModeCounterChangeSource;  // 0C8
    uint8_t unk120[0x1B0 - 0x120];
    BSTHashMap<BSFixedString, UIMenuEntry> kMenuMap;  // 1B0
    uint8_t unk1D8[0x1E0 - 0x1D8];
    union {
        uint32_t uiMenuMode;       // 1E0
        uint32_t uiMenuModeCopy;   // 1E0
    };
};

// src: PC_PDB_2019 0x1420440d0
void UI::UpdateMenuMode(const BSFixedString& arName, bool abEnable)
{
    typedef BSTHashMap<BSFixedString, UIMenuEntry>::Entry Entry;
    IMenu* pMenu = nullptr;
    Entry* pEntry;
    BSReadWriteLock_LockForRead((__int64)&DAT_1465774b8);
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arName.pData), 0);
    auto findEntry = [&]() -> Entry* {
        Entry* pFound = nullptr;
        if (kMenuMap.pEntries) {
            Entry* pCur = &kMenuMap.pEntries[uiHash & (kMenuMap.uiCapacity - 1)];
            if (pCur && pCur->pNext) {
                do {
                    if (pCur->key == arName) {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->pNext;
                } while (pCur && pCur != kMenuMap.pSentinel);
            }
        }
        return pFound;
    };
    pEntry = findEntry();
    if (pEntry) {
        if (pEntry->value.spMenu.pObject) {
            pEntry->value.spMenu.pObject->AddRef();
        }
        pMenu = pEntry->value.spMenu.pObject;
    }
    BSReadWriteLock_UnlockRead((__int64)&DAT_1465774b8);
    if (pMenu) {
        const bool bPausesGame = (pMenu->uiMenuFlags & 1) > 0;
        if (bPausesGame != abEnable) {
            const uint32_t uiOldMenuMode = uiMenuMode;
            if (abEnable) {
                pMenu->uiMenuFlags |= 1;
                ++uiMenuMode;
                BSTEventSource_Notify_2((__int64)&kMenuModeCounterChangeSource, (__int64)&MenuModeCounterChangedEvent(arName, true));
            } else {
                pMenu->uiMenuFlags &= ~1u;
                --uiMenuMode;
                BSTEventSource_Notify_2((__int64)&kMenuModeCounterChangeSource, (__int64)&MenuModeCounterChangedEvent(arName, false));
            }
            bool bEnteringMenuMode;
            if (uiOldMenuMode == 0) {
                uint32_t uiCurMenuMode = [&]() -> uint32_t {
                    if (abEnable) {
                        return uiMenuMode;
                    }
                    return uiMenuModeCopy;
                }();
                if (uiCurMenuMode == 0) {
                    goto Release;
                }
                bEnteringMenuMode = true;
            } else {
                if (uiMenuMode != 0) {
                    goto Release;
                }
                bEnteringMenuMode = false;
            }
            BSTEventSource_Notify((__int64)&kMenuModeChangeSource, (__int64)&MenuModeChangeEvent(arName, bEnteringMenuMode));
        }
    Release:
        pMenu->Release();
    }
}
}   // namespace f4m_1420440d0

// @f4 0x142044630
// UI::AddToMenuStack   ui.cpp:209
namespace f4m_142044640 {
// src: PC_PDB_2019 0x142044640

class IMenu;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

}

class IMenu {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
};

struct UIMenuEntry {
    Scaleform::Ptr<IMenu> spMenu;
    void* pfCreate;
    void* pfStaticUpdate;
};

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
    uint64_t unk00;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { T* items = static_cast<T*>(data); return items[index]; }
    bool Insert(uint32_t index, const T& item);
    uint32_t Add(const T& item);
};

class UI {
protected:
    void AddToMenuStack(UIMenuEntry& menuEntry);
    void OnMenuStackChanged();
private:
    uint8_t unk000[0x190];
public:
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuStack;
};

extern BSReadWriteLock DAT_1465774b0;

int MenuStackCompare_f(UIMenuEntry& menuEntry, Scaleform::Ptr<IMenu>& stackItem);

void UI::AddToMenuStack(UIMenuEntry& menuEntry)
{
    DAT_1465774b0.LockForWrite();

    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>* stack = &MenuStack;
    uint32_t index = 0xFFFFFFFFu;
    if (stack->size != 0) {
        uint32_t last = stack->size - 1;
        uint32_t lo = 0;
        uint32_t hi = last;
        if (last != 0) {
            Scaleform::Ptr<IMenu>* items = static_cast<Scaleform::Ptr<IMenu>*>(stack->data);
            while (lo != hi) {
                uint32_t mid = lo + (hi - lo) / 2;
                if (MenuStackCompare_f(menuEntry, items[mid]) < 0) {
                    if (mid <= lo)
                        break;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
        }
        index = lo;
        if (MenuStackCompare_f(menuEntry, MenuStack[index]) >= 0) {
            if (index == last)
                index = 0xFFFFFFFFu;
            else
                index++;
        }
    }
    if (index == 0xFFFFFFFFu)
        stack->Add(menuEntry.spMenu);
    else
        stack->Insert(index, menuEntry.spMenu);

    DAT_1465774b0.UnlockWrite();

    menuEntry.spMenu->Unk0B();
    OnMenuStackChanged();
}
}   // namespace f4m_142044640

// @f4 0x142044730
// UI::RemoveFromMenuStack   ui.cpp:227
namespace f4m_142044740 {
struct BSReadWriteLock {
    void UnlockWrite();
};

extern BSReadWriteLock DAT_1465774b0;

bool UI_GetMenuOpen_3(void* self, void* item, void** out);
void BSReadWriteLock_LockForWrite(void* lock);
void BSTArray_Remove(void* arr, int64_t index, int flag);
void UI_OnMenuStackChanged(void* self);
void Scaleform_RefCountImpl_Release(void* item);

struct ItemBase {
    void** vtbl;
};

struct Item {
    ItemBase* base;
};

struct Manager {
    uint8_t data[0x190];
    uint8_t* array;
};

bool UI_RemoveFromMenuStack(Manager* self, Item* item)
{
    void* found;
    bool result = UI_GetMenuOpen_3(self, item->base, &found);
    if (result)
    {
        BSReadWriteLock_LockForWrite(&DAT_1465774b0);
        uint8_t** arr = &self->array;
        BSTArray_Remove(arr, ((uint8_t*)found - *arr) >> 3, 1);
        DAT_1465774b0.UnlockWrite();
        ItemBase* b = item->base;
        ((void(*)(ItemBase*))b->vtbl[12])(b);
        UI_OnMenuStackChanged(self);
    }
    if (item->base)
    {
        Scaleform_RefCountImpl_Release(item->base);
    }
    return result;
}
}   // namespace f4m_142044740

// @f4 0x142044ae0
// UI::RemoveMenuEntry   ui.cpp:1331
namespace f4m_142044af0 {
class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile unsigned int uiLockCount;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw() { pLock->UnlockRead(); }
    BSReadWriteLock *pLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { pLock->UnlockWrite(); }
    BSReadWriteLock *pLock;
};

extern BSReadWriteLock DAT_1465774b8;

extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

class BSFixedString {
public:
    const char *pString;
    bool operator==(const BSFixedString &arRhs) const throw() { return pString == arRhs.pString; }
};

namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef() throw();
    void Release() throw();
};
template <class C> class Ptr {
public:
    Ptr() throw() : pObject(0) {}
    Ptr(const Ptr &arRhs) throw() : pObject(arRhs.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr() throw() {
        if (pObject)
            pObject->Release();
    }
    Ptr &operator=(const Ptr &arRhs) throw() {
        if (arRhs.pObject)
            arRhs.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = arRhs.pObject;
        return *this;
    }
    Ptr &operator=(C *apObject) throw() {
        if (apObject)
            apObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = apObject;
        return *this;
    }
    C *operator->() const throw() { return pObject; }
    operator C *() const throw() { return pObject; }
    C *pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    void ReleaseMenu() throw();
};

struct UIMenuEntry {
    UIMenuEntry() throw() : pCreate(0), pMovie(0) {}
    Scaleform::Ptr<IMenu> spMenu;
    void *pCreate;
    void *pMovie;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
    BSTScatterTableEntry(const K &aKey, const V &aValue, BSTScatterTableEntry *apNext) throw()
        : key(aKey), value(aValue), next(apNext) {}
    void Init(const K &aKey, const V &aValue, BSTScatterTableEntry *apNext) throw() {
        new (this) BSTScatterTableEntry(aKey, aValue, apNext);
    }
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key K;
    typedef typename Traits::Value V;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};
    unsigned int traits, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    static unsigned int Hash(const K &key) throw() {
        unsigned int hash;
        BSCRC32_GenerateCRC(hash, *(const unsigned __int64 *)&key, 0);
        return hash;
    }
    Entry *GetNewEntry(Entry *apTable) throw();
    template <class Previous>
    bool SetAt(Entry *apTable, unsigned int auiHashValue, const K &aKey, const V &aValue, Previous &arPreviousValueHandler) throw() {
        if (!apTable)
            return false;
        Entry *pTarget = &apTable[auiHashValue & (capacity - 1)];
        if (!pTarget->next) {
            pTarget->Init(aKey, aValue, sentinel);
            --freeCount;
            return true;
        }
        for (Entry *pEntry = pTarget; pEntry != sentinel; pEntry = pEntry->next) {
            if (pEntry->key == aKey) {
                pEntry->value = aValue;
                return true;
            }
        }
        Entry *pFresh = GetNewEntry(apTable);
        if (!pFresh)
            return false;
        Entry *pHome = &apTable[Hash(pTarget->key) & (capacity - 1)];
        if (pHome == pTarget) {
            pFresh->Init(aKey, aValue, pTarget->next);
            pTarget->next = pFresh;
        } else {
            while (pHome->next != pTarget)
                pHome = pHome->next;
            memcpy(pFresh, pTarget, sizeof(Entry));
            pHome->next = pFresh;
            pTarget->Init(aKey, aValue, sentinel);
        }
        return true;
    }
    __forceinline Entry *Find(const K &key) const throw() {
        unsigned int hash = Hash(key);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool GetAt(const K &key, V &value) const throw() {
        Entry *found = Find(key);
        if (found) {
            value = found->value;
            return true;
        }
        return false;
    }
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    void Rehash() throw();

public:
    __forceinline void SetAt(const typename Traits::Key &key, const typename Traits::Value &value) throw() {
        unsigned int hash = Kernel::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(this->entries, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> MenuEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                  BSTScatterTableHeapAllocator<MenuEntry>, 8> > MenuTable;

class UI {
public:
    void RemoveMenuEntry(const BSFixedString &arMenuName);

    char bases[0x178];
    char ReleasedMoviesA[0x18];
    char MenuStack[0x18];
    unsigned __int64 MenuMapPad;
    MenuTable MenuMap;
};

// src: PC_PDB_2019 0x142044af0
void UI::RemoveMenuEntry(const BSFixedString &arMenuName) {
    UIMenuEntry menuEntry;
    {
        BSAutoReadLock lock(DAT_1465774b8);
        MenuMap.GetAt(arMenuName, menuEntry);
    }
    if (menuEntry.spMenu)
        menuEntry.spMenu->ReleaseMenu();
    menuEntry.spMenu = 0;
    BSAutoWriteLock lock(DAT_1465774b8);
    MenuMap.SetAt(arMenuName, menuEntry);
}
}   // namespace f4m_142044af0

// @f4 0x1420450d0
// <lambda_9442a515b248f98a0933759081dda7a4>::operator()   ui.cpp:108
namespace f4m_1420450e0 {
struct Arg1;
class Type1_0;
struct Arg2;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
};

struct Arg2
{
	unsigned char u0;
};



unsigned int lambda_9442a515_op_call(void*, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->p0->V12();
	apArg2->u0 = 1;
	return 1;
}
}   // namespace f4m_1420450e0

// @f4 0x142045100
// <lambda_9442a515b248f98a0933759081dda7a4>::<helper_func_cdecl>   ui.cpp:112
namespace f4m_142045110 {
struct VirtualObject {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
};

struct ObjectHandle {
    VirtualObject* object;
};

int lambda_9442a515(ObjectHandle* handle, bool* result) {
    VirtualObject* object = handle->object;
    object->Slot12();
    *result = true;
    return 1;
}
}   // namespace f4m_142045110

// @f4 0x142045170
// `anonymous namespace'::BubbleSortMenus   ui.cpp:185
namespace f4m_142045180 {
namespace Scaleform
{
    // src: PC_PDB_2019, menu array element type
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class Movie;

        // src: modding community, Scaleform value layout
        class Value
        {
            class ObjectInterface;
            ObjectInterface* objectInterface;
            uint32_t type;
            union
            {
                bool boolean;
                int32_t integer;
                uint32_t unsignedInteger;
                double number;
                const char* string;
                void* object;
            } value;
            uintptr_t dataAux;
        };
    }
}

// src: RTTI, first base of IMenu
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    uint32_t refCount;
};

// src: RTTI, second base of IMenu
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

// src: modding community, menu layout and depth priority
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    uint32_t menuFlags;
    uint32_t menuAdvanceCount;
    uint32_t inputContext;
    uint8_t depthPriority;
};

namespace
{
    typedef Scaleform::Ptr<IMenu> MenuPtr;

    // src: PC_PDB_2019 0x142045150
    inline int MenuStackCompare(const MenuPtr& lhs, const MenuPtr& rhs)
    {
        if (lhs->depthPriority > rhs->depthPriority)
            return 1;
        if (lhs->depthPriority < rhs->depthPriority)
            return -1;
        return 0;
    }

    // src: PC_PDB_2019 0x142045180
    void BubbleSortMenus(BSTArray<MenuPtr, BSTArrayHeapAllocator>& arArray)
    {
        uint32_t count = arArray.size;
        if (count > 1)
        {
            for (uint32_t first = 0; first < count - 1; ++first)
            {
                for (uint32_t index = first; index < count - 1; ++index)
                {
                    if (MenuStackCompare(static_cast<MenuPtr*>(arArray.data)[index],
                                         static_cast<MenuPtr*>(arArray.data)[index + 1]) > 0)
                    {
                        // Q14: Exchange the pointer slots through their first members.
                        IMenu** current = reinterpret_cast<IMenu**>(&static_cast<MenuPtr*>(arArray.data)[index]);
                        IMenu** next = reinterpret_cast<IMenu**>(&static_cast<MenuPtr*>(arArray.data)[index + 1]);
                        IMenu* previous = *current;
                        *current = *next;
                        *next = previous;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142045180

// @f4 0x142045230
// <lambda_714bde5306120dbcdb8cf2ecc49cc075>::operator()   ui.cpp:276
namespace f4m_142045240 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);

uint64_t lambda_714bde53_op_call(uint64_t *argument1,int64_t *argument2)



{

  if (argument2[10] == *(int64_t *)*argument1) {

    *(uint8_t *)argument1[1] = 1;

  }

  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x48)))((uint64_t)(argument2), (uint64_t)(*argument1), (uint64_t)(*(uint8_t *)argument1[1]));

  return 1;

}
}   // namespace f4m_142045240

// @f4 0x142045270
// <lambda_9d0c2f591d20f2fe88c62107be1585d8>::operator()   ui.cpp:311
namespace f4m_142045280 {
extern "C" {
    typedef void (*VFn_142045280)();
}

struct TargetObject_142045280 {
    uint8_t unk00[0x10];
    VFn_142045280 callback;
};

int32_t lambda_9d0c2f59_op_call(void* param_rcx, void* param_rdx, TargetObject_142045280* self) {
    if (self->callback != nullptr) {
        self->callback();
    }

    return 1;
}
}   // namespace f4m_142045280

// @f4 0x142045290
// <lambda_9d0c2f591d20f2fe88c62107be1585d8>::<helper_func_cdecl>   ui.cpp:315
namespace f4m_1420452a0 {
extern "C" {
    typedef void (*VFn_1420452a0)();
}

struct TargetObject {
    uint8_t unk00[0x10];
    VFn_1420452a0 func;
};

int32_t lambda_9d0c2f59(void* param_rcx, TargetObject* self) {
    if (self->func != nullptr) {
        self->func();
    }

    return 1;
}
}   // namespace f4m_1420452a0

// @f4 0x1420452c0
// <lambda_5be6560c4a68d3caf9aff9bec6bf5674>::operator()   ui.cpp:859
namespace f4m_1420452d0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(int, void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern Object2* DAT_1458de410;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor_2(void*, void*);
void* BSScaleformRenderer_BeginScene(void*);
void* BSScaleformRenderer_EndScene(void*);
void* IMenu_DisplayMenu(void*, int);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

int lambda_5be6560c_op_call(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    unsigned char result3 = apArg2->vf7(2, DAT_1458d4170);
    if (result3 != 0)
    {
        BSScaleformRenderer_BeginScene(DAT_1458de410->m18);
        unsigned char result5 = IMenu_IsMenuDisplayEnabled(apArg2);
        IMenu_DisplayMenu(apArg2, result5);
        BSScaleformRenderer_EndScene(DAT_1458de410->m18);
    }
    return 1;
}
}   // namespace f4m_1420452d0

// @f4 0x1420453a0
// <lambda_b9571ee61fdd3c11011f73baba85d4d0>::operator()   ui.cpp:908
namespace f4m_1420453b0 {
struct Item_1420453b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual bool Matches(int kind, void* key); // slot 7
};

// A search functor: sets *found when an item matches the key; returns true to keep searching.
struct Finder_1420453b0
{
    bool lambda_b9571ee6_op_call(Item_1420453b0* item);

    bool* found; // 0x00
    void* key;   // 0x08
};

bool Finder_1420453b0::lambda_b9571ee6_op_call(Item_1420453b0* item)
{
    if (item->Matches(3, key))
    {
        *found = true;
    }
    return *found == false;
}
}   // namespace f4m_1420453b0

// @f4 0x142045400
// <lambda_b5de1ddea9d5b56edb19f5431cc646f8>::operator()   ui.cpp:928
namespace f4m_142045410 {
class DispatchInterface142045410_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
uint64_t IMenu_IsMenuDisplayEnabled(uint64_t);

bool lambda_b5de1dde_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult311 = reinterpret_cast<DispatchInterface142045410_1f*>(arg2)->Invoke(4, value131);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t callResult411 = IMenu_IsMenuDisplayEnabled(arg2);
        if (!(static_cast<uint8_t>(callResult411) == 0)) {
            const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value501) = 1;
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value661 = *reinterpret_cast<const uint8_t*>(value561);
    return value661 == static_cast<uint8_t>(0);
}
}   // namespace f4m_142045410

// @f4 0x142045480
// <lambda_cac9fe86b5dd6cffeb47784eba87fad1>::operator()   ui.cpp:950
namespace f4m_142045490 {
struct Cls_142045490 {
    uint8_t* unk00;
    void* unk08;
};

extern "C" int lambda_cac9fe86_op_call(Cls_142045490* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    void* r8 = self->unk08;
    typedef bool (*Fn38)(void*, int, void*);
    bool ok = reinterpret_cast<Fn38>(vtable[7])(obj, 3, r8);
    if (ok) {
        *self->unk00 = 1;
        void** vt2 = *reinterpret_cast<void***>(obj);
        typedef void (*Fn88)(void*, void*);
        reinterpret_cast<Fn88>(vt2[17])(obj, self->unk08);
    }
    return 1;
}
}   // namespace f4m_142045490

// @f4 0x142045500
// <lambda_98c189285bdd7a9db28897439b631e1f>::operator()   ui.cpp:979
namespace f4m_142045510 {
class VisitedNode
{
public:
    virtual ~VisitedNode();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool Matches(uint32_t type, void* context);
};

struct NodeLock
{
    uint8_t unk00[0x18];
    void* lock;
};

extern NodeLock* DAT_1458de410;

bool IMenu_IsMenuDisplayEnabled(VisitedNode* node);
void IMenu_DisplayMenu(VisitedNode* node, bool enable);
void BSScaleformRenderer_BeginScene(void* lock);
void BSScaleformRenderer_EndScene(void* lock);

struct NodeStateVisitor
{
    bool* anyActive;
    bool* enable;
    void* context;

    int lambda_98c18928_op_call(VisitedNode* node);
};

int NodeStateVisitor::lambda_98c18928_op_call(VisitedNode* node)
{
    if (node->Matches(4, context))
    {
        bool active = IMenu_IsMenuDisplayEnabled(node);
        if (active)
            *anyActive = true;
        BSScaleformRenderer_BeginScene(DAT_1458de410->lock);
        IMenu_DisplayMenu(node, *enable && active);
        BSScaleformRenderer_EndScene(DAT_1458de410->lock);
    }
    return 1;
}
}   // namespace f4m_142045510

// @f4 0x1420455a0
// <lambda_608bdc143fd963e60def85fc296b0e34>::operator()   ui.cpp:1009
namespace f4m_1420455b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5();
    virtual void vf6();
    virtual unsigned char vf7(int, void*);
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor_2(void*, void*);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

int lambda_608bdc14_op_call(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    unsigned char result3 = apArg2->vf7(1, DAT_1458d4170);
    if (result3 != 0)
    {
        unsigned char result4 = IMenu_IsMenuDisplayEnabled(apArg2);
        if (result4 != 0)
        {
            apArg2->vf5();
        }
    }
    return 1;
}
}   // namespace f4m_1420455b0

// @f4 0x142045640
// <lambda_ea11dcdfa1290bfbac81022785447fe6>::operator()   ui.cpp:1053
namespace f4m_142045650 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(int, void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern Object2* DAT_1458de410;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor_2(void*, void*);
void* BSScaleformRenderer_BeginScene(void*);
void* BSScaleformRenderer_EndScene(void*);
void* IMenu_DisplayMenu(void*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

int lambda_ea11dcdf_op_call(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    unsigned char result3 = apArg2->vf7(5, DAT_1458d4170);
    if (result3 != 0)
    {
        BSScaleformRenderer_BeginScene(DAT_1458de410->m18);
        IMenu_DisplayMenu(apArg2, 0);
        BSScaleformRenderer_EndScene(DAT_1458de410->m18);
    }
    return 1;
}
}   // namespace f4m_142045650

// @f4 0x1420456f0
// <lambda_fbafdd68a5e55bb2b7f8e11a7d388110>::operator()   ui.cpp:1065
namespace f4m_142045700 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    virtual unsigned char vf7(int, void*);
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor_2(void*, void*);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

int lambda_fbafdd68_op_call(void* apArg1, Object* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    unsigned char result3 = apArg2->vf7(6, DAT_1458d4170);
    if (result3 != 0)
    {
        unsigned char result4 = IMenu_IsMenuDisplayEnabled(apArg2);
        if (result4 != 0)
        {
            apArg2->vf6();
        }
    }
    return 1;
}
}   // namespace f4m_142045700

// @f4 0x142045770
// <lambda_fbafdd68a5e55bb2b7f8e11a7d388110>::<helper_func_cdecl>   ui.cpp:1074
namespace f4m_142045780 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    virtual unsigned char vf7(int, void*);
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor_2(void*, void*);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

int lambda_fbafdd68(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    unsigned char result3 = apArg1->vf7(6, DAT_1458d4170);
    if (result3 != 0)
    {
        unsigned char result4 = IMenu_IsMenuDisplayEnabled(apArg1);
        if (result4 != 0)
        {
            apArg1->vf6();
        }
    }
    return 1;
}
}   // namespace f4m_142045780

// @f4 0x142045820
// <lambda_6c28e7ae4a850ec095e8f337ba7df0a8>::operator()   ui.cpp:1160
namespace f4m_142045830 {
// src: reasoned name. A UI.cpp functor: sets the captured flag when the item's key is in the captured list and asks the
// visit to go on only while nothing was found.

struct UIEntry
{
    char header[0x50];
    void* key;  // 50
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int Find(const T& item) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size; ++i) {
            if (index != -1) {
                break;
            }
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

enum ForEachResult
{
    kStop,
    kContinue
};

struct FindEntryKeyFunctor
{
    bool* found;
    BSTArray<void*>* keys;

    ForEachResult operator()(UIEntry* const& entry) const;
};

ForEachResult FindEntryKeyFunctor::operator()(UIEntry* const& entry) const
{
    void* const& key = entry->key;
    *found = keys->Find(key) != -1;
    return *found ? kStop : kContinue;
}
}   // namespace f4m_142045830

// @f4 0x142045bf0
// UI::EnumerateMenuStack<<lambda_5be6560c4a68d3caf9aff9bec6bf5674> >   ui.cpp:883
namespace f4m_142045c00 {
extern char DAT_1465774b0;      // lock
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

void Scaleform_RefCountImpl_AddRef(void* object) throw();
void Scaleform_RefCountImpl_Release(void* object) throw();

struct Listener_142045c00;
int lambda_5be6560c_op_call(void* context, Listener_142045c00* listener);

struct Listener_142045c00
{
    char unknown[1];
};

class Dispatcher_142045c00
{
public:
    void UI_EnumerateMenuStack_6(void* context);

    char pad00[0x190];
    Listener_142045c00** listeners;     // 0x190
    char pad198[0x8];
    uint32_t count;                     // 0x1A0

    Listener_142045c00** begin() { return count == 0 ? 0 : listeners; }
    Listener_142045c00** end() { return count == 0 ? 0 : listeners + count; }
};

void Dispatcher_142045c00::UI_EnumerateMenuStack_6(void* context)
{
    BSReadWriteLock_LockForRead(&DAT_1465774b0);
    Listener_142045c00** it = begin();
    Listener_142045c00** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            Scaleform_RefCountImpl_AddRef(*it);
        Listener_142045c00* listener = *it;
        int result = lambda_5be6560c_op_call(context, listener);
        if (result != 1)
        {
            if (listener)
                Scaleform_RefCountImpl_Release(listener);
            break;
        }
        if (listener)
            Scaleform_RefCountImpl_Release(listener);
    }
    BSReadWriteLock_UnlockRead(&DAT_1465774b0);
}
}   // namespace f4m_142045c00

// @f4 0x142045e60
// UI::EnumerateMenuStack<<lambda_98c189285bdd7a9db28897439b631e1f> >   ui.cpp:883
namespace f4m_142045e70 {
// src: reasoned name (UI::EnumerateMenuStack<lambda> from the PC PDB; the lambda type cannot be spelled, so the placeholder is kept)

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};
extern "C" {
    extern unsigned char Scaleform_System_HasMemoryLeaks[];
}

struct BSScaleformRenderer {
    void BeginScene();
    void EndScene();
};
struct BSScaleformManager {
    char pad[0x18];
    BSScaleformRenderer* renderer;
};
extern "C" {
    extern unsigned char vBS2HkScaleSC[];
}

namespace Scaleform {
struct RefCountVImpl {
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

struct IMenu : Scaleform::RefCountVImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Dispatch(unsigned int, void*);
    void DisplayMenu(bool);
    bool IsMenuDisplayEnabled() const;
};

struct MenuEntry {
    IMenu* menu;
};
struct MenuArray {
    MenuEntry* data;
    char pad[8];
    unsigned int size;
    MenuEntry* begin() const { return size == 0 ? 0 : data; }
    MenuEntry* end() const { return size == 0 ? 0 : data + size; }
};
struct UIObject {
    char pad0[0x190];
    MenuArray menuStack;
};
struct Cursor {
    MenuEntry* p;
};
struct RenderLambda {
    unsigned char* first;
    unsigned char* second;
    void* callback;
};

extern "C" void UI_EnumerateMenuStack_5(UIObject* self, RenderLambda const& apfRenderFunc)
{
    ((BSReadWriteLock *) & Scaleform_System_HasMemoryLeaks[0x10])->LockForRead();
    for (MenuEntry& entry : self->menuStack)
    {
        if ((entry.menu))
        {
            entry.menu->AddRef();
        }
        IMenu * menu = entry.menu;
        if (menu->Dispatch(4, apfRenderFunc.callback))
        {
            uint8_t displayEnabled;
            displayEnabled =(menu->IsMenuDisplayEnabled());
            if (!((displayEnabled) == 0))
            {
                * apfRenderFunc.first = 1;
            }
            (*(BSScaleformManager * *) & vBS2HkScaleSC[0x10])->renderer->BeginScene();
            menu->DisplayMenu(* apfRenderFunc.second && displayEnabled);
            (*(BSScaleformManager * *) & vBS2HkScaleSC[0x10])->renderer->EndScene();
        }
        menu->Release();
    }
    ((BSReadWriteLock *) & *((((Scaleform_System_HasMemoryLeaks))) +((0x10))))->UnlockRead();
}
}   // namespace f4m_142045e70

// @f4 0x142046040
// UI::EnumerateMenuStack<<lambda_b9571ee61fdd3c11011f73baba85d4d0> >   ui.cpp:883
namespace f4m_142046050 {
void BSReadWriteLock_LockForRead(BSSpinLock* a_lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* a_lock);

extern BSSpinLock DAT_1465774b0;

// A reference-counted object that can be asked a question by kind.
struct Listener
{
	virtual void Vfunc00();
	virtual void Vfunc08();
	virtual void Vfunc10();
	virtual void Vfunc18();
	virtual void Vfunc20();
	virtual void Vfunc28();
	virtual void Vfunc30();
	virtual bool Query(uint32_t a_kind, void* a_argument);

	void Scaleform_RefCountImpl_AddRef();
	void Scaleform_RefCountImpl_Release();
};

// What the visit is asked and where the answer goes.
struct QueryContext
{
	bool* m_found;
	void* m_argument;
};

// The array of listeners: a BSTArray of Listener pointers.
struct ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	bool empty() const { return size == 0; }
	Listener** begin() const { return empty() ? 0 : (Listener**)data; }
	Listener** end() const { return empty() ? 0 : (Listener**)data + size; }
};

// The holder of the listener list.
struct ListenerOwner
{
	void* m_unk000;
	uint64_t m_unk008;
	uint64_t m_unk010;
	uint64_t m_unk018;
	uint64_t m_unk020;
	uint64_t m_unk028;
	uint64_t m_unk030;
	uint64_t m_unk038;
	uint64_t m_unk040;
	uint64_t m_unk048;
	uint64_t m_unk050;
	uint64_t m_unk058;
	uint64_t m_unk060;
	uint64_t m_unk068;
	uint64_t m_unk070;
	uint64_t m_unk078;
	uint64_t m_unk080;
	uint64_t m_unk088;
	uint64_t m_unk090;
	uint64_t m_unk098;
	uint64_t m_unk0a0;
	uint64_t m_unk0a8;
	uint64_t m_unk0b0;
	uint64_t m_unk0b8;
	uint64_t m_unk0c0;
	uint64_t m_unk0c8;
	uint64_t m_unk0d0;
	uint64_t m_unk0d8;
	uint64_t m_unk0e0;
	uint64_t m_unk0e8;
	uint64_t m_unk0f0;
	uint64_t m_unk0f8;
	uint64_t m_unk100;
	uint64_t m_unk108;
	uint64_t m_unk110;
	uint64_t m_unk118;
	uint64_t m_unk120;
	uint64_t m_unk128;
	uint64_t m_unk130;
	uint64_t m_unk138;
	uint64_t m_unk140;
	uint64_t m_unk148;
	uint64_t m_unk150;
	uint64_t m_unk158;
	uint64_t m_unk160;
	uint64_t m_unk168;
	uint64_t m_unk170;
	uint64_t m_unk178;
	uint64_t m_unk180;
	uint64_t m_unk188;
	ListenerArray m_listeners;

	void UI_EnumerateMenuStack_2(QueryContext* a_context);
};

// Asks each listener, under the global lock, until one answers yes.
void ListenerOwner::UI_EnumerateMenuStack_2(QueryContext* a_context)
{
	BSReadWriteLock_LockForRead(&DAT_1465774b0);
	Listener** it = m_listeners.begin();
	Listener** end = m_listeners.end();
	for (; it != end; ++it)
	{
		if (*it)
			(*it)->Scaleform_RefCountImpl_AddRef();
		Listener* listener = *it;
		if (listener->Query(3, a_context->m_argument))
			*a_context->m_found = true;
		if (*a_context->m_found)
		{
			listener->Scaleform_RefCountImpl_Release();
			break;
		}
		listener->Scaleform_RefCountImpl_Release();
	}
	BSReadWriteLock_UnlockRead(&DAT_1465774b0);
}
}   // namespace f4m_142046050

// @f4 0x142046100
// UI::EnumerateMenuStack<<lambda_cac9fe86b5dd6cffeb47784eba87fad1> >   ui.cpp:883
namespace f4m_142046110 {
extern char DAT_1465774b0;      // lock
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

void Scaleform_RefCountImpl_AddRef(void* object) throw();
void Scaleform_RefCountImpl_Release(void* object) throw();

class Listener_142046110
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool Accepts(uint32_t type, void* data);        // 0x38
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Notify(void* data);                        // 0x88
};

struct HeldListener_142046110
{
    HeldListener_142046110(Listener_142046110* listener) : listener(listener)
    {
        if (listener)
            Scaleform_RefCountImpl_AddRef(listener);
    }
    ~HeldListener_142046110() { Scaleform_RefCountImpl_Release(listener); }

    Listener_142046110* listener;
};

struct Event_142046110
{
    bool* handled;      // 0x00
    void* data;         // 0x08
};

class Dispatcher_142046110
{
public:
    void UI_EnumerateMenuStack_4(Event_142046110* event);

    char pad00[0x190];
    Listener_142046110** listeners;     // 0x190
    char pad198[0x8];
    uint32_t count;                     // 0x1A0

    Listener_142046110** begin() { return count == 0 ? 0 : listeners; }
    Listener_142046110** end() { return count == 0 ? 0 : listeners + count; }
};

void Dispatcher_142046110::UI_EnumerateMenuStack_4(Event_142046110* event)
{
    BSReadWriteLock_LockForRead(&DAT_1465774b0);
    Listener_142046110** it = begin();
    Listener_142046110** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            Scaleform_RefCountImpl_AddRef(*it);
        Listener_142046110* listener = *it;
        if (listener->Accepts(3, event->data))
        {
            *event->handled = true;
            listener->Notify(event->data);
        }
        Scaleform_RefCountImpl_Release(listener);
    }
    BSReadWriteLock_UnlockRead(&DAT_1465774b0);
}
}   // namespace f4m_142046110

// @f4 0x1420461c0
// UI::EnumerateMenuStack<<lambda_ea11dcdfa1290bfbac81022785447fe6> >   ui.cpp:883
namespace f4m_1420461d0 {
class BSFixedString;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual ~IMenu();
    virtual void MenuSlot1();
    virtual void MenuSlot2();
    virtual void MenuSlot3();
    virtual void MenuSlot4();
    virtual void MenuSlot5();
    virtual void Render();
    virtual bool ShouldRender(int stage, const BSFixedString& name);
    void DisplayMenu(bool);
};

struct MenuStack {
    IMenu** entries;
    uint64_t allocation;
    uint32_t count;

    bool empty() const { return count == 0; }
    IMenu** begin() const { return empty() ? 0 : entries; }
    IMenu** end() const { return empty() ? 0 : entries + count; }
};

class UI {
public:
    unsigned char state[0x190];
    MenuStack menus;
};

class BSScaleformRenderer {
public:
    void BeginScene();
    void EndScene();
};

struct ScaleformManager {
    unsigned char state[0x18];
    BSScaleformRenderer* renderer;
};

extern ScaleformManager* DAT_1458de410;
extern BSReadWriteLock DAT_1465774b0;
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();
extern void BSFixedString_ctor_2(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

void UI_EnumerateMenuStack_7(UI* ui)
{
    DAT_1465774b0.LockForRead();
    for (IMenu** menu = ui->menus.begin(), **end = ui->menus.end(); menu != end; ++menu) {
        if (*menu)
            (*menu)->AddRef();
        IMenu* item = *menu;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        if (item->ShouldRender(5, DAT_1458d4170)) {
            DAT_1458de410->renderer->BeginScene();
            item->DisplayMenu(false);
            DAT_1458de410->renderer->EndScene();
        }
        item->Release();
    }
    DAT_1465774b0.UnlockRead();
}
}   // namespace f4m_1420461d0

// @f4 0x1420462c0
// UI::EnumerateMenuStack<<lambda_fbafdd68a5e55bb2b7f8e11a7d388110> >   ui.cpp:883
namespace f4m_1420462d0 {
class BSFixedString;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual ~IMenu();
    virtual void MenuSlot1();
    virtual void MenuSlot2();
    virtual void MenuSlot3();
    virtual void MenuSlot4();
    virtual void MenuSlot5();
    virtual void Render();
    virtual bool ShouldRender(int stage, const BSFixedString& name);
    bool IsMenuDisplayEnabled() const;
};

struct MenuStack {
    IMenu** entries;
    uint64_t allocation;
    uint32_t count;

    bool empty() const { return count == 0; }
    IMenu** begin() const { return empty() ? 0 : entries; }
    IMenu** end() const { return empty() ? 0 : entries + count; }
};

class UI {
public:
    unsigned char state[0x190];
    MenuStack menus;
};

extern BSReadWriteLock DAT_1465774b0;
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();
extern void BSFixedString_ctor_2(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

void UI_EnumerateMenuStack_8(UI* ui)
{
    DAT_1465774b0.LockForRead();
    for (IMenu** menu = ui->menus.begin(), **end = ui->menus.end(); menu != end; ++menu) {
        if (*menu)
            (*menu)->AddRef();
        IMenu* item = *menu;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        if (item->ShouldRender(6, DAT_1458d4170) && item->IsMenuDisplayEnabled())
            item->Render();
        item->Release();
    }
    DAT_1465774b0.UnlockRead();
}
}   // namespace f4m_1420462d0

// @f4 0x1420464c0
// BSTArray<Scaleform::Ptr<IMenu>,BSTArrayHeapAllocator>::ForEach<<lambda_6c28e7ae4a850ec095e8f337ba7df0a8> >   bstarray.h:676
namespace f4m_1420464d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    // The index of the first element equal to arItem, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < GetSize() && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// src: modding community (IMenu: the menu name at 0x50)
class IMenu
{
public:
    virtual ~IMenu();

    char cData[0x48];
    BSFixedString strMenuName;
};

namespace Scaleform
{
    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// The lambda in UI::GetMenuOpen that tests the open menus against a list of names.
class lambda_6c28e7ae4a850ec095e8f337ba7df0a8
{
public:
    BSContainer::ForEachResult operator()(const Scaleform::Ptr<IMenu>& arspMenu) const
    {
        const BSFixedString& rName = arspMenu->strMenuName;
        const BSTArray<BSFixedString>& rNames = rMenuNames;
        rbOpen = rNames.GetItemIndex(rName) != (unsigned int)-1;
        return rbOpen ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbOpen;
    const BSTArray<BSFixedString>& rMenuNames;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1420464d0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<Scaleform::Ptr<IMenu> >::ForEach<lambda_6c28e7ae4a850ec095e8f337ba7df0a8>(
    lambda_6c28e7ae4a850ec095e8f337ba7df0a8& functor);
}   // namespace f4m_1420464d0

// @f4 0x1420465b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:1520
namespace f4m_1420465c0 {
extern "C" void IMenu_SetCaptureThreadID(void* obj);
struct _1420465c0_Entry {
    uint64_t key;
    void* val;
    uint64_t pad10[2];
    _1420465c0_Entry* next;
};

struct _1420465c0_Iter {
    _1420465c0_Entry* cur;
    _1420465c0_Entry* end;

    _1420465c0_Iter(_1420465c0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1420465c0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1420465c0_Entry* entries;

    _1420465c0_Iter Begin() const {
        return _1420465c0_Iter(entries, cap);
    }

    _1420465c0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1420465c0
void _1420465c0_TraverseEntries(_1420465c0_Table* table) {
    _1420465c0_Iter it = table->Begin();
    _1420465c0_Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->val) {
            IMenu_SetCaptureThreadID(it.cur->val);
        }
        it.Advance();
    }
}
}   // namespace f4m_1420465c0

// @f4 0x142046640
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:1505
namespace f4m_142046650 {
struct _142046650_Entry {
    uint64_t key;
    uint64_t pad08[2];
    void (*cb)();
    _142046650_Entry* next;
};

struct _142046650_Iter {
    _142046650_Entry* cur;
    _142046650_Entry* end;

    _142046650_Iter(_142046650_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142046650_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _142046650_Entry* entries;

    _142046650_Iter Begin() const {
        return _142046650_Iter(entries, cap);
    }

    _142046650_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x142046650
void _142046650_TraverseEntries(_142046650_Table* table) {
    _142046650_Iter it = table->Begin();
    _142046650_Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->cb) {
            it.cur->cb();
        }
        it.Advance();
    }
}
}   // namespace f4m_142046650

// @f4 0x142046770
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_142046780 {
// src: PC_PDB_2019 0x142046780
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        void Scaleform_RefCountImpl_AddRef(); // RefCountVImpl::AddRef
        void Scaleform_RefCountImpl_Release(); // RefCountVImpl::Release
    };
}

class BSFixedString
{
public:
    void* pData;
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
};

struct UIMenuEntry
{
    Scaleform::RefCountVImpl* pMenu;
    void* pCreate;
    unsigned __int64 uiFlags;
    UIMenuEntry& operator=(const UIMenuEntry& o)
    {
        if (o.pMenu)
            o.pMenu->Scaleform_RefCountImpl_AddRef();
        if (pMenu)
            pMenu->Scaleform_RefCountImpl_Release();
        pMenu = o.pMenu;
        pCreate = o.pCreate;
        uiFlags = o.uiFlags;
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;

template <class K, class V, class S, class H, class A, int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N> >
{
public:
    typedef BSTScatterTableEntry<K, V, S> Entry;
    unsigned int pad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;          // +0x10
    template <class T> bool GetAt(const Entry* apTable, unsigned int auiHashValue, const K& aKey, T& aValue) const;
};

template <class K, class V, class S, class H, class A, int N>
template <class T>
bool BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N> >::GetAt(const Entry* apTable, unsigned int auiHashValue, const K& aKey, T& aValue) const
{
    const Entry* pFound = 0;
    if (apTable)
    {
        const Entry* p = &apTable[auiHashValue & (uiCapacity - 1)];
        if (p && p->pNext)
        {
            do
            {
                if (p->key == aKey)
                {
                    pFound = p;
                    break;
                }
                p = p->pNext;
            } while (p && p != pSentinel);
        }
    }
    bool bFound = pFound != 0;
    if (bFound)
        aValue = pFound->value;
    return bFound;
}

typedef BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> >, 8> Traits_142046780;
template bool BSTScatterTableKernel<Traits_142046780>::GetAt<UIMenuEntry>(const BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage>*, unsigned int, const BSFixedString&, UIMenuEntry&) const;
}   // namespace f4m_142046780

// @f4 0x1420470e0
// BSTScatterTableDefaultKVStorage<BSFixedString,UIMenuEntry>::BSTScatterTableDefaultKVStorage<BSFixedString,UIMenuEntry>   bstscattertable.h:1611
namespace f4m_1420470f0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);

struct BSFixedString_1420470f0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" BSFixedString_1420470f0* BSTScatterTableDefaultKVStorage_ctor(BSFixedString_1420470f0* self, const void* other, BSFixedString_1420470f0* src)
{
    BSFixedString_ctor(self, other);
    void* p = src->unk00;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    self->unk08 = reinterpret_cast<uint64_t>(src->unk00);
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
    return self;
}
}   // namespace f4m_1420470f0

// @f4 0x142047130
// BSTScatterTableEntry<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_142047140 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

struct RefCountedMenu;
void Scaleform_RefCountImpl_AddRef(RefCountedMenu* apObject);

struct MenuPtr
{
    MenuPtr(const MenuPtr& arRhs)
    {
        if (arRhs.pObject)
            Scaleform_RefCountImpl_AddRef(arRhs.pObject);
        pObject = arRhs.pObject;
    }
    RefCountedMenu* pObject;
};

struct UIMenuEntry
{
    MenuPtr spMenu;
    void* pCreateFunc;
    void* pData;
};

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S> class BSTScatterTableEntry
{
public:
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue);

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x142047140
template <class K, class V, class S> BSTScatterTableEntry<K, V, S>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
    : kKey(aKey), kValue(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(
    BSTScatterTableEntry*, const BSFixedString&, const UIMenuEntry&);
}   // namespace f4m_142047140

// @f4 0x142047400
// BSScrapArray<Scaleform::Ptr<IMenu> >::~BSScrapArray<Scaleform::Ptr<IMenu> >
namespace f4m_142047410 {
struct Entry
{
    void* pointer;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void Scaleform_RefCountImpl_Release(void* value);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* value = entry->pointer;
                if (value != NULL)
                {
                    Scaleform_RefCountImpl_Release(value);
                }
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace f4m_142047410

// @f4 0x142047f70
// `anonymous namespace'::CloseAllMenusFunctor::operator()   ui.cpp:1274
namespace f4m_142047f80 {
extern uint64_t DAT_1458d0ac8;
extern uint64_t IsInArray_2(uint64_t, uint64_t);
extern uint64_t InterfaceStrings_QButtonBarMenu(void);
extern uint64_t InterfaceStrings_QClosingAllMenus(void);
extern uint64_t InterfaceStrings_QCursorMenu(void);
extern uint64_t InterfaceStrings_QDebugTextMenu(void);
extern uint64_t InterfaceStrings_QHUDMenu(void);
extern uint64_t InterfaceStrings_QPowerArmorHUDMenu(void);
extern uint64_t UIMessageQueue_HasMessage(uint64_t, uint64_t, uint64_t);
extern void BSUIMessageData_SendUIStringMessage(uint64_t, uint64_t, uint64_t);

uint64_t CloseAllMenusFunctor_op_call(uint64_t *argument1,int64_t *argument2,uint64_t argument3)
{
  char value1;
  int64_t *value2;
  uint64_t value3;

  value2 = (int64_t *)InterfaceStrings_QHUDMenu();
  if ((((*argument2 != *value2) && (value2 = (int64_t *)InterfaceStrings_QPowerArmorHUDMenu(), *argument2 != *value2)) &&
      (value2 = (int64_t *)InterfaceStrings_QDebugTextMenu(), *argument2 != *value2)) &&
     ((value2 = (int64_t *)InterfaceStrings_QCursorMenu(), *argument2 != *value2 &&
      (value2 = (int64_t *)InterfaceStrings_QButtonBarMenu(), *argument2 != *value2)))) {
    value1 = (char)(IsInArray_2((uint64_t)(*argument1), (uint64_t)(argument3)));
    if ((value1 == '\0') && (value1 = (char)(UIMessageQueue_HasMessage((uint64_t)(DAT_1458d0ac8), (uint64_t)(argument2), (uint64_t)(1))), value1 == '\0')) {
      return 1;
    }
    value3 = InterfaceStrings_QClosingAllMenus();
    BSUIMessageData_SendUIStringMessage((uint64_t)(argument2), (uint64_t)(3), (uint64_t)(value3));
  }
  return 1;
}
}   // namespace f4m_142047f80

// @f4 0x142048910
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,UIMenuEntry,BSTDefaultScatterTable<BSFixedString,UIMenuEntry> > >::GetAt   bsthashmap.h:211
namespace f4m_142048920 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_142048920

// @f4 0x1420489d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:1133
namespace f4m_1420489e0 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1420489e0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_1420489e0::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_1420489e0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1420489e0

// @f4 0x142048b00
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,UIMenuEntry,BSTDefaultScatterTable<BSFixedString,UIMenuEntry> > >::GetValue   bsthashmap.h:394
namespace f4m_142048b10 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Src_142048b10 {
    uint8_t unk00[8];
    void* p08;
    uint64_t v10;
    uint64_t v18;
};

struct Dst_142048b10 {
    void* p00;
    uint64_t v08;
    uint64_t v10;
};

extern "C" void BSTHashMapBase_GetValue(void* a, Src_142048b10** src, Dst_142048b10* dst)
{
    Src_142048b10* s = *src;
    if (s != nullptr) {
        if (s->p08 != nullptr) {
            Scaleform_RefCountImpl_AddRef(s->p08);
        }
        if (dst->p00 != nullptr) {
            Scaleform_RefCountImpl_Release(dst->p00);
        }
        dst->p00 = s->p08;
        dst->v08 = s->v10;
        dst->v10 = s->v18;
    }
}
}   // namespace f4m_142048b10

// @f4 0x142048b60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:1369
namespace f4m_142048b70 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Src_142048b10 {
    uint8_t unk00[8];
    void* p08;
    uint64_t v10;
    uint64_t v18;
};

struct Dst_142048b10 {
    void* p00;
    uint64_t v08;
    uint64_t v10;
};

extern "C" void BSTScatterTableBase_GetValueImpl(void* a, Src_142048b10** src, Dst_142048b10* dst)
{
    Src_142048b10* s = *src;
    if (s != nullptr) {
        if (s->p08 != nullptr) {
            Scaleform_RefCountImpl_AddRef(s->p08);
        }
        if (dst->p00 != nullptr) {
            Scaleform_RefCountImpl_Release(dst->p00);
        }
        dst->p00 = s->p08;
        dst->v08 = s->v10;
        dst->v10 = s->v18;
    }
}
}   // namespace f4m_142048b70

// @f4 0x14204a460
// BSTScatterTableDefaultKVStorage<BSFixedString,UIMenuEntry>::SetValue   bstscattertable.h:1617
namespace f4m_14204a470 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls_14204a470 {
    uint64_t unk00;
    void* ptr08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Src_14204a470 {
    void* ptr00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableDefaultKVStorage_SetValue(Cls_14204a470* self, Src_14204a470* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = src->ptr00;
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
}
}   // namespace f4m_14204a470

// @f4 0x14204a4b0
// BSTScatterTableEntry<BSFixedString,UIMenuEntry,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_14204a4c0 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls_14204a470 {
    uint64_t unk00;
    void* ptr08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Src_14204a470 {
    void* ptr00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_SetValue(Cls_14204a470* self, Src_14204a470* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = src->ptr00;
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
}
}   // namespace f4m_14204a4c0

// @f4 0x142b14e80
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142b14e90 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b14e90()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b14e90
