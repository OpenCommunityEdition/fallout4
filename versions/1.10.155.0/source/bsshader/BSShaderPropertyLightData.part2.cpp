#include "f4_common.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1428b9740
// BSShaderPropertyLightData::IsAttachedToLight   bsshaderpropertylightdata.cpp:32
namespace f4m_1428b9750 {
struct PointerList_1428b9750 {
    uint64_t unk00;      
    uint64_t unk08;      
    void** items;        
    uint32_t unk18;      
    uint32_t unk1c;      
    uint32_t size;       
};

bool BSShaderPropertyLightData_IsAttachedToLight(PointerList_1428b9750* list, void* value, int unused, int* outIndex)
{
    uint32_t count = list->size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (list->items[i] == value)
            index = i;
    }
    *outIndex = index;
    return index != ~0u;
}
}   // namespace f4m_1428b9750

// @f4 0x1428b97a0
// BSShaderPropertyLightData::AreLightsSorted   bsshaderpropertylightdata.cpp:42
namespace f4m_1428b97b0 {
class Track;
float BSLight_GetLuminanceToBound(Track* track, void* time);

extern float DAT_14309ba20;

struct TrackSet {
    uint32_t count;
    uint32_t unk04;
    uint64_t unk08;
    Track** tracks;
    uint64_t unk18;
    uint32_t limit;
};

// True when the last two present tracks decrease at time (or when fewer than two are present).
bool BSShaderPropertyLightData_AreLightsSorted(TrackSet* set, void* time) {
    uint32_t count = set->limit < set->count ? set->limit : set->count;
    float previous = DAT_14309ba20;
    bool decreasing = true;
    for (uint32_t i = 0; i < count; ++i) {
        Track* track = set->tracks[i];
        if (track) {
            float value = BSLight_GetLuminanceToBound(track, time);
            decreasing = previous > value;
            previous = value;
        }
    }
    return decreasing;
}
}   // namespace f4m_1428b97b0

// @f4 0x1428b9830
// BSShaderPropertyLightData::RemoveFromLights   bsshaderpropertylightdata.cpp:68
namespace f4m_1428b9840 {
struct Arr {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    __forceinline void** first() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data);
    }
    __forceinline void** last() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data) + base.size;
    }
};

struct Target {
    int32_t cursor;
    int32_t unk04;
    int64_t unk08;
    Arr arr;
};

void BSLight_RemoveFadeNode(void* item, void* arg);

void BSShaderPropertyLightData_RemoveFromLights(Target* self, void* arg)
{
    if (!arg)
        return;

    void** items = self->arr.first();
    void** end = self->arr.last();

    for (void** it = items; it != end; ++it) {
        BSLight_RemoveFadeNode(*it, arg);
        self->cursor = -1;
    }

    if (self->arr.heap.data)
        self->arr.base.size = 0;
}
}   // namespace f4m_1428b9840

// @f4 0x1428b98d0
// BSShaderPropertyLightData::GetTotaledLuminanceAtPoint   bsshaderpropertylightdata.cpp:84
namespace f4m_1428b98e0 {
extern "C" float BSLight_GetLuminanceAtPoint(void* a, void* b, void* c);

struct Cls_1428b98e0 {
    uint8_t unk00[0x10];
    void** data;
    uint8_t unk18[8];
    uint32_t count;
};

extern "C" float BSShaderPropertyLightData_GetTotaledLuminanceAtPoint(Cls_1428b98e0* self, void* b, void* c, uint32_t start)
{
    float sum = 0.0f;
    for (uint32_t i = start; i < self->count; ++i) {
        void** data = self->data;
        sum += BSLight_GetLuminanceAtPoint(data[i], b, c);
    }
    return sum;
}
}   // namespace f4m_1428b98e0

// @f4 0x1428b9950
// BSShaderPropertyLightData::AttachLight   bsshaderpropertylightdata.cpp:99
namespace f4m_1428b9960 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};

class BSLight;
class NiBound;

extern void BSTArray_Remove(void *self, unsigned int aiIndex, unsigned int aiHowMany) throw();
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *self, void *arFunctor, void *apBuffer, unsigned int auiAllocSize,
                          unsigned int auiIndex, unsigned int auiElemSize) throw();

extern unsigned int DAT_146721bb0;

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) throw() { return static_cast<T *>(data)[index]; }
  unsigned Find(const T &value) throw() {
    unsigned idx = unsigned(-1);
    for (unsigned i = 0; i < size && idx == unsigned(-1); ++i)
      if (static_cast<T *>(data)[i] == value)
        idx = i;
    return idx;
  }
  void Remove(unsigned index, unsigned count) throw() { BSTArray_Remove(this, index, count); }
  void Insert(unsigned index, const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (BSTArrayBase_InsertUninitialized(this, &functor, data, uiCapacity, index, sizeof(T)))
      new (static_cast<T *>(data) + index) T(value);
  }
  unsigned Add(const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
    return index;
  }
};

