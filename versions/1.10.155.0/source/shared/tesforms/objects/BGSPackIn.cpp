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

// @f4 0x1402f92a0
// ConcreteFormFactory<BGSPackIn,139>::ConcreteFormFactory<BGSPackIn,139>   tesform.h:206
namespace f4m_1402f92b0 {
class TESForm;
class BGSPackIn;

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
ConcreteFormFactory<BGSPackIn, 139>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(139, this);
}
}   // namespace f4m_1402f92b0

// @f4 0x1402f9310
// ConcreteFormFactory<BGSPackIn,139>::~ConcreteFormFactory<BGSPackIn,139>   tesform.h:207
namespace f4m_1402f9320 {
class TESForm;
class BGSPackIn;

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
ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(139);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402f9320

// @f4 0x1402f9370
// ConcreteFormFactory<BGSPackIn,139>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f9380 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSPackIn;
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

ConcreteFormFactory<BGSPackIn, 139>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSPackIn, 139>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f9380
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f93e0
// ConcreteObjectFormFactory<BGSPackIn,139,103,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f93f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSPackIn;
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

ConcreteFormFactory<BGSPackIn, 139>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSPackIn, 139>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f93f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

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

// @f4 0x1402f9520
// ConcreteFormFactory<BGSPackIn,139>::GetFormID   tesform.h:219
namespace f4m_1402f9530 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSPackIn factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetPackInFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8b);
}
}   // namespace f4m_1402f9530

// @f4 0x1402f9530
// ConcreteFormFactory<BGSPackIn,139>::GetFormName   tesform.h:215
namespace f4m_1402f9540 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f9540

// @f4 0x1402f9540
// ConcreteObjectFormFactory<BGSPackIn,139,103,4>::GetObjectCategory   tesform.h:235
namespace f4m_1402f9550 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSPackIn factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetPackInFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(4);
}
}   // namespace f4m_1402f9550

// @f4 0x1402f9550
// ConcreteObjectFormFactory<BGSPackIn,139,103,4>::GetObjectName   tesform.h:233
namespace f4m_1402f9560 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f9560

// @f4 0x1402f9560
// ConcreteObjectFormFactory<BGSPackIn,139,103,4>::GetObjectType   tesform.h:234
namespace f4m_1402f9570 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSPackIn factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(103);
}
}   // namespace f4m_1402f9570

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
