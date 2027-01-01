#include "f4_common.h"
#include <new>

// @f4 0x141a98960
// finishLoadedObjecthkxVertexAnimation   hkxvertexanimationreflection.cpp:123
namespace f4m_141a98970 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int value) : value(value) {}
    int value;
};

class hkxVertexBuffer
{
public:
    hkxVertexBuffer(hkFinishLoadedObjectFlag flag);
};

class hkxVertexAnimation
{
public:
    hkxVertexAnimation(hkFinishLoadedObjectFlag flag) : vertexBuffer(flag) {}
    virtual void unknown000();
    uint8_t unknown008[0x10];
    hkxVertexBuffer vertexBuffer;
};

void finishLoadedObjecthkxVertexAnimation_f(void* object, int finishing)
{
    if (object == nullptr)
        return;
    new (object) hkxVertexAnimation(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141a98970
