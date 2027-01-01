#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <atomic>
#include <stdint.h>
#include <math.h>
#include <xapobase.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x141b037e0
// BSXAudio2AudioEffects::GetEffect   bsxaudio2audioeffect.cpp:469
namespace f4m_141b037f0 {
// src: PC_PDB_2019 0x141b037f0
// BSAudio/XAudio2/BSXAudio2AudioEffect.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSCXAPOWrapper;

namespace BSXAudio2AudioEffects
{
    typedef BSCXAPOWrapper* (*CreateEffectFunc)();

    BSCXAPOWrapper* GetEffect(unsigned int auiID);
}

// the registered effect factories, by effect ID
extern BSTHashMap<unsigned int, BSXAudio2AudioEffects::CreateEffectFunc, BSTDefaultScatterTable> DAT_143843ce0;

BSCXAPOWrapper* BSXAudio2AudioEffects::GetEffect(unsigned int auiID)
{
    BSCXAPOWrapper* pEffect = 0;
    CreateEffectFunc pfnCreate;
    if (DAT_143843ce0.GetValue(auiID, pfnCreate))
        pEffect = pfnCreate();
    return pEffect;
}
}   // namespace f4m_141b037f0

// @f4 0x141b03870
// `anonymous namespace'::GetBSOverdrive_XAPOInstance   bsxaudio2audioeffect.cpp:460
namespace f4m_141b03880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d750;
void BSCXAPOCache_QFreeObject(void *object);

void GetBSOverdrive_XAPOInstance_f() { BSCXAPOCache_QFreeObject(&DAT_145b0d750); }
}   // namespace f4m_141b03880

// @f4 0x141b03890
// `anonymous namespace'::GetBSStateVariableFilter_XAPOInstance   bsxaudio2audioeffect.cpp:461
namespace f4m_141b038a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0dc60;
void BSCXAPOCache_QFreeObject_2(void *object);

void GetBSStateVariableFilter_XAPOInstance_f() { BSCXAPOCache_QFreeObject_2(&DAT_145b0dc60); }
}   // namespace f4m_141b038a0

// @f4 0x141b038b0
// `anonymous namespace'::GetBSDelayEffect_XAPOInstance   bsxaudio2audioeffect.cpp:462
namespace f4m_141b038c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0e4e0;
void BSCXAPOCache_QFreeObject_3(void *object);

void GetBSDelayEffect_XAPOInstance_f() { BSCXAPOCache_QFreeObject_3(&DAT_145b0e4e0); }
}   // namespace f4m_141b038c0

// @f4 0x141b03c00
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSDelayEffect_XAPO,8>::BSCXAPOCache<`anonymous namespace'::BSDelayEffect_XAPO,8>   bsxaudio2audioeffect.cpp:386
namespace f4m_141b03c10 {
struct XAPO_REGISTRATION_PROPERTIES;
struct XAPOVirtualTable; // src: reasoned name for the effect's virtual interface

extern const XAPO_REGISTRATION_PROPERTIES BSDelayEffect_XAPO_RegPropC_f;
extern const XAPOVirtualTable DAT_142e0a448;

// src: PC_PDB_2019 0x141b016c4
struct CXAPOBase
{
    const XAPOVirtualTable* virtualFunctions;

    // src: reasoned names for the XAPO base state
    long referenceCount;
    int locked;
    const XAPO_REGISTRATION_PROPERTIES* registration;
    unsigned int inputFrameSize;
    unsigned int outputFrameSize;
    const void* mixFunction;
    const void* mixMatrix;
};

extern "C" CXAPOBase* CXAPOBase_ctor(
    CXAPOBase* effect, const XAPO_REGISTRATION_PROPERTIES* registrationProperties);

namespace
{
    // src: RTTI
    struct BSDelayEffect_XAPO
    {
        BSDelayEffect_XAPO()
        {
            CXAPOBase_ctor(&base, &BSDelayEffect_XAPO_RegPropC_f);
            base.virtualFunctions = &DAT_142e0a448;
            delayEnd = delaySamples;
            delayCursor = delaySamples;
            delayDuration = 0.0;
            playbackTime = 0.0;
            memset(delaySamples, 0, sizeof(delaySamples));
        }

        CXAPOBase base;

        // src: reasoned names for the delay line and its state
        float delaySamples[9600];
        float* delayEnd;
        float* delayCursor;
        double delayDuration;
        double playbackTime;
    };

    template <class Effect, int Capacity>
    struct BSCXAPOCache
    {
        BSCXAPOCache();

        // src: reasoned name for the preallocated effects
        Effect effects[Capacity];
    };

    // src: PC_PDB_2019 0x141b03c10
    template <>
    BSCXAPOCache<BSDelayEffect_XAPO, 8>::BSCXAPOCache()
    {
    }
}
}   // namespace f4m_141b03c10

// @f4 0x141b03ca0
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSOverdrive_XAPO,16>::BSCXAPOCache<`anonymous namespace'::BSOverdrive_XAPO,16>   bsxaudio2audioeffect.cpp:386
namespace f4m_141b03cb0 {
extern "C" void CXAPOBase_ctor(void* element, void* arg);
extern "C" uint8_t BSOverdrive_XAPO_RegPropC_f[];
extern "C" uint8_t DAT_142e0a308[];

// One overdrive XAPO element.  src: reasoned name
struct Element
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;   // 0x30
    float m_fField34;      // 0x34
    float m_fField38;      // 0x38
    float m_fField3c;      // 0x3c
    float m_fField40;      // 0x40
    float m_fField44;      // 0x44
    float m_fField48;      // 0x48
    uint8_t m_auGap4c[4];
};

// src: reasoned name
struct Self
{
    Element m_kElements[16];
};

// src: reasoned name — constructs the sixteen XAPO elements.
Self* BSCXAPOCache_ctor(Self* self)
{
    Element* element = self->m_kElements;
    for (int i = 15; i >= 0; --i)
    {
        CXAPOBase_ctor(element, BSOverdrive_XAPO_RegPropC_f);
        element->m_pVtable = DAT_142e0a308;
        element->m_uField30 = 0;
        element->m_fField34 = 1.0f;
        element->m_fField38 = 1.0f;
        element->m_fField3c = 0.25f;
        element->m_fField40 = 0.75f;
        element->m_fField44 = 2.0f;
        element->m_fField48 = 3.0f;
        ++element;
    }

    return self;
}
}   // namespace f4m_141b03cb0

