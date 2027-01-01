#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x1424cac50
// BSPathingNode::BSPathingNode   bspathingnode.cpp:33
namespace f4m_1424cac60 {
extern void BSPathingLocation_ctor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1424cac60 {
public:
    char pad1[0x2B];        // Q4 debt (0x00-0x2A)
    uint8_t f2b;            // +0x2b
    char pad2[4];           // Q4 debt (0x2c-0x2f)
    uint64_t f30;           // +0x30

    Cls1424cac60* BSPathingNode_ctor();
};

Cls1424cac60* Cls1424cac60::BSPathingNode_ctor()
{
    BSPathingLocation_ctor(this);
    f30 = 0;
    f2b = 0;
    return this;
}
}   // namespace f4m_1424cac60

// @f4 0x1424cac80
// BSPathingNode::BSPathingNode   bspathingnode.cpp:43
namespace f4m_1424cac90 {
extern "C" void BSPathingLocation_ctor_2(void* self, void* other);

struct RefCounted_1424cac90 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

struct Obj_1424cac90 {
    uint8_t unk00[0x30];
    RefCounted_1424cac90* ptr30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Obj_1424cac90* BSPathingNode_ctor_2(Obj_1424cac90* self, Obj_1424cac90* other)
{
    BSPathingLocation_ctor_2(self, other);
    self->ptr30 = other->ptr30;
    if (other->ptr30 != nullptr) {
        _InterlockedIncrement(&other->ptr30->refCount);
    }
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    self->unk40 = other->unk40;
    return self;
}
}   // namespace f4m_1424cac90

// @f4 0x1424cacd0
// BSPathingNode::BSPathingNode   bspathingnode.cpp:53
namespace f4m_1424cace0 {
extern "C" void BSPathingLocation_ctor_2(void* self);

struct Sub_1424cace0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Cls_1424cace0 {
    uint8_t unk00[0x2B];
    uint8_t unk2b;
    uint8_t unk2c[0x04];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Cls_1424cace0* BSPathingNode_ctor_3(Cls_1424cace0* self, void* a2, Sub_1424cace0* src)
{
    BSPathingLocation_ctor_2(self);
    uint32_t v0 = src->unk00;
    self->unk30 = nullptr;
    self->unk38 = v0;
    uint32_t v1 = src->unk04;
    self->unk3c = v1;
    uint32_t v2 = src->unk08;
    self->unk40 = v2;
    self->unk2b = 0;
    return self;
}
}   // namespace f4m_1424cace0

// @f4 0x1424cad20
// BSPathingNode::BSPathingNode   bspathingnode.cpp:66
namespace f4m_1424cad30 {
struct Object_1424cad30 {
    uint8_t field00[0x30];
};

struct Object2_1424cad30 {
    virtual void unk00();
    virtual void unk08();
    uint32_t refCount;
};

struct RefCountedPtr_1424cad30 {
    Object2_1424cad30* object;
};

struct Message_1424cad30 {
    uint8_t field00[0x2b];
    uint8_t unk2b;
    uint8_t unk2c[4];
    RefCountedPtr_1424cad30 door;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

struct Vec3_1424cad30 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

void BSPathingLocation_ctor_2(Object_1424cad30* self, const Object_1424cad30* other);
void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
Object2_1424cad30* MovementMessageActivateDoor_ctor(Object2_1424cad30* self, const RefCountedPtr_1424cad30* source);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

Message_1424cad30* BSPathingNode_ctor_4(Message_1424cad30* self, const Object_1424cad30* location, const RefCountedPtr_1424cad30* door, const Vec3_1424cad30* position)
{
    BSPathingLocation_ctor_2(reinterpret_cast<Object_1424cad30*>(self), location);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* owner = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    Object2_1424cad30* created = owner ? MovementMessageActivateDoor_ctor(reinterpret_cast<Object2_1424cad30*>(owner), door) : 0;

    self->door.object = created;
    if (created)
        _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));

    self->unk38 = position->x;
    self->unk3c = position->y;
    self->unk40 = position->z;

    uint8_t* flagSlot = &self->unk2b;
    *flagSlot = 0;

    return self;
}
}   // namespace f4m_1424cad30

// @f4 0x1424cadc0
// BSPathingNode::BSPathingNode   bspathingnode.cpp:79
namespace f4m_1424cadd0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct ObjectPointer
{
    NiRefObject* object;
};

struct RecordBase
{
    uint32_t unk00;          // 00
    uint32_t unk04;          // 04
    uint32_t unk08;          // 08
    uint64_t unk10;          // 10
    uint64_t unk18;          // 18
    ObjectPointer unk20;     // 20
    uint16_t unk28;          // 28
    uint8_t unk2A;           // 2A
    uint8_t unk2B;           // 2B
};

// Copy constructor of the base record.
RecordBase* BSPathingLocation_ctor_2(RecordBase* self, const RecordBase& other);

struct PlacedRecord : RecordBase
{
    ObjectPointer object;  // 30
    NiPoint3 position;     // 38

