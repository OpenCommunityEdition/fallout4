#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141cc6610
// BSFurnitureMarkerUtils::InitSDM   bsfurnituremarker.cpp:31
namespace f4m_141cc6620 {
extern unsigned char BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[];
extern unsigned char DAT_146098d58[];
extern unsigned char DAT_146098d60[];
extern unsigned char DAT_146098d68[];
extern unsigned char DAT_146098d70[];
void BSFixedString_op_shift_left(void*, const char*);

void BSFurnitureMarkerUtils_InitSDM()
{
    BSFixedString_op_shift_left(BSFurnitureMarkerUtils_FurnitureAnimationFilterNames, "Front");
    BSFixedString_op_shift_left(DAT_146098d58, "Rear");
    BSFixedString_op_shift_left(DAT_146098d60, "Right");
    BSFixedString_op_shift_left(DAT_146098d68, "Left");
    BSFixedString_op_shift_left(DAT_146098d70, "Other");
}
}   // namespace f4m_141cc6620

// @f4 0x141cc6680
// BSFurnitureMarkerUtils::GetFurnitureAnimationFilterTypeFromString   bsfurnituremarker.cpp:42
namespace f4m_141cc6690 {
extern uint64_t BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[5];

uint32_t BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString(const uint64_t* key)
{
    uint32_t i;
    for (i = 0; i < 5; ++i)
        if (BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[i] == *key)
            break;
    uint32_t result = 0;
    if (i < 5)
        result = 1u << i;
    return result;
}
}   // namespace f4m_141cc6690