// @f4 0x141b03f30
// `anonymous namespace'::AutoRegisterBSCXAPOCreator::AutoRegisterBSCXAPOCreator   bsxaudio2audioeffect.cpp:442
namespace f4m_141b03f40 {
extern unsigned char DAT_143843ce8[];
extern void* DAT_143843d08;
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);
void BSCRC32_GenerateCRC(void*, int, int);

void* AutoRegisterBSCXAPOCreator_ctor(void* apArg1, int apArg2, void* apArg3)
{
    int tmp;
    unsigned char tmp2[16];
    BSCRC32_GenerateCRC(&tmp, apArg2, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt(DAT_143843ce8, DAT_143843d08, tmp, &apArg2, &apArg3, tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(DAT_143843ce8);
        } while ((BSTScatterTableKernel_SetAt(DAT_143843ce8, DAT_143843d08, value, &apArg2, &apArg3, tmp2)) == 0);
    }
    return apArg1;
}
}   // namespace f4m_141b03f40

// @f4 0x141b03fe0
// BSCXAPOWrapper::BSCXAPOWrapper   bsxaudio2audioeffect.h:26
namespace f4m_141b03ff0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CXAPOBase_ctor(ConstructedObject* object);

extern const char DAT_142e0a208;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSCXAPOWrapper_ctor(ConstructedObject* object)
{
    CXAPOBase_ctor(object);
    object->vtable = &DAT_142e0a208;
    return object;
}
}   // namespace f4m_141b03ff0

// @f4 0x141b04010
// `anonymous namespace'::BSDelayEffect_XAPO::BSDelayEffect_XAPO   bsxaudio2audioeffect.cpp:279
namespace f4m_141b04020 {
extern "C" void CXAPOBase_ctor(void* self, void* param);
extern "C" void* memset_f(void* dest, int value, size_t size);
extern "C" void* BSDelayEffect_XAPO_RegPropC_f;
extern "C" char DAT_142e0a448;

struct BSDelayEffect_XAPO_141b04020 {
    void* vtable;
    uint8_t unk08[0x28];
    void* ptr30;
    uint8_t unk38[0x95f8];
    void* ptr9630;
    void* ptr9638;
    void* ptr9640;
    void* ptr9648;
};

extern "C" BSDelayEffect_XAPO_141b04020* BSDelayEffect_XAPO_ctor(BSDelayEffect_XAPO_141b04020* self)
{
    CXAPOBase_ctor(self, &BSDelayEffect_XAPO_RegPropC_f);
    self->vtable = &DAT_142e0a448;
    void* p = &self->ptr30;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->ptr9630 = p;
    self->ptr9638 = p;
    self->ptr9640 = nullptr;
    self->ptr9648 = nullptr;
    memset_f(&self->ptr30, 0, 0x9600);
    return self;
}
}   // namespace f4m_141b04020

// @f4 0x141b04070
// `anonymous namespace'::BSOverdrive_XAPO::BSOverdrive_XAPO   bsxaudio2audioeffect.cpp:55
namespace f4m_141b04080 {
// BSOverdrive_XAPO (anonymous namespace): the effect parameters are stored
// directly behind the base object.  src: RTTI (??_7BSOverdrive_XAPO@?A0xd3ae6fc7@@6B@)
struct BSOverdrive_XAPO {
    void* m_pVtable;          // 0x00
    uint8_t pad008[0x28];     // 0x08
    int32_t m_iField30;       // 0x30
    float m_fGain;            // 0x34
    float m_fField38;         // 0x38
    float m_fField3C;         // 0x3c
    float m_fField40;         // 0x40
    float m_fField44;         // 0x44
    float m_fField48;         // 0x48
};

// Vtable of the class and the base-class descriptor.  src: RTTI / reasoned name
extern "C" char DAT_142e0a308[];
extern "C" char BSOverdrive_XAPO_RegPropC_f[];

// Base constructor.  src: reasoned name
extern "C" void CXAPOBase_ctor(void* self, void* descriptor);

// Constructs an overdrive effect with its default parameter set.
// src: RTTI (BSOverdrive_XAPO)
void* BSOverdrive_XAPO_ctor(BSOverdrive_XAPO* self)
{
    CXAPOBase_ctor(self, BSOverdrive_XAPO_RegPropC_f);
    self->m_pVtable = DAT_142e0a308;
    self->m_iField30 = 0;
    self->m_fGain = 1.0f;
    self->m_fField38 = 1.0f;
    self->m_fField3C = 0.25f;
    self->m_fField40 = 0.75f;
    self->m_fField44 = 2.0f;
    self->m_fField48 = 3.0f;
    return self;
}
}   // namespace f4m_141b04080

// @f4 0x141b040d0
// `anonymous namespace'::BSStateVariableFilter_XAPO::BSStateVariableFilter_XAPO   bsxaudio2audioeffect.cpp:159
namespace f4m_141b040e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    float m74; // +0x74
    __int64 m78; // +0x78
    int m80; // +0x80
};

extern unsigned char DAT_142e0a3a8[];
extern unsigned char BSStateVariableFilter_XAPO_RegPropC_f[];
void CXAPOBase_ctor(void*, void*);
float sinf_f(float);

void* BSStateVariableFilter_XAPO_ctor(Object* apArg1)
{
    CXAPOBase_ctor(apArg1, BSStateVariableFilter_XAPO_RegPropC_f);
    apArg1->m78 = 0x3f800000;
    apArg1->m0 = DAT_142e0a3a8;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m74 = (sinf_f(((*(float*)&apArg1->m70) * 3.1415927f) * 2.0833333e-05f)) * 2.0f;
    return apArg1;
}
}   // namespace f4m_141b040e0

