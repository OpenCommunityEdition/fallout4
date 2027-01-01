#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x141cc2f70
// BSMultiStreamInstanceTriShape::CopyMembers   bsmultistreaminstancetrishape.cpp:158
namespace f4m_141cc2f80 {
extern "C" void BSTriShape_CopyMembers(void* self, void* other);

struct Cls_141cc2f80 {
    uint8_t unk00[0x188];
    uint32_t f188;
    uint32_t f18c;
    uint32_t f190;
};

extern "C" void BSMultiStreamInstanceTriShape_CopyMembers(Cls_141cc2f80* self, Cls_141cc2f80* other)
{
    BSTriShape_CopyMembers(self, other);
    other->f188 = self->f188;
    other->f18c = self->f18c;
    other->f190 = self->f190;
}
}   // namespace f4m_141cc2f80

// @f4 0x141cc2fc0
// BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape   bsmultistreaminstancetrishape.cpp:147
namespace f4m_141cc2fd0 {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&count); }
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct InstanceGroup;
    BSMultiStreamInstanceTriShape();
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

// src: PC_PDB_2019 0x141cc2fd0
BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape() :
    uiNumTrianglesPerInstance(0), uiMaxInstancesPerGroup(0), fMaxFar(0),
    pfInstanceDataBuffer(0), uiCurrentGroupInstanceCount(0),
    uiCurrentGroupFloatsPerInstance(0), uiActiveGroupCount(0)
{
    type = 10;
}
}   // namespace f4m_141cc2fd0

// @f4 0x141cc3370
// BSMultiStreamInstanceTriShape::GetRenderableTris   bsmultistreaminstancetrishape.cpp:668
namespace f4m_141cc3380 {
int BSMultiStreamInstanceTriShape_GetRenderableTris(int64_t argument1)



{

  int64_t value1;

  int value2;

  int64_t *value3;

  uint64_t value4;

  

  value4 = (uint64_t)*(uint32_t *)(argument1 + 0x180);

  value2 = 0;

  if (*(uint32_t *)(argument1 + 0x180) != 0) {

    value3 = *(int64_t **)(argument1 + 0x170);

    do {

      value1 = *value3;

      if ((value1 != 0) && (*(char *)(value1 + 0x50) != '\0')) {

        value2 = value2 + *(int *)(value1 + 0x48);

      }

      value3 = value3 + 1;

      value4 = value4 - 1;

    } while (value4 != 0);

  }

  return value2;

}
}   // namespace f4m_141cc3380

// @f4 0x141cc33b0
// BSMultiStreamInstanceTriShape::BeginAddingInstances   bsmultistreaminstancetrishape.cpp:179
namespace f4m_141cc33c0 {
// The engine's heap.  src: modding community (MemoryManager)
class ScrapHeap;
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

struct GeometryBuilder {
    void BSMultiStreamInstanceTriShape_BeginAddingInstances(uint32_t capacity);

    uint8_t unk000[0x198];
    void* buffer;
    uint32_t used;
    uint32_t capacity;
};

// Starts a build: records the capacity and takes a 256 KB scratch buffer.
void GeometryBuilder::BSMultiStreamInstanceTriShape_BeginAddingInstances(uint32_t newCapacity) {
    capacity = newCapacity;
    used = 0;
    buffer = ScrapHeap_Allocate(GetMemoryManager().GetThreadScrapHeap(), 0x40000, 8);
}
}   // namespace f4m_141cc33c0

