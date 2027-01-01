#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1402ef730
// BGSLensFlare::BGSLensFlare   bgslensflare.cpp:42
namespace f4m_1402ef740 {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
void TESForm_ctor(void* self);

// Stand-in for the base form; its out-of-line constructor does the real work.
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual void Unk00();

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
};

struct BSLensFlareSpriteArray {
    BSLensFlareSpriteArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

union LensFlarePair {
    LensFlarePair()
    {
        first = 0;
        second = 0;
    }

    struct {
        volatile uint32_t first;
        volatile uint32_t second;
    };
    volatile uint64_t whole;
};

class BSLensFlareRenderData {
public:
    BSLensFlareRenderData()
    {
        unk48 = 0;
    }

    float fadeDistRadiusScale;
    float colorInfluence;
    BSLensFlareSpriteArray sprites;
    LensFlarePair unk40;
    uint32_t unk48;
};

// src: PC_PDB_2019 0x1402ef740
class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
public:
    BGSLensFlare();
};

BGSLensFlare::BGSLensFlare()
{
    formType = 0x9b;
    fadeDistRadiusScale = 1.0f;
    colorInfluence = 0.0f;
}
}   // namespace f4m_1402ef740

// @f4 0x1402ef790
// BGSLensFlare::~BGSLensFlare   bgslensflare.cpp:50
namespace f4m_1402ef7a0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&m_refCount);
        if (count == 0) {
            DeleteThis();
        }
        return count;
    }
    volatile long m_refCount;
};

class BSLensFlareSpriteRenderData : public NiRefObject {
public:
    uint64_t unk10;
};

template <class T>
class NiPointer {
public:
    ~NiPointer() throw()
    {
        if (m_object) {
            m_object->DecRefCount();
        }
    }
    T* m_object;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() throw();
    T* GetData() { return static_cast<T*>(this->data); }
    void Clear()
    {
        T* pItems = GetData();
        if (pItems) {
            uint32_t count = this->size;
            if (count) {
                uint64_t remaining = count;
                do {
                    pItems->~T();
                    ++pItems;
                    --remaining;
                } while (remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class TESForm {
public:
    virtual ~TESForm() throw();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BSLensFlareRenderData {
public:
    uint64_t unk00;
    BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator> sprites;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
public:
    virtual ~BGSLensFlare() throw();
};

// src: PC_PDB_2019 0x1402ef7a0
BGSLensFlare::~BGSLensFlare() throw()
{
    sprites.Clear();
}
}   // namespace f4m_1402ef7a0

// @f4 0x1402efba0
// BGSLensFlare::ClearData   bgslensflare.cpp:67
namespace f4m_1402efbb0 {
// addr: 0x1402efbb0
// src: RTTI (BGSLensFlare, virtual slot 8 ClearData)

class NiRefObject_1402efbb0
{
public:
    virtual ~NiRefObject_1402efbb0();
    virtual void DeleteThis();

    long DecRefCount() throw()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer_1402efbb0
{
    ~NiPointer_1402efbb0() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct SpriteArray_1402efbb0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        NiPointer_1402efbb0<NiRefObject_1402efbb0>* items = (NiPointer_1402efbb0<NiRefObject_1402efbb0>*)data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items->~NiPointer_1402efbb0<NiRefObject_1402efbb0>();
                ++items;
            }
            Deallocate();
            size = 0;
        }
    }
};

class BGSLensFlare_1402efbb0
{
public:
    virtual ~BGSLensFlare_1402efbb0();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void BGSLensFlare_ClearData();

    char unk08[0x28 - 0x08];
    SpriteArray_1402efbb0 sprites;
};

void BGSLensFlare_1402efbb0::BGSLensFlare_ClearData()
{
    sprites.Clear();
}
}   // namespace f4m_1402efbb0

// @f4 0x1402efff0
// BGSLensFlare::`scalar deleting destructor'
namespace f4m_1402f0000 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSLensFlare_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLensFlare_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSLensFlare_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f0000

// @f4 0x1402f0120
// ConcreteFormFactory<BGSLensFlare,155>::Create   tesform.h:210
namespace f4m_1402f0130 {
// MemoryManager globals  // src: PDB 1.10.155
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;
// BGSLensFlare's vftable  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c70bd8[];

extern "C" void TESForm_ctor(void* self);                                                        // TESForm::TESForm
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned __int64 size, unsigned int align, bool zeroed);  // MemoryManager::Allocate
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);                                 // MemoryManager::UpdateInitState
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);                                  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void BSTArrayBase_ctor(BSTArrayBase* arrayBase);                                           // BSTArrayBase::BSTArrayBase

// One BSTArray<NiPointer<BSLensFlareSpriteRenderData>,BSTArrayHeapAllocator> subobject.  // src: PDB 1.10.155
struct LensFlareSpriteArray {
    __forceinline LensFlareSpriteArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// src: PDB 1.10.155 - TESForm, the fields a lens flare form touches
struct TESForm {
    __forceinline TESForm() { TESForm_ctor(this); }

    const void* __vftable;                 // 0x00
    void* SourceFiles;                     // 0x08  TESFileContainer
    unsigned int iFormFlags;               // 0x10
    unsigned int iFormID;                  // 0x14
    unsigned short sInGameFormFlags;       // 0x18
    unsigned char cFormType;               // 0x1a
    unsigned char pad_1b[5];               // 0x1b
};

// src: PDB 1.10.155
struct BSLensFlareRenderData {
    __forceinline BSLensFlareRenderData() {
        Lock.owningThread = 0;
        Lock.lockCount = 0;
        (void)lockPair;
        uiRefCount = 0;
    }

    float FadeDistRadiusScale;             // 0x00
    float ColorInfluence;                  // 0x04
    LensFlareSpriteArray Sprites;          // 0x08
    union {
        BSSpinLock Lock;
        volatile unsigned __int64 lockPair;
    };                                     // 0x20
    unsigned int uiRefCount;               // 0x28
};

// src: PDB 1.10.155 - BGSLensFlare : TESForm, BSLensFlareRenderData
struct BGSLensFlare : TESForm, BSLensFlareRenderData {
    __forceinline BGSLensFlare() {
        cFormType = 0x9b;
        __vftable = DAT_142c70bd8;
        FadeDistRadiusScale = 1.0f;
        ColorInfluence = 0.0f;
    }
};

// ConcreteFormFactory<BGSLensFlare,155>::Create  // src: PC_PDB_2019 0x1402f0130
TESForm* ConcreteFormFactory_Create(void*)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    BGSLensFlare* pForm = (BGSLensFlare*)MemoryManager_Allocate(DAT_1438cc980, sizeof(BGSLensFlare), 0, false);
    return pForm != nullptr ? new (pForm) BGSLensFlare : nullptr;
}
}   // namespace f4m_1402f0130

// @f4 0x1429c17a0
// `anonymous namespace'::`dynamic initializer for 'sLensFlareFactory''   bgslensflare.cpp:37
namespace f4m_1429c17b0 {
extern void* sLensFlareFactory_f;
extern void* DAT_142c70e88[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLensFlareFactory();
int atexit_f(void (*apFunc)());

void init_sLensFlareFactory()
{
	IFormFactory_RegisterFormFactory(0x9b, &sLensFlareFactory_f);
	sLensFlareFactory_f = DAT_142c70e88;
	atexit_f(destroy_sLensFlareFactory);
}
}   // namespace f4m_1429c17b0
