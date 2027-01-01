#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>


// 1.10.163: 0x1428a76b0
namespace f4m_1428a76b0 {
namespace Umbra
{
class Frustum
{
 public:
    Frustum(float fovY, float aspect, float zNear, float zFar);

    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

// src: PDB 1.10.155 0x1428a76b0 (Umbra::Frustum::Frustum(float, float, float, float))
Frustum::Frustum(float fovY, float aspect, float zNear_, float zFar_)
    : left(0.0f), right(0.0f), top(0.0f), bottom(0.0f), zNear(0.0f), zFar(0.0f), type(0)
{
    if (zNear_ > 0.0f && zFar_ > zNear_ && fovY > 0.0f && fovY < 3.1415925f && aspect > 0.0f)
    {
        float h = tanf(fovY * 0.5f) * zNear_;
        zNear = zNear_;
        zFar = zFar_;
        top = h;
        bottom = -h;
        right = h * aspect;
        left = -right;
    }
}
}
}   // namespace f4m_1428a76b0

// 1.10.163: 0x1428a7b40
namespace f4m_1428a7b40 {
struct Record_1428a7b40 {
    void* pointer;
    uint32_t a;
    uint32_t b;
};

// Constructs a record in the storage (aligned to 8 bytes) when there is storage.
char* FUN_1428a7b40(char* storage, void* pointer, uint32_t a, uint32_t b)
{
    if (storage) {
        Record_1428a7b40* record = reinterpret_cast<Record_1428a7b40*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->pointer = pointer;
            record->a = a;
            record->b = b;
        }
    }
    return storage;
}
}   // namespace f4m_1428a7b40

// 1.10.163: 0x1428a7b60
namespace f4m_1428a7b60 {
struct Record_1428a7b60 {
    void* first;
    void* second;
};

// Constructs an empty record in the storage (aligned to 8 bytes) when there is storage.
char* FUN_1428a7b60(char* storage)
{
    if (storage) {
        Record_1428a7b60* record = reinterpret_cast<Record_1428a7b60*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->first = 0;
            record->second = 0;
        }
    }
    return storage;
}
}   // namespace f4m_1428a7b60