// @f4 0x141cc3420
// BSMultiStreamInstanceTriShape::AddInstances   bsmultistreaminstancetrishape.cpp:192
namespace f4m_141cc3430 {
// src: RTTI (.?AVBSMultiStreamInstanceTriShape@@); fields from this function
class BSMultiStreamInstanceTriShape {
public:
    virtual ~BSMultiStreamInstanceTriShape();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint16_t* instanceData;   // 198 (room for 0x20000 values)
    uint32_t instanceCount;   // 1A0
    uint32_t instanceStride;  // 1A4 (values per instance)
};

// src: RTTI (slot 67 of BSMultiStreamInstanceTriShape's vtable) and a reasoned name. Appends count instances to the
// instance buffer when they still fit in it.
void AddInstances(BSMultiStreamInstanceTriShape* shape, uint32_t count, const void* data)
{
    uint32_t used = shape->instanceCount * shape->instanceStride;
    uint32_t bytes = shape->instanceStride * count * 2;
    if ((size_t)bytes + (size_t)used * 2 < 0x40000) {
        memcpy_s(shape->instanceData + used, (int)(0x20000 - used) * 2, data, bytes);
        shape->instanceCount += count;
    }
}
}   // namespace f4m_141cc3430

// @f4 0x141cc3640
// BSMultiStreamInstanceTriShape::GetIsAddingInstances   bsmultistreaminstancetrishape.cpp:235
namespace f4m_141cc3650 {
struct Obj {
    char m_pad_0x0[0x198];
    void* m_value;
};

bool BSMultiStreamInstanceTriShape_GetIsAddingInstances(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141cc3650

// @f4 0x141cc43f0
// BSMultiStreamInstanceTriShape::RemoveGroup   bsmultistreaminstancetrishape.cpp:518
namespace f4m_141cc4400 {
// Sleep is the Win32 one, reached through the import table.
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

extern "C" uint32_t BSMultiStreamInstanceTriShape_AddGroupLock;   // guard around the item table
extern "C" uint32_t DAT_1438cce00;   // memory-manager state
extern "C" uint32_t NiRefObject_ms_uiObjects;   // live-item counter
extern "C" uint8_t DAT_1438cc980[];  // the memory manager
extern "C" uint8_t DAT_142c4cc38[];  // NiRefObject vtable
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// The engine's heap.  src: symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
typedef class
{
public:
    void Deallocate(void* block, bool flag);
} MemoryManager;

// The renderer-side manager that is notified when an item goes away.
// src: reasoned name (global singleton, vtable slot 0x148)
typedef struct
{
    void* slot[0x148 / 8];
    void (*Notify)(void* self, void* value);
} ManagerVtbl;

typedef struct
{
    ManagerVtbl* vtbl;   // 0x00
} Manager;

extern "C" Manager* IRendererResourceManager_pInstance;

// One item of the table: a reference-counted object with a payload handle.
// src: reasoned name (vtable and +0x40 are the only fields read)
typedef struct
{
    void* vtbl;         // 0x00
    char pad08[0x38];
    void* field40;      // 0x40
} Element;

// The owner of the table: the item block at +0x170 and the count at +0x1A8.
// src: reasoned name
typedef struct
{
    char pad000[0x170];
    Element** items;    // 0x170
    char pad178[0x30];
    uint32_t count;     // 0x1A8
} Owner;

// Drops one item from the table: unlinks it, notifies the renderer, and frees it.
// src: reasoned name
void RemoveItem(Owner* owner, uint32_t index)
{
    uint32_t spin = 0;
    if (_InterlockedCompareExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 1, 0) != 0)
    {
        do
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 1, 0) != 0);
    }
    _mm_mfence();

    Element* elem = owner->items[index];
    if (elem)
    {
        IRendererResourceManager_pInstance->vtbl->Notify(IRendererResourceManager_pInstance, elem->field40);
        elem->vtbl = DAT_142c4cc38;
        _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(elem, false);
    }
    owner->items[index] = 0;
    --owner->count;

    _mm_mfence();
    _InterlockedExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 0);
}
}   // namespace f4m_141cc4400

