#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x1403ac2a0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1403ac2b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1403ac2b0

// @f4 0x1403ac300
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1403ac310 {
// Object that judges items one at a time.
class ItemTester
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(void* item);
};

// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

// Visitor that ANDs the tester's verdict on every item into a shared flag.
struct AllItemsPassVisitor
{
    bool* allPass;        // 0x00
    ItemTester* tester;   // 0x08

    VisitControl lambda_8070c6ed_op_call(void* context, void* item);
};

// Folds the verdict for one item into the flag and keeps visiting.
VisitControl AllItemsPassVisitor::lambda_8070c6ed_op_call(void* context, void* item)
{
    if (item)
        *allPass &= tester->Test(item);
    return kVisitContinue;
}
}   // namespace f4m_1403ac310

// @f4 0x1403d0800
// TESForm::InitItemTT<BGSLightingTemplate,TESForm::DefaultFormIDResolver<BGSLightingTemplate> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")
namespace f4m_1403d0810 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
#define F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
class BGSLightingTemplate : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSLightingTemplate>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSLightingTemplate*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1403d0810
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")

// @f4 0x1403d2750
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1403d2760 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1403d2760

// @f4 0x1403d36b0
// ConcreteFormFactory<TESObjectCELL,63>::ConcreteFormFactory<TESObjectCELL,63>   tesform.h:206
namespace f4m_1403d36c0 {
class TESForm;
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(63, this);
}
}   // namespace f4m_1403d36c0

// @f4 0x1403d40a0
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::~BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1403d40b0 {
struct RefBase_1403d40b0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1403d40b0 { RefBase_1403d40b0* obj; uint64_t unk08; uint64_t unk10; };

struct ScrapArr_1403d40b0 {
    Elem_1403d40b0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1403d40b0::BSTArray_dtor_4() {
    Elem_1403d40b0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1403d40b0

// @f4 0x1403d5700
// ConcreteFormFactory<TESObjectCELL,63>::~ConcreteFormFactory<TESObjectCELL,63>   tesform.h:207
namespace f4m_1403d5710 {
class TESForm;
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(63);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403d5710

// @f4 0x1403d67e0
// TESForm::DefaultFormIDResolver<BGSLightingTemplate>::operator()   tesform.h:1147
namespace f4m_1403d67f0 {
// src: RTTI
class BGSLightingTemplate : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLightingTemplate.
BGSLightingTemplate* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSLightingTemplate*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1403d67f0

// @f4 0x1403d72b0
// ConcreteFormFactory<TESObjectCELL,63>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403d72c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectCELL;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectCELL, 63>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectCELL, 63>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d72c0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403d7450
// CELLJobs::AnimatedRefJobData::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1403d7460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** CELLJobs_AnimatedRefJobData_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403d7460
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d7a20
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1403d7a30 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_5(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	v2->u14 = (unsigned char)apArg1->u14;
	}
	return v1;
}
}   // namespace f4m_1403d7a30

// @f4 0x1403d7cd0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1403d7ce0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_7(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_6(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_7(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403d7ce0

// @f4 0x1403d7ea0
// BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *>::AddTail   bssimplelist.inl:237
namespace f4m_1403d7eb0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1403d7eb0 {
    explicit ListNode1403d7eb0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1403d7eb0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1403d7eb0::BSSimpleList_AddTail(void* const& value, ListNode1403d7eb0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1403d7eb0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode1403d7eb0), 0, false);
        node->next = memory ? new (memory) ListNode1403d7eb0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1403d7eb0

// @f4 0x1403d7f70
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::AddTail   nitpointerlistbase.inl:220
namespace f4m_1403d7f80 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct ListEntry_1403d7f80
{
    ListEntry_1403d7f80* next;   
    ListEntry_1403d7f80* prev;   
    void* value;                 
};

struct List_1403d7f80
{
    ListEntry_1403d7f80* head;   
    ListEntry_1403d7f80* tail;   
    uint32_t count;              
    uint32_t unk14;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

void NiTPointerListBase_AddTail(List_1403d7f80* list, void** value)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ListEntry_1403d7f80* entry = (ListEntry_1403d7f80*)MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);

    entry->value = *value;
    entry->next = 0;
    entry->prev = list->tail;

    if (list->tail)
    {
        list->tail->next = entry;
        ++list->count;
        list->tail = entry;
    }
    else
    {
        ++list->count;
        list->head = entry;
        list->tail = entry;
    }
}
}   // namespace f4m_1403d7f80

// @f4 0x1403d8040
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403d8050 {
struct CELLJobs_AnimatedRefJobData;  // CELLJobs::AnimatedRefJobData

// BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>
struct CELLJobs_AnimatedRefJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CELLJobs_AnimatedRefJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CELLJobs::AnimatedRefJobData) */);
}
}   // namespace f4m_1403d8050

