#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df8ea0
// hclClothData::staticClass   hclclothdatareflection.cpp:104
namespace f4m_141df8eb0 {
extern char hclClothDataClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclClothData_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclClothData_staticClass() const
{
    return &hclClothDataClass_f;
}
}   // namespace f4m_141df8eb0

// @f4 0x141df8eb0
// finishLoadedObjecthclClothData   hclclothdatareflection.cpp:111
namespace f4m_141df8ec0 {
uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e86fe8[];

void finishLoadedObjecthclClothData_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e86fe8);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141df8ec0

// @f4 0x141df8ee0
// cleanupLoadedObjecthclClothData   hclclothdatareflection.cpp:117
namespace f4m_141df8ef0 {
struct Object_141df8ef0
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclClothData_f();
};

// Calls virtual function 0 with 0.
void Object_141df8ef0::cleanupLoadedObjecthclClothData_f()
{
    Call(0);
}
}   // namespace f4m_141df8ef0

// @f4 0x141df8ef0
// getVtablehclClothData   hclclothdatareflection.cpp:121
namespace f4m_141df8f00 {
// src: PC_PDB_2019 0x141df8f00
extern uint8_t DAT_142e86fe8[];
extern "C" void hkStringPtr_ctor(void* self, uint32_t flag);

struct Obj
{
    uint64_t vtablePtr;   // 0x00 -> rsp+0x20
    uint8_t pad[0x10];    // 0x08..0x17
    uint8_t tail[0x60];   // 0x18..0x77
};

uint64_t getVtablehclClothData_f()
{
    Obj o;
    o.vtablePtr = (uint64_t)DAT_142e86fe8;
    hkStringPtr_ctor(&o.pad[8], 0);
    return o.vtablePtr;
}
}   // namespace f4m_141df8f00

// @f4 0x141df9040
// hclClothData::hclClothData   hclclothdata.h:224
namespace f4m_141df9050 {
extern void* DAT_142e86fe8[];
void hkStringPtr_ctor(void* apThis);

void** hclClothData_ctor(void** apThis)
{
	*apThis = DAT_142e86fe8;
	hkStringPtr_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_141df9050

// @f4 0x141df9300
// hclClothData::`scalar deleting destructor'
namespace f4m_141df9310 {
void hclClothData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothData(void* object, uint32_t flags) {
    hclClothData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df9310

// @f4 0x142b0bcc0
// `dynamic initializer for 'hclClothDataClass''   hclclothdatareflection.cpp:101
namespace f4m_142b0bcd0 {
extern unsigned char hclClothDataEnums[];
extern unsigned char hclClothDataClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclClothDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothDataClass()
{
    hkClass_ctor(hclClothDataClass_f, "hclClothData", hkReferencedObjectClass_f, 128, 0, 0, hclClothDataEnums, 1, hclClothDataClass_Members_f, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b0bcd0

// @f4 0x142b0bd40
// `dynamic initializer for 'hclClothDataClass_Members''   hclclothdatareflection.cpp:84
namespace f4m_142b0bd50 {
extern uint64_t hclClothDataPlatformEnum;
extern uint64_t DAT_1438601d8;

// src: REASONED; Copies the static scalar value.
void init_hclClothDataClass_Members() {
    DAT_1438601d8 = hclClothDataPlatformEnum;
}
}   // namespace f4m_142b0bd50

// @f4 0x142b0bd50
// `dynamic initializer for 'hclClothDataTypeInfo''   hclclothdatareflection.cpp:143
namespace f4m_142b0bd60 {
extern const void* hclClothDataTypeInfo_f;
extern const void* DAT_146571608;
extern void (*DAT_146571610)();
extern void (*DAT_146571618)();
extern void* DAT_146571620;
extern unsigned __int64 DAT_146571628;
extern char DAT_142de00b8[];
extern char DAT_142e87008[];
void* getVtablehclClothData_f();
void finishLoadedObjecthclClothData_f();
void cleanupLoadedObjecthclClothData_f();

void init_hclClothDataTypeInfo()
{
	void* pResult = getVtablehclClothData_f();
	hclClothDataTypeInfo_f = DAT_142de00b8;
	DAT_146571608 = DAT_142e87008;
	DAT_146571610 = finishLoadedObjecthclClothData_f;
	DAT_146571618 = cleanupLoadedObjecthclClothData_f;
	DAT_146571620 = pResult;
	DAT_146571628 = 0x80;
}
}   // namespace f4m_142b0bd60
