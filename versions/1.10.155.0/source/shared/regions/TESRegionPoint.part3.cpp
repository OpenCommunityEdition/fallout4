#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140296770
// TESRegionPoint::TESRegionPoint   tesregionpoint.cpp:21
namespace f4m_140296780 {
struct Record_140296780
{
    unsigned int first;
    unsigned int second;
};

// src: reasoned - clears both record fields and returns the record.
Record_140296780* ClearRecordFields(Record_140296780* record)
{
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace f4m_140296780

// @f4 0x140296780
// TESRegionPoint::TESRegionPoint   tesregionpoint.cpp:30
namespace f4m_140296790 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_140296790(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_140296790

// @f4 0x1402967a0
// TESRegionPoint::TESRegionPoint   tesregionpoint.cpp:39
namespace f4m_1402967b0 {
struct Object_1402967b0
{
    Object_1402967b0& TESRegionPoint_ctor(const Object_1402967b0& other);

    void* value; // 0x00
};

// Assignment.
Object_1402967b0& Object_1402967b0::TESRegionPoint_ctor(const Object_1402967b0& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1402967b0

// @f4 0x1402967b0
// TESRegionPoint::TESRegionPoint   tesregionpoint.cpp:47
namespace f4m_1402967c0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_1402967c0(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_1402967c0

// @f4 0x1402967d0
// TESRegionPoint::TESRegionPoint   tesregionpoint.cpp:57
namespace f4m_1402967e0 {
struct FloatPair {
    float x;
    float y;
};

FloatPair* TESRegionPoint_ctor_2(FloatPair* point, float x, float y)
{
    point->x = x;
    point->y = y;
    return point;
}
}   // namespace f4m_1402967e0

// @f4 0x1402967f0
// TESRegionPoint::GetAsNiPoint3   tesregionpoint.cpp:68
namespace f4m_140296800 {
struct S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

S* TESRegionPoint_GetAsNiPoint3(const S* src, S* dst)
{
    uint32_t a = src->a;
    dst->c = 0;
    dst->a = a;
    dst->b = src->b;
    return dst;
}
}   // namespace f4m_140296800

// @f4 0x140296810
// TESRegionPoint::operator=   tesregionpoint.cpp:84
namespace f4m_140296820 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_140296820(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_140296820

// @f4 0x140296830
// TESRegionPoint::operator=   tesregionpoint.cpp:95
namespace f4m_140296840 {
struct Object_140296840
{
    Object_140296840& TESRegionPoint_op_assign(const Object_140296840& other);

    void* value; // 0x00
};

// Assignment.
Object_140296840& Object_140296840::TESRegionPoint_op_assign(const Object_140296840& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140296840

// @f4 0x140296840
// TESRegionPoint::operator=   tesregionpoint.cpp:105
namespace f4m_140296850 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_140296850(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_140296850

// @f4 0x140296860
// TESRegionPoint::operator==   tesregionpoint.cpp:116
namespace f4m_140296870 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_op_equals(V2* a, V2* b)
{
    float bx = b->x;
    float ax = a->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float by = b->y;
        float ay = a->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace f4m_140296870

// @f4 0x1402968c0
// TESRegionPoint::operator==   tesregionpoint.cpp:127
namespace f4m_1402968d0 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_op_equals_2(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace f4m_1402968d0

// @f4 0x140296920
// TESRegionPoint::operator==   tesregionpoint.cpp:138
namespace f4m_140296930 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_op_equals_3(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace f4m_140296930

// @f4 0x140296980
// TESRegionPoint::operator!=   tesregionpoint.cpp:149
namespace f4m_140296990 {
// Two-component float vector (NiPoint2 layout).
struct Point2
{
    float x;
    float y;
};

// Tolerance for treating two coordinates as the same.
const float CoordinateTolerance = 0.001f;

// True when a and b differ by less than the tolerance.
inline bool NearlyEqual(float a, float b)
{
    bool close;
    if (a > b)
        close = !(a - b >= CoordinateTolerance);
    else
        close = !(b - a >= CoordinateTolerance);
    return close;
}

// Inequality with tolerance: true unless both coordinates match.
bool TESRegionPoint_op_differs(const Point2* point, const Point2* other)
{
    return !(NearlyEqual(point->x, other->x) && NearlyEqual(point->y, other->y));
}
}   // namespace f4m_140296990

// @f4 0x1402969e0
// TESRegionPoint::operator!=   tesregionpoint.cpp:160
namespace f4m_1402969f0 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_op_differs_2(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace f4m_1402969f0

// @f4 0x140296a40
// TESRegionPoint::operator!=   tesregionpoint.cpp:171
namespace f4m_140296a50 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_op_differs_3(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace f4m_140296a50

// @f4 0x140296aa0
// TESRegionPoint::Copy   tesregionpoint.cpp:183
namespace f4m_140296ab0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct IdPair {
    uint32_t first;
    uint32_t second;
    IdPair() : first(0), second(0) {}
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
};

IdPair* TESRegionPoint_Copy(const IdPair* source, IdPair* dest)
{
    IdPair* target = dest ? dest : new IdPair();
    target->first = source->first;
    target->second = source->second;
    return target;
}
}   // namespace f4m_140296ab0

// @f4 0x140296b60
// TESRegionPoint::GetDistanceSquared   tesregionpoint.cpp:212
namespace f4m_140296b70 {
extern float DAT_142c4b1f0;

struct V2 {
    float x;
    float y;
};

float TESRegionPoint_GetDistanceSquared(const V2* a, const V2* b)
{
    if (!b)
        return DAT_142c4b1f0;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return dy * dy + dx * dx;
}
}   // namespace f4m_140296b70

// @f4 0x140296c00
// TESRegionPoint::XIntercept   tesregionpoint.cpp:260
namespace f4m_140296c10 {
struct V2 {
    float x;
    float y;
};

float TESRegionPoint_XIntercept(const V2* a, const V2* b, float t)
{
    if (!a || !b)
        return 0.0f;
    float bx = b->x;
    float by = b->y;
    float ax = a->x;
    float ay = a->y;
    float dx = ax - bx;
    float dy = ay - by;
    float dt = by - t;
    return bx - dx / dy * dt;
}
}   // namespace f4m_140296c10