// @f4 0x141cc6740
// BSFurnitureMarker::LoadBinary   bsfurnituremarker.cpp:292
namespace f4m_141cc6750 {
uint64_t NiPoint3_LoadBinary();
class DispatchInterface141cc6750_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cc6750_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSFurnitureMarker_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    NiPoint3_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cc6750_31*>(value2)->Invoke(arg1 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    outputValue1 = 0;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cc6750_58*>(value6)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cc6750

// @f4 0x141cc67c0
// BSFurnitureMarker::SaveBinary   bsfurnituremarker.cpp:302
namespace f4m_141cc67d0 {
uint64_t NiPoint3_SaveBinary();
class DispatchInterface141cc67d0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cc67d0_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSFurnitureMarker_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    NiPoint3_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cc67d0_31*>(value2)->Invoke(arg1 + 0x18, 4);
    outputValue1 = 0;
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cc67d0_58*>(value7)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cc67d0

// @f4 0x141cc6840
// BSFurnitureMarkerNode::CreateClone   bsfurnituremarker.cpp:94
namespace f4m_141cc6850 {
class BSFurnitureMarkerNode;

BSFurnitureMarkerNode* BSFurnitureMarkerNode_CreateClone(BSFurnitureMarkerNode* self)
{
    return self;
}
}   // namespace f4m_141cc6850

// @f4 0x141cc6970
// BSFurnitureMarkerNode::LoadBinary   bsfurnituremarker.cpp:124
namespace f4m_141cc6980 {
struct Object_141cc6980 {
    float unk00;
    float unk04;
    float unk08;
    uint64_t unk10;
    float unk18;
    uint32_t unk1c;
};

struct Reader_141cc6980 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t unk28(void* buffer, uint32_t size) = 0;
    uint64_t position;
};

struct Stream_141cc6980 {
    uint8_t unk00[0x398];
    Reader_141cc6980* reader;
};

struct ExtraData_141cc6980 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_141cc6980* entries;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void NiExtraData_LoadBinary(void* object, void* stream);
void BSTArray_SetSize(Object_141cc6980** entries, uint32_t count);
void NiPoint3_LoadBinary(Object_141cc6980* entry, Stream_141cc6980* stream);

void BSFurnitureMarkerNode_LoadBinary(ExtraData_141cc6980* self, Stream_141cc6980* stream)
{
    NiExtraData_LoadBinary(self, stream);

    Reader_141cc6980* reader = stream->reader;
    uint32_t count;
    reader->position += reader->unk28(&count, 4);

    if (count == 0)
        return;

    BSTArray_SetSize(&self->entries, count);

    Object_141cc6980 item;
    item.unk1c = -1;
    item.unk00 = NiPoint3_ZERO;
    item.unk04 = DAT_145c08da4;
    item.unk08 = DAT_145c08da8;
    item.unk10 = 0;
    item.unk18 = 0.0f;

    uint32_t index = 0;
    while (index < count) {
        NiPoint3_LoadBinary(&item, stream);

        reader = stream->reader;
        reader->position += reader->unk28(&item.unk18, 4);

        uint32_t skipped = 0;
        reader = stream->reader;
        reader->position += reader->unk28(&skipped, 4);

        Object_141cc6980* dest = &self->entries[index];
        dest->unk00 = item.unk00;
        dest->unk04 = item.unk04;
        dest->unk08 = item.unk08;
        dest->unk18 = item.unk18;
        dest->unk10 = item.unk10;
        dest->unk1c = item.unk1c;

        ++index;
    }
}
}   // namespace f4m_141cc6980

// @f4 0x141cc6ae0
// BSFurnitureMarkerNode::LinkObject   bsfurnituremarker.cpp:150
namespace f4m_141cc6af0 {
void NiExtraData_LinkObject();

void BSFurnitureMarkerNode_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cc6af0

// @f4 0x141cc6af0
// BSFurnitureMarkerNode::RegisterStreamables   bsfurnituremarker.cpp:163
namespace f4m_141cc6b00 {
void NiExtraData_RegisterStreamables();

void BSFurnitureMarkerNode_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141cc6b00

// @f4 0x141cc6b00
// BSFurnitureMarkerNode::SaveBinary   bsfurnituremarker.cpp:172
namespace f4m_141cc6b10 {
class StreamWriter_141cc6b10 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t unk08;
};

// src: RTTI
class NiStream {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    StreamWriter_141cc6b10* writer;
};

struct Marker_141cc6b10 {
    uint64_t unk00, unk08, unk10;
    uint32_t value18;
    uint32_t unk1c;
};

void NiPoint3_SaveBinary(Marker_141cc6b10* marker, NiStream* stream);

// src: RTTI
class NiExtraData {
public:
    uint64_t unk00, unk08, unk10;

    void SaveBinary(NiStream& stream);
};

static inline void WriteBytes(NiStream* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141cc6b10* writer = stream->writer;
    writer->unk08 += writer->Write(buffer, size);
}

static inline void WriteValue(NiStream* stream, uint32_t value)
{
    WriteBytes(stream, &value, 4);
}

// src: RTTI
class BSFurnitureMarkerNode : public NiExtraData {
public:
    Marker_141cc6b10* markers;
    uint64_t unk20;
    uint32_t markerCount;

    void BSFurnitureMarkerNode_SaveBinary(NiStream* stream);
};

void BSFurnitureMarkerNode::BSFurnitureMarkerNode_SaveBinary(NiStream* stream)
{
    SaveBinary(*stream);
    uint32_t count = markerCount;
    WriteBytes(stream, &count, 4);
    for (uint32_t i = 0; i < count; i++) {
        Marker_141cc6b10* marker = &markers[i];
        NiPoint3_SaveBinary(marker, stream);
        WriteBytes(stream, &marker->value18, 4);
        WriteValue(stream, 0);
    }
}
}   // namespace f4m_141cc6b10

// @f4 0x141cc6bd0
// BSFurnitureMarkerNode::IsEqual   bsfurnituremarker.cpp:192
namespace f4m_141cc6be0 {
void NiExtraData_IsEqual();

void BSFurnitureMarkerNode_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}
}   // namespace f4m_141cc6be0

// @f4 0x141cc6cf0
// BSFurnitureMarkerNode::FindBSFurnitureMarkerNode   bsfurnituremarker.cpp:252
namespace f4m_141cc6d00 {
// src: PC_PDB_2019 0x141cc6d00 (BSFurnitureMarkerNode::FindBSFurnitureMarkerNode)
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSFurnitureMarkerNode_ms_RTTI;
extern NiFixedName BSFurnitureMarkerNode_TagS;

struct ListOwner
{
    virtual void*      Unknown0();
    virtual void*      Unknown1() throw();
    virtual RTTIEntry* GetList();
};

ListOwner* NiObjectNET_GetExtraData(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(ListOwner* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &BSFurnitureMarkerNode_ms_RTTI)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline ListOwner* DynamicCast(ListOwner* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

ListOwner* BSFurnitureMarkerNode_FindBSFurnitureMarkerNode(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(NiObjectNET_GetExtraData(object, &BSFurnitureMarkerNode_TagS));

    return result;
}
}   // namespace f4m_141cc6d00

// @f4 0x141cc6d70
// AllocateSufficient<BSFurnitureMarker,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_141cc6d80 {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Arr { BSTArrayHeapAllocator allocator; BSTArrayBase base; };

void AllocateSufficient_f(Arr* self, uint32_t count) {
    uint32_t need = self->base.size + count;
    uint32_t cap = self->allocator.capacity;
    if (need <= cap) return;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    BSTArrayBase_SetAllocSize(&self->base, functor, cap, need, 0x20);
}
}   // namespace f4m_141cc6d80

// @f4 0x141cc6db0
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::ConstructItems<BSFurnitureMarker const &>   bstarray.inl:1352
namespace f4m_141cc6dc0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
class BGSKeyword;
class BSFurnitureMarker {
public:
    NiPoint3 position;
    BGSKeyword* actorMustHaveKeyword;
    float heading;
    unsigned allowedAnimations;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141cc6dc0
void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructItems<const BSFurnitureMarker&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFurnitureMarker& aP0)
{
    BSFurnitureMarker* next = static_cast<BSFurnitureMarker*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFurnitureMarker(aP0);
}
}   // namespace f4m_141cc6dc0

// @f4 0x141cc7030
// BSFurnitureMarkerNode::`scalar deleting destructor'
namespace f4m_141cc7040 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_141cc7040 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_141cc7040() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// Stand-in for the base class of BSFurnitureMarkerNode; its destructor is NiExtraData_dtor.
class NodeBase_FUN_141b96670
{
public:
    virtual ~NodeBase_FUN_141b96670() throw();

    char pad08[0x18 - 0x8];
};

// src: RTTI (class name)
class BSFurnitureMarkerNode : public NodeBase_FUN_141b96670
{
public:
    virtual ~BSFurnitureMarkerNode() throw() {}
    void* BSFurnitureMarkerNode_scalar_deleting_destructor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    BSTArray_141cc7040<void*> markers;   // 0x18
};

void* BSFurnitureMarkerNode::BSFurnitureMarkerNode_scalar_deleting_destructor(uint32_t flags)
{
    this->BSFurnitureMarkerNode::~BSFurnitureMarkerNode();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141cc7040

// @f4 0x141cc70d0
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141cc70e0 {
// BSFurnitureMarker
struct BSFurnitureMarker {
    BSFurnitureMarker(const BSFurnitureMarker& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
        value5 = other.value5;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint64_t value3;
    uint32_t value4;
    uint32_t value5;
};

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSFurnitureMarker& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSFurnitureMarkerArray::Add(const BSFurnitureMarker& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSFurnitureMarker));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSFurnitureMarker*>(data)[index]) BSFurnitureMarker(item);
    }
    return index;
}
}   // namespace f4m_141cc70e0

