#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c62ce0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c62cf0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62cf0

// @f4 0x140c62d30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c62d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c62d40

// @f4 0x140c62d80
// MagicCaster::MagicCaster   magiccaster.cpp:91
namespace f4m_140c62d90 {
// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class MagicCaster;
class MagicItem;

extern void (*DAT_142d30108[])(MagicCaster* apCaster) throw();   // MagicCaster's virtual table

// Sets the virtual table before the members are built.
struct MagicCasterVirtuals
{
    MagicCasterVirtuals() : pVirtuals(DAT_142d30108) {}

    void (**pVirtuals)(MagicCaster* apCaster) throw();   // 0x0
};

struct BSSoundHandle
{
    char pad00[0x8];
};

class BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator() throw();

    void* pBuffer;               // 0x0
    unsigned int iAllocSize;     // 0x8
};

class BSTArrayBase
{
public:
    BSTArrayBase() throw();

    unsigned int iSize;   // 0x0
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize) throw();
};

struct ObjectRefHandle
{
    ObjectRefHandle() : iBits(0) {}

    unsigned int iBits;   // 0x0
};

class MagicCaster : public MagicCasterVirtuals
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    MagicCaster();

    // SetCurrentSpell with no spell; slot 17 is SetCurrentSpellImpl.
    void ClearCurrentSpell() throw()
    {
        pCurrentSpell = NULL;
        fNextTargetUpdate = 0.0f;
        fCastingTimer = 0.0f;
        fCurrentSpellCost = 1.0f;
        eState = NO_SPELL;
        pVirtuals[17](this);
    }

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;   // 0x8
    ObjectRefHandle hDesiredTarget;                           // 0x20
    MagicItem* pCurrentSpell;                                 // 0x28
    State eState;                                             // 0x30
    float fCastingTimer;                                      // 0x34
    float fCurrentSpellCost;                                  // 0x38
    float fMagnitudeOverride;                                 // 0x3C
    float fNextTargetUpdate;                                  // 0x40
    float fProjectileTimer;                                   // 0x44
};

// src: PC_PDB_2019 0x140c62d90
MagicCaster::MagicCaster()
    : eState(NO_SPELL), fMagnitudeOverride(0.0f), fNextTargetUpdate(0.0f), fProjectileTimer(0.0f)
{
    ScopedMemoryContext memoryContext(0x5c);
    ClearCurrentSpell();
    fCurrentSpellCost = 1.0f;
    hSounds.SetSize(5);
}
}   // namespace f4m_140c62d90

// @f4 0x140c62e50
// MagicCaster::~MagicCaster   magiccaster.cpp:112
namespace f4m_140c62e60 {
namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

struct BSSoundHandle
{
    bool IsValid() const throw();
    bool Release(bool abImmediate) throw();

    char pad00[0x8];
};

class BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator() throw();
    void Deallocate() throw();

    void* pBuffer;               // 0x0
    unsigned int iAllocSize;     // 0x8
};

class BSTArrayBase
{
public:
    ~BSTArrayBase() throw();

    unsigned int iSize;   // 0x0
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw()
    {
        if (this->pBuffer) {
            this->Deallocate();
            iSize = 0;
        }
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->pBuffer)[aiIndex]; }
};

class MagicCaster
{
public:
    virtual ~MagicCaster();

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;   // 0x8
};

// src: PC_PDB_2019 0x140c62e60
MagicCaster::~MagicCaster()
{
    for (int eid = 0; eid <= MagicSystem::ESSID_CAST_LOOP; ++eid) {
        if (hSounds[eid].IsValid()) {
            hSounds[eid].Release(true);
        }
    }
}
}   // namespace f4m_140c62e60
