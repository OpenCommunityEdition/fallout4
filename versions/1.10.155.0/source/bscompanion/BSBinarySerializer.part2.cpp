#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x141b0cac0
// BSBinarySerializer::BSBinarySerializer   bsbinaryserializer.cpp:10
namespace f4m_141b0cad0 {
void* BSBinarySerializer_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141b0cad0

// @f4 0x141b0cad0
// BSBinarySerializer::Serialize   bsbinaryserializer.cpp:19
namespace f4m_141b0cae0 {
void BSByteBuffer_Write(void* object, void* data, unsigned long long size);

struct Holder_141b0cae0 {
    void* object;  // 00
};

// src: reasoned; BSByteBuffer_Write with one more byte than the length (the terminator), returning that size. Name unknown.
unsigned long long BSBinarySerializer_Serialize(const Holder_141b0cae0* holder, void* data, unsigned long long length)
{
    unsigned long long size = length + 1;
    BSByteBuffer_Write(holder->object, data, size);
    return size;
}
}   // namespace f4m_141b0cae0