// @f4 0x141cc4500
// BSMultiStreamInstanceTriShape::SaveGroup   bsmultistreaminstancetrishape.cpp:531
namespace f4m_141cc4510 {
extern "C" void BSIOStreamTraits_Write(void* self, void* out, uint32_t size, uint32_t arg);

struct Cls_141cc4510 {
    uint8_t unk00[0x170];
    void** array;
};

struct Item_141cc4510 {
    uint8_t unk00[0x20];
    float f20;
    float f24;
    float f28;
    uint32_t unk2c;
    float f30;
    float f34;
    float f38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
};

struct Out_141cc4510 {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    uint32_t u18;
    uint32_t u1c;
    uint32_t u20;
};

extern "C" void BSMultiStreamInstanceTriShape_SaveGroup(Cls_141cc4510* self, uint32_t index, void* out, uint32_t arg)
{
    Item_141cc4510* item = static_cast<Item_141cc4510*>(self->array[index]);
    Out_141cc4510 tmp;
    tmp.f00 = item->f20;
    tmp.f04 = item->f24;
    tmp.f08 = item->f28;
    tmp.f0c = item->f30;
    tmp.f10 = item->f34;
    tmp.f14 = item->f38;
    tmp.u20 = arg;
    tmp.u1c = item->unk4c;
    tmp.u18 = item->unk48;
    BSIOStreamTraits_Write(static_cast<uint8_t*>(out) + 8, &tmp, 0x24, arg);
}
}   // namespace f4m_141cc4510

// @f4 0x141cc49f0
// BSMultiStreamInstanceTriShape::ProcessGroupAttachQueue   bsmultistreaminstancetrishape.cpp:243
namespace f4m_141cc4a00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

struct HeapArrayFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

