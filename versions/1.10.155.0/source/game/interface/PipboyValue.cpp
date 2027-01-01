#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c47ab0
// PipboyValue::PipboyValue   pipboyvalue.cpp:32
namespace f4m_140c47ac0 {
extern int32_t PipboyValue_uiNextIdS;

class PipboyValue {
public:
    PipboyValue(uint64_t value);
    virtual ~PipboyValue();
    uint32_t id;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t pade[0x2];
    uint64_t value;
};

PipboyValue::PipboyValue(uint64_t value)
    : id((uint32_t)PipboyValue_uiNextIdS), flagA(1), flagB(1), value(value)
{
    ++PipboyValue_uiNextIdS;
}
}   // namespace f4m_140c47ac0

// @f4 0x140c47ae0
// PipboyValue::~PipboyValue   pipboyvalue.cpp:37
namespace f4m_140c47af0 {
// The destructor of PipboyValue: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class PipboyValue {
public:
    virtual ~PipboyValue();
};

PipboyValue::~PipboyValue()
{
}
}   // namespace f4m_140c47af0

// @f4 0x140c47b00
// PipboyValue::GetId   pipboyvalue.cpp:42
namespace f4m_140c47b10 {
// Stand-in for the object this accessor reads a counter from.
struct CounterObject
{
    void *unk00;
    int unk08;
};

int PipboyValue_GetId(CounterObject *self)
{
    return self->unk08;
}
}   // namespace f4m_140c47b10

// @f4 0x140c47b10
// PipboyValue::SerializeChanges   pipboyvalue.cpp:98
namespace f4m_140c47b20 {
class Stream_140c47b20;

void BSByteBuffer_Write(Stream_140c47b20* stream, const void* data, uint32_t size) throw();

class PipboyValue_140c47b20
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual uint8_t GetType();

    uint32_t id;        // 0x08
    uint8_t pad[1];
    uint8_t dirty;      // 0x0d

    void PipboyValue_SerializeChanges(Stream_140c47b20** stream);
};

void PipboyValue_140c47b20::PipboyValue_SerializeChanges(Stream_140c47b20** stream)
{
    union { uint8_t byte; uint32_t word; } tmp;
    tmp.byte = GetType();
    BSByteBuffer_Write(*stream, &tmp, 1);
    tmp.word = id;
    BSByteBuffer_Write(*stream, &tmp, 4);
    dirty = 0;
}
}   // namespace f4m_140c47b20

// @f4 0x140c47b70
// PipboyValue::SetDirty   pipboyvalue.cpp:50
namespace f4m_140c47b80 {
// name: tail-called by 16 functions

// src: reasoned name (walks a linked list of nodes, initializing each node's two flags to 1 and

struct FlagNode {
    uint32_t pad[3];
    uint8_t initialized;
    uint8_t done;
    uint8_t pad2[2];
    FlagNode* next;
};

void MarkNodeChainDone_140c47b80(FlagNode* node)
{
    for (;;) {
        if (node->initialized && node->done)
            return;
        node->initialized = 1;
        node->done = 1;
        node = node->next;
        if (!node)
            return;
    }
}
}   // namespace f4m_140c47b80

// @f4 0x140c47ba0
// PipboyValue::SetDirtyToGame   pipboyvalue.cpp:67
namespace f4m_140c47bb0 {
// Reasoned: marks this node and its unmarked parents (flag 0xc, parent 0x10).
struct FUN_140c47bb0_Node
{
    void PipboyValue_SetDirtyToGame();

    uint8_t          unk00[0xc];
    bool             marked; // 0xc
    uint8_t          unkPad[3];
    FUN_140c47bb0_Node*     parent; // 0x10
};

void FUN_140c47bb0_Node::PipboyValue_SetDirtyToGame()
{
    FUN_140c47bb0_Node* node = this;
    if (node->marked)
        return;
    do
    {
        node->marked = true;
        node = node->parent;
    } while (node && !node->marked);
}
}   // namespace f4m_140c47bb0

// @f4 0x140c47bd0
// PipboyValue::SetDirtyToCompanion   pipboyvalue.cpp:83
namespace f4m_140c47be0 {
// Reasoned: marks this node and its unmarked parents (flag 0xd, parent 0x10).
struct FUN_140c47be0_Node
{
    void PipboyValue_SetDirtyToCompanion();

    uint8_t          unk00[0xd];
    bool             marked; // 0xd
    uint8_t          unkPad[2];
    FUN_140c47be0_Node*     parent; // 0x10
};

void FUN_140c47be0_Node::PipboyValue_SetDirtyToCompanion()
{
    FUN_140c47be0_Node* node = this;
    if (node->marked)
        return;
    do
    {
        node->marked = true;
        node = node->parent;
    } while (node && !node->marked);
}
}   // namespace f4m_140c47be0

// @f4 0x140c47c00
// BSBinarySerializer::Serialize<enum PipboyValue::SERIALIZATION_DATA_TYPE>   bsbinaryserializer.h:46
namespace f4m_140c47c10 {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c47c10

// @f4 0x140c47c20
// PipboyValue::`scalar deleting destructor'
namespace f4m_140c47c30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVPipboyValue@@)
class PipboyValue {
public:
    virtual ~PipboyValue() {}
};

// src: RTTI (slot 0 of PipboyValue's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyValue* object, unsigned int flags)
{
    object->PipboyValue::~PipboyValue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c47c30