    PlacedRecord* BSPathingNode_ctor_5(const RecordBase& base, const ObjectPointer& source, const NiPoint3& point);
};

// Builds the record from a base record, a counted object reference and a position.
PlacedRecord* PlacedRecord::BSPathingNode_ctor_5(const RecordBase& base, const ObjectPointer& source, const NiPoint3& point)
{
    BSPathingLocation_ctor_2(this, base);
    object.object = source.object;
    if (source.object)
        _InterlockedIncrement(&source.object->refCount);
    position.x = point.x;
    position.y = point.y;
    position.z = point.z;
    unk2B = 0;
    return this;
}
}   // namespace f4m_1424cadd0

// @f4 0x1424cae60
// BSPathingNode::Read   bspathingnode.cpp:93
namespace f4m_1424cae70 {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* data);
};

struct NiPoint3
{
    float x; // +0x38
    float y; // +0x3c
    float z; // +0x40

    void Read(BSPathingStreamRead& arStream)
    {
        arStream.Read(&x);
        arStream.Read(&y);
        arStream.Read(&z);
    }
};

struct BSPathingNode
{
    char pad0[0x30];
    void* spActionAtNode; // +0x30
    NiPoint3 Tangent; // +0x38

    void Read(BSPathingStreamRead& arStream);
};

void BSPathingLocation_Read(BSPathingNode* self, BSPathingStreamRead& arStream);
void BSTPathingFactoryManager_Read(BSPathingStreamRead& arStream, void*& spActionAtNode);

void BSPathingNode::Read(BSPathingStreamRead& arStream)
{
    BSPathingLocation_Read(this, arStream);
    Tangent.Read(arStream);
    return BSTPathingFactoryManager_Read(arStream, spActionAtNode);
}
}   // namespace f4m_1424cae70

// @f4 0x1424caed0
// BSPathingNode::Write   bspathingnode.cpp:107
namespace f4m_1424caee0 {
class SaveStream {
public:
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteUInt32(uint32_t value);
};

class SavedChild {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual uint32_t GetSaveType();
    virtual void Save(SaveStream* stream);
};

struct SavedVector {
    void BSPathingNode_Write(SaveStream* stream);

    uint8_t unk00[0x30];
    SavedChild* child;
    float x;
    float y;
    float z;
};

void BSPathingLocation_Write(SavedVector* object, SaveStream* stream);

// Saves the base part, the three components, then the child's type and data (type 0 when there is none).
void SavedVector::BSPathingNode_Write(SaveStream* stream) {
    BSPathingLocation_Write(this, stream);
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    if (child) {
        uint32_t type = child->GetSaveType();
        stream->WriteUInt32(type);
        child->Save(stream);
    } else {
        stream->WriteUInt32(0);
    }
}
}   // namespace f4m_1424caee0

// @f4 0x1424caf60
// BSPathingNode::Copy   bspathingnode.cpp:122
namespace f4m_1424caf70 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct MovementMessage
{
    virtual ~MovementMessage();
    volatile long uiRefCount;       // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
    }
    T* pPtr;
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& aOther) throw();
    char pad[0x30];
};

class BSPathingNode
{
public:
    BSPathingNode* Copy() const;

    static void* operator new(size_t aSize) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, aSize, 0, false);
    }

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 0x1424caf70
BSPathingNode* BSPathingNode::Copy() const
{
    return new BSPathingNode(*this);
}
}   // namespace f4m_1424caf70

// @f4 0x1424cb160
// BSPathingNode::GetActionAtNode   bspathingnode.cpp:166
namespace f4m_1424cb170 {
struct Object_1424cb170
{
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Source_1424cb170
{
    char pad00[0x30];
    Object_1424cb170* object;       // 0x30

    bool BSPathingNode_GetActionAtNode(Object_1424cb170** out);
};

bool Source_1424cb170::BSPathingNode_GetActionAtNode(Object_1424cb170** out)
{
    Object_1424cb170* newObj = object;
    if (newObj)
    {
        Object_1424cb170* old = *out;
        if (newObj != old)
        {
            _InterlockedIncrement(&newObj->refCount);
            *out = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424cb170