// @f4 0x1403d82f0
// DFALL<NiTListItem<TESObjectCELL *> >::Allocate   nitdefaultallocator.h:30
namespace f4m_1403d8300 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_1403d8300

// @f4 0x1403d8a60
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d8a70 {
struct RefBase_1403d8a70 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem24_1403d8a70 {
    RefBase_1403d8a70* obj;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapArr_1403d8a70 {
    Elem24_1403d8a70* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1403d8a70::BSTArray_Clear_3(bool freeMem) {
    Elem24_1403d8a70* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403d8a70

// @f4 0x1403d9c40
// ConcreteFormFactory<TESObjectCELL,63>::Create   tesform.h:210
namespace f4m_1403d9c50 {
class MemoryManager;
class TESObjectCELL;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCELL* TESObjectCELL_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCELL* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCELL* ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xf0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectCELL_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403d9c50

// @f4 0x1403d9ed0
// DFALL<NiTListItem<TESObjectCELL *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_1403d9ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9ee0

// @f4 0x1403d9f10
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::DeleteItem   nitpointerlistbase.inl:50
namespace f4m_1403d9f20 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

struct PooledNode1403d9f20 {
    void* unk00;
    void* unk08;
    void* next;
};

struct NodeAllocator1403d9f20 {
    void Free(PooledNode1403d9f20* node);
};

// src: reasoned name (clears the node's link and returns it to the memory pool)
void NodeAllocator1403d9f20::Free(PooledNode1403d9f20* node)
{
    node->next = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, node, 0);
}
}   // namespace f4m_1403d9f20

// @f4 0x1403da0a0
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403da0b0 {
// MSVC recognizes this name as an intrinsic; declare it explicitly so the
// translation unit builds without pulling in a platform header.
extern "C" long _InterlockedDecrement(volatile long* addend);

// Refcounted target: vtable pointer at +0, refcount at +8.
struct RefTarget {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    volatile long refCount;   // +8
};

struct Element {
    RefTarget* target;   // +0
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder {
    Element* data;   // +0
};

// Releases the refcounted target held by each element in a range.
void BSTArray_DestructItems_2(Holder* self, uint32_t start, uint32_t count)
{
    Element* elem = self->data + start;
    for (uint32_t i = 0; i < count; ++i) {
        RefTarget* p = elem->target;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->vfn1();
        }
        ++elem;
    }
}
}   // namespace f4m_1403da0b0

// @f4 0x1403daf10
// ConcreteFormFactory<TESObjectCELL,63>::GetFormID   tesform.h:219
namespace f4m_1403daf20 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCELL factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCELLFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3f);
}
}   // namespace f4m_1403daf20

// @f4 0x1403daf20
// ConcreteFormFactory<TESObjectCELL,63>::GetFormName   tesform.h:215
namespace f4m_1403daf30 {
class TESObjectCELLFactory
{
public:
    virtual ~TESObjectCELLFactory();
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* formName;
};

const char* TESObjectCELLFactory::ConcreteFormFactory_GetFormName() const
{
    return formName;
}
}   // namespace f4m_1403daf30

// @f4 0x1403daf40
// NiTListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::GetHeadPos   nitlistbase.inl:48
namespace f4m_1403daf50 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403daf50 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiTListBase_GetHeadPos(Owner_1403daf50* p) { return p->value; }
}   // namespace f4m_1403daf50

// @f4 0x1403db1f0
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::GetNext   nitpointerlistbase.inl:70
namespace f4m_1403db200 {
// A chain of fixed nodes whose head pointer lives inside another object, so this function is
// handed the address of that pointer rather than the pointer itself. Only the first link slot is
// followed and only the address of the payload is handed back, so nothing here claims what the
// other slot holds or what the payload is; the first argument is never consulted either.
struct Node
{
    Node* links[2];
    unsigned long long payload;
};

void* NiTPointerListBase_GetNext(void* context, Node** head)
{
    void* result = &(*head)->payload;
    Node* next = (*head)->links[0];
    *head = next;
    return result;
}
}   // namespace f4m_1403db200

// @f4 0x1403db8b0
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::NewItem   nitpointerlistbase.inl:43
namespace f4m_1403db8c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTPointerListBase_NewItem()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_1403db8c0

// @f4 0x1403dc7a0
// NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *> >,TESObjectCELL *>::RemoveAll   nitpointerlistbase.inl:16
namespace f4m_1403dc7b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct List_14012ba60 {
    void* head;
    void* unk08;
    uint32_t count;
};

