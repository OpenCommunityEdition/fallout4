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