// @f4 0x141b04160
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSDelayEffect_XAPO,8>::~BSCXAPOCache<`anonymous namespace'::BSDelayEffect_XAPO,8>
namespace f4m_141b04170 {
extern "C" void CXAPOBase_dtor(void* self);
extern "C" void* DAT_142e0a208;

extern "C" void BSCXAPOCache_dtor(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x4b280;
    for (int i = 7; i >= 0; --i) {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &DAT_142e0a208;
        CXAPOBase_dtor(p);
    }
}
}   // namespace f4m_141b04170

// @f4 0x141b041b0
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSOverdrive_XAPO,16>::~BSCXAPOCache<`anonymous namespace'::BSOverdrive_XAPO,16>
namespace f4m_141b041c0 {
extern "C" void* DAT_142e0a208;
extern "C" void CXAPOBase_dtor(void* self);

struct BSCXAPOWrapper_141b041c0 {
    void* vtable;
};

extern "C" void BSCXAPOCache_dtor_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSCXAPOWrapper_141b041c0* elem = reinterpret_cast<BSCXAPOWrapper_141b041c0*>(p + 0x500);
    int count = 0xF;
    do {
        elem = reinterpret_cast<BSCXAPOWrapper_141b041c0*>(reinterpret_cast<uint8_t*>(elem) - 0x50);
        elem->vtable = &DAT_142e0a208;
        CXAPOBase_dtor(elem);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_141b041c0

// @f4 0x141b04210
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSStateVariableFilter_XAPO,16>::~BSCXAPOCache<`anonymous namespace'::BSStateVariableFilter_XAPO,16>
namespace f4m_141b04220 {
extern "C" void CXAPOBase_dtor(void* self);
extern "C" void* DAT_142e0a208;

extern "C" void BSCXAPOCache_dtor_3(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = p + 0x880;
    int edi = 0xF;
    void* vtable = &DAT_142e0a208;
    do {
        rbx -= 0x88;
        *reinterpret_cast<void**>(rbx) = vtable;
        CXAPOBase_dtor(rbx);
        --edi;
    } while (edi >= 0);
}
}   // namespace f4m_141b04220

// @f4 0x141b04420
// BSCXAPOWrapper::`scalar deleting destructor'
namespace f4m_141b04430 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSCXAPOWrapper_scalar_deleting_destructor(unsigned int flags);
};

void* BSCXAPOWrapper::BSCXAPOWrapper_scalar_deleting_destructor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141b04430

// @f4 0x141b04480
// `anonymous namespace'::BSDelayEffect_XAPO::`scalar deleting destructor'
namespace f4m_141b04490 {
struct MemoryManager;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AudioProcessorWrapper
{
    const void* dispatch;
};

extern const void* DAT_142e0a208;
void CXAPOBase_dtor(AudioProcessorWrapper* wrapper);

inline void FreeWrapper(AudioProcessorWrapper* wrapper)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, wrapper, false);
}

AudioProcessorWrapper* BSDelayEffect_XAPO_scalar_deleting_destructor(AudioProcessorWrapper* wrapper, uint32_t flags)
{
    wrapper->dispatch = &DAT_142e0a208;
    CXAPOBase_dtor(wrapper);

    if (flags & 1)
        FreeWrapper(wrapper);
    return wrapper;
}
}   // namespace f4m_141b04490

// @f4 0x141b044e0
// `anonymous namespace'::BSOverdrive_XAPO::`scalar deleting destructor'
namespace f4m_141b044f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSOverdrive_XAPO_scalar_deleting_destructor(unsigned int flags);
};

void* BSCXAPOWrapper::BSOverdrive_XAPO_scalar_deleting_destructor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141b044f0

// @f4 0x141b04540
// `anonymous namespace'::BSStateVariableFilter_XAPO::`scalar deleting destructor'
namespace f4m_141b04550 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void CXAPOBase_dtor(void* object);

// src: RTTI (BSCXAPOWrapper, vtable slot 0 is its scalar deleting destructor)
class BSCXAPOWrapper
{
public:
	virtual ~BSCXAPOWrapper() { CXAPOBase_dtor(this); }

	void* BSStateVariableFilter_XAPO_scalar_deleting_destructor(unsigned int flags);
};

void* BSCXAPOWrapper::BSStateVariableFilter_XAPO_scalar_deleting_destructor(unsigned int flags)
{
	this->BSCXAPOWrapper::~BSCXAPOWrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141b04550

// @f4 0x141b04660
// `anonymous namespace'::BSDelayEffect_XAPO::DoApplyParams   bsxaudio2audioeffect.cpp:363
namespace f4m_141b04670 {
struct FUN_141b04670_Parameters {
    uint8_t base[8];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

struct FUN_141b04670_Effect {
    uint8_t base[0x9640];
    uint32_t delay;
    uint32_t feedback;
    uint32_t mix;
};

// Copies the delay, feedback and mix settings from the parameter block into the effect.
void BSDelayEffect_XAPO_DoApplyParams(FUN_141b04670_Effect* effect, const FUN_141b04670_Parameters* parameters)
{
    effect->delay = parameters->delay;
    effect->feedback = parameters->feedback;
    effect->mix = parameters->mix;
}
}   // namespace f4m_141b04670

// @f4 0x141b04680
// `anonymous namespace'::BSOverdrive_XAPO::DoApplyParams   bsxaudio2audioeffect.cpp:126
namespace f4m_141b04690 {
struct RangeSource_141b04690
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t start;
    uint32_t unk0c;
    uint32_t low;
    uint32_t high;
};

struct RangeTarget_141b04690
{
    char pad00[0x34];
    uint32_t start;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t high;
    float inverseSpan;
    float ratio;
};

void BSOverdrive_XAPO_DoApplyParams(RangeTarget_141b04690* target, const RangeSource_141b04690* source)
{
    target->start = source->start;
    target->unk38 = source->unk0c;
    target->unk3c = source->low;
    target->high = source->high;

    float span = *(const float*)&source->high - *(const float*)&source->low;
    target->inverseSpan = 1.0f / span;
    target->ratio = *(const float*)&source->high / *(const float*)&source->low;
}
}   // namespace f4m_141b04690

// @f4 0x141b046d0
// `anonymous namespace'::BSStateVariableFilter_XAPO::DoApplyParams   bsxaudio2audioeffect.cpp:233
namespace f4m_141b046e0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	float fc;
	unsigned int u10;
};

struct Object
{
	char pad00[0x70];
	unsigned int u70;
	char pad74[0x4];
	float f78;
	char pad7c[0x4];
	unsigned int u80;
};



void BSStateVariableFilter_XAPO_DoApplyParams(Object* apThis, Arg1* apArg1)
{
	apThis->u70 = apArg1->u8;
	float v0 = 1.0f / apArg1->fc;
	apThis->f78 = v0;
	unsigned int v1 = apArg1->u10;
	apThis->u80 = v1;
}
}   // namespace f4m_141b046e0

// @f4 0x141b04800
// `anonymous namespace'::BSDelayEffect_XAPO::GetKey   bsxaudio2audioeffect.cpp:288
namespace f4m_141b04810 {
void BSAudioEffects_BSDelayEffectParams_GetKeyS();

void BSDelayEffect_XAPO_GetKey(void)
{
    BSAudioEffects_BSDelayEffectParams_GetKeyS();
    return;
}
}   // namespace f4m_141b04810

// @f4 0x141b04810
// `anonymous namespace'::BSOverdrive_XAPO::GetKey   bsxaudio2audioeffect.cpp:59
namespace f4m_141b04820 {
void BSAudioEffects_BSOverdriveParams_GetKeyS();

void BSOverdrive_XAPO_GetKey(void)
{
    BSAudioEffects_BSOverdriveParams_GetKeyS();
    return;
}
}   // namespace f4m_141b04820