class BSShaderPropertyLightData {
public:
  unsigned int uiLightListFence;
  unsigned int uiShadowAccumFlags;
  unsigned int uiLightListChanged;
  BSTArray<BSLight *> lLightList;

  void AttachLight(BSLight *apSSLight, NiBound *apObjBound);
};

// src: PC_PDB_2019 0x1428b9960
void BSShaderPropertyLightData::AttachLight(BSLight *apSSLight, NiBound *apObjBound) {
  MemoryContextScope context(0x1c);
  if (uiLightListFence != unsigned(-1)) {
    unsigned idx = lLightList.Find(apSSLight);
    if (idx != unsigned(-1)) {
      BSLight *pLight = lLightList[idx];
      lLightList.Remove(idx, 1);
      lLightList.Insert(uiLightListFence, pLight);
    } else {
      lLightList.Insert(uiLightListFence, apSSLight);
      uiLightListChanged = DAT_146721bb0;
    }
    ++uiLightListFence;
  } else if (lLightList.Find(apSSLight) == unsigned(-1)) {
    lLightList.Add(apSSLight);
    uiLightListChanged = DAT_146721bb0;
  }
}
}   // namespace f4m_1428b9960

// @f4 0x1428b9b40
// BSShaderPropertyLightData::RemoveLight   bsshaderpropertylightdata.cpp:140
namespace f4m_1428b9b50 {
extern int DAT_146721bb0;

class Item;

// A BSTArray<Item*> that can remove an element by value.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void RemoveFirstEqual_f(Item* const& item);
};

struct Stand {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    ItemArray items;

    void BSShaderPropertyLightData_RemoveLight(Item* item);
};

// When the id is unset, drops the item from the array and resets the field at +0x08.
void Stand::BSShaderPropertyLightData_RemoveLight(Item* item)
{
    if (unk00 == -1) {
        items.RemoveFirstEqual_f(item);
        unk08 = DAT_146721bb0;
    }
}
}   // namespace f4m_1428b9b50

// @f4 0x1428b9c00
// BSShaderPropertyLightData::RemoveFencedLights   bsshaderpropertylightdata.cpp:236
namespace f4m_1428b9c10 {
// src: reasoned name unknown; kept as the placeholder.
// Runs and removes the queued items from the back down to the cursor, then clears the cursor.

extern uint32_t DAT_146721bb0;   // the current time

struct Item1428b9c10;
void BSLight_RemoveFadeNode(Item1428b9c10* item, void* context);

// A BSTArray of item pointers.
struct ItemArray1428b9c10
{
    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
        {
            if (allocator.data)
                base.size = 0;
        }
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(Item1428b9c10*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Queue1428b9c10
{
    uint32_t cursor;
    uint32_t unk04;
    uint32_t time;
    uint32_t unk0c;
    ItemArray1428b9c10 items;

    void BSShaderPropertyLightData_RemoveFencedLights(void* context);
};

void Queue1428b9c10::BSShaderPropertyLightData_RemoveFencedLights(void* context)
{
    if (cursor != 0xffffffff)
        time = DAT_146721bb0;
    uint32_t i = items.base.size - 1;
    if (items.base.size)
    {
        do
        {
            if (i < cursor || i == 0xffffffff)
                break;
            BSLight_RemoveFadeNode(((Item1428b9c10**)items.allocator.data)[i], context);
            items.RemoveAt(i);
            --i;
        } while (items.base.size > 0);
    }
    cursor = 0xffffffff;
}
}   // namespace f4m_1428b9c10

// @f4 0x1428b9ce0
// BSShaderPropertyLightData::CreateActiveLightList   bsshaderpropertylightdata.cpp:266
namespace f4m_1428b9cf0 {
struct NiLight
{
	uint8_t unk000[0x108];
	uint8_t ucFlags;  // 108
};

class BSLight
{
public:
	uint8_t unk00[0xB8];
	NiLight* pLight;  // B8
};

class ShadowSceneNode
{
public:
	uint8_t unk000[0x1F8];
	BSLight* pSunLight;        // 1F8
	uint64_t unk200;           // 200
	BSLight* pShadowDirLight;  // 208
};

class BSShaderPropertyLightData
{
public:
	unsigned CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir);

	uint8_t unk00[0x10];
	BSLight** pLights;     // 10
	uint64_t unk18;        // 18
	unsigned uiNumLights;  // 20
};

// src: PC_PDB_2019 0x1428b9cf0
unsigned BSShaderPropertyLightData::CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir)
{
	apLights[0] = !abShadowDir ? apSSN->pSunLight : apSSN->pShadowDirLight;
	unsigned uiCount = 1;
	for (unsigned i = 0; i < uiNumLights && uiCount < auiLightArraySize; ++i) {
		BSLight* pLight = pLights[i];
		if (!pLight || !(pLight->pLight->ucFlags & 1))
			apLights[uiCount++] = pLight;
	}
	return uiCount;
}
}   // namespace f4m_1428b9cf0