// @f4 0x141cc7150
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141cc7160 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_141cc7160

// @f4 0x141cc7190
// BSFurnitureMarkerNode::GetRTTI   bsfurnituremarker.h:143
namespace f4m_141cc71a0 {
struct NiRTTI;
extern const NiRTTI BSFurnitureMarkerNode_ms_RTTI;

class BSFurnitureMarkerNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFurnitureMarkerNode::GetRTTI() const
{
    return &BSFurnitureMarkerNode_ms_RTTI;
}
}   // namespace f4m_141cc71a0

// @f4 0x141cc71a0
// BSFurnitureMarkerNode::GetTag   bsfurnituremarker.h:165
namespace f4m_141cc71b0 {
extern char BSFurnitureMarkerNode_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSFurnitureMarkerNode_GetTag() const;
};

const void* BGSProcedureRangeExecState::BSFurnitureMarkerNode_GetTag() const
{
    return &BSFurnitureMarkerNode_TagS;
}
}   // namespace f4m_141cc71b0

// @f4 0x141cc71b0
// BSFurnitureMarkerNode::KeepForExport   bsfurnituremarker.h:168
namespace f4m_141cc71c0 {
class BSFurnitureMarkerNode;

bool BSFurnitureMarkerNode_KeepForExport(const BSFurnitureMarkerNode*)
{
    return true;
}
}   // namespace f4m_141cc71c0