struct Node_14012ba60 {
    Node_14012ba60* next;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTPointerListBase_RemoveAll(List_14012ba60* self)
{
    Node_14012ba60* node = static_cast<Node_14012ba60*>(self->head);
    if (node != nullptr) {
        do {
            Node_14012ba60* cur = node;
            node = node->next;
            cur->unk10 = 0;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk08 = nullptr;
}
}   // namespace f4m_1403dc7b0

// @f4 0x1403dd2d0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd2e0 {
struct PoolBlock_1403dd2e0
{
    void* items[32];
    PoolBlock_1403dd2e0* next;
};

struct BlockPool_1403dd2e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1403dd2e0** tailLink;
    PoolBlock_1403dd2e0* current;
    PoolBlock_1403dd2e0* freeList;
    void** cursor;
    PoolBlock_1403dd2e0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1403dd2e0* pool, size_t size);

void** BSTObjectArena_Reserve_7(BlockPool_1403dd2e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1403dd2e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1403dd2e0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1403dd2e0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1403dd2e0

// @f4 0x1403dd830
// BSTArray<CELLJobs::AnimatedRefJobData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1403dd840 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1403dd840

// @f4 0x1429cc030
// `dynamic initializer for 'TESObjectCELL::fSeenDataUpdateRadius''   tesobjectcell.cpp:238
namespace f4m_1429cc040 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESObjectCELL_fSeenDataUpdateRadius;
void SettingDestructor_fSeenDataUpdateRadius();
int atexit_f(void (*apFunc)());

// src: STRING "fSeenDataUpdateRadius"
void InitGameSetting_fSeenDataUpdateRadius()
{
    GameSettingCollection::Register(&TESObjectCELL_fSeenDataUpdateRadius, 1024.0f);
    atexit_f(SettingDestructor_fSeenDataUpdateRadius);
}
}   // namespace f4m_1429cc040

// @f4 0x1429cc0a0
// `dynamic initializer for 'TESObjectCELL::fSkyCellRefProcessDistanceMult''   tesobjectcell.cpp:242
namespace f4m_1429cc0b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESObjectCELL_fSkyCellRefProcessDistanceMult;
void SettingDestructor_fSkyCellRefProcessDistanceMult();
int atexit_f(void (*apFunc)());

// src: STRING "fSkyCellRefProcessDistanceMult"
void InitGameSetting_fSkyCellRefProcessDistanceMult()
{
    GameSettingCollection::Register(&TESObjectCELL_fSkyCellRefProcessDistanceMult, 10.0f);
    atexit_f(SettingDestructor_fSkyCellRefProcessDistanceMult);
}
}   // namespace f4m_1429cc0b0

// @f4 0x1429cc110
// `dynamic initializer for 'TESObjectCELL::iHoursToClearCorpses''   tesobjectcell.cpp:239
namespace f4m_1429cc120 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_iHoursToClearCorpses[];
void SettingT_InitCollection();
void destroy_iHoursToClearCorpses();
int atexit_f(void (*callback)());

// src: string iHoursToClearCorpses; registers the game setting and its exit handler.
int RegisterIHoursToClearCorpses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_iHoursToClearCorpses);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iHoursToClearCorpses);
}
}   // namespace f4m_1429cc120

// @f4 0x1429cc170
// `dynamic initializer for 'TESObjectCELL::iHoursToRespawnCell''   tesobjectcell.cpp:240
namespace f4m_1429cc180 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_iHoursToRespawnCell[];
void SettingT_InitCollection();
void destroy_iHoursToRespawnCell();
int atexit_f(void (*callback)());

// src: string iHoursToRespawnCell; registers the game setting and its exit handler.
int RegisterIHoursToRespawnCell() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_iHoursToRespawnCell);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iHoursToRespawnCell);
}
}   // namespace f4m_1429cc180

// @f4 0x1429cc1d0
// `dynamic initializer for 'TESObjectCELL::iHoursToRespawnCellCleared''   tesobjectcell.cpp:241
namespace f4m_1429cc1e0 {
struct GameSetting;

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSettings* SettingT_pCollection;
extern GameSetting TESObjectCELL_iHoursToRespawnCellCleared;

void SettingT_InitCollection();
void destroy_iHoursToRespawnCellCleared();
int atexit_f(void (*cleanup)());

int init_iHoursToRespawnCellCleared()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESObjectCELL_iHoursToRespawnCellCleared);
    *context = previous;

    return atexit_f(destroy_iHoursToRespawnCellCleared);
}
}   // namespace f4m_1429cc1e0

// @f4 0x1429cc230
// `dynamic initializer for 'TESObjectCELL::sDefaultCellName''   tesobjectcell.cpp:237
namespace f4m_1429cc240 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_sDefaultCellName[];
void SettingT_InitCollection();
void destroy_sDefaultCellName();
int atexit_f(void (*callback)());