template <class T> class BSTArray {
public:
  T *Data() const { return static_cast<T *>(allocator.data); }
  uint32_t Push(const T &item) {
    HeapArrayFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        allocator.capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (&Data()[index]) T(item);
    return index;
  }
  uint32_t GetItemIndex(const T &item) const {
    uint32_t index = 0xffffffff;
    for (uint32_t j = 0; j < base.size && index == 0xffffffff; ++j) {
      if (Data()[j] == item)
        index = j;
    }
    return index;
  }
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

class BSMultiStreamInstanceTriShape {
public:
  struct InstanceGroup;
  struct AttachEntry {
    BSMultiStreamInstanceTriShape *pShape;
    InstanceGroup *pGroup;
    BSTArray<uint32_t> *pGroupIndices;
  };

  char pad0[0x170];
  BSTArray<InstanceGroup *> GroupsA;
  uint32_t uiNumTrianglesPerInstance;
  uint32_t uiMaxInstancesPerGroup;
  float fMaxFar;
  unsigned short *pfInstanceDataBuffer;
  uint32_t uiCurrentGroupInstanceCount;
  uint32_t uiCurrentGroupFloatsPerInstance;
  uint32_t uiActiveGroupCount;

  static void ProcessGroupAttachQueue();
};

extern BSTArray<BSMultiStreamInstanceTriShape::AttachEntry> BSMultiStreamInstanceTriShape_GroupAttachQueue;
extern BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;

// src: PC_PDB_2019 0x141cc4a00
void BSMultiStreamInstanceTriShape::ProcessGroupAttachQueue() {
  BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
  for (uint32_t i = 0; i < BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size; ++i) {
    BSMultiStreamInstanceTriShape *pShape = BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pShape;
    BSTArray<InstanceGroup *> &groups = pShape->GroupsA;
    uint32_t uiIndex = groups.GetItemIndex(0);
    if (uiIndex == 0xffffffff)
      uiIndex = groups.Push(BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pGroup);
    else
      groups.Data()[uiIndex] = BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pGroup;
    BSMultiStreamInstanceTriShape_GroupAttachQueue.Data()[i].pGroupIndices->Push(uiIndex);
    ++pShape->uiActiveGroupCount;
  }
  if (BSMultiStreamInstanceTriShape_GroupAttachQueue.Data())
    BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size = 0;
  BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace f4m_141cc4a00

// @f4 0x141cc4bc0
// BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue   bsmultistreaminstancetrishape.cpp:261
namespace f4m_141cc4bd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);

extern const unsigned char DAT_142c4cc38[];  // NiRefObject vtable
extern unsigned char DAT_1438cc980[];        // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;           // MemoryManager init fence
extern unsigned int NiRefObject_ms_uiObjects;           // live object count
extern void* BSMultiStreamInstanceTriShape_GroupAttachQueue;                  // queue data
extern unsigned int DAT_146098d40;           // queue size
extern unsigned int BSMultiStreamInstanceTriShape_AddGroupLock;           // queue lock

// src: PDB 1.10.155
class BSMultiStreamInstanceTriShape
{
public:
    void RemoveFromGroupAttachQueue();
};

// The renderer-side group of streamed instances a queue entry carries.  src: PDB 1.10.155
struct InstanceGroup
{
    const void* __vftable;  // 0x00
    char pad08[0x38];       // 0x08
    void* pVertexStream;    // 0x40
};

// src: PDB 1.10.155
struct GroupAttachTask
{
    BSMultiStreamInstanceTriShape* pTriShape;  // 0x00
    InstanceGroup* pGroup;                     // 0x08
    void* pHandles;                            // 0x10
};

// src: CommonLibF4 (the vtable order the interface was published with)
class IRendererResourceManager
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void DecRefVertexBuffer(void* apRendererData);  // 0x148
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;

// Drops every queue entry that waits to attach a group of this shape, releasing the
// group's vertex stream and compacting the queue under its lock.  src: PDB 1.10.155
void BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue()
{
    unsigned int spinCount = 0;
    while (_InterlockedCompareExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 1, 0) != 0)
    {
        if (spinCount < 0x2710)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    unsigned int iSize = DAT_146098d40;
    for (unsigned int i = 0; i < iSize; ++i)
    {
        GroupAttachTask* pTask = &((GroupAttachTask*)BSMultiStreamInstanceTriShape_GroupAttachQueue)[i];
        if (this == pTask->pTriShape)
        {
            InstanceGroup* pGroup = pTask->pGroup;
            if (pGroup != nullptr)
            {
                IRendererResourceManager_pInstance->DecRefVertexBuffer(pGroup->pVertexStream);
                pGroup->__vftable = DAT_142c4cc38;
                _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, pGroup, false);
                iSize = DAT_146098d40;
            }

            unsigned int count = 1;
            unsigned int tail = iSize - i - 1;
            if (tail < count)
            {
                count = tail;
            }
            ((BSTArrayBase*)&DAT_146098d40)->MoveItems((GroupAttachTask*)BSMultiStreamInstanceTriShape_GroupAttachQueue, i, iSize - count, count, sizeof(GroupAttachTask));

            iSize = DAT_146098d40 - 1;
            --i;
            --DAT_146098d40;
        }
    }

    _mm_mfence();
    _InterlockedExchange((long*)&BSMultiStreamInstanceTriShape_AddGroupLock, 0);
}
}   // namespace f4m_141cc4bd0

// @f4 0x141cc4e80
// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask,BSTArrayHeapAllocator>::Add<BSMultiStreamInstanceTriShape *,BSMultiStreamInstanceTriShape::InstanceGroup *,BSTArray<unsigned int,BSTArrayHeapAll   bstarray.inl:653
namespace f4m_141cc4e90 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};



unsigned int BSTArray_Add(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = auiArg2;
	v1->u10 = auiArg3;
	}
	}
	return r0;
}
}   // namespace f4m_141cc4e90

// @f4 0x141cc5090
// BSInstanceTriShape::BSInstanceTriShape   bsinstancetrishape.h:41
namespace f4m_141cc50a0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142e30258[];
void BSTriShape_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Object* BSInstanceTriShape_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	BSTriShape_ctor(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4);
	apThis->pVtable = DAT_142e30258;
	return apThis;
}
}   // namespace f4m_141cc50a0

