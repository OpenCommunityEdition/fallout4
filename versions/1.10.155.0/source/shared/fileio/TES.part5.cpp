#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x140106120
// BSScrapArray<TESObjectCELL *>::~BSScrapArray<TESObjectCELL *>
namespace f4m_140106130 {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELLPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140106130

// @f4 0x1401065b0
// BSTEventSource<LoadingStatusChanged::Event>::~BSTEventSource<LoadingStatusChanged::Event>
namespace f4m_1401065c0 {
struct LoadingStatusChanged_EventSink;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct LoadingStatusChanged_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<LoadingStatusChanged::Event>
struct LoadingStatusChanged_EventSource {
    BSSpinLock lock;
    LoadingStatusChanged_EventSinkPtrArray sinks;
    LoadingStatusChanged_EventSinkPtrArray pendingRegisters;
    LoadingStatusChanged_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LoadingStatusChanged_EventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1401065c0

// @f4 0x1401067d0
// `anonymous namespace'::GatherQueuedRefFunctor::~GatherQueuedRefFunctor
namespace f4m_1401067e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void GatherQueuedRefFunctor_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1401067e0

// @f4 0x140106820
// TES::ParticleObjectCache::~ParticleObjectCache   tes.h:1126
namespace f4m_140106830 {
// src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        const long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!remaining) {
            DeleteThis();
        }
    }

private:
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// src: PC_PDB_2019 0x141b0f2e0, 0x141b0f450
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// src: reasoned name for access to the lazily initialized memory manager
inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: modding community
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* previous = m_pObject;
            m_pObject = object;
            if (object) {
                object->IncRefCount();
            }
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140106830
class TES {
public:
    class ParticleObjectCache {
    public:
        ~ParticleObjectCache() throw();

    private:
        NiPointer<NiAVObject> spModel;
        NiPointer<NiAVObject>* pspClones;
        ParticleObjectCache* pNext;
    };
};

// src: reasoned name for the count stored before a dynamically allocated clone array
struct __declspec(align(8)) CloneArrayHeader {
    int count;
};

// src: PC_PDB_2019 0x140106830
TES::ParticleObjectCache::~ParticleObjectCache() throw()
{
    spModel = 0;
    if (pspClones) {
        CloneArrayHeader* allocation = reinterpret_cast<CloneArrayHeader*>(pspClones) - 1;
        int remaining = allocation->count;
        NiPointer<NiAVObject>* end = pspClones + remaining;
        while (--remaining >= 0) {
            (--end)->~NiPointer();
        }
        MemoryManager::GetSingleton()->Deallocate(allocation, false);
    }
}
}   // namespace f4m_140106830

// @f4 0x140106da0
// BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_140106db0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* TESModelDB_TESQueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner106db0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_op_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner106db0::BSAutoQueuedResourceCollection_op_arrow()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? TESModelDB_TESQueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_140106db0
