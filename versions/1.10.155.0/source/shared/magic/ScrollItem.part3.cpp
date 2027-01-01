#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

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