// @f4 0x141cc50c0
// BSInstanceTriShape::BSInstanceTriShape   bsinstancetrishape.h:43
namespace f4m_141cc50d0 {
struct DispatchObject141cc50d0 { const void* dispatch; };
extern const char DAT_142e30258[];
void BSTriShape_ctor_2(DispatchObject141cc50d0* self);

DispatchObject141cc50d0* BSInstanceTriShape_ctor_2(DispatchObject141cc50d0* self)
{
    BSTriShape_ctor_2(self);
    self->dispatch = DAT_142e30258;
    return self;
}
}   // namespace f4m_141cc50d0

// @f4 0x141cc5100
// BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup   bsmultistreaminstancetrishape.cpp:51
namespace f4m_141cc5110 {
class RendererResourceManager
{
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot0a() {}
    virtual void slot0b() {}
    virtual void slot0c() {}
    virtual void slot0d() {}
    virtual void slot0e() {}
    virtual void slot0f() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot1a() {}
    virtual void slot1b() {}
    virtual void slot1c() {}
    virtual void slot1d() {}
    virtual void slot1e() {}
    virtual void slot1f() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void* CreateVertexBuffer(unsigned int* size, void* source, unsigned int flags, void* reserved);
};

extern RendererResourceManager* IRendererResourceManager_pInstance;
extern const unsigned char DAT_142c5b038[];

void BSMultiBoundShape_ctor(void* object);

class BSMultiStreamInstanceTriShape
{
public:
    struct InstanceGroup
    {
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible,
                      unsigned int auiNumTriangles, unsigned int auiInstanceCount,
                      unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance); // src: PC_PDB_2019 0x141cc5110

        void* vtable;
        unsigned __int64 unk08;
        unsigned __int64 unk10;
        unsigned __int64 unk18;
        NiPoint3 center;
        unsigned int unk2c;
        NiPoint3 halfExtents;
        unsigned int unk3c;
        void* pVertexStream;
        unsigned int uiNumTriangles;
        unsigned int uiInstanceCount;
        bool bVisible;
        bool bHidden;
    };
};

BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends,
                                                             bool abVisible, unsigned int auiNumTriangles,
                                                             unsigned int auiInstanceCount,
                                                             unsigned short* apfInstanceData,
                                                             unsigned int auiFloatsPerInstance)
{
    BSMultiBoundShape_ctor(this);
    this->vtable = (void*)DAT_142c5b038;
    this->center = arCenter;
    this->halfExtents = arHalfExtends;
    unsigned char* bytes = (unsigned char*)this;
    bytes[0x50] = abVisible;
    this->uiNumTriangles = auiNumTriangles;
    bytes[0x51] = false;
    this->uiInstanceCount = auiInstanceCount;
    unsigned int uisize = auiInstanceCount * auiFloatsPerInstance * 2;
    this->pVertexStream = IRendererResourceManager_pInstance->CreateVertexBuffer(&uisize, apfInstanceData, 0, 0);
}
}   // namespace f4m_141cc5110

// @f4 0x141cc5450
// BSMultiStreamInstanceTriShape::InstanceGroup::~InstanceGroup   bsmultistreaminstancetrishape.cpp:78
namespace f4m_141cc5460 {
extern "C" void* IRendererResourceManager_pInstance;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" void* DAT_142c4cc38;

extern "C" void BSMultiStreamInstanceTriShape_InstanceGroup_dtor(void* self)
{
    void* obj = IRendererResourceManager_pInstance;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*);
    Func func = reinterpret_cast<Func>(vtable[0x148 / 8]);
    func(obj, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40));
    *reinterpret_cast<void**>(self) = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141cc5460

// @f4 0x141cc54c0
// BSInstanceTriShape::`scalar deleting destructor'
namespace f4m_141cc54d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSTriShape_dtor(void*, int);

