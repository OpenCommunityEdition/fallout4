#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14250ff50
// BSNavmeshTriangleEdgePortal::Write   bsnavmeshportal.cpp:38
namespace f4m_14250ff60 {
struct Stream_14250ff60 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
    virtual void Unused7();
    virtual void WriteUInt8(uint8_t value);
    virtual void Unused9();
    virtual void Unused10();
    virtual void WriteUInt32(uint32_t value);
};

// Writes the record's 32-bit id, 16-bit index and byte (offsets 0, 4 and 6) to the stream.
void BSNavmeshTriangleEdgePortal_Write(const char* record, Stream_14250ff60* stream)
{
    stream->WriteUInt32(*reinterpret_cast<const uint32_t*>(record));
    stream->WriteUInt16(*reinterpret_cast<const uint16_t*>(record + 4));
    stream->WriteUInt8(*reinterpret_cast<const uint8_t*>(record + 6));
}
}   // namespace f4m_14250ff60

// @f4 0x14250ffa0
// BSNavmeshTriangleEdgePortal::Read   bsnavmeshportal.cpp:52
namespace f4m_14250ffb0 {
class DispatchInterface14250ffb0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14250ffb0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14250ffb0_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14250ffb0_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t BSNavmeshTriangleEdgePortal_Read(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface14250ffb0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface14250ffb0_26*>(arg2)->Invoke(arg1 + 0x4);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14250ffb0_2f*>(arg2)->Invoke();
    if (!(static_cast<uint32_t>(callResult3) < 0x80)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
        return reinterpret_cast<DispatchInterface14250ffb0_50*>(arg2)->Invoke(arg1 + 0x6);
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x6) = 3;
    return callResult3;
}
}   // namespace f4m_14250ffb0

// @f4 0x142510010
// BSNavmeshTriangleEdgePortal::FixupNumericID   bsnavmeshportal.cpp:73
namespace f4m_142510020 {
struct Visitor_142510020 {
    virtual void Unused0();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's second virtual function).
void BSNavmeshTriangleEdgePortal_FixupNumericID(void* object, Visitor_142510020* visitor)
{
    visitor->Visit(object);
}
}   // namespace f4m_142510020

// @f4 0x142510030
// BSNavmeshTriangleEdgePortal::IsValid   bsnavmeshportal.cpp:82
namespace f4m_142510040 {
struct BSNavmeshTriangleEdgePortal
{
    uint32_t meshID;
    uint16_t triangleIndex;
    uint8_t edgeIndex;

    bool IsValid() const;
};

// src: PC_PDB_2019 0x142510040
bool BSNavmeshTriangleEdgePortal::IsValid() const
{
    bool valid = true;
    if (meshID == 0)
        valid = false;
    else if (triangleIndex == UINT16_MAX)
        valid = false;
    else if (edgeIndex >= 3)
        valid = false;
    return valid;
}
}   // namespace f4m_142510040

// @f4 0x142510060
// BSNavmeshTriangleDoorPortal::Write   bsnavmeshportal.cpp:103
namespace f4m_142510070 {
struct Cls_142510070 {
    void* unk00;
    uint16_t unk08;
};

struct Vtbl_142510070 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" void BSNavmeshTriangleDoorPortal_Write(Cls_142510070* self, Vtbl_142510070** obj)
{
    Vtbl_142510070* v = *obj;
    reinterpret_cast<void(*)(void*, uint16_t)>(v->unk30)(obj, self->unk08);
    void* p = self->unk00;
    if (p != nullptr) {
        void** pv = *reinterpret_cast<void***>(p);
        int r = reinterpret_cast<int(*)(void*)>(pv[1])(p);
        Vtbl_142510070* v2 = *obj;
        reinterpret_cast<void(*)(void*, int)>(v2->unk20)(obj, r);
        void* p2 = self->unk00;
        void** pv2 = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, void*)>(pv2[3])(p2, obj);
        return;
    }
    Vtbl_142510070* v3 = *obj;
    reinterpret_cast<void(*)(void*, int)>(v3->unk20)(obj, 0);
}
}   // namespace f4m_142510070

// @f4 0x1425100d0
// BSNavmeshTriangleDoorPortal::Read   bsnavmeshportal.cpp:115
namespace f4m_1425100e0 {
struct Stream_1425100e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Write(void* value);
};

void BSTPathingFactoryManager_Read(Stream_1425100e0* stream, void* object);

// Writes the object's member at +0x8 to the stream (its seventh virtual function), then the rest with BSTPathingFactoryManager_Read.
void BSNavmeshTriangleDoorPortal_Read(char* object, Stream_1425100e0* stream)
{
    stream->Write(object + 8);
    BSTPathingFactoryManager_Read(stream, object);
}
}   // namespace f4m_1425100e0

// @f4 0x142510110
// BSNavmeshTriangleDoorPortal::FixupNumericID   bsnavmeshportal.cpp:127
namespace f4m_142510120 {
struct Target_142510120
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Call(); // slot 5
};

struct Object_142510120
{
    void BSNavmeshTriangleDoorPortal_FixupNumericID();

    Target_142510120* target; // 0x00
};

// Forwards to the target.
void Object_142510120::BSNavmeshTriangleDoorPortal_FixupNumericID()
{
    target->Call();
}
}   // namespace f4m_142510120

// @f4 0x142510120
// BSNavmeshTriangleDoorPortal::IsValid   bsnavmeshportal.cpp:136
namespace f4m_142510130 {
struct Object
{
    uint64_t unknown000;
    uint16_t unknown008;
};

bool BSNavmeshTriangleDoorPortal_IsValid(Object* object)
{
    bool result = true;
    if (object->unknown000 == 0)
        return false;
    if (object->unknown008 == 0xffff)
        result = false;
    return result;
}
}   // namespace f4m_142510130
