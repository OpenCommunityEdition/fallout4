#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdlib.h>

// @f4 0x140d451b0
// BGSImpactManager::BGSImpactManager
namespace f4m_140d451c0 {
struct BGSFootstepEvent;
struct BGSCombatImpactEvent;
struct BGSCollisionSoundEvent;
template<class Event> class BSTEventSink { public: BSTEventSink() {} virtual ~BSTEventSink(); };
class BGSImpactManager;
extern BGSImpactManager* DAT_1459da120;
struct ImpactSingletonStorage { unsigned char storage; };
class ImpactSingletonBase : public ImpactSingletonStorage {};
class ImpactManagerSingleton : public ImpactSingletonBase
{
public:
    ImpactManagerSingleton();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct ImpactDebugArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() {owningThread=0;lockCount=0;} };
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public BSTEventSink<BGSCombatImpactEvent>, public BSTEventSink<BGSCollisionSoundEvent>, public ImpactManagerSingleton
{
    struct CollisionSoundHistoryItem;
    struct CollisionHistory { CollisionSoundHistoryItem* head; CollisionHistory() : head(0) {} };
    struct ImpactDebugDataManager
    {
        ImpactDebugArray DebugData;
        ConstructedSpinLock DebugDataLock;
        unsigned int uiTrackerIndex;
        int eCurrentLogLevel;
        bool bDebugEnabled, bDataChanged;
        ImpactDebugDataManager() : DebugDataLock(ConstructedSpinLock()), uiTrackerIndex(0), eCurrentLogLevel(1), bDebugEnabled(false), bDataChanged(false) {}
    };
    CollisionHistory CollisionSoundHistory;
    ImpactDebugDataManager DebugManager;
public:
    BGSImpactManager();
    virtual ~BGSImpactManager();
};
inline ImpactManagerSingleton::ImpactManagerSingleton() { DAT_1459da120 = static_cast<BGSImpactManager*>(this); }
// src: PC_PDB_2019 0x140d451c0
BGSImpactManager::BGSImpactManager() {}


}   // namespace f4m_140d451c0
