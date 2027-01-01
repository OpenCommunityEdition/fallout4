#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>

// @f4 0x1420f03b0
// BSGFxFunctionHandler::ClearFunctionHandler   bsgfxfunctionhandler.cpp:62
namespace f4m_1420f03c0 {
// src: PC_PDB_2019 0x1420f03c0

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_DisplayObject = 0x0A
    };

    union ValueUnion
    {
        int          IValue;
        unsigned int UIValue;
        double       NValue;
        bool         BValue;
        void*        pData;
    };

    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    ValueType GetType() const      { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const   { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const    { return ((Type >> 6) & 1) != 0; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    void SetUndefined() { ChangeType(VT_Undefined); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    unsigned int     Type;              // 0x08
    ValueUnion       mValue;            // 0x10
    void*            DataAux;           // 0x18
};

// RefCountBase<FunctionHandler>: vtable + refcount.
class FunctionHandler
{
public:
    virtual ~FunctionHandler();
    int RefCount;  // 0x08
};

}} // namespace Scaleform::GFx

class BSFixedStringCS
{
public:
    const char* QString() const;
private:
    void* pData;
};

class BSGFxFunctionBase;

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    void ClearFunctionHandler();

    Scaleform::GFx::Value FlashTarget;                 // 0x10
    Scaleform::GFx::Value OriginalFunctionDefinition;  // 0x30
    BSFixedStringCS       FuncName;                    // 0x50
    BSGFxFunctionBase*    pOwner;                      // 0x58
};

void BSGFxFunctionHandler::ClearFunctionHandler()
{
    FlashTarget.SetMember(FuncName.QString(), OriginalFunctionDefinition);
    pOwner = nullptr;
    FlashTarget.SetUndefined();
    OriginalFunctionDefinition.SetUndefined();
}
}   // namespace f4m_1420f03c0

// @f4 0x1420f0480
// BSGFxFunctionBase::BSGFxFunctionBase   bsgfxfunctionhandler.cpp:80
namespace f4m_1420f0490 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1420f0490 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb43c0[];
extern uint8_t DAT_142eb43d8[];
void BSFixedStringCS_ctor(uint8_t*);
void BSFixedStringCS_ctor_2(uint8_t*, uint8_t*);
void BSGFxFunctionHandler_InitFunctionHandler(uint8_t*, uint8_t*, uint8_t*, uint8_t*);

struct Vol1420f0490_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol1420f0490_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t BSGFxFunctionBase_ctor(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eb43d8;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, (0 + 0x60), 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142d274a0;
        ((Vol1420f0490_8_uint32_t*)((uint8_t*)(uint8_t*)r2))->f = 1;
        ((Vol1420f0490_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142eb43c0;
        ((uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x10))[0] = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x18) = 0;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x30) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x38) = 0;
        BSFixedStringCS_ctor((uint8_t*)(r2 + (uint64_t)0x50));
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x58) = (uint64_t)0;
        v0 = r2;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(a0 + 0x8) = v0;
    BSFixedStringCS_ctor_2((a0 + 0x10), (uint8_t*)a2);
    t4 = *(uint64_t*)(a0 + 0x8);
    *(uint64_t*)(a0 + 0x18) = a1;
    BSGFxFunctionHandler_InitFunctionHandler((uint8_t*)t4, a0, (uint8_t*)a2, (uint8_t*)a3);
    return (uint64_t)a0;
}
}   // namespace f4m_1420f0490

// @f4 0x142b151c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b151d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b151d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b151d0