// @f4 0x141b04820
// `anonymous namespace'::BSStateVariableFilter_XAPO::GetKey   bsxaudio2audioeffect.cpp:167
namespace f4m_141b04830 {
void BSAudioEffects_BSStateVariableFilterParams_GetKeyS();

void BSStateVariableFilter_XAPO_GetKey(void)
{
    BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
    return;
}
}   // namespace f4m_141b04830

// @f4 0x141b04830
// `anonymous namespace'::BSDelayEffect_XAPO::GetName   bsxaudio2audioeffect.cpp:292
namespace f4m_141b04840 {
void BSAudioEffects_BSDelayEffectParams_GetNameS();

void BSDelayEffect_XAPO_GetName(void)
{
    BSAudioEffects_BSDelayEffectParams_GetNameS();
    return;
}
}   // namespace f4m_141b04840

// @f4 0x141b04840
// `anonymous namespace'::BSOverdrive_XAPO::GetName   bsxaudio2audioeffect.cpp:60
namespace f4m_141b04850 {
void BSAudioEffects_BSOverdriveParams_GetNameS();

void BSOverdrive_XAPO_GetName(void)
{
    BSAudioEffects_BSOverdriveParams_GetNameS();
    return;
}
}   // namespace f4m_141b04850

// @f4 0x141b04850
// `anonymous namespace'::BSStateVariableFilter_XAPO::GetName   bsxaudio2audioeffect.cpp:168
namespace f4m_141b04860 {
void BSAudioEffects_BSStateVariableFilterParams_GetNameS();

void BSStateVariableFilter_XAPO_GetName(void)
{
    BSAudioEffects_BSStateVariableFilterParams_GetNameS();
    return;
}
}   // namespace f4m_141b04860

// @f4 0x141b04930
// `anonymous namespace'::BSDelayEffect_XAPO::LockForProcess   bsxaudio2audioeffect.cpp:343
namespace f4m_141b04940 {
struct BufferHolder_141b04940
{
    uint32_t buffer[0x258c];       
    uint32_t* bufferPtr;           
    uint64_t unk9638;              
    uint64_t unk9640;              
    uint32_t count;                
    uint32_t mode;                 
};

struct AudioInfo_141b04940
{
    uint8_t unk00;                 
    uint8_t unk01;                 
    uint16_t channels;             
    uint32_t sampleRate;           
};

void CXAPOBase_LockForProcess(BufferHolder_141b04940* holder, uint32_t arg2, AudioInfo_141b04940** info, uint32_t arg4, uint32_t arg5);

void BSDelayEffect_XAPO_LockForProcess(BufferHolder_141b04940* holder, uint32_t arg2, AudioInfo_141b04940** info, uint32_t arg4, uint32_t arg5)
{
    AudioInfo_141b04940* audio;
    if (arg2 != 0 && info != 0 && (audio = *info) != 0 &&
        audio->channels <= 2 && audio->sampleRate <= 48000 && holder->count != 0)
    {
        size_t pos = audio->channels * holder->count * audio->sampleRate / 1000;
        holder->bufferPtr = &holder->buffer[pos + 12];
        holder->mode = audio->channels;
    }
    else
    {
        holder->mode = 0;
        holder->bufferPtr = &holder->buffer[12];
    }
    CXAPOBase_LockForProcess(holder, arg2, info, arg4, arg5);
}
}   // namespace f4m_141b04940

// @f4 0x141b049e0
// `anonymous namespace'::BSOverdrive_XAPO::LockForProcess   bsxaudio2audioeffect.cpp:112
namespace f4m_141b049f0 {
uint64_t CXAPOBase_LockForProcess(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSOverdrive_XAPO_LockForProcess(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint32_t>(arg2) == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
            const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x2);
            *reinterpret_cast<uint32_t*>(arg1 + 0x30) = static_cast<uint32_t>(value2);
            return CXAPOBase_LockForProcess(arg1, arg2, arg3, arg4);
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
        return CXAPOBase_LockForProcess(arg1, arg2, arg3, arg4);
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return CXAPOBase_LockForProcess(arg1, arg2, arg3, arg4);
}
}   // namespace f4m_141b049f0

// @f4 0x141b04a10
// `anonymous namespace'::BSStateVariableFilter_XAPO::LockForProcess   bsxaudio2audioeffect.cpp:216
namespace f4m_141b04a20 {
// The audio format block of the Windows SDK (the leading fields used here).
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;        // 0x00
    unsigned short nChannels;         // 0x02
    unsigned long nSamplesPerSec;     // 0x04
    unsigned long nAvgBytesPerSec;    // 0x08
    unsigned short nBlockAlign;       // 0x0c
    unsigned short wBitsPerSample;    // 0x0e
    unsigned short cbSize;            // 0x10
};

// src: PC_PDB_2019 (XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS: the buffer parameters an audio processing object is locked with)
struct XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS
{
    const tWAVEFORMATEX* pFormat;      // 0x00
    unsigned int MaxFrameCount;       // 0x08
};

// The audio processing object base of the XAudio2 SDK.
class CXAPOBase
{
public:
    virtual ~CXAPOBase();
    virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

    char cData08[0x68];
};

namespace
{
    // src: PC_PDB_2019 (BSStateVariableFilter_XAPO: a state variable filter effect; field names assumed)
    class BSStateVariableFilter_XAPO : public CXAPOBase
    {
    public:
        virtual long LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
            unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams);

        float fFrequency;         // 0x70
        float fFrequencyCoef;     // 0x74
        char cData78[4];
        unsigned int uiChannels;  // 0x7c
    };

    // Takes the channel count (at most 8) and the sample rate of the input format, and sets the filter's frequency
    // coefficient 2 sin(pi f / rate); without an input it assumes 48000 Hz.
    // src: PC_PDB_2019 0x141b04a20
    long BSStateVariableFilter_XAPO::LockForProcess(unsigned int auiInputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
        unsigned int auiOutputParamCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
    {
        if (auiInputParamCount && apInputParams)
        {
            const unsigned short usChannels = apInputParams->pFormat->nChannels;
            uiChannels = usChannels < 8 ? usChannels : 8;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f / static_cast<float>(apInputParams->pFormat->nSamplesPerSec)) * 2.0f;
        }
        else
        {
            uiChannels = 0;
            fFrequencyCoef = sinf(fFrequency * 3.1415927f * (1.0f / 48000.0f)) * 2.0f;
        }
        return CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
    }
}
}   // namespace f4m_141b04a20