// src: string sDefaultCellName; registers the game setting and its exit handler.
int RegisterSDefaultCellName() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_sDefaultCellName);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sDefaultCellName);
}
}   // namespace f4m_1429cc240

// @f4 0x1429cc290
// `dynamic initializer for 'TESObjectCELL::sDefaultInteriorCubeMapName''   tesobjectcell.cpp:243
namespace f4m_1429cc2a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESObjectCELL_sDefaultInteriorCubeMapName[];
void SettingT_InitCollection();
void destroy_sDefaultInteriorCubeMapName();
int atexit_f(void (*callback)());

// src: string sDefaultCubeMap; registers the game setting and its exit handler.
int RegisterSDefaultCubeMap() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESObjectCELL_sDefaultInteriorCubeMapName);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sDefaultInteriorCubeMapName);
}
}   // namespace f4m_1429cc2a0

// @f4 0x142b69090
// `dynamic atexit destructor for 'TESObjectCELL::fSeenDataUpdateRadius''
namespace f4m_142b690a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fSeenDataUpdateRadius" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_fSeenDataUpdateRadius;

void SettingDestructor_fSeenDataUpdateRadius()
{
    TESObjectCELL_fSeenDataUpdateRadius = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_fSeenDataUpdateRadius);

    Setting_dtor(&TESObjectCELL_fSeenDataUpdateRadius);
}
}   // namespace f4m_142b690a0

// @f4 0x142b690d0
// `dynamic atexit destructor for 'TESObjectCELL::fSkyCellRefProcessDistanceMult''
namespace f4m_142b690e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fSkyCellRefProcessDistanceMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_fSkyCellRefProcessDistanceMult;

void SettingDestructor_fSkyCellRefProcessDistanceMult()
{
    TESObjectCELL_fSkyCellRefProcessDistanceMult = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_fSkyCellRefProcessDistanceMult);

    Setting_dtor(&TESObjectCELL_fSkyCellRefProcessDistanceMult);
}
}   // namespace f4m_142b690e0

// @f4 0x142b69110
// `dynamic atexit destructor for 'TESObjectCELL::iHoursToClearCorpses''
namespace f4m_142b69120 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iHoursToClearCorpses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToClearCorpses;

void SettingDestructor_iHoursToClearCorpses()
{
    TESObjectCELL_iHoursToClearCorpses = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_iHoursToClearCorpses);

    Setting_dtor(&TESObjectCELL_iHoursToClearCorpses);
}
}   // namespace f4m_142b69120

// @f4 0x142b69150
// `dynamic atexit destructor for 'TESObjectCELL::iHoursToRespawnCell''
namespace f4m_142b69160 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iHoursToRespawnCell" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToRespawnCell;

void SettingDestructor_iHoursToRespawnCell()
{
    TESObjectCELL_iHoursToRespawnCell = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_iHoursToRespawnCell);

    Setting_dtor(&TESObjectCELL_iHoursToRespawnCell);
}
}   // namespace f4m_142b69160

// @f4 0x142b69190
// `dynamic atexit destructor for 'TESObjectCELL::iHoursToRespawnCellCleared''
namespace f4m_142b691a0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iHoursToRespawnCellCleared" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_iHoursToRespawnCellCleared;

void SettingDestructor_iHoursToRespawnCellCleared()
{
    TESObjectCELL_iHoursToRespawnCellCleared = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_iHoursToRespawnCellCleared);

    Setting_dtor(&TESObjectCELL_iHoursToRespawnCellCleared);
}
}   // namespace f4m_142b691a0

// @f4 0x142b691d0
// `dynamic atexit destructor for 'TESObjectCELL::sDefaultCellName''
namespace f4m_142b691e0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sDefaultCellName" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_sDefaultCellName;

void SettingDestructor_sDefaultCellName()
{
    TESObjectCELL_sDefaultCellName = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_sDefaultCellName);

    Setting_dtor(&TESObjectCELL_sDefaultCellName);
}
}   // namespace f4m_142b691e0

// @f4 0x142b69210
// `dynamic atexit destructor for 'TESObjectCELL::sDefaultInteriorCubeMapName''
namespace f4m_142b69220 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sDefaultCubeMap" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESObjectCELL_sDefaultInteriorCubeMapName;

void SettingDestructor_sDefaultCubeMap()
{
    TESObjectCELL_sDefaultInteriorCubeMapName = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESObjectCELL_sDefaultInteriorCubeMapName);

    Setting_dtor(&TESObjectCELL_sDefaultInteriorCubeMapName);
}
}   // namespace f4m_142b69220
