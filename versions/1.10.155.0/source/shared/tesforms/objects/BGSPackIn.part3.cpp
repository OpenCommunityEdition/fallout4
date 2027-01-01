#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1402f8e00
// BGSPackIn::BGSPackIn   bgspackin.cpp:28
namespace f4m_1402f8e10 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* DAT_142c72268[];
void TESForm_ctor(Object* apThis);

Object* BGSPackIn_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142c72268;
	apThis->uiValue = 0x8b;
	return apThis;
}
}   // namespace f4m_1402f8e10

// @f4 0x1402f9010
// BGSPackIn::InitItemImpl   bgspackin.cpp:87
namespace f4m_1402f9020 {
class BGSPackIn;

void TESForm_SetInitialized(BGSPackIn* form, bool enabled);

// src: BGSPackIn vtable and CommonLibF4 TESForm::InitItemImpl.
void InitializePackInItem(BGSPackIn* form)
{
    TESForm_SetInitialized(form, true);
}
}   // namespace f4m_1402f9020

// @f4 0x1402f9020
// <lambda_b27cb0d345b9f4a85702e7842c8b59f6>::<lambda_b27cb0d345b9f4a85702e7842c8b59f6>   bsqueuedresourcecollection.h:216
namespace f4m_1402f9030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_b27cb0d3_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402f9030

// @f4 0x1402f9030
// <lambda_b27cb0d345b9f4a85702e7842c8b59f6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f9040 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b27cb0d3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f9040

// @f4 0x1402f90b0
// <lambda_bae687047116f5220aebab8d40df1ad1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f90c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bae68704_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f90c0

// @f4 0x1402f9140
// <lambda_95130e03fd3b4155b75e959ba02ce9ec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f9150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_95130e03_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f9150

// @f4 0x1402f9190
// <lambda_95130e03fd3b4155b75e959ba02ce9ec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402f91a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_95130e03(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f91a0

// @f4 0x1402f9210
// <lambda_f831c2dc9e7fc308542fb733b0e31767>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f9220 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f831c2dc_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402f9220

// @f4 0x1402f9230
// <lambda_f831c2dc9e7fc308542fb733b0e31767>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402f9240 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f831c2dc(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402f9240

// @f4 0x1402f9450
// BGSPackIn::`scalar deleting destructor'
namespace f4m_1402f9460 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSPackIn, vtable slot 0 is its scalar deleting destructor)
class BGSPackIn
{
public:
	virtual ~BGSPackIn() { TESForm_dtor(this); }

	void* BGSPackIn_scalar_deleting_destructor(unsigned int flags);
};

void* BGSPackIn::BGSPackIn_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSPackIn::~BGSPackIn();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402f9460

// @f4 0x1402f94b0
// ConcreteFormFactory<BGSPackIn,139>::Create   tesform.h:210
namespace f4m_1402f94c0 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c72268[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0x8b;
	r1->pVtable = DAT_142c72268;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1402f94c0

// @f4 0x1429c21d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c21e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c21e0

// @f4 0x1429c21e0
// `anonymous namespace'::`dynamic initializer for 'sPackInFactory''   bgspackin.cpp:19
namespace f4m_1429c21f0 {
extern void* sPackInFactory_f;
extern void* DAT_142c72518[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sPackInFactory();
int atexit_f(void (*apFunc)());

void init_sPackInFactory()
{
	IFormFactory_RegisterFormFactory(0x8b, &sPackInFactory_f);
	sPackInFactory_f = DAT_142c72518;
	atexit_f(destroy_sPackInFactory);
}
}   // namespace f4m_1429c21f0