// @f4 0x141b04ae0
// `anonymous namespace'::BSDelayEffect_XAPO::Process   bsxaudio2audioeffect.cpp:306
namespace f4m_141b04af0 {
struct AudioProcessBuffer {
    float* samples;
    unsigned flags;
    unsigned validFrames;
};

struct EchoEffect {
    char processorState[0x30];
    float delay[9600];
    float* delayEnd;
    float* cursor;
    float wetGain;
    float feedback;
    unsigned delayFrames;
    unsigned channels;
};

void BSDelayEffect_XAPO_Process(EchoEffect* effect, unsigned inputCount, const AudioProcessBuffer* inputs,
                   unsigned, AudioProcessBuffer*, int enabled)
{
    if (!enabled || !inputCount || !inputs || inputs->flags != 1 || !effect->channels)
        return;

    float* sample = inputs->samples;
    float* end = sample + inputs->validFrames * effect->channels;
    for (; sample < end; ++sample) {
        if (effect->cursor == effect->delayEnd)
            effect->cursor = effect->delay;
        float delayed = *effect->cursor;
        float input = *sample;
        float output = delayed * effect->wetGain;
        float next = delayed * effect->feedback + input;
        *effect->cursor = next >= 1.0f ? 1.0f : next;
        output += input;
        *sample = output >= 1.0f ? 1.0f : output;
        ++effect->cursor;
    }
}
}   // namespace f4m_141b04af0

// @f4 0x141b05080
// `anonymous namespace'::BSStateVariableFilter_XAPO::Process   bsxaudio2audioeffect.cpp:179
namespace f4m_141b05090 {
namespace
{
// src: RTTI
class BSStateVariableFilter_XAPO : public CXAPOBase
{
public:
    virtual void Process(unsigned int auiInputParamCount,
                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                         unsigned int auiOutputParamCount,
                         XAPO_PROCESS_BUFFER_PARAMETERS* apOutputParams,
                         int abIsEnabled);

private:
    // src: reasoned from the per-channel state-variable filter and its coefficients.
    float lowPass[8];
    float bandPass[8];
    float sampleRate;
    float frequencyCoefficient;
    float damping;
    unsigned int channelCount;
    int outputMode;
};

// src: PC_PDB_2019 0x141b05090
void BSStateVariableFilter_XAPO::Process(unsigned int auiInputParamCount,
                                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                                         unsigned int,
                                         XAPO_PROCESS_BUFFER_PARAMETERS*,
                                         int abIsEnabled)
{
    if (abIsEnabled == 0 || auiInputParamCount == 0 || apInputParams == nullptr
        || apInputParams->BufferFlags != XAPO_BUFFER_VALID)
        return;

    float* pBuffer = static_cast<float*>(apInputParams->pBuffer);
    float fpassOutputA[4];

    for (unsigned int frame = 0; frame < apInputParams->ValidFrameCount; frame++)
    {
        for (unsigned int i = 0; i < channelCount; i++)
        {
            const float fInput = *pBuffer++;
            const float residual = fInput - lowPass[i];
            const float dampedBand = bandPass[i] * damping;
            const float highPassOutput = residual - dampedBand;
            fpassOutputA[0] = highPassOutput;
            // Q14: Retain the order of state updates and response calculations.
            const float fBandpassOutput = frequencyCoefficient * highPassOutput + bandPass[i];
            const float lowPassOutput = frequencyCoefficient * fBandpassOutput + lowPass[i];
            fpassOutputA[2] = fBandpassOutput;
            fpassOutputA[3] = lowPassOutput + highPassOutput;
            bandPass[i] = fBandpassOutput;
            lowPass[i] = lowPassOutput;
            fpassOutputA[1] = lowPassOutput;
            *(pBuffer - 1) = fpassOutputA[outputMode];
        }
    }
}
}
}   // namespace f4m_141b05090

// @f4 0x141b05290
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSOverdrive_XAPO,16>::QFreeObject   bsxaudio2audioeffect.cpp:390
namespace f4m_141b052a0 {
// src: PC_PDB_2019 0x141b052a0
namespace
{
// Cache entry of BSCXAPOCache<BSOverdrive_XAPO,16>: an XAPO effect object with a
// COM-style reference count at 0x2c and the overdrive gain/threshold settings at
// 0x30..0x48 (total size 0x50).
struct BSOverdrive_XAPO
{
    virtual void vf00();
    virtual int AddRef();
    virtual void Release();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void ResetState();

    char gap08[0x24];
    int m_lReferenceCount;
    unsigned int uiChannelCount;
    float fInputGain;
    float fOutputGain;
    float fLowThreshold;
    float fHighThreshold;
    float fInverseThresholdDelta;
    float fThresholdRatio;
    char gap4c[4];
};

// Fixed-size pool of XAPO effects; QFreeObject hands out a slot whose reference
// count is one, raising it for the caller, or allocates a fresh effect.
template <class T, unsigned int N>
struct BSCXAPOCache
{
    T ObjectCacheA[N];

    T* QFreeObject();
};
}

extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char BSOverdrive_XAPO_RegPropC_f[];
extern unsigned char DAT_142e0a308[];

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, unsigned int alignment, bool zero);
void CXAPOBase_ctor(void* object, const void* registrationProperties);

BSOverdrive_XAPO* BSCXAPOCache<BSOverdrive_XAPO, 16>::QFreeObject()
{
    BSOverdrive_XAPO* found = 0;
    unsigned int index = 0;
    while (index < 16)
    {
        BSOverdrive_XAPO* object = &ObjectCacheA[index];
        if (object->m_lReferenceCount == 1)
        {
            if (object->AddRef() == 2)
            {
                found = object;
                object->ResetState();
            }
            else
            {
                object->Release();
            }
        }
        ++index;
        if (!found)
            continue;
        return found;
    }
    if (!found)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        found = (BSOverdrive_XAPO*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
        if (!found)
            return found;

        CXAPOBase_ctor(found, BSOverdrive_XAPO_RegPropC_f);
        found->uiChannelCount = 0;
        *(void**)found = DAT_142e0a308;
        found->fInputGain = 1.0f;
        found->fOutputGain = 1.0f;
        found->fLowThreshold = 0.25f;
        found->fHighThreshold = 0.75f;
        found->fInverseThresholdDelta = 2.0f;
        found->fThresholdRatio = 3.0f;
        return found;
    }
    return found;
}
}   // namespace f4m_141b052a0

