#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stddef.h>
#include <intrin.h>

// @f4 0x141c1a830
// BSMultiTargetTreadTransfController::CreateClone   bsmultitargettreadtransfcontroller.cpp:124
namespace f4m_141c1a840 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiObjectCopyInfo;

class NiTimeController_FUN_141c1b820 {
public:
    NiTimeController_FUN_141c1b820() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class BSMultiTargetTreadTransfController : public NiTimeController_FUN_141c1b820 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    BSMultiTargetTreadTransfController() : targets(0), targetCount(0), transforms(0), transformCount(0) {}
    virtual ~BSMultiTargetTreadTransfController() {}
    void* targets;
    uint16_t targetCount;
    void* transforms;
    uint16_t transformCount;
};

void NiInterpController_CopyMembers(BSMultiTargetTreadTransfController* source, BSMultiTargetTreadTransfController* clone, NiObjectCopyInfo* info);

BSMultiTargetTreadTransfController* BSMultiTargetTreadTransfController_CreateClone(BSMultiTargetTreadTransfController* source, NiObjectCopyInfo* info)
{
    ContextSave context(0x74);
    BSMultiTargetTreadTransfController* clone = new BSMultiTargetTreadTransfController();
    NiInterpController_CopyMembers(source, clone, info);
    context.Restore();
    return clone;
}
}   // namespace f4m_141c1a840

// @f4 0x141c1a9d0
// BSMultiTargetTreadTransfController::~BSMultiTargetTreadTransfController   bsmultitargettreadtransfcontroller.cpp:47
namespace f4m_141c1a9e0 {
extern "C" {
extern const unsigned char DAT_142e1c9e8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
void MemoryManager_Deallocate(void* buffer, void* block, bool zero);
void MemoryManager_UpdateInitState(void* buffer, unsigned* state);
void NiFree_f(void* block);
void NiTimeController_dtor(void* controller);
}

struct AllocHeader
{
    unsigned refCount;
    unsigned reserved;
};

struct BSBlendTreadTransfInterpolator
{
    virtual void Release(int mode) = 0;  // src: PDB 1.10.155
};

struct Controller
{
    unsigned char pad0[0x48];
    BSBlendTreadTransfInterpolator* BlendInterpsA;  // src: PDB 1.10.155
    unsigned short usNumInterps;                    // src: PDB 1.10.155
    unsigned char pad1[6];
    void** pLinksA;                                 // src: PDB 1.10.155
    unsigned short usNumLinks;                      // src: PDB 1.10.155
};

// BSMultiTargetTreadTransfController::~BSMultiTargetTreadTransfController  // src: PC_PDB_2019 0x141c1a9e0
void BSMultiTargetTreadTransfController_dtor(Controller* controller)
{
    *(void**)controller = (void*)DAT_142e1c9e8;

    BSBlendTreadTransfInterpolator* blend = controller->BlendInterpsA;
    if (blend)
    {
        if (((AllocHeader*)blend)[-1].refCount != 0)
        {
            blend->Release(3);
        }
        else
        {
            AllocHeader* header = &((AllocHeader*)blend)[-1];
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, header, false);
        }
    }

    for (unsigned short i = 0; i < controller->usNumLinks; ++i)
    {
        void* link = controller->pLinksA[i];
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, link, false);
    }
    NiFree_f(controller->pLinksA);

    NiTimeController_dtor(controller);
}
}   // namespace f4m_141c1a9e0

// @f4 0x141c1aab0
// BSMultiTargetTreadTransfController::GetBlendInterpolator   bsmultitargettreadtransfcontroller.cpp:403
namespace f4m_141c1aac0 {
struct EntryTable_141c1aac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* entries;
};

struct Entry_141c1aac0
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry_141c1aac0* BSMultiTargetTreadTransfController_GetBlendInterpolator(const EntryTable_141c1aac0* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry_141c1aac0*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace f4m_141c1aac0

// @f4 0x141c1aad0
// BSMultiTargetTreadTransfController::GetInterpolatorTarget   bsmultitargettreadtransfcontroller.cpp:414
namespace f4m_141c1aae0 {
uint64_t BSMultiTargetTreadTransfController_GetInterpolatorTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return value3;
}
}   // namespace f4m_141c1aae0