void* BSInstanceTriShape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc54d0

// @f4 0x141cc5520
// BSMultiStreamInstanceTriShape::`scalar deleting destructor'
namespace f4m_141cc5530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiStreamInstanceTriShape_dtor(void*, int);

void* BSMultiStreamInstanceTriShape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSMultiStreamInstanceTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc5530

// @f4 0x141cc5580
// BSMultiStreamInstanceTriShape::InstanceGroup::`scalar deleting destructor'
namespace f4m_141cc5590 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* vf41(void*);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};


extern Object* IRendererResourceManager_pInstance;
extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSMultiStreamInstanceTriShape_InstanceGroup_scalar_deleting_destructor(Object2* apArg1, int apArg2)
{
    IRendererResourceManager_pInstance->vf41(apArg1->m40);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cc5590

// @f4 0x142af4970
// `dynamic initializer for 'BSMultiStreamInstanceTriShape::AddGroupLock''   bsmultistreaminstancetrishape.cpp:239
namespace f4m_142af4980 {
void destroy_AddGroupLock();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AddGroupLock()
{
    atexit_f(destroy_AddGroupLock);
}
}   // namespace f4m_142af4980

// @f4 0x142af4980
// `dynamic initializer for 'BSMultiStreamInstanceTriShape::GroupAttachQueue''   bsmultistreaminstancetrishape.cpp:36
namespace f4m_142af4990 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char BSMultiStreamInstanceTriShape_GroupAttachQueue[];
extern unsigned char DAT_146098d40[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_GroupAttachQueue();

void init_GroupAttachQueue()
{
    BSTArrayHeapAllocator_ctor(BSMultiStreamInstanceTriShape_GroupAttachQueue);
    BSTArrayBase_ctor(DAT_146098d40);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = BSMultiStreamInstanceTriShape_GroupAttachQueue;
        BSTArrayBase_InitialReserve(DAT_146098d40, &tmp, 0x200, 0x18);
    }
    atexit_f(destroy_GroupAttachQueue);
}
}   // namespace f4m_142af4990

// @f4 0x142af49e0
// `dynamic initializer for 'BSMultiStreamInstanceTriShape::ms_RTTI''   bsmultistreaminstancetrishape.cpp:33
namespace f4m_142af49f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiStreamInstanceTriShape_ms_RTTI;
extern TypeInfo BSInstanceTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiStreamInstanceTriShape type by name.  src: STRING "BSMultiStreamInstanceTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiStreamInstanceTriShape_ms_RTTI, "BSMultiStreamInstanceTriShape", &BSInstanceTriShape_ms_RTTI);
}
}   // namespace f4m_142af49f0

// @f4 0x142bfe550
// `dynamic atexit destructor for 'BSMultiStreamInstanceTriShape::AddGroupLock''
namespace f4m_142bfe560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_AddGroupLock()
{
}
}   // namespace f4m_142bfe560

// @f4 0x142bfe560
// `dynamic atexit destructor for 'BSMultiStreamInstanceTriShape::GroupAttachQueue''
namespace f4m_142bfe570 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSMultiStreamInstanceTriShape_GroupAttachQueue;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_GroupAttachQueue()
{
    if (BSMultiStreamInstanceTriShape_GroupAttachQueue.heap.data) {
        BSTArray_DestructItems(&BSMultiStreamInstanceTriShape_GroupAttachQueue, 0, BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size);
        BSMultiStreamInstanceTriShape_GroupAttachQueue.heap.Deallocate();
        BSMultiStreamInstanceTriShape_GroupAttachQueue.base.size = 0;
    }
    BSTArrayBase_dtor(&BSMultiStreamInstanceTriShape_GroupAttachQueue.base);
    BSTArrayHeapAllocator_dtor(&BSMultiStreamInstanceTriShape_GroupAttachQueue.heap);
}
}   // namespace f4m_142bfe570