// @f4 0x141b053a0
// `anonymous namespace'::BSCXAPOCache<`anonymous namespace'::BSStateVariableFilter_XAPO,16>::QFreeObject   bsxaudio2audioeffect.cpp:390
namespace f4m_141b053b0 {
struct BSCXAPOWrapperVtbl
{
    virtual void s0();
    virtual int s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
};

struct BSCXAPOWrapper : BSCXAPOWrapperVtbl
{
    uint8_t pad0[0x24];
    int m_state;
    uint8_t pad30[0x58];
};

struct BSCXAPOCache
{
    BSCXAPOWrapper m_objects[16];
};

extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* BSStateVariableFilter_XAPO_ctor(void* p);

BSCXAPOWrapper* BSCXAPOCache_QFreeObject_2(BSCXAPOCache* self)
{
    BSCXAPOWrapper* p = 0;
    unsigned int i = 0;
    do
    {
        if (i >= 16)
            break;
        BSCXAPOWrapper* e = &self->m_objects[i];
        if (e->m_state == 1)
        {
            int r = e->s1();
            if (r == 2)
            {
                p = e;
                e->s17();
            }
            else
            {
                e->s2();
            }
        }
        ++i;
    } while (p == 0);

    if (p == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x88, 0, 0);
        p = mem != 0 ? (BSCXAPOWrapper*)BSStateVariableFilter_XAPO_ctor(mem) : (BSCXAPOWrapper*)0;
    }
    return p;
}
}   // namespace f4m_141b053b0

// @f4 0x141b055e0
// `anonymous namespace'::BSDelayEffect_XAPO::ResetState   bsxaudio2audioeffect.cpp:296
namespace f4m_141b055f0 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct Pool_141b055f0 {
    char unk0000[0x30];
    char storage[0x9600];  // 30
    char unk9630[8];
    char* next;            // 9638
    char unk9640[0xc];
    unsigned int used;     // 964c
};

// src: reasoned; clears the pool storage and resets the allocation cursor. Name unknown.
void BSDelayEffect_XAPO_ResetState(Pool_141b055f0* pool)
{
    memset(pool->storage, 0, 0x9600);
    pool->next = pool->storage;
    pool->used = 0;
}
}   // namespace f4m_141b055f0

// @f4 0x141b05620
// `anonymous namespace'::BSOverdrive_XAPO::ResetState   bsxaudio2audioeffect.cpp:62
namespace f4m_141b05630 {
// Does nothing (an empty override or callback).
void BSOverdrive_XAPO_ResetState()
{
}
}   // namespace f4m_141b05630

// @f4 0x141b05630
// `anonymous namespace'::BSStateVariableFilter_XAPO::ResetState   bsxaudio2audioeffect.cpp:171
namespace f4m_141b05640 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And38And40And48And50And58And60And68(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 104) = 0;
}
}   // namespace f4m_141b05640

// @f4 0x141b057c0
// `anonymous namespace'::BSStateVariableFilter_XAPO::SetFrequencyControl   bsxaudio2audioeffect.cpp:243
namespace f4m_141b057d0 {
// The sine function.  src: reasoned name
extern "C" float sinf(float aValue);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0x74];
    float m_f74;  // 0x74
};

// Stores the scaled sine of the ratio.
// src: reasoned name
void BSStateVariableFilter_XAPO_SetFrequencyControl(Self* self, float a2, float a3)
{
    self->m_f74 = sinf(a2 * 3.14159274f / a3) * 2.0f;
}
}   // namespace f4m_141b057d0

// @f4 0x142aec210
// `anonymous namespace'::`dynamic initializer for 'BSCXAPOFactory''   bsxaudio2audioeffect.cpp:437
namespace f4m_142aec220 {
void destroy_BSCXAPOFactory();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSCXAPOFactory()
{
    atexit_f(destroy_BSCXAPOFactory);
}
}   // namespace f4m_142aec220

// @f4 0x142aec220
// `anonymous namespace'::`dynamic initializer for 'BSDelayEffect_XAPOCache''   bsxaudio2audioeffect.cpp:462
namespace f4m_142aec230 {
struct GlobalObject;
extern GlobalObject DAT_145b0e4e0;
void BSCXAPOCache_ctor_2(GlobalObject* object);
void destroy_BSDelayEffect_XAPOCache();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSDelayEffect_XAPOCache()
{
    BSCXAPOCache_ctor_2(&DAT_145b0e4e0);
    return atexit_f(destroy_BSDelayEffect_XAPOCache);
}
}   // namespace f4m_142aec230

// @f4 0x142aec240
// `anonymous namespace'::`dynamic initializer for 'BSDelayEffect_XAPOCreator''   bsxaudio2audioeffect.cpp:462
namespace f4m_142aec250 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the checker
// binds only placeholders.
// init_BSDelayEffect_XAPOCreator: after BSAudioEffects_BSDelayEffectParams_GetNameS, registers GetBSDelayEffect_XAPOInstance_2 under the key BSAudioEffects_BSDelayEffectParams_GetKeyS gives in the global scatter
// table DAT_143843ce8, growing the table until the insertion succeeds. The table (a BSTScatterTable, field names after
// CommonLibF4) and its entries are private stand-ins in own words.

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

struct Registered;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        Registered* value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument starts null.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint32_t& key, Registered* const& value, Entry*& entry);
    void BSTScatterTableBase_Rehash();  // grows the table

    void Insert(const uint32_t& key, Registered* const& value)
    {
        Entry* entry = 0;
        uint32_t hash = HashKey(key);
        while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, entry))
            BSTScatterTableBase_Rehash();
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

extern ScatterTable DAT_143843ce8;
extern Registered GetBSDelayEffect_XAPOInstance_2;

void BSAudioEffects_BSDelayEffectParams_GetNameS();
uint32_t BSAudioEffects_BSDelayEffectParams_GetKeyS();

void init_BSDelayEffect_XAPOCreator()
{
    BSAudioEffects_BSDelayEffectParams_GetNameS();
    DAT_143843ce8.Insert(BSAudioEffects_BSDelayEffectParams_GetKeyS(), &GetBSDelayEffect_XAPOInstance_2);
}
}   // namespace f4m_142aec250

