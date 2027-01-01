#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14007c770
// ScrollItem::ScrollItem   scrollitem.cpp:37
namespace f4m_14007c770 {
extern "C" void SpellItem_ctor(void* self);
extern "C" void BGSModelMaterialSwap_ctor(void* self);
extern "C" void BGSDestructibleObjectForm_ctor(void* self);
extern "C" void BGSPickupPutdownSounds_ctor(void* self);
extern "C" void TESWeightForm_ctor(void* self);
extern "C" void TESValueForm_ctor(void* self);
extern "C" void SpellItem_InitializeData(void* self);

extern "C" void* DAT_142c509f8;
extern "C" void* DAT_142c50e28;
extern "C" void* DAT_142c50e78;
extern "C" void* DAT_142c50ec0;
extern "C" void* DAT_142c50ee8;
extern "C" void* DAT_142c50f38;
extern "C" void* DAT_142c50f88;
extern "C" void* DAT_142c50fc8;
extern "C" void* DAT_142c51028;
extern "C" void* DAT_142c51068;
extern "C" void* DAT_142c510a8;
extern "C" void* DAT_142c510e8;

struct Cls_14007c770 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
    uint8_t unk68[0x10];
    uint8_t unk78[0x8];
    uint8_t unk80[0x50];
    uint8_t unk_d0[0x10];
    uint8_t unk_e0[0x10];
    uint8_t unk_f0[0x40];
    uint8_t unk130[0x40];
    uint8_t unk170[0x10];
    uint8_t unk180[0x18];
    uint8_t unk198[0x10];
    uint8_t unk1a8[0x8];
};

extern "C" Cls_14007c770* ScrollItem_ctor(Cls_14007c770* self)
{
    SpellItem_ctor(self);
    BGSModelMaterialSwap_ctor(&self->unk130);
    BGSDestructibleObjectForm_ctor(&self->unk170);
    BGSPickupPutdownSounds_ctor(&self->unk180);
    TESWeightForm_ctor(&self->unk198);
    TESValueForm_ctor(&self->unk1a8);
    *reinterpret_cast<void**>(self) = &DAT_142c509f8;
    self->unk1a = 0x1a;
    *reinterpret_cast<void**>(&self->unk68) = &DAT_142c50e28;
    *reinterpret_cast<void**>(&self->unk78) = &DAT_142c50e78;
    *reinterpret_cast<void**>(&self->unk80) = &DAT_142c50ec0;
    *reinterpret_cast<void**>(&self->unk_d0) = &DAT_142c50ee8;
    *reinterpret_cast<void**>(&self->unk_e0) = &DAT_142c50f38;
    *reinterpret_cast<void**>(&self->unk_f0) = &DAT_142c50f88;
    *reinterpret_cast<void**>(&self->unk130) = &DAT_142c50fc8;
    *reinterpret_cast<void**>(&self->unk170) = &DAT_142c51028;
    *reinterpret_cast<void**>(&self->unk180) = &DAT_142c51068;
    *reinterpret_cast<void**>(&self->unk198) = &DAT_142c510a8;
    *reinterpret_cast<void**>(&self->unk1a8) = &DAT_142c510e8;
    SpellItem_InitializeData(self);
    return self;
}
}   // namespace f4m_14007c770

// @f4 0x14007c8a0
// ScrollItem::GetSkillUsageData   scrollitem.cpp:76
namespace f4m_14007c8a0 {
// Always false (a trivial override).
bool ScrollItem_GetSkillUsageData()
{
    return false;
}
}   // namespace f4m_14007c8a0

// @f4 0x14007c8b0
// ScrollItem::InitItemImpl   scrollitem.cpp:46
namespace f4m_14007c8b0 {
struct Object14007c8b0 {
    uint8_t unk00[0x10];
    uint32_t flags;
};

void SpellItem_InitItemImpl(Object14007c8b0* object);

// Runs the update unless the object is marked to skip it.
void ScrollItem_InitItemImpl(Object14007c8b0* object)
{
    bool skip = (object->flags >> 3) & 1;
    if (!skip)
        SpellItem_InitItemImpl(object);
}
}   // namespace f4m_14007c8b0