// @f4 0x141c1aaf0
// BSMultiTargetTreadTransfController::SetInterpolatorTarget   bsmultitargettreadtransfcontroller.cpp:425
namespace f4m_141c1ab00 {
struct Entry
{
    uint16_t unknown000;
    uint8_t unknown002[6];
    void* unknown008;
    void* unknown010;
};

struct Source
{
    uint8_t unknown000[0x108];
    uint64_t unknown108;
};

struct Object
{
    uint8_t unknown000[0x58];
    Entry** unknown058;
};

void BSMultiTargetTreadTransfController_SetInterpolatorTarget(Object* object, uint16_t index, Source* source, uint16_t value, void* context)
{
    object->unknown058[index]->unknown008 = source;
    object->unknown058[index]->unknown010 = context;
    object->unknown058[index]->unknown000 = value;
    if (source != nullptr)
    {
        source->unknown108 |= 0x80;
    }
}
}   // namespace f4m_141c1ab00

// @f4 0x141c1ab40
// BSMultiTargetTreadTransfController::SetInterpolatorTarget   bsmultitargettreadtransfcontroller.cpp:441
namespace f4m_141c1ab50 {
void BSMultiTargetTreadTransfController_SetInterpolatorTarget_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = arg3;
    if (arg3 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg3 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg3 + 0x108) | 0x80);
    return;
}
}   // namespace f4m_141c1ab50

// @f4 0x141c1abb0
// BSMultiTargetTreadTransfController::AddInterpolatorTarget   bsmultitargettreadtransfcontroller.cpp:475
namespace f4m_141c1abc0 {
extern uint16_t NiInterpController_INVALID_INDEX;

struct Target_141c1abc0
{
    uint8_t pad[0x108];
    uint64_t flags;
};

struct Slot_141c1abc0
{
    uint16_t id;
    uint16_t pad02[3];
    Target_141c1abc0* target;
    uint64_t value;
};

struct Pool_141c1abc0
{
    uint8_t pad[0x58];
    Slot_141c1abc0** slots;
    uint16_t count;

    uint16_t BSMultiTargetTreadTransfController_AddInterpolatorTarget(Target_141c1abc0* target, uint16_t id, uint64_t value);
};

uint16_t Pool_141c1abc0::BSMultiTargetTreadTransfController_AddInterpolatorTarget(Target_141c1abc0* target, uint16_t id, uint64_t value)
{
    uint16_t i = 0;
    while ((int)i < (int)count)
    {
        if (!slots[i]->target)
        {
            slots[i]->value = value;
            slots[i]->id = id;
            slots[i]->target = target;
            target->flags |= 0x80;
            return i;
        }
        ++i;
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace f4m_141c1abc0

// @f4 0x141c1ac60
// BSMultiTargetTreadTransfController::Update   bsmultitargettreadtransfcontroller.cpp:170
namespace f4m_141c1ac70 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float v) const { return NiPoint3(x * v, y * v, z * v); }
  NiPoint3 &operator*=(float s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct NiMatrix3;
struct NiQuaternion {
  void NiQuaternion_ToRotation(NiMatrix3 &result) const;
  float w, x, y, z;
  void NiQuaternion_Slerp(float weight, const NiQuaternion &from,
                     const NiQuaternion &to);
};
struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiAVObject {
  char sceneGraphData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  char worldState[0x98];
  unsigned __int64 flags;
  bool selective() const { return (flags & 2) != 0; }
};
struct NiQuatTransform {
  NiPoint3 translate;
  NiQuaternion rotate;
  float scale;
  NiQuatTransform()
      : translate(NiQuatTransform_INVALID_TRANSLATE), rotate(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}
};
struct BSBlendTreadTransfInterpolator;
struct BlendMethods {
  void *interpolationMethods[40];
  bool (*update)(BSBlendTreadTransfInterpolator *, float, NiAVObject *,
                 NiQuatTransform *);
};
struct BSBlendTreadTransfInterpolator {
  BlendMethods *methods;
  char blendState[0x40];
  float weight, blendTime;
};

struct TreadBinding {
  unsigned short interpolatorIndex;
  NiAVObject *target;
  NiQuatTransform *endpoints;
};
struct BSMultiTargetTreadTransfController {
  char objectState[0x10];
  unsigned short flags;
  char controllerState[0x36];
  BSBlendTreadTransfInterpolator *interpolators;
  unsigned short interpolatorCount;
  TreadBinding **bindings;
  unsigned short bindingCount;
  bool active() const { return ((flags >> 3) & 1) != 0; }
  void BSMultiTargetTreadTransfController_Update(const float &time);
};
void BSMultiTargetTreadTransfController::BSMultiTargetTreadTransfController_Update(const float &time) {
  if (!active())
    return;
  NiQuatTransform value;
  for (int i = 0; i < interpolatorCount; ++i) {
    if (!interpolators[i].methods->update(&interpolators[i], time, 0, &value))
      continue;
    float t = interpolators[i].weight;
    for (unsigned short j = 0; j < bindingCount; ++j) {
      TreadBinding &binding = *bindings[j];
      if (i != binding.interpolatorIndex || !binding.target ||
          !binding.target->selective())
        continue;
      const NiQuatTransform *ends = binding.endpoints;
      const NiPoint3 &start = ends[0].translate;
      const NiPoint3 &finish = ends[1].translate;
      const NiQuaternion first = binding.endpoints[0].rotate;
      const NiQuaternion second = binding.endpoints[1].rotate;
      float u = 1.0f - t;
      NiPoint3 position = start;
      position *= u;
      position += finish * t;
      NiQuaternion rotation;
      rotation.NiQuaternion_Slerp(u, second, first);
      bindings[j]->target->translate = position;
      rotation.NiQuaternion_ToRotation(bindings[j]->target->rotate);
    }
  }
}
}   // namespace f4m_141c1ac70

// @f4 0x141c1af30
// BSMultiTargetTreadTransfController::GetInterpolatorID   bsmultitargettreadtransfcontroller.cpp:238
namespace f4m_141c1af40 {
uint64_t BSFixedString_QString(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSMultiTargetTreadTransfController_GetInterpolatorID(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg2))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return BSFixedString_QString((value3 + 16), arg2, arg3, arg4);
}
}   // namespace f4m_141c1af40

// @f4 0x141c1af50
// BSMultiTargetTreadTransfController::GetInterpolatorIndex   bsmultitargettreadtransfcontroller.cpp:249
namespace f4m_141c1af60 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct NamedObject
{
    void* vtable;
    uint32_t references;
    FixedString name;
};

struct ObjectSlot
{
    void* slotOwner;
    NamedObject* object;
};

extern uint16_t NiInterpController_INVALID_INDEX;
const char* BSFixedString_QString(const FixedString* name);

struct NamedObjectTable
{
    struct SlotArray
    {
        ObjectSlot** entries;
        uint16_t count;
    };

