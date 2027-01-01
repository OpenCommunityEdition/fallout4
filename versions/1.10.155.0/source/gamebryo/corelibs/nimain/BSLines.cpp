#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1429765e0
// BSLines::CopyMembers   bslines.cpp:52
namespace f4m_1429765f0 {
uint64_t BSGeometry_CopyMembers();
uint64_t BSGeometry_SetRendererData(uint64_t, uint64_t);
class DispatchInterface1429765f0_47 {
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
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1429765f0_2b {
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
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t IRendererResourceManager_pInstance;

uint32_t BSLines_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    BSGeometry_CopyMembers();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x148);
    if (!(value211 == 0)) {
        const uint64_t value331 = IRendererResourceManager_pInstance;
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value331);
        reinterpret_cast<DispatchInterface1429765f0_2b*>(value331)->Invoke(value211);
    }
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    if (!(value491 == 0)) {
        const uint64_t value611 = IRendererResourceManager_pInstance;
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value611);
        reinterpret_cast<DispatchInterface1429765f0_47*>(value611)->Invoke(value491);
    }
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    BSGeometry_SetRendererData(arg2, value771);
    const uint16_t value921 = *reinterpret_cast<const uint16_t*>(arg1 + 0x160);
    *reinterpret_cast<uint16_t*>(arg2 + 0x160) = static_cast<uint16_t>(static_cast<uint32_t>(value921));
    const uint16_t value1061 = *reinterpret_cast<const uint16_t*>(arg1 + 0x162);
    *reinterpret_cast<uint16_t*>(arg2 + 0x162) = static_cast<uint16_t>(static_cast<uint32_t>(value1061));
    return static_cast<uint32_t>(value1061);
}
}   // namespace f4m_1429765f0

// @f4 0x142976670
// BSLines::BSLines   bslines.cpp:29
namespace f4m_142976680 {
class BSGeometry
{
public:
    virtual ~BSGeometry();

protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);

public:
    char geometryState[0x150];
    unsigned char ucType;
};

class BSLines : public BSGeometry
{
public:
    BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount);
    virtual ~BSLines();

    unsigned short usLineCount;
    unsigned short usVertexCount;
};

// src: PC_PDB_2019 0x142976680
BSLines::BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount)
    : BSGeometry(apRendererData, auiVertexDesc),
      usLineCount((unsigned short)auiLineCount),
      usVertexCount((unsigned short)auiVertexCount)
{
    ucType = 12;
}
}   // namespace f4m_142976680

// @f4 0x1429766c0
// BSLines::BSLines   bslines.cpp:36
namespace f4m_1429766d0 {
// src: RTTI and the vftable ??_7BSLines@@6B@ in the executable identify this as
// the default constructor of BSLines, built on the engine's shared base helper.
class BSLines;

extern "C" void* BSGeometry_ctor(const void* obj);

struct BaseHelper {
    BaseHelper(void* self);
};

// The leading bytes hold the vftable pointer; declared member offsets therefore
// run eight bytes behind their positions in the complete object.
class BSLines : public BaseHelper {
public:
    BSLines();
    virtual void Unk00();

    char pad0[0x150];
    uint8_t state;          // 0x158
    char pad1[7];
    uint32_t count;         // 0x160
};

inline BaseHelper::BaseHelper(void* self)
{
    BSGeometry_ctor(self);
}

BSLines::BSLines() : BaseHelper(this)
{
    state = 0xc;
    memset(&count, 0, sizeof(count));
}
}   // namespace f4m_1429766d0

// @f4 0x142976700
// BSLines::~BSLines   bslines.cpp:41
namespace f4m_142976710 {
extern "C" void* DAT_1430a30f8;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" void BSGeometry_SetRendererData(void* self, void* ptr);
extern "C" void BSGeometry_dtor(void* self);

extern "C" void BSLines_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x148);
    *reinterpret_cast<void**>(p) = &DAT_1430a30f8;
    if (ptr != nullptr) {
        void* mgr = IRendererResourceManager_pInstance;
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x17]);
        func(mgr, ptr);
        BSGeometry_SetRendererData(self, nullptr);
    }
    BSGeometry_dtor(self);
}
}   // namespace f4m_142976710

// @f4 0x142976750
// BSLines::`scalar deleting destructor'
namespace f4m_142976760 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void* vf23(void*);
};

extern Object2* IRendererResourceManager_pInstance;
extern int DAT_1438cce00;
extern unsigned char DAT_1430a30f8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometry_dtor(Object*);
void* BSGeometry_SetRendererData(Object*, int);

Object* BSLines_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m148;
    apArg1->m0 = DAT_1430a30f8;
    if (value != 0)
    {
        IRendererResourceManager_pInstance->vf23(value);
        BSGeometry_SetRendererData(apArg1, 0);
    }
    BSGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_142976760

// @f4 0x1429767e0
// BSLines::GetRTTI   bslines.h:25
namespace f4m_1429767f0 {
struct NiRTTI;
extern const NiRTTI BSLines_ms_RTTI;

class BSLines {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLines::GetRTTI() const
{
    return &BSLines_ms_RTTI;
}
}   // namespace f4m_1429767f0

// @f4 0x1429767f0
// BSLines::IsLinesGeom   bslines.h:37
namespace f4m_142976800 {
class BSLines;

BSLines* BSLines_IsLinesGeom(BSLines* self)
{
    return self;
}
}   // namespace f4m_142976800

// @f4 0x142b51460
// `dynamic initializer for 'BSLines::ms_RTTI''   bslines.cpp:21
namespace f4m_142b51470 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLines_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLines type by name.  src: STRING "BSLines"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLines_ms_RTTI, "BSLines", &BSGeometry_ms_RTTI);
}
}   // namespace f4m_142b51470