// @f4 0x14007c8d0
// ScrollItem::GetSpellType   scrollitem.cpp:91
namespace f4m_14007c8d0 {
class ScrollItem;

unsigned int ScrollItem_GetSpellType(const ScrollItem*)
{
    return 0xdu;
}
}   // namespace f4m_14007c8d0

// @f4 0x14007c8e0
// ScrollItem::GetCastingType   scrollitem.cpp:86
namespace f4m_14007c8e0 {
class ScrollItem;

unsigned int ScrollItem_GetCastingType(const ScrollItem*)
{
    return 0x1u;
}
}   // namespace f4m_14007c8e0

// @f4 0x14007c8f0
// ScrollItem::GetAssociatedSkill   scrollitem.cpp:82
namespace f4m_14007c8f0 {
// Returns zero.
int ScrollItem_GetAssociatedSkill()
{
    return 0;
}
}   // namespace f4m_14007c8f0

// @f4 0x14007c900
// ScrollItem::LoadMagicItemChunk   scrollitem.cpp:57
namespace f4m_14007c900 {
class ScrollItemBase
{
public:
	virtual ~ScrollItemBase();
	uint8_t unk08[0x128];
};

class TESModel
{
public:
	virtual ~TESModel();
	uint8_t unk08[0x28];
	uint64_t materialSwap;
	float colorRemapIndex;
	uint32_t unk3c;
};

class BGSDestructibleObjectForm
{
public:
	virtual ~BGSDestructibleObjectForm();
	void* data;
};

class ScrollItem : public ScrollItemBase, public TESModel, public BGSDestructibleObjectForm
{
public:
	uint64_t unk180;
	uint64_t pickupSound;
	uint64_t putdownSound;
};

void SpellItem_LoadMagicItemChunk(ScrollItem* item, void* file, int32_t chunk);
void TESFile_GetChunkData(void* file, void* buffer, uint32_t size);
void TESForm_LoadData(ScrollItem* item, void* file, uint32_t unused0, uint32_t unused1);
void BGSDestructibleObjectForm_LoadChunk(BGSDestructibleObjectForm* destructible, void* file);
void TESModel_LoadModelChunk(TESModel* model, void* file);

// Loads one record chunk of a scroll.
void ScrollItem_LoadMagicItemChunk(ScrollItem* item, void* file, int32_t chunk)
{
	SpellItem_LoadMagicItemChunk(item, file, chunk);
	switch (chunk)
	{
	case 'CDOM':
		{
			float remap = 0.0f;
			TESFile_GetChunkData(file, &remap, 4);
			static_cast<TESModel*>(item)->colorRemapIndex = remap;
		}
		break;
	case 'ATAD':
		TESForm_LoadData(item, file, 0, 0);
		break;
	case 'CMAD':
	case 'DTSD':
	case 'TSED':
		BGSDestructibleObjectForm_LoadChunk(static_cast<BGSDestructibleObjectForm*>(item), file);
		break;
	case 'LDOM':
	case 'DDOM':
	case 'DSOM':
	case 'TDOM':
		TESModel_LoadModelChunk(static_cast<TESModel*>(item), file);
		break;
	case 'SDOM':
		{
			uint32_t formID = 0;
			TESFile_GetChunkData(file, &formID, 4);
			static_cast<TESModel*>(item)->materialSwap = formID;
		}
		break;
	case 'MANZ':
		{
			uint32_t formID = 0;
			TESFile_GetChunkData(file, &formID, 4);
			item->putdownSound = formID;
		}
		break;
	case 'MANY':
		{
			uint32_t formID = 0;
			TESFile_GetChunkData(file, &formID, 4);
			item->pickupSound = formID;
		}
		break;
	}
}
}   // namespace f4m_14007c900

// @f4 0x14007cb80
// <lambda_fec70dffab1236b260ba74ebc7161a43>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007cb80 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fec70dff_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007cb80

// @f4 0x14007cc00
// <lambda_123104b11bb222a86050c3952da1b838>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007cc00 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_123104b1_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007cc00

// @f4 0x14007cc90
// <lambda_8fe6ef03fd3b20cfb0bd304b4ee125ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007cc90 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8fe6ef03_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14007cc90

