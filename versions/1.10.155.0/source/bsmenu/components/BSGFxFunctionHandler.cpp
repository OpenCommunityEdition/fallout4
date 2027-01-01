#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>

// @f4 0x1420f0180
// BSGFxFunctionHandler::BSGFxFunctionHandler   bsgfxfunctionhandler.cpp:30
namespace f4m_1420f0190 {
extern "C" {
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb43c0[];
}

extern "C" void BSFixedStringCS_ctor(void*);

struct FunctionHandler
{
    void* volatile vftable;
    uint32_t volatile refCount;
};

struct Value
{
    void* volatile m0;
    uint32_t volatile m8;
    uint64_t volatile m10;
    uint64_t volatile m18;
};

struct BSFixedStringCS
{
    void* m0;
};

struct BSGFxFunctionHandler : FunctionHandler
{
    Value FlashTarget;
    Value OriginalFunctionDefinition;
    BSFixedStringCS FuncName;
    void* volatile pOwner;

    BSGFxFunctionHandler* BSGFxFunctionHandler_ctor();
};

BSGFxFunctionHandler* BSGFxFunctionHandler::BSGFxFunctionHandler_ctor()
{
    vftable = DAT_142d274a0;
    refCount = 1;
    vftable = DAT_142eb43c0;
    FlashTarget.m0 = 0;
    FlashTarget.m8 = 0;
    OriginalFunctionDefinition.m0 = 0;
    OriginalFunctionDefinition.m8 = 0;
    BSFixedStringCS_ctor(&FuncName);
    pOwner = 0;
    return this;
}
}   // namespace f4m_1420f0190

// @f4 0x1420f01e0
// BSGFxFunctionHandler::~BSGFxFunctionHandler   bsgfxfunctionhandler.cpp:35
namespace f4m_1420f01f0 {
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    void* pData;
};

class BSGFxFunctionBase;

namespace Scaleform {

class RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~RefCountVImpl_FUN_14210ead0();
    uint64_t refCount;
};

namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* data) throw();
    };

    ~Value() throw()
    {
        if (IsManagedValue())
        {
            pObjectInterface->ObjectRelease(this, mData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;  // 0x00
    uint32_t Type;                      // 0x08
    void* mData;                        // 0x10
    uint64_t dataAux;                   // 0x18
};

class FunctionHandler : public RefCountVImpl_FUN_14210ead0
{
public:
    virtual ~FunctionHandler() throw() {}
    virtual void Call(void* params);
};

}
}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~BSGFxFunctionHandler() throw();
    virtual void Call(void* params);

    Scaleform::GFx::Value FlashTarget;                  // 0x10
    Scaleform::GFx::Value OriginalFunctionDefinition;   // 0x30
    BSFixedStringCS FuncName;                           // 0x50
    BSGFxFunctionBase* pOwner;                          // 0x58
};

// src: PC_PDB_2019 0x1420f01f0
BSGFxFunctionHandler::~BSGFxFunctionHandler() throw()
{
}
}   // namespace f4m_1420f01f0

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

// @f4 0x1420f0460
// BSGFxFunctionHandler::Call   bsgfxfunctionhandler.cpp:71
namespace f4m_1420f0470 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x8
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void BSGFxFunctionHandler_Call(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSGFxFunctionHandler_Call(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1420f0470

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

// @f4 0x1420f0550
// BSGFxFunctionBase::~BSGFxFunctionBase   bsgfxfunctionhandler.cpp:85
namespace f4m_1420f0560 {
extern "C" void* DAT_142eb43d8;
extern "C" void BSGFxFunctionHandler_ClearFunctionHandler(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

struct BSGFxFunctionBase_1420f0560 {
    void* vtable;
    void* unk08;
    uint64_t unk10;
};

extern "C" void BSGFxFunctionBase_dtor(BSGFxFunctionBase_1420f0560* self)
{
    self->vtable = &DAT_142eb43d8;
    BSGFxFunctionHandler_ClearFunctionHandler(self->unk08);
    BSFixedStringCS_dtor(&self->unk10);
    if (self->unk08 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk08);
    }
}
}   // namespace f4m_1420f0560

// @f4 0x1420f05b0
// BSGFxFunctionBase::`scalar deleting destructor'
namespace f4m_1420f05c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142eb43d8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);
void* BSGFxFunctionHandler_ClearFunctionHandler(void*, int);
void* Scaleform_RefCountImpl_Release(void*);

void* BSGFxFunctionBase_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb43d8;
    BSGFxFunctionHandler_ClearFunctionHandler(apArg1->m8, apArg2);
    BSFixedStringCS_dtor(&apArg1->m10);
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1420f05c0

// @f4 0x1420f0630
// BSGFxFunctionHandler::`scalar deleting destructor'
namespace f4m_1420f0640 {
extern "C" void BSGFxFunctionHandler_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *BSGFxFunctionHandler_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::BSGFxFunctionHandler_scalar_deleting_destructor(unsigned int flag)
{
    BSGFxFunctionHandler_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1420f0640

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