// @f4 0x142aec300
// `anonymous namespace'::`dynamic initializer for 'BSDelayEffect_XAPO_RegPropC''   bsxaudio2audioeffect.cpp:252
namespace f4m_142aec310 {
// src: PC_PDB_2019 0x142aec310 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142e0a2a0;
extern __m128 DAT_142e0a2b0;
extern __m128 DAT_142e0a2c0;
extern __m128 DAT_142e0a2d0;
extern __m128 DAT_142e0a2e0;
extern __m128 DAT_143843ac0;
extern __m128 DAT_143843ad0;
extern __m128 DAT_143843ae0;
extern __m128 DAT_143843af0;
extern __m128 DAT_143843b00;
extern double DAT_142e0a2f0;
extern double DAT_143843b10;
extern uint16_t DAT_142e0a2fc;
extern uint16_t DAT_143843b1c;
extern uint32_t DAT_142e0a2f8;
extern uint32_t DAT_143843b18;
extern uint32_t DAT_143843cc8;
extern uint32_t DAT_143843ccc;
extern uint32_t DAT_143843cd0;
extern uint32_t DAT_143843cd4;
extern uint32_t DAT_143843cd8;
extern uint64_t DAT_143843cc0;
extern uint8_t DAT_1438438dc[];
extern uint8_t DAT_143843b1e[];
void memset_f(uint8_t*, uint32_t, uint32_t);

void init_BSDelayEffect_XAPO_RegPropC()
{
    __m128 t0;
    __m128 t1;
    uint16_t t2;
    __m128 t3;
    __m128 t4;
    __m128 t5;
    memset_f(DAT_1438438dc, 0, 0x1e4);
    t0 = DAT_142e0a2a0;
    t1 = DAT_142e0a2b0;
    DAT_143843b18 = DAT_142e0a2f8;
    t2 = DAT_142e0a2fc;
    DAT_143843ac0 = t0;
    t3 = DAT_142e0a2c0;
    DAT_143843ad0 = t1;
    DAT_143843b1c = (uint16_t)t2;
    t4 = DAT_142e0a2d0;
    DAT_143843ae0 = t3;
    t5 = DAT_142e0a2e0;
    DAT_143843af0 = t4;
    DAT_143843b00 = t5;
    DAT_143843b10 = DAT_142e0a2f0;
    memset_f(DAT_143843b1e, 0, 0x1a2);
    DAT_143843cc0 = (uint64_t)1;
    DAT_143843cc8 = 0x3f;
    DAT_143843ccc = 1;
    DAT_143843cd0 = 1;
    DAT_143843cd4 = 1;
    DAT_143843cd8 = 1;
}
}   // namespace f4m_142aec310

// @f4 0x142aec3e0
// `anonymous namespace'::`dynamic initializer for 'BSOverdrive_XAPOCache''   bsxaudio2audioeffect.cpp:460
namespace f4m_142aec3f0 {
// Dynamic initializer: constructs a global object in place, then schedules its destructor at exit.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_145b0d750[];

void BSCXAPOCache_ctor(void* object);   // the object's constructor
void destroy_BSOverdrive_XAPOCache();               // its exit-time destructor
int atexit_f(void (*function)());   // atexit

int init_BSOverdrive_XAPOCache()
{
    BSCXAPOCache_ctor(DAT_145b0d750);
    return atexit_f(destroy_BSOverdrive_XAPOCache);
}
}   // namespace f4m_142aec3f0

// @f4 0x142aec400
// `anonymous namespace'::`dynamic initializer for 'BSOverdrive_XAPOCreator''   bsxaudio2audioeffect.cpp:460
namespace f4m_142aec410 {
// `anonymous namespace'::`dynamic initializer for 'BSOverdrive_XAPOCreator''  // src: PDB 1.10.155

extern unsigned char DAT_143843ce8[];       // BSCXAPOFactory scatter table
extern unsigned __int64 DAT_143843d08;      // BSCXAPOFactory table entries

void BSAudioEffects_BSOverdriveParams_GetNameS();                                       // GetNameS
unsigned int BSAudioEffects_BSOverdriveParams_GetKeyS();                               // GetKeyS
void* GetBSOverdrive_XAPOInstance_f();                                      // GetBSOverdrive_XAPOInstance
void BSCRC32_GenerateCRC(unsigned* crc, unsigned key, unsigned seed); // GenerateCRC
void BSTScatterTableBase_Rehash(void* table);                            // Rehash

typedef void* (*XapoFactory)();
bool BSTScatterTableKernel_SetAt(void* table, unsigned __int64 entries, unsigned crc,
                   unsigned* key, XapoFactory* value, XapoFactory* previous); // SetAt

bool init_BSOverdrive_XAPOCreator()
{
    unsigned int aKey;
    unsigned int aiCRC;
    XapoFactory previousValueHandler;
    XapoFactory value;

    BSAudioEffects_BSOverdriveParams_GetNameS();
    value = GetBSOverdrive_XAPOInstance_f;
    unsigned int keyS = BSAudioEffects_BSOverdriveParams_GetKeyS();
    previousValueHandler = nullptr;
    aKey = keyS;
    BSCRC32_GenerateCRC(&aiCRC, keyS, 0);
    unsigned int crc = aiCRC;

    bool result = BSTScatterTableKernel_SetAt(DAT_143843ce8, DAT_143843d08, crc, &aKey, &value, &previousValueHandler);
    while (!result)
    {
        BSTScatterTableBase_Rehash(DAT_143843ce8);
        result = BSTScatterTableKernel_SetAt(DAT_143843ce8, DAT_143843d08, crc, &aKey, &value, &previousValueHandler);
    }
    return result;
}
}   // namespace f4m_142aec410

// @f4 0x142aec4c0
// `anonymous namespace'::`dynamic initializer for 'BSOverdrive_XAPO_RegPropC''   bsxaudio2audioeffect.cpp:39
namespace f4m_142aec4d0 {
extern char DAT_143843078[0x1e8];
extern __declspec(align(16)) char DAT_143843260[0x5e];
extern const __declspec(align(16)) char DAT_142e0a2a0[0x5e];
extern char DAT_1438432be[0x1a2];
extern uint64_t DAT_143843460;
extern uint32_t DAT_143843468;
extern uint32_t DAT_14384346c;
extern uint32_t DAT_143843470;
extern uint32_t DAT_143843474;
extern uint32_t DAT_143843478;

void init_BSOverdrive_XAPO_RegPropC()
{
    memset(DAT_143843078, 0, sizeof(DAT_143843078));
    memcpy(DAT_143843260, DAT_142e0a2a0, sizeof(DAT_143843260));
    memset(DAT_1438432be, 0, sizeof(DAT_1438432be));
    DAT_143843460 = 1;
    DAT_143843468 = 0x3f;
    DAT_14384346c = 1;
    DAT_143843470 = 1;
    DAT_143843474 = 1;
    DAT_143843478 = 1;
}
}   // namespace f4m_142aec4d0