// @f4 0x14007ccb0
// <lambda_8fe6ef03fd3b20cfb0bd304b4ee125ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14007ccb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8fe6ef03(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14007ccb0

// @f4 0x14007cce0
// <lambda_e1f14d73278778e724ee7429b737bc51>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007cce0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1f14d73_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14007cce0

// @f4 0x14007cd30
// <lambda_e1f14d73278778e724ee7429b737bc51>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14007cd30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1f14d73(ManagedObject* const& object)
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
}   // namespace f4m_14007cd30

// @f4 0x14007cd90
// ConcreteFormFactory<ScrollItem,26>::ConcreteFormFactory<ScrollItem,26>   tesform.h:206
namespace f4m_14007cd90 {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<ScrollItem, 26>; registers the named form factory.
template <>
ConcreteFormFactory<ScrollItem, 26>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(26, this);
}
}   // namespace f4m_14007cd90

// @f4 0x14007cdc0
// ConcreteObjectFormFactory<ScrollItem,26,100,9>::ConcreteObjectFormFactory<ScrollItem,26,100,9>   tesform.h:231
namespace f4m_14007cdc0 {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the ScrollItem object factory specialization.
template <>
ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<ScrollItem, 26>(name)
{}
}   // namespace f4m_14007cdc0

// @f4 0x14007ce00
// ConcreteFormFactory<ScrollItem,26>::~ConcreteFormFactory<ScrollItem,26>   tesform.h:207
namespace f4m_14007ce00 {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<ScrollItem, 26>; unregisters the form factory.
template <>
ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(26);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14007ce00

// @f4 0x14007ce30
// ConcreteObjectFormFactory<ScrollItem,26,100,9>::~ConcreteObjectFormFactory<ScrollItem,26,100,9>
namespace f4m_14007ce30 {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the ScrollItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_14007ce30

// @f4 0x14007ce60
// ScrollItem::~ScrollItem
namespace f4m_14007ce60 {
// Callees: cleanup routines of the embedded subobjects, then a shared routine on the whole object.
void TESValueForm_dtor(void* subobject);
void TESWeightForm_dtor(void* subobject);
void BGSPickupPutdownSounds_dtor(void* subobject);
void BGSDestructibleObjectForm_dtor(void* subobject);
void BGSModelMaterialSwap_dtor(void* subobject);
void SpellItem_dtor(void* object);

// Destroys the subobjects stored at fixed offsets of the object and then tail-calls the object's base routine.
void ScrollItem_dtor(char* self) {
    TESValueForm_dtor(self + 0x1a8);
    TESWeightForm_dtor(self + 0x198);
    BGSPickupPutdownSounds_dtor(self + 0x180);
    BGSDestructibleObjectForm_dtor(self + 0x170);
    BGSModelMaterialSwap_dtor(self + 0x130);
    return SpellItem_dtor(self);
}
}   // namespace f4m_14007ce60

// @f4 0x14007cf40
// ConcreteFormFactory<ScrollItem,26>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14007cf40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class ScrollItem;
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

ConcreteFormFactory<ScrollItem, 26>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<ScrollItem, 26>* object, unsigned int flags)
{
    object->ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007cf40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007cfb0
// ConcreteObjectFormFactory<ScrollItem,26,100,9>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14007cfb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class ScrollItem;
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

ConcreteFormFactory<ScrollItem, 26>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<ScrollItem, 26>* object, unsigned int flags)
{
    object->ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007cfb0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007d020
// ScrollItem::`scalar deleting destructor'
namespace f4m_14007d020 {
extern "C" void TESValueForm_dtor(void*);
extern "C" void TESWeightForm_dtor(void*);
extern "C" void BGSPickupPutdownSounds_dtor(void*);
extern "C" void BGSDestructibleObjectForm_dtor(void*);
extern "C" void BGSModelMaterialSwap_dtor(void*);
extern "C" void SpellItem_dtor(void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

struct S { char pad[0x200]; };

void* ScrollItem_scalar_deleting_destructor(S* self, uint32_t flags)
{
    TESValueForm_dtor((char*)self + 0x1a8);
    TESWeightForm_dtor((char*)self + 0x198);
    BGSPickupPutdownSounds_dtor((char*)self + 0x180);
    BGSDestructibleObjectForm_dtor((char*)self + 0x170);
    BGSModelMaterialSwap_dtor((char*)self + 0x130);
    SpellItem_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14007d020

// @f4 0x14007d0c0
// ConcreteFormFactory<ScrollItem,26>::Create   tesform.h:210
namespace f4m_14007d0c0 {
class MemoryManager;
class ScrollItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern ScrollItem* ScrollItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<ScrollItem, static_cast<ENUM_FORM_ID>(26)> {
public:
    virtual ScrollItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
ScrollItem* ConcreteFormFactory<ScrollItem, static_cast<ENUM_FORM_ID>(26)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1b8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return ScrollItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14007d0c0

// @f4 0x14007d110
// SpellItem::GetChunkID   spellitem.h:165
namespace f4m_14007d110 {
class ScrollItem;

unsigned int SpellItem_GetChunkID(const ScrollItem*)
{
    return 0x54495053u;
}
}   // namespace f4m_14007d110

// @f4 0x14007d120
// SpellItem::GetData   spellitem.h:169
namespace f4m_14007d120 {
struct Obj { char m_pad[1]; };
Obj* SpellItem_GetData(Obj* self) { return (Obj*)((char*)self + 0x108); }
}   // namespace f4m_14007d120

// @f4 0x14007d130
// SpellItem::GetData   spellitem.h:170
namespace f4m_14007d130 {
struct Obj { char m_pad[1]; };
Obj* SpellItem_GetData_2(Obj* self) { return (Obj*)((char*)self + 0x108); }
}   // namespace f4m_14007d130

// @f4 0x14007d140
// SpellItem::GetDataSize   spellitem.h:174
namespace f4m_14007d140 {
class ScrollItem;

unsigned int SpellItem_GetDataSize(const ScrollItem*)
{
    return 0x28u;
}
}   // namespace f4m_14007d140

// @f4 0x14007d150
// SpellItem::GetDelivery   spellitem.h:125
namespace f4m_14007d150 {
struct Obj {
    char m_pad[0x11c];
    int m_value;
};

int SpellItem_GetDelivery(Obj* self) { return self->m_value; }
}   // namespace f4m_14007d150

// @f4 0x14007d160
// SpellItem::GetFixedCastDuration   spellitem.h:140
namespace f4m_14007d160 {
struct S {
    virtual int f0();
    virtual int f1();
    virtual int f2();
    virtual int f3();
    virtual int f4();
    virtual int f5();
    virtual int f6();
    virtual int f7();
    virtual int f8();
    virtual int f9();
    virtual int f10();
    virtual int f11();
    virtual int f12();
    virtual int f13();
    virtual int f14();
    virtual int f15();
    virtual int f16();
    virtual int f17();
    virtual int f18();
    virtual int f19();
    virtual int f20();
    virtual int f21();
    virtual int f22();
    virtual int f23();
    virtual int f24();
    virtual int f25();
    virtual int f26();
    virtual int f27();
    virtual int f28();
    virtual int f29();
    virtual int f30();
    virtual int f31();
    virtual int f32();
    virtual int f33();
    virtual int f34();
    virtual int f35();
    virtual int f36();
    virtual int f37();
    virtual int f38();
    virtual int f39();
    virtual int f40();
    virtual int f41();
    virtual int f42();
    virtual int f43();
    virtual int f44();
    virtual int f45();
    virtual int f46();
    virtual int f47();
    virtual int f48();
    virtual int f49();
    virtual int f50();
    virtual int f51();
    virtual int f52();
    virtual int f53();
    virtual int f54();
    virtual int f55();
    virtual int f56();
    virtual int f57();
    virtual int f58();
    virtual int f59();
    virtual int f60();
    virtual int f61();
    virtual int f62();
    virtual int f63();
    virtual int f64();
    virtual int f65();
    virtual int f66();
    virtual int f67();
    virtual int f68();
    virtual int f69();
    virtual int f70();
    virtual int f71();
    virtual int f72();
    virtual int f73();
    virtual int f74();
    virtual int f75();
    virtual int f76();
    virtual int f77();
    virtual int f78();
    virtual int f79();
    virtual int f80();
    virtual int f81();
    virtual int f82();
    virtual int f83();
    virtual int f84();
    virtual int f85();
    virtual int f86();
    virtual int f87();
    virtual int f88();
    virtual int f89();
    virtual int f90();
    virtual int f91();
    virtual int f92();
    virtual int f93();
    virtual int f94();
    virtual int f95();
    virtual int f96();
    virtual int f97();
    virtual int f98();
    virtual int f99();
    virtual int f100();
    virtual int f101();
    virtual int f102();
    virtual int f103();
    virtual int f104();
    virtual int f105();
    char pad[0x120 - 8];
    float value;
};

float SpellItem_GetFixedCastDuration(S* self)
{
    if (self->f105() == 2)
        return self->value;
    return 0.0f;
}
}   // namespace f4m_14007d160

// @f4 0x14007d190
// ConcreteFormFactory<ScrollItem,26>::GetFormID   tesform.h:219
namespace f4m_14007d190 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: ScrollItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetScrollItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1a);
}
}   // namespace f4m_14007d190

// @f4 0x14007d1a0
// ConcreteFormFactory<ScrollItem,26>::GetFormName   tesform.h:215
namespace f4m_14007d1a0 {
// src: RTTI ?$ConcreteFormFactory@VScrollItem@@$0BK@, virtual slot 2 of the
// concrete form factory instantiated for ScrollItem; it hands back the form it
// created, held in the pointer at offset 8.
struct ConcreteFormFactoryScrollItem
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_GetFormName(ConcreteFormFactoryScrollItem *self)
{
    return self->unk08;
}
}   // namespace f4m_14007d1a0

// @f4 0x14007d1b0
// ConcreteObjectFormFactory<ScrollItem,26,100,9>::GetObjectCategory   tesform.h:235
namespace f4m_14007d1b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: ScrollItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetScrollItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_14007d1b0

// @f4 0x14007d1c0
// ConcreteObjectFormFactory<ScrollItem,26,100,9>::GetObjectName   tesform.h:233
namespace f4m_14007d1c0 {
struct StoredPointer {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* ConcreteObjectFormFactory_GetObjectName(StoredPointer* self)
{
    return self->value;
}
}   // namespace f4m_14007d1c0

// @f4 0x14007d1d0
// ConcreteObjectFormFactory<ScrollItem,26,100,9>::GetObjectType   tesform.h:234
namespace f4m_14007d1d0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, ScrollItem factory object-type template argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(100);
}
}   // namespace f4m_14007d1d0

// @f4 0x14007d1e0
// SpellItem::Data::QCastDuration   spellitem.h:276
namespace f4m_14007d1e0 {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x18.
struct FloatValueAt18 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float value18;
};

// Returns the float at offset 0x18.
float SpellItem_Data_QCastDuration(FloatValueAt18* self)
{
    return self->value18;
}
}   // namespace f4m_14007d1e0

// @f4 0x14007d1f0
// SpellItem::Data::QDelivery   spellitem.h:275
namespace f4m_14007d1f0 {
// Returns the 32-bit field at offset 0x14 of the object.
int SpellItem_Data_QDelivery(int* object)
{
    return object[5];
}
}   // namespace f4m_14007d1f0

// @f4 0x1429a5b80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a5b90 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a5b90

// @f4 0x1429a5b90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a5ba0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a5ba0

// @f4 0x1429a5ba0
// `anonymous namespace'::`dynamic initializer for 'sScrollItemFactory''   scrollitem.cpp:32
namespace f4m_1429a5bb0 {
extern void* sScrollItemFactory_f;
extern void* DAT_142c51178[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sScrollItemFactory();
int atexit_f(void (*apFunc)());

void init_sScrollItemFactory()
{
	IFormFactory_RegisterFormFactory(0x1a, &sScrollItemFactory_f);
	sScrollItemFactory_f = DAT_142c51178;
	atexit_f(destroy_sScrollItemFactory);
}
}   // namespace f4m_1429a5bb0

// @f4 0x142b541d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b541e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b541e0

// @f4 0x142b541e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b541f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b541f0
