#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <type_traits>

// @f4 0x140bffcb0
// TMenuFactory<WorkshopMenu,&g_pWorkshopMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_140bffcc0 {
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
class WorkshopMenu : public IMenu {
public:
    // WorkshopMenu::WorkshopMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    WorkshopMenu* WorkshopMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pWorkshopMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a WorkshopMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<WorkshopMenu, &g_pWorkshopMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x440);  // sizeof(WorkshopMenu)
    if (memory) {
        return static_cast<WorkshopMenu*>(memory)->WorkshopMenu_ctor(message);
    }
    return 0;
}
}   // namespace f4m_140bffcc0