// @f4 0x142aec5a0
// `anonymous namespace'::`dynamic initializer for 'BSStateVariableFilter_XAPOCache''   bsxaudio2audioeffect.cpp:461
namespace f4m_142aec5b0 {
struct GlobalObject;
extern GlobalObject DAT_145b0dc60;
void BSCXAPOCache_ctor_3(GlobalObject* object);
void destroy_BSStateVariableFilter_XAPOCache();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSStateVariableFilter_XAPOCache()
{
    BSCXAPOCache_ctor_3(&DAT_145b0dc60);
    return atexit_f(destroy_BSStateVariableFilter_XAPOCache);
}
}   // namespace f4m_142aec5b0

// @f4 0x142aec5c0
// `anonymous namespace'::`dynamic initializer for 'BSStateVariableFilter_XAPOCreator''   bsxaudio2audioeffect.cpp:461
namespace f4m_142aec5d0 {
struct Map { char data[0x20]; void* entries; };
extern Map DAT_143843ce8;
void GetBSStateVariableFilter_XAPOInstance_2();
void BSAudioEffects_BSStateVariableFilterParams_GetNameS();
unsigned int BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
void BSCRC32_GenerateCRC(unsigned int* out, unsigned int key, int seed);
bool BSTScatterTableKernel_SetAt(Map*, void*, unsigned int, unsigned int*, void (**)(), void**);
void BSTScatterTableBase_Rehash(Map*);
void init_BSStateVariableFilter_XAPOCreator() {
    BSAudioEffects_BSStateVariableFilterParams_GetNameS();
    void (*fn)() = GetBSStateVariableFilter_XAPOInstance_2;
    unsigned int key = BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
    void* extra = 0;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt(&DAT_143843ce8, DAT_143843ce8.entries, hash, &key, &fn, &extra)) {
        BSTScatterTableBase_Rehash(&DAT_143843ce8);
    }
}
}   // namespace f4m_142aec5d0

// @f4 0x142aec680
// `anonymous namespace'::`dynamic initializer for 'BSStateVariableFilter_XAPO_RegPropC''   bsxaudio2audioeffect.cpp:143
namespace f4m_142aec690 {
// XAPO registration properties of the state variable filter effect: class id,
// friendly name, copyright text, then the version and buffer-count limits.
struct CopyrightText  // src: PDB 1.10.155
{
    wchar_t text[47];
};

struct __declspec(align(16)) XAPO_REGISTRATION_PROPERTIES  // src: PDB 1.10.155
{
    unsigned char clsid[16];
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    unsigned int MajorVersion;
    unsigned int MinorVersion;
    unsigned int Flags;
    unsigned int MinInputBufferCount;
    unsigned int MaxInputBufferCount;
    unsigned int MinOutputBufferCount;
    unsigned int MaxOutputBufferCount;
};

extern XAPO_REGISTRATION_PROPERTIES BSStateVariableFilter_XAPO_RegPropC_f;
extern const __declspec(align(16)) CopyrightText DAT_142e0a2a0;

// Dynamic initializer of the state variable filter's registration properties:
// blanks the tail of the friendly name above the first 22 characters, writes
// the copyright notice and its blank tail, then the version and limits.
void init_BSStateVariableFilter_XAPO_RegPropC()  // src: PDB 1.10.155
{
    memset(&BSStateVariableFilter_XAPO_RegPropC_f.FriendlyName[22], 0, 0x1D4);
    *(CopyrightText*)BSStateVariableFilter_XAPO_RegPropC_f.CopyrightInfo = DAT_142e0a2a0;
    memset(&BSStateVariableFilter_XAPO_RegPropC_f.CopyrightInfo[47], 0, 0x1A2);
    BSStateVariableFilter_XAPO_RegPropC_f.MajorVersion = 1;
    BSStateVariableFilter_XAPO_RegPropC_f.MinorVersion = 0;
    BSStateVariableFilter_XAPO_RegPropC_f.Flags = 63;
    BSStateVariableFilter_XAPO_RegPropC_f.MinInputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC_f.MaxInputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC_f.MinOutputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC_f.MaxOutputBufferCount = 1;
}
}   // namespace f4m_142aec690

// @f4 0x142bfd010
// `anonymous namespace'::`dynamic atexit destructor for 'BSCXAPOFactory''
namespace f4m_142bfd020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143843ce8;
void BSTScatterTableBase_dtor(void *object);

void destroy_BSCXAPOFactory() { BSTScatterTableBase_dtor(&DAT_143843ce8); }
}   // namespace f4m_142bfd020

// @f4 0x142bfd020
// `anonymous namespace'::`dynamic atexit destructor for 'BSDelayEffect_XAPOCache''
namespace f4m_142bfd030 {
extern "C" void* DAT_142e0a208;
extern "C" void CXAPOBase_dtor(void* self);
extern "C" uint8_t BSCompanionAutodiscover_IS_BUSY_KEY;

extern "C" void destroy_BSDelayEffect_XAPOCache()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(&BSCompanionAutodiscover_IS_BUSY_KEY);
    int count = 7;
    do {
        p -= 0x9650;
        *reinterpret_cast<void**>(p) = &DAT_142e0a208;
        CXAPOBase_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bfd030

// @f4 0x142bfd070
// `anonymous namespace'::`dynamic atexit destructor for 'BSOverdrive_XAPOCache''
namespace f4m_142bfd080 {
struct Object_142bfd080
{
    void* vtable;          
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    uint64_t unk28;        
    uint64_t unk30;        
    uint64_t unk38;        
    uint64_t unk40;        
    uint64_t unk48;        
};

extern "C" {
    extern Object_142bfd080 DAT_145b0dc50;
    extern void* DAT_142e0a208;
}
void CXAPOBase_dtor(void*);

void destroy_BSOverdrive_XAPOCache()
{
    Object_142bfd080* object = &DAT_145b0dc50;
    int count = 0xf;
    void* vtable = &DAT_142e0a208;
    do {
        --object;
        object->vtable = vtable;
        CXAPOBase_dtor((void*)object);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142bfd080

// @f4 0x142bfd0d0
// `anonymous namespace'::`dynamic atexit destructor for 'BSStateVariableFilter_XAPOCache''
namespace f4m_142bfd0e0 {
extern "C" {
extern uint8_t DAT_145b0e4e0;
extern void* DAT_142e0a208;
}

void CXAPOBase_dtor(void* object);

struct WrapperObject_142bfd0e0
{
    void* vtable;                    
};

void destroy_BSStateVariableFilter_XAPOCache()
{
    char* cursor = (char*)&DAT_145b0e4e0;
    int i = 15;
    void* vtable = &DAT_142e0a208;
    do {
        cursor -= 0x88;
        ((WrapperObject_142bfd0e0*)cursor)->vtable = vtable;
        CXAPOBase_dtor(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bfd0e0
