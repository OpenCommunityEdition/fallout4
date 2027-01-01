#include "f4_common.h"
#include "MemoryManager.h"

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