// @f4 0x141cc71c0
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141cc71d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141cc71d0

// @f4 0x141cc71d0
// BSFurnitureMarkerNode::QNumMarkers   bsfurnituremarker.h:153
namespace f4m_141cc71e0 {
struct Object_141cc71e0
{
    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t BSFurnitureMarkerNode_QNumMarkers(const Object_141cc71e0* object)
{
    return object->value;
}
}   // namespace f4m_141cc71e0

// @f4 0x141cc71e0
// BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141cc71f0 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_141cc71f0

// @f4 0x142af4a00
// `dynamic initializer for 'BSFurnitureMarkerNode::TagS''   bsfurnituremarker.cpp:72
namespace f4m_142af4a10 {
class BSFixedString;

extern BSFixedString BSFurnitureMarkerNode_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeFRNFixedString()
{
    BSFixedString_ctor(&BSFurnitureMarkerNode_TagS, "FRN");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4a10

// @f4 0x142af4a30
// `dynamic initializer for 'BSFurnitureMarkerNode::ms_RTTI''   bsfurnituremarker.cpp:70
namespace f4m_142af4a40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFurnitureMarkerNode_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFurnitureMarkerNode type by name.  src: STRING "BSFurnitureMarkerNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSFurnitureMarkerNode_ms_RTTI, "BSFurnitureMarkerNode", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af4a40

// @f4 0x142af4a50
// BSFurnitureMarkerUtils::`dynamic initializer for 'FurnitureAnimationFilterNames''   bsfurnituremarker.cpp:28
namespace f4m_142af4a60 {
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" void BSFurnitureMarkerUtils_destroy_FurnitureAnimationFilterNames();
extern "C" void atexit_f(void* fn);
extern "C" uint8_t BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[];

extern "C" void BSFurnitureMarkerUtils_init_FurnitureAnimationFilterNames()
{
    uint8_t* p = BSFurnitureMarkerUtils_FurnitureAnimationFilterNames;
    int32_t count = 4;
    do {
        BSFixedString_ctor_2(p);
        p += 8;
        --count;
    } while (count >= 0);
    atexit_f(reinterpret_cast<void*>(&BSFurnitureMarkerUtils_destroy_FurnitureAnimationFilterNames));
}
}   // namespace f4m_142af4a60

// @f4 0x142bfe5c0
// `dynamic atexit destructor for 'BSFurnitureMarkerNode::TagS''
namespace f4m_142bfe5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFurnitureMarkerNode_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSFurnitureMarkerNode_TagS); }
}   // namespace f4m_142bfe5d0

// @f4 0x142bfe5d0
// BSFurnitureMarkerUtils::`dynamic atexit destructor for 'FurnitureAnimationFilterNames''
namespace f4m_142bfe5e0 {
// src: reasoned name. An engine string handle (8 bytes).
struct StringHandle_142bfe5e0 {
    void* data;
};
extern StringHandle_142bfe5e0 BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[5];
void BSFixedString_dtor(StringHandle_142bfe5e0* string);  // releases a string

// Destroys the 5 strings of the global array at 0x146098d50 at exit, last first.
void BSFurnitureMarkerUtils_destroy_FurnitureAnimationFilterNames()
{
    StringHandle_142bfe5e0* string = BSFurnitureMarkerUtils_FurnitureAnimationFilterNames + 5;
    int count = 4;
    do {
        --string;
        BSFixedString_dtor(string);
    } while (--count >= 0);
}
}   // namespace f4m_142bfe5e0