    const SlotArray& Slots() const
    {
        return *reinterpret_cast<const SlotArray*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    uint16_t BSMultiTargetTreadTransfController_GetInterpolatorIndex(const char* name) const;
};

uint16_t NamedObjectTable::BSMultiTargetTreadTransfController_GetInterpolatorIndex(const char* name) const
{
    if (!name)
    {
        return NiInterpController_INVALID_INDEX;
    }

    for (uint16_t index = 0; index < Slots().count; ++index)
    {
        const NamedObject* object = Slots().entries[index]->object;
        if (object && strcmp(BSFixedString_QString(&object->name), name) == 0)
        {
            return index;
        }
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace f4m_141c1af60

// @f4 0x141c1b010
// BSMultiTargetTreadTransfController::GetInterpolatorIndexFx   bsmultitargettreadtransfcontroller.cpp:273
namespace f4m_141c1b020 {
struct Target_141c1b020
{
	char pad00[0x10];
	uint64_t key;              // 0x10
};

struct Entry_141c1b020
{
	char pad00[8];
	Target_141c1b020* target;  // 0x08
};

struct Controller_141c1b020
{
	char pad00[0x50];
	uint16_t count;            // 0x50
	char pad52[6];
	Entry_141c1b020** entries; // 0x58

	uint16_t BSMultiTargetTreadTransfController_GetInterpolatorIndexFx(const uint64_t* key);
};

extern uint16_t NiInterpController_INVALID_INDEX;   // invalid index

uint16_t Controller_141c1b020::BSMultiTargetTreadTransfController_GetInterpolatorIndexFx(const uint64_t* key)
{
	for (uint16_t i = 0; (int)i < (int)count; ++i)
	{
		Target_141c1b020* t = entries[i]->target;
		if (t && t->key == *key)
			return i;
	}
	return NiInterpController_INVALID_INDEX;
}
}   // namespace f4m_141c1b020

// @f4 0x141c1b070
// BSMultiTargetTreadTransfController::GetInterpolator   bsmultitargettreadtransfcontroller.cpp:291
namespace f4m_141c1b080 {
struct EntryTable_141c1b080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* entries;
};

struct Entry_141c1b080
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry_141c1b080* BSMultiTargetTreadTransfController_GetInterpolator(const EntryTable_141c1b080* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry_141c1b080*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace f4m_141c1b080

// @f4 0x141c1b0a0
// BSMultiTargetTreadTransfController::GuaranteeTimeRange   bsmultitargettreadtransfcontroller.cpp:319
namespace f4m_141c1b0b0 {
// src: reasoned. One interpolator held inline by the controller (80 bytes); vtable slot 53 updates it with the time
// and weight the controller was given.
class TreadInterpolator {
public:
    virtual ~TreadInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Update(float time, float weight);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

// src: RTTI (.?AVBSMultiTargetTreadTransfController@@); fields from this function
class BSMultiTargetTreadTransfController {
public:
    virtual ~BSMultiTargetTreadTransfController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    TreadInterpolator* interpolators;  // 48
    uint16_t interpolatorCount;  // 50
};

// src: RTTI (slot 61 of BSMultiTargetTreadTransfController's vtable) and a reasoned name. Passes the update on to every interpolator it holds.
void UpdateInterpolators(BSMultiTargetTreadTransfController* controller, float time, float weight)
{
    for (uint16_t i = 0; i < controller->interpolatorCount; ++i) {
        controller->interpolators[i].Update(time, weight);
    }
}
}   // namespace f4m_141c1b0b0

// @f4 0x141c1b120
// BSMultiTargetTreadTransfController::CreateBlendInterpolator   bsmultitargettreadtransfcontroller.cpp:334
namespace f4m_141c1b130 {
struct EntryTable_141c1b130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* entries;
};

struct Entry_141c1b130
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry_141c1b130* BSMultiTargetTreadTransfController_CreateBlendInterpolator(const EntryTable_141c1b130* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (Entry_141c1b130*)((uint8_t*)table->entries + scaled * 16);
}
}   // namespace f4m_141c1b130

// @f4 0x141c1b420
// BSMultiTargetTreadTransfController::InterpolatorIsCorrectType   bsmultitargettreadtransfcontroller.cpp:309
namespace f4m_141c1b430 {
// BSMultiTargetTreadTransfController_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c1b430 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object_141c1b430 {
    uint64_t unk00;  // 00

    void BSMultiTargetTreadTransfController_InterpolatorIsCorrectType(Inner_141c1b430* a_object);
};

void Object_141c1b430::BSMultiTargetTreadTransfController_InterpolatorIsCorrectType(Inner_141c1b430* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c1b430

// @f4 0x141c1b450
// BSMultiTargetTreadTransfController::LinkAVObj::LinkAVObj   bsmultitargettreadtransfcontroller.h:88
namespace f4m_141c1b460 {
struct Object
{
	unsigned short u0;
	char pad02[0x6];
	unsigned __int64 u8;
	unsigned __int64 u10;
};


Object* BSMultiTargetTreadTransfController_LinkAVObj_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_141c1b460

// @f4 0x141c1b470
// BSBlendTreadTransfInterpolator::`vector deleting destructor'
namespace f4m_141c1b480 {
typedef uint64_t code_t(...);


extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSBlendTreadTransfInterpolator_dtor(uint64_t *a1);
void BSBlendTreadTransfInterpolator_dtor(void);

void * BSBlendTreadTransfInterpolator_vector_deleting_destructor(void *a1,uint32_t a2)
{
  int i1;
  void *pv2;
  
  if ((a2 & 2) != 0) {
    i1 = *(int *)((int64_t)a1 + -8);
    pv2 = (void *)((int64_t)i1 * 0x50 + (int64_t)a1);
    while (i1 = i1 + -1, i1 >= 0) {
      pv2 = (void *)((int64_t)pv2 + -0x50);
      BSBlendTreadTransfInterpolator_dtor((uint64_t *)(pv2));
    }
    if ((a2 & 1) != 0) {
      if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
      }
      MemoryManager_Deallocate(&DAT_1438cc980,(void *)((int64_t)a1 + -8),0);
    }
    return (void *)((int64_t)a1 + -8);
  }
  BSBlendTreadTransfInterpolator_dtor();
  if ((a2 & 1) != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980,a1,0);
  }
  return a1;
}
}   // namespace f4m_141c1b480

// @f4 0x142af0840
// `dynamic initializer for 'BSMultiTargetTreadTransfController::ms_RTTI''   bsmultitargettreadtransfcontroller.cpp:26
namespace f4m_142af0850 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiTargetTreadTransfController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiTargetTreadTransfController type by name.  src: STRING "BSMultiTargetTreadTransfController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiTargetTreadTransfController_ms_RTTI, "BSMultiTargetTreadTransfController", &NiInterpController_ms_RTTI);
}
}   // namespace f4m_142af0850
