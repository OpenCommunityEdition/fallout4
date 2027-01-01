#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "BSTArray.h"
#include <utility>
#include "MemoryManager.h"
#include "Actor.h"

// @f4 0x140ab8f20
// <lambda_f68d42429c20b16d3229a2c9a1d74da6>::operator()   hudrollovermodel.cpp:226
namespace f4m_140ab8f30 {
// HUDRolloverModel.cpp: a [&] lambda choosing a rollover reference from three cached
// conditions, each paired with a cached handle taken from the view caster data.

extern int BSUntypedPointerHandle_hNull;   // the invalid handle value

template <class T>
struct BSTOptional
{
    T    kValue;
    bool bHasValue;

    void SetValue(const T& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }
};

template <class F>
class BSTCachedCalculation
{
public:
    typedef typename F::result_type result_type;

    const result_type& operator()()
    {
        if (!kResult.bHasValue)
            kResult.SetValue(kCalculation());
        return kResult.kValue;
    }

    BSTOptional<result_type> kResult;
    F                        kCalculation;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;

    ObjectRefHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }
};

struct ViewCasterData
{
    ObjectRefHandle hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    ObjectRefHandle hTarget;     // 08
    ObjectRefHandle hActivate;   // 0C
    void*           pUnk10;      // 10
    void*           pUnk18;      // 18
    uint32_t        uiUnk20;     // 20
};

struct ViewCasterDataGetter;

template <>
class BSTCachedCalculation<ViewCasterDataGetter>
{
public:
    ViewCasterData& operator()();
};

bool lambda_a41a3c1f_op_call(const void* apCalculation);
bool lambda_a39b6857_op_call(const void* apCalculation);
bool lambda_51191e85_op_call(const void* apCalculation);

struct ConditionA { typedef bool result_type; void* pCapture; bool operator()() const { return lambda_a41a3c1f_op_call(this); } };
struct ConditionB { typedef bool result_type; void* pCapture; bool operator()() const { return lambda_a39b6857_op_call(this); } };
struct ConditionC { typedef bool result_type; void* pCapture; bool operator()() const { return lambda_51191e85_op_call(this); } };

struct CasterHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hCaster; }
};

struct TargetHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct ActivateHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hActivate; }
};

struct RolloverRefLambda
{
    BSTCachedCalculation<ConditionA>*     pConditionA;   // 00
    BSTCachedCalculation<CasterHandle>*   pCaster;       // 08
    BSTCachedCalculation<ConditionB>*     pConditionB;   // 10
    BSTCachedCalculation<TargetHandle>*   pTarget;       // 18
    BSTCachedCalculation<ConditionC>*     pConditionC;   // 20
    BSTCachedCalculation<ActivateHandle>* pActivate;     // 28

    ObjectRefHandle lambda_f68d4242_op_call() const;
};

// src: PC_PDB_2019 0x140ab8f30
ObjectRefHandle RolloverRefLambda::lambda_f68d4242_op_call() const
{
    ObjectRefHandle hResult;
    if ((*pConditionA)())
        hResult = (*pCaster)();
    else if ((*pConditionB)())
        hResult = (*pTarget)();
    else if ((*pConditionC)())
        hResult = (*pActivate)();
    return hResult;
}
}   // namespace f4m_140ab8f30

// @f4 0x140ab9060
// <lambda_074410dcc3ce31d6802da231c5da58b1>::operator()   hudrollovermodel.cpp:246
namespace f4m_140ab9070 {
struct Reference_140ab9070;

struct Handle_140ab9070 { uint32_t value; };
struct Source_140ab9070 { int pad; };
void lambda_f68d4242_op_call(Source_140ab9070* source, Handle_140ab9070* result);
void BSPointerHandleManagerInterface_GetSmartPointer(const Handle_140ab9070* handle, Reference_140ab9070** reference);
struct HandleCache_140ab9070
{
    Handle_140ab9070 handle;
    bool valid;
    Source_140ab9070* source;
};
struct HandleOwner_140ab9070
{
    HandleCache_140ab9070* cache;
    Reference_140ab9070** lambda_074410dc_op_call(Reference_140ab9070** out);
};
Reference_140ab9070** HandleOwner_140ab9070::lambda_074410dc_op_call(Reference_140ab9070** out)
{
    HandleCache_140ab9070* c = cache;
    if (!c->valid)
    {
        Handle_140ab9070 value;
        lambda_f68d4242_op_call(c->source, &value);
        Handle_140ab9070* h = &c->handle;
        if (c->valid)
            *h = value;
        else
        {
            *h = value;
            c->valid = true;
        }
    }
    *out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&c->handle, out);
    return out;
}
}   // namespace f4m_140ab9070

// @f4 0x140ab91b0
// <lambda_b33565bc65c063963725105ffc53994e>::operator()   hudrollovermodel.cpp:253
namespace f4m_140ab91c0 {
// HUDRolloverModel.cpp: a [&] lambda over four cached calculations.

template <class T>
struct BSTOptional
{
    T    kValue;
    bool bHasValue;

    void SetValue(const T& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }
};

template <class F>
class BSTCachedCalculation
{
public:
    typedef typename F::result_type result_type;

    const result_type& operator()()
    {
        if (!kResult.bHasValue)
            kResult.SetValue(kCalculation());
        return kResult.kValue;
    }

    BSTOptional<result_type> kResult;
    F                        kCalculation;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;

    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }

    bool operator==(const ObjectRefHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
};

struct ViewCasterData
{
    ObjectRefHandle hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    ObjectRefHandle hTarget;     // 08
    uint32_t        uiUnk0C;     // 0C
    void*           pUnk10;      // 10
    void*           pUnk18;      // 18
    uint32_t        uiUnk20;     // 20
};

struct ViewCasterDataGetter;

template <>
class BSTCachedCalculation<ViewCasterDataGetter>
{
public:
    ViewCasterData& operator()();
};

bool lambda_a39b6857_op_call(const void* apCalculation);
struct RolloverRefLambda
{
    ObjectRefHandle lambda_f68d4242_op_call() const;
};
const bool& BSTCachedCalculation_op_call_8(void* apCachedCalculation);

struct ShowCalculation
{
    typedef bool result_type;
    void* pCapture;
    bool operator()() const { return lambda_a39b6857_op_call(this); }
};

struct RolloverRefCalculation
{
    typedef ObjectRefHandle result_type;
    const RolloverRefLambda* pLambda;
    ObjectRefHandle operator()() const { return pLambda->lambda_f68d4242_op_call(); }
};

struct ViewCasterTargetCalculation
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct Closure_140ab91c0
{
    BSTCachedCalculation<ShowCalculation>*             pShow;        // 00
    BSTCachedCalculation<RolloverRefCalculation>*      pRolloverRef; // 08
    BSTCachedCalculation<ViewCasterTargetCalculation>* pViewTarget;  // 10
    void*                                              pCondition;   // 18
};

// src: PC_PDB_2019 0x140ab91c0
bool lambda_b33565bc_op_call(const Closure_140ab91c0* apClosure)
{
    return (*apClosure->pShow)() && (*apClosure->pRolloverRef)() == (*apClosure->pViewTarget)() && BSTCachedCalculation_op_call_8(apClosure->pCondition);
}
}   // namespace f4m_140ab91c0

// @f4 0x140ab9290
// <lambda_4fb85a08f9654f1b5e6f6ea5af460f37>::operator()   hudrollovermodel.cpp:254
namespace f4m_140ab92a0 {
struct Object2
{
    uint8_t m0;
    uint8_t m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object3
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mC;
};

struct Cache
{
    uint32_t value;
    uint8_t initialized;
    uint8_t pad5[0x3];
    void* context;
};

struct Object
{
    Object2* m0;
    Cache* m8;
    Cache* m10;
};

struct Scratch
{
    volatile uint32_t value;
};

unsigned char lambda_51191e85_op_call(void*);
Object3* BSTCachedCalculation_op_call_2(void*);
void* lambda_f68d4242_op_call(void*, void*);

bool lambda_4fb85a08_op_call(Object* apArg1)
{
    Object2* condition = apArg1->m0;
    if (condition->m1 == 0)
    {
        condition->m0 = lambda_51191e85_op_call((uint8_t*)condition + 8);
        if (condition->m1 == 0)
        {
            condition->m1 = 1;
        }
    }

    if (condition->m0 != 0)
    {
        Cache* viewCasterData = apArg1->m10;
        if (viewCasterData->initialized == 0)
        {
            Object3* result = BSTCachedCalculation_op_call_2(viewCasterData->context);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            viewCasterData->value = result->mC;
            if (viewCasterData->initialized == 0)
            {
                viewCasterData->initialized = 1;
            }
        }

        Cache* otherData = apArg1->m8;
        if (otherData->initialized == 0)
        {
            Scratch scratch;
            lambda_f68d4242_op_call(otherData->context, const_cast<uint32_t*>(&scratch.value));
            otherData->value = scratch.value;
            if (otherData->initialized == 0)
            {
                otherData->initialized = 1;
            }
        }

        if (otherData->value == viewCasterData->value)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ab92a0

// @f4 0x140ab9360
// <lambda_3aaf97cb33e5f7805682c7e747cff2ae>::operator()   hudrollovermodel.cpp:255
namespace f4m_140ab9370 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object6* m10;
    Object5* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int m0;
    unsigned char m4;
};

struct Object6
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Handle
{
    volatile int value;
};

unsigned char BuildABot_QEnabled(Object*);
void* BuildABot_QBuildRobot(void*);
void* lambda_f68d4242_op_call(void*, void*);
Object4* BSTCachedCalculation_op_call_6(void*);

bool lambda_3aaf97cb_op_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        unsigned char result = BuildABot_QEnabled(apArg1);
        value->m0 = result;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    void* value15 = value3;
    if (value3->m0 != 0)
    {
        Object3* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value4 = apArg1->m8;
            Object4* result2 = (Object4*)BSTCachedCalculation_op_call_6(apArg1->m8->m8);
            value4->m0 = (result2->m0 != 0);
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        void* value14 = value7;
        if (value7->m0 != 0)
        {
            Object5* value10 = apArg1->m18;
            if (apArg1->m18->m4 == 0)
            {
                Object5* value8 = apArg1->m18;
                Handle robotHandle;
                BuildABot_QBuildRobot(&robotHandle);
                int robotValue = robotHandle.value;
                (&value8->m0)[0] = robotValue;
                if (value8->m4 == 0)
                {
                    (&value8->m4)[0] = 1;
                }
                value10 = value8;
            }
            Object6* value13 = apArg1->m10;
            if (apArg1->m10->m4 == 0)
            {
                Object6* value11 = apArg1->m10;
                Handle componentHandle;
                lambda_f68d4242_op_call(apArg1->m10->m8, &componentHandle);
                int componentValue = componentHandle.value;
                (&value11->m0)[0] = componentValue;
                if (value11->m4 == 0)
                {
                    (&value11->m4)[0] = 1;
                }
                value13 = value11;
            }
            if (value13->m0 == value10->m0)
            {
                return true;
            }
            value14 = value13;
        }
        value15 = value14;
    }
    return false;
}
}   // namespace f4m_140ab9370

// @f4 0x140ab9460
// <lambda_f4087031aa2597e0d7c431c310137444>::operator()   hudrollovermodel.cpp:257
namespace f4m_140ab9470 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char lambda_b33565bc_op_call(void*);
unsigned char lambda_4fb85a08_op_call(void*);

unsigned char lambda_f4087031_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_b33565bc_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = lambda_4fb85a08_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (!v1->u0)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140ab9470

// @f4 0x140ab9e90
// <lambda_b74c8fcc508ca4ea192195472335efb7>::operator()   hudrollovermodel.cpp:288
namespace f4m_140ab9ea0 {
struct Object;
struct Type1_0;
struct Result0;
class Type3_0;
struct Type4_8;

struct Object
{
	Type1_0* p0;
	Type4_8* p8;
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	unsigned __int64 u8;
};

struct Result0
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
};

struct Member8_Type4_8
{
	char data[0x8];
};

struct Type4_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type4_8 k8;
};

Result0* BSTCachedCalculation_op_call_7(unsigned __int64);
unsigned char lambda_cbd5779d_op_call(void*);

unsigned char lambda_b74c8fcc_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	Result0* r0 = BSTCachedCalculation_op_call_7(v0->u8);
	unsigned char r1 = r0->p0->V49();
	v0->u0 = (unsigned char)r1;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type4_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r2 = lambda_cbd5779d_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r2;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (!v1->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ab9ea0

// @f4 0x140aba760
// <lambda_ffd5fc989af2362490fe5078ce0c7b78>::operator()   hudrollovermodel.cpp:317
namespace f4m_140aba770 {
// src: PDB 1.10.155 0x140aba770 (function name)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by
// their offset)

class Actor;
class HandleManager;

// src: PDB 1.10.155 (class, the first base)
class TESObjectREFR : public TESForm
{
};

// src: PDB 1.10.155 0x140154ea0 (GetAsActor, the shared map has no name at this address)
Actor* GetAsActor_f(TESForm* apForm);

namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca55d0
    bool PlayerCanCommandHealTarget(const Actor& arActor);
}

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class T, class TManager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the dereference and the conversion)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    operator TESObjectREFR*() const { return pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_074410dcc3ce31d6802da231c5da58b1;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_f1836b7b055ebbb1e533311ab360df81;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_074410dcc3ce31d6802da231c5da58b1
{
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;

    BSTCachedCalculation<class lambda_d0d58322d3b4799b11583f63f6222ee9>& activatePickRefHandle; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& BSTCachedCalculation_op_call_7();

    lambda_074410dcc3ce31d6802da231c5da58b1 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_1ee2024255ac0b03dad68359438f6a67
{
public:
    Actor* operator()() const { return GetAsActor_f(spPickRef.BSTCachedCalculation_op_call_7()); }

    BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>& spPickRef; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67> : protected BSTOptional<Actor*>
{
public:
    Actor*& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_1ee2024255ac0b03dad68359438f6a67 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_f1836b7b055ebbb1e533311ab360df81
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81> : protected BSTOptional<bool>
{
public:
    // BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    bool& BSTCachedCalculation_op_call_9();

    lambda_f1836b7b055ebbb1e533311ab360df81 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_de2e78296680cee40c0ba07f7abfa906
{
public:
    bool operator()() const
    {
        return pickRefIsActor.BSTCachedCalculation_op_call_9() && ActorUtils::PlayerCanCommandHealTarget(*pickRefActor());
    }

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_de2e78296680cee40c0ba07f7abfa906 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9c60 (the shared map has no name at this address)
bool lambda_6a9bf61a_op_call(const class lambda_6a9bf61a07403d15e32d451c0a13a74c* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_6a9bf61a07403d15e32d451c0a13a74c
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_6a9bf61a_op_call(&Functor));
        return this->QValue();
    }

    lambda_6a9bf61a07403d15e32d451c0a13a74c Functor; // 08
};

// src: PDB 1.10.155 0x140ab9f30 (the shared map has no name at this address)
bool lambda_46d9b811_op_call(const class lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_46d9b811_op_call(&Functor));
        return this->QValue();
    }

    lambda_46d9b811a0317e3fbecbfe2986656634 Functor; // 08
};

// src: PDB 1.10.155 0x140aba6b0 (the shared map has no name at this address)
bool lambda_b9f595b1_op_call(const class lambda_b9f595b149132af044412d54a73e03d1* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;                     // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_b9f595b1_op_call(&Functor));
        return this->QValue();
    }

    lambda_b9f595b149132af044412d54a73e03d1 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9db0 (the shared map has no name at this address)
bool lambda_cbd5779d_op_call(const class lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;              // 00
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;         // 08
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak; // 10
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_cbd5779d_op_call(&Functor));
        return this->QValue();
    }

    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;             // 00
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;              // 08
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;           // 10
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;       // 18
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;       // 20
};

// src: PDB 1.10.155 0x140aba770 (the lambda's call operator)
bool lambda_ffd5fc989af2362490fe5078ce0c7b78::operator()() const
{
    return targetActorCanDoFavor() || (playerShouldActivate() ? (targetActorNeedsStimpak() || inRoboticsExpertCommandMode()) : hasActorDoingPlayerCommand());
}
}   // namespace f4m_140aba770

// @f4 0x140abaa60
// <lambda_8b438faee5213a593ea2ed1c4a5ecccb>::operator()   hudrollovermodel.cpp:325
namespace f4m_140abaa70 {
// addr: 0x140abaa70
// src: reasoned name, PC_PDB_2019 0x140abaa70 lambda in HUDRolloverModel

struct Process_140abaa70;

struct Form_140abaa70
{
    char pad00[0x32];
    unsigned short formType;  // 0x32
};

struct Topic_140abaa70
{
    char pad00[0x20];
    Form_140abaa70* owner;  // 0x20
    char pad28[0x1c];
    unsigned char flags;  // 0x44
};

struct Greeting_140abaa70
{
    char pad00[0x18];
    Topic_140abaa70* topic;  // 0x18
};

struct Actor_140abaa70
{
    char pad000[0x300];
    Process_140abaa70* currentProcess;  // 0x300
};

struct Lazy_140abaa70
{
    Actor_140abaa70* value;
    bool init;
    void* src;
};

struct Lambda_140abaa70
{
    void* first;
    Lazy_140abaa70* lazy;
};

extern bool* BSTCachedCalculation_op_call_9(void* p);
extern void** BSTCachedCalculation_op_call_7(void* p);
extern Actor_140abaa70* GetAsActor_f(void* p);
extern void* AIProcess_GetGreetingInfo(Process_140abaa70* p);  // AIProcess::GetGreetingInfo

bool lambda_8b438fae_op_call(Lambda_140abaa70* self)
{
    if (*BSTCachedCalculation_op_call_9(self->first))
    {
    Lazy_140abaa70* lazy = self->lazy;
    if (!lazy->init)
    {
        Actor_140abaa70* v = GetAsActor_f(*BSTCachedCalculation_op_call_7(lazy->src));
        if (lazy->init)
        {
            lazy->value = v;
        }
        else
        {
            lazy->value = v;
            lazy->init = true;
        }
    }
        Process_140abaa70* proc = lazy->value->currentProcess;
        if (proc)
        {
            Greeting_140abaa70* g = (Greeting_140abaa70*)AIProcess_GetGreetingInfo(proc);
            if (g && g->topic)
            {
                Topic_140abaa70* t = g->topic;
                if ((t->flags & 1) || (t->owner && t->owner->formType == 0x17))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140abaa70

// @f4 0x140abab80
// <lambda_d446bb1e501fc3edb675fd42c15d57eb>::operator()   hudrollovermodel.cpp:348
namespace f4m_140abab90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object4* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object5
{
    uint8_t pad0[0x4c];
    unsigned char m4c; // +0x4c
};

extern Object5* DAT_1458ceb30;
unsigned char lambda_38a82a0e_op_call(void*);
unsigned char lambda_8b438fae_op_call(void*);

bool lambda_d446bb1e_op_call(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = lambda_38a82a0e_op_call(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    void* value8 = value2;
    if (value2->m0 != 0)
    {
        Object3* value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value3 = apArg1->m8;
            value3->m0 = lambda_8b438fae_op_call(apArg1->m8->m8);
            if (value3->m1 == 0)
            {
                value3->m1 = 1;
            }
            value4 = value3;
        }
        if (value4->m0 == 0)
        {
            Object4* value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object4* value5 = apArg1->m10;
                apArg1->m10->m0 = DAT_1458ceb30->m4c;
                value5->m1 = 1;
                value7 = value5;
            }
            if (value7->m0 == 0)
            {
                return false;
            }
        }
        value8 = value4;
    }
    return true;
}
}   // namespace f4m_140abab90

// @f4 0x140abac80
// <lambda_06ab170b73f3a4569c7d0a58ea7dbe8c>::operator()   hudrollovermodel.cpp:351
namespace f4m_140abac90 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Result2;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	unsigned __int64 u8;
};

struct Result2
{
	unsigned __int64 u0;
};

extern unsigned __int64 pPlayer_f;
unsigned char lambda_cbd5779d_op_call(void*);
unsigned char lambda_33a57347_op_call(void*);
Result2* BSTCachedCalculation_op_call_7(unsigned __int64);
unsigned char PlayerCharacter_CloseEnoughForPlayerToActivate(unsigned __int64, unsigned __int64);

unsigned char lambda_06ab170b_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_cbd5779d_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = lambda_33a57347_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (v1->u0)
	{
	Type3_10* v2 = apThis->p10;
	if (!v2->u1)
	{
	Result2* r2 = BSTCachedCalculation_op_call_7(apThis->p10->u8);
	unsigned char r3 = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer_f, r2->u0);
	v2->u0 = (unsigned char)r3;
	if (!v2->u1)
	{
	v2->u1 = 1;
	}
	}
	if (v2->u0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140abac90

// @f4 0x140abb200
// <lambda_8d89925220ccc10ca911947e6c1a66f1>::operator()   hudrollovermodel.cpp:379
namespace f4m_140abb210 {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays

struct Object_140abb210;
struct Object2_140abb210;
struct Object3_140abb210;
struct Object4_140abb210;
struct Object5_140abb210;
struct Object6_140abb210;
struct Object7_140abb210;
struct Object8_140abb210;
struct Object9_140abb210;
struct Object10_140abb210;
struct Object11_140abb210;
struct Object12_140abb210;
struct Object13_140abb210;
struct Object14_140abb210;
struct Object15_140abb210;

struct Object_140abb210
{
    Object2_140abb210* m0; // +0x0
    Object4_140abb210* m8; // +0x8
    Object5_140abb210* m10; // +0x10
    Object6_140abb210* m18; // +0x18
    Object7_140abb210* m20; // +0x20
    Object8_140abb210* m28; // +0x28
    Object9_140abb210* m30; // +0x30
    Object10_140abb210* m38; // +0x38
    Object11_140abb210* m40; // +0x40
    Object12_140abb210* m48; // +0x48
    Object15_140abb210* m50; // +0x50
};

struct Object2_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object3_140abb210
{
    uint8_t pad0[0x134];
    int m134; // +0x134
    uint8_t pad138[0xbb0];
    int mce8; // +0xce8
};

struct Object4_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object6_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object7_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object8_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object9_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object10_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object11_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object12_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object13_140abb210
{
    Object14_140abb210* m0; // +0x0
};

struct Object14_140abb210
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual unsigned char vf49();
};

struct Object15_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

extern Object3_140abb210* pPlayer_f;
extern void* DAT_1458d0780;
unsigned char Actor_IsOnMount(void*);
unsigned char PowerArmor_QActorInPowerArmor(void*);
unsigned char lambda_3aaf97cb_op_call(void*);
unsigned char lambda_33556d3a_op_call(void*);
unsigned char lambda_ffd5fc98_op_call(void*);
unsigned char lambda_34357358_op_call(void*);
unsigned char lambda_e3d1ba53_op_call(void*, void*);
Object13_140abb210* BSTCachedCalculation_op_call_7(void*);
unsigned char BSInputEnableManager_OtherEventEnabled(void*, int);

bool lambda_8d899252_op_call(Object_140abb210* apArg1)
{
    Object2_140abb210* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140abb210* value = apArg1->m0;
        apArg1->m0->m0 = (pPlayer_f->mce8 == 1);
        value->m1 = 1;
        value3 = value;
    }
    void* value48 = apArg1;
    if (value3->m0 == 0)
    {
        Object4_140abb210* value6 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4_140abb210* value4 = apArg1->m8;
            unsigned char result = lambda_3aaf97cb_op_call(&apArg1->m8->m8);
            value4->m0 = result;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value6 = value4;
        }
        void* value46 = apArg1;
        void* value47 = value6;
        if (value6->m0 == 0)
        {
            Object5_140abb210* value9 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5_140abb210* value7 = apArg1->m10;
                unsigned char result2 = lambda_ffd5fc98_op_call(&apArg1->m10->m8);
                value7->m0 = result2;
                if (value7->m1 == 0)
                {
                    value7->m1 = 1;
                }
                value9 = value7;
            }
            void* value44 = apArg1;
            void* value45 = value9;
            if (value9->m0 == 0)
            {
                Object6_140abb210* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6_140abb210* value10 = apArg1->m18;
                    unsigned char result3 = lambda_34357358_op_call(&apArg1->m18->m8);
                    value10->m0 = result3;
                    if (value10->m1 == 0)
                    {
                        value10->m1 = 1;
                    }
                    value12 = value10;
                }
                void* value42 = apArg1;
                void* value43 = value12;
                if (value12->m0 == 0)
                {
                    Object7_140abb210* value16 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7_140abb210* value13 = apArg1->m20;
                        apArg1->m20->m0 = ((((((unsigned int)pPlayer_f->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
                        value13->m1 = 1;
                        value16 = value13;
                    }
                    void* value20 = value12;
                    if (value16->m0 != 0)
                    {
                        Object8_140abb210* value19 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object8_140abb210* value17 = apArg1->m28;
                            unsigned char result4 = lambda_e3d1ba53_op_call(&apArg1->m28->m8, value16);
                            value17->m0 = result4;
                            if (value17->m1 == 0)
                            {
                                value17->m1 = 1;
                            }
                            value19 = value17;
                        }
                        if (value19->m0 == 0)
                        {
                            return true;
                        }
                        value20 = value19;
                    }
                    Object9_140abb210* value23 = apArg1->m30;
                    if (apArg1->m30->m1 == 0)
                    {
                        Object9_140abb210* value21 = apArg1->m30;
                        unsigned char result5 = lambda_33556d3a_op_call(&apArg1->m30->m8);
                        value21->m0 = result5;
                        if (value21->m1 == 0)
                        {
                            value21->m1 = 1;
                        }
                        value23 = value21;
                    }
                    void* value40 = apArg1;
                    void* value41 = value23;
                    if (value23->m0 == 0)
                    {
                        Object10_140abb210* value26 = apArg1->m38;
                        if (apArg1->m38->m1 == 0)
                        {
                            Object10_140abb210* value24 = apArg1->m38;
                            unsigned char result6 = Actor_IsOnMount(pPlayer_f);
                            value24->m0 = result6;
                            if (value24->m1 == 0)
                            {
                                value24->m1 = 1;
                            }
                            value26 = value24;
                        }
                        void* value38 = apArg1;
                        void* value39 = value26;
                        if (value26->m0 == 0)
                        {
                            Object11_140abb210* value29 = apArg1->m40;
                            if (apArg1->m40->m1 == 0)
                            {
                                Object11_140abb210* value27 = apArg1->m40;
                                unsigned char result7 = PowerArmor_QActorInPowerArmor(pPlayer_f);
                                value27->m0 = result7;
                                if (value27->m1 == 0)
                                {
                                    value27->m1 = 1;
                                }
                                value29 = value27;
                            }
                            void* value34 = value29;
                            if (value29->m0 != 0)
                            {
                                Object12_140abb210* value33 = apArg1->m48;
                                if (apArg1->m48->m1 == 0)
                                {
                                    Object12_140abb210* value30 = apArg1->m48;
                                    Object13_140abb210* result8 = (Object13_140abb210*)BSTCachedCalculation_op_call_7(apArg1->m48->m8);
                                    unsigned char result9 = result8->m0->vf49();
                                    value30->m0 = result9;
                                    if (value30->m1 == 0)
                                    {
                                        value30->m1 = 1;
                                    }
                                    value33 = value30;
                                }
                                if (value33->m0 != 0)
                                {
                                    return true;
                                }
                                value34 = value33;
                            }
                            Object15_140abb210* value37 = apArg1->m50;
                            if (apArg1->m50->m1 == 0)
                            {
                                Object15_140abb210* value35 = apArg1->m50;
                                unsigned char result10 = BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 2);
                                value35->m0 = result10;
                                if (value35->m1 == 0)
                                {
                                    value35->m1 = 1;
                                }
                                value37 = value35;
                            }
                            if (value37->m0 != 0)
                            {
                                return false;
                            }
                            value38 = value37;
                            value39 = value34;
                        }
                        value40 = value38;
                        value41 = value39;
                    }
                    value42 = value40;
                    value43 = value41;
                }
                value44 = value42;
                value45 = value43;
            }
            value46 = value44;
            value47 = value45;
        }
        value48 = value46;
    }
    return true;
}
}   // namespace f4m_140abb210

// @f4 0x140abb460
// <lambda_f36bc0b57b0f34e66cffe948de5f22ad>::operator()   hudrollovermodel.cpp:387
namespace f4m_140abb470 {
// A boolean worked out on first use and kept.  src: reasoned
template <class Source>
struct CachedFlag {
    void Set(bool newValue)
    {
        value = newValue;
        if (!known) {
            known = true;
        }
    }

    __forceinline const bool& Get()
    {
        if (!known) {
            Set(source.Compute());
        }
        return value;
    }

    bool value;
    bool known;
    Source source;
};

struct Item;
struct ItemList;
struct Checker;
struct FirstTest;
struct SecondTest;

extern ItemList* pPlayer_f;
Item** BSTCachedCalculation_op_call_7(void* holder);
bool PlayerCharacter_CanActivateAtADistance(ItemList* list, Item* item);
bool lambda_27307e64_op_call(FirstTest* test);
bool lambda_bca777f3_op_call(SecondTest* test);

// Checks whether the item held by the holder is in the list.  src: reasoned
struct ListedTest {
    bool Compute() { return PlayerCharacter_CanActivateAtADistance(pPlayer_f, *BSTCachedCalculation_op_call_7(holder)); }

    void* holder;
};

struct FirstTest {
    bool Compute() { return lambda_27307e64_op_call(this); }

    void* unknown00;
};

struct SecondTest {
    bool Compute() { return lambda_bca777f3_op_call(this); }

    void* unknown00;
};

const bool& BSTCachedCalculation_op_call_9(void* flag);
const bool& BSTCachedCalculation_op_call_17(void* flag);
const bool& BSTCachedCalculation_op_call_18(void* flag);
const bool& BSTCachedCalculation_op_call_19(void* flag);
const bool& BSTCachedCalculation_op_call_20(void* flag);
const bool& BSTCachedCalculation_op_call_21(void* flag);

// A set of conditions, each worked out once.  src: reasoned
struct Conditions {
    bool lambda_f36bc0b5_op_call();

    void* flag00;
    void* flag08;
    void* flag10;
    void* flag18;
    void* flag20;
    void* flag28;
    CachedFlag<ListedTest>* listed;
    CachedFlag<FirstTest>* first;
    CachedFlag<SecondTest>* second;
};

// Combines the conditions into one answer.
bool Conditions::lambda_f36bc0b5_op_call()
{
    return !BSTCachedCalculation_op_call_9(flag00) || BSTCachedCalculation_op_call_17(flag08) ||
           (!BSTCachedCalculation_op_call_18(flag10) && BSTCachedCalculation_op_call_19(flag18) && (BSTCachedCalculation_op_call_20(flag20) || BSTCachedCalculation_op_call_21(flag28))) ||
           listed->Get() || (first->Get() && second->Get());
}
}   // namespace f4m_140abb470

// @f4 0x140abb5c0
// <lambda_f869debaeec46f69b86f8ad22d64165d>::operator()   hudrollovermodel.cpp:397
namespace f4m_140abb5d0 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);
uint64_t lambda_8d899252_op_call(uint64_t);
uint64_t lambda_f36bc0b5_op_call(uint64_t);
uint64_t lambda_235c8588_op_call(uint64_t);
uint64_t BSTCachedCalculation_op_call_9(uint64_t);
uint64_t lambda_803b1499_op_call(uint64_t);
uint64_t BSTCachedCalculation_op_call_14(uint64_t);

uint8_t lambda_f869deba_op_call(uint64_t *argument1)

{
  uint8_t *destination1;
  char value2;
  int64_t *value3;
  char *destination4;
  int64_t value5;
  
  value3 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*argument1));
  if (*value3 != 0) {
    destination4 = (char *)argument1[1];
    if (destination4[1] == '\0') {
      value2 = (char)(lambda_8d899252_op_call((uint64_t)(destination4 + 8)));
      *destination4 = value2;
      if (destination4[1] == '\0') {
        destination4[1] = '\x01';
      }
    }
    if (*destination4 == '\0') {
      destination4 = (char *)argument1[2];
      if (destination4[1] == '\0') {
        value2 = (char)(lambda_f36bc0b5_op_call((uint64_t)(destination4 + 8)));
        *destination4 = value2;
        if (destination4[1] == '\0') {
          destination4[1] = '\x01';
        }
      }
      if (*destination4 != '\0') {
        destination4 = (char *)argument1[3];
        if (destination4[1] == '\0') {
          value2 = (char)(lambda_235c8588_op_call((uint64_t)(destination4 + 8)));
          *destination4 = value2;
          if (destination4[1] == '\0') {
            destination4[1] = '\x01';
          }
        }
        if (*destination4 != '\0') {
          destination1 = (uint8_t *)argument1[4];
          if (destination1[1] == 0) {
            value3 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*(uint64_t *)(destination1 + 8)));
            *destination1 = (uint8_t)(*(uint32_t *)(*value3 + 0x10) >> 0x17) & 1;
            if (destination1[1] == 0) {
              destination1[1] = 1;
            }
          }
          if ((*destination1 != 0) && (destination4 = (char *)BSTCachedCalculation_op_call_9((uint64_t)(argument1[5])), *destination4 == '\0')) {
            return static_cast<uint8_t>(0);
          }
          destination4 = (char *)argument1[6];
          if (destination4[1] == '\0') {
            value2 = (char)(lambda_803b1499_op_call((uint64_t)(destination4 + 8)));
            *destination4 = value2;
            if (destination4[1] == '\0') {
              destination4[1] = '\x01';
            }
          }
          if (*destination4 == '\0') {
            destination4 = (char *)argument1[7];
            if (destination4[1] == '\0') {
              value5 = BSTCachedCalculation_op_call_14((uint64_t)(*(uint64_t *)(destination4 + 8)));
              *destination4 = *(short *)(value5 + 8) != 0;
              if (destination4[1] == '\0') {
                destination4[1] = '\x01';
              }
            }
            if (*destination4 != '\0') {
              return static_cast<uint8_t>(1);
            }
          }
        }
      }
    }
  }
  return static_cast<uint8_t>(0);
}
}   // namespace f4m_140abb5d0

// @f4 0x140abba10
// <lambda_f9cf8c493007a86a599fa5a389cc1725>::operator()   hudrollovermodel.cpp:439
namespace f4m_140abba20 {
// src: PC_PDB_2019 0x140abba20

struct PipboyManager_140abba20
{
    uint8_t unk00;                       
};

extern PipboyManager_140abba20* DAT_1459d9dd0;

bool PipboyManager_QPipboyActive(PipboyManager_140abba20* manager);

struct EventData_140abba20
{
    uint8_t value;                       
    uint8_t initialized;                 
};

EventData_140abba20& BSTCachedCalculation_op_call(void* sink);
EventData_140abba20& BSTCachedCalculation_op_call_23(void* sink);

bool lambda_a7aca241_op_call(void* target);
bool lambda_4fb85a08_op_call(void* target);
bool lambda_34357358_op_call(void* target);
bool lambda_ffd5fc98_op_call(void* target);
bool lambda_d446bb1e_op_call(void* target);
bool lambda_f869deba_op_call(void* target);

struct QueryResult_140abba20
{
    uint64_t unk00;                      
    uint8_t flag;                        
};

QueryResult_140abba20* BSTCachedCalculation_op_call_22(void* sink);

struct LazyBool_140abba20
{
    uint8_t value;                       
    uint8_t computed;                    
    uint16_t unk02;                      
    uint32_t unk04;                      
    union
    {
        void* object;                    
        uint8_t storage;                 
    };
};

static inline void CompleteLazy_140abba20(LazyBool_140abba20* lazy, uint8_t value)
{
    lazy->value = value;
    if (!lazy->computed)
        lazy->computed = 1;
}

struct Conditions_140abba20
{
    LazyBool_140abba20* pipboy;          
    LazyBool_140abba20* eventA;          
    LazyBool_140abba20* conditionC;      
    LazyBool_140abba20* eventB;          
    LazyBool_140abba20* conditionE;      
    LazyBool_140abba20* conditionF;      
    LazyBool_140abba20* conditionG;      
    LazyBool_140abba20* conditionH;      
    LazyBool_140abba20* conditionI;      
    LazyBool_140abba20* conditionJ;      
};

bool lambda_f9cf8c49_op_call(Conditions_140abba20* conditions)
{
    LazyBool_140abba20* lazy = conditions->pipboy;
    if (!lazy->computed)
    {
        PipboyManager_140abba20* manager = DAT_1459d9dd0;
        uint8_t value = manager != 0 && PipboyManager_QPipboyActive(manager);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->eventA;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_op_call(lazy->object).initialized &&
                        BSTCachedCalculation_op_call(lazy->object).value != 0;
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->conditionC;
    if (!lazy->computed)
    {
        uint8_t value = lambda_a7aca241_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->eventB;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_op_call_23(lazy->object).initialized &&
                        BSTCachedCalculation_op_call_23(lazy->object).value != 0;
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->conditionE;
    if (!lazy->computed)
    {
        uint8_t value = lambda_4fb85a08_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->conditionF;
    if (!lazy->computed)
    {
        uint8_t value = lambda_34357358_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_true;

    lazy = conditions->conditionG;
    if (!lazy->computed)
    {
        uint8_t value = lambda_ffd5fc98_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
    {
        lazy = conditions->conditionH;
        if (!lazy->computed)
        {
            uint8_t value = lambda_d446bb1e_op_call(&lazy->storage);
            CompleteLazy_140abba20(lazy, value);
        }
        if (!lazy->value)
            goto exit_true;
    }

    lazy = conditions->conditionI;
    if (!lazy->computed)
    {
        uint8_t value = lambda_f869deba_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_true;

    lazy = conditions->conditionJ;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_op_call_22(lazy->object)->flag;
        CompleteLazy_140abba20(lazy, value);
    }
    if (!lazy->value)
        goto exit_false;
    goto exit_true;
exit_true:
    return true;
exit_false:
    return false;
}
}   // namespace f4m_140abba20

// @f4 0x140abca20
// <lambda_6153a36288bcbe2d7dd816bbcfd31b3a>::operator()   hudrollovermodel.cpp:638
namespace f4m_140abca30 {
typedef uint64_t code_t(...);

extern uint64_t DAT_14372fcf8;
int64_t * BSTCachedCalculation_op_call_7(int64_t *a1);
int64_t * BSTCachedCalculation_op_call_31(int64_t *a1);

bool lambda_6153a362_op_call(uint64_t *a1)
{
  char *pc1;
  uint8_t *_Str2;
  uint64_t *pu3;
  int64_t l4;
  int64_t *pl5;
  char *_Str1;
  bool b6;

  pu3 = (uint64_t *)BSTCachedCalculation_op_call_7((int64_t *)(*a1));
  l4 = (**(code_t **)(*(int64_t *)*pu3 + 0x5b0))(*pu3);
  if (l4 != 0) {
    _Str2 = (uint8_t *)(DAT_14372fcf8);
    pl5 = (int64_t *)BSTCachedCalculation_op_call_31((int64_t *)(a1[1]));
    pc1 = (char *)*pl5;
    _Str1 = "";
    if (pc1 != (char *)0x0) {
      _Str1 = pc1;
    }
    b6 = false;
    if (_Str2 != (uint8_t *)0x0) {
      if (_stricmp(_Str1, (const char *)_Str2) == 0) {
        b6 = true;
      }
    } else if (pc1 == (char *)0x0) {
      b6 = true;
    }
    if (b6) {
      return true;
    }
  }
  return false;
}
}   // namespace f4m_140abca30

// @f4 0x140abcb40
// <lambda_ea7887a4a5a5b7f81780546e0fc515d0>::operator()   hudrollovermodel.cpp:641
namespace f4m_140abcb50 {
struct Sub_140abcb50 { char pad[8]; };
struct Item_140abcb50 { char pad[8]; };

bool lambda_2d8a3232_op_call(void* sub);
bool lambda_6153a362_op_call(void* sub);
Item_140abcb50** BSTCachedCalculation_op_call_7(void* owner);
bool TESObjectREFR_IsCrimeToActivate(Item_140abcb50* item);

struct Lazy_140abcb50 {
    bool value;
    bool valid;
    char pad[6];
    Sub_140abcb50 sub;
};

struct Owner_140abcb50 {
    Lazy_140abcb50* condA;
    void* owner;
    Lazy_140abcb50* condB;

    bool lambda_ea7887a4_op_call();
};

bool Owner_140abcb50::lambda_ea7887a4_op_call() {
    Lazy_140abcb50* a = condA;
    if (!a->valid) {
        bool v = lambda_2d8a3232_op_call(&a->sub);
        a->value = v;
        if (!a->valid) a->valid = true;
    }
    if (!a->value) {
        if (*BSTCachedCalculation_op_call_7(owner) != 0) {
            Lazy_140abcb50* b = condB;
            if (!b->valid) {
                bool v = lambda_6153a362_op_call(&b->sub);
                b->value = v;
                if (!b->valid) b->valid = true;
            }
            if (!b->value && TESObjectREFR_IsCrimeToActivate(*BSTCachedCalculation_op_call_7(owner))) return true;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140abcb50

// @f4 0x140abceb0
// <lambda_8022aa1ecef21b90f81b2e7ef14cf80a>::operator()   hudrollovermodel.cpp:715
namespace f4m_140abcec0 {
enum CrosshairMode
{
    INVALID = 0,
    HOLSTERED = 1,
    MELEE = 2,
    HAND_TO_HAND = 3,
    GUN = 4,
    ADS_NO_SCOPE = 5,
    ADS = 6,
    COMMAND = 7,
    ACTIVATE = 8
};

template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

template <class TFunctor>
class BSTCachedCalculation;

class HUDRolloverModel;
class lambda_93f6bb602d78c5515970ab71c23b7e0a;
class lambda_e9b5912bfaf07e2906df034070109dc4;
class lambda_5a817c840c9f9d8a8a0880b297b4e4ed;
class lambda_4fb85a08f9654f1b5e6f6ea5af460f37;
class lambda_34357358392e405b1fc4c5107cadc693;
class lambda_d446bb1e501fc3edb675fd42c15d57eb;
class lambda_f869debaeec46f69b86f8ad22d64165d;
class lambda_4a847f2b1b62f6b42ea0048b4261237a;
class lambda_ffd5fc989af2362490fe5078ce0c7b78;
class lambda_cbd5779dc508b30efb9b5e3d90f1c272;
class lambda_46d9b811a0317e3fbecbfe2986656634;
class lambda_b9f595b149132af044412d54a73e03d1;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_6a9bf61a07403d15e32d451c0a13a74c;
class lambda_de2e78296680cee40c0ba07f7abfa906;

bool lambda_a7aca241_op_call(const class lambda_a7aca2418be375bbf678a8f5ed5d5859* apClosure);

class lambda_a7aca2418be375bbf678a8f5ed5d5859
{
public:
    bool operator()() const;
    HUDRolloverModel* __this;
};

template <>
class BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_a7aca241_op_call(&Functor));
        return this->QValue();
    }
    lambda_a7aca2418be375bbf678a8f5ed5d5859 Functor;
};

bool lambda_f9cf8c49_op_call(const class lambda_f9cf8c493007a86a599fa5a389cc1725* apClosure);

class lambda_f9cf8c493007a86a599fa5a389cc1725
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_93f6bb602d78c5515970ab71c23b7e0a>& pipboyActive;
    BSTCachedCalculation<lambda_e9b5912bfaf07e2906df034070109dc4>& rolloverSuppressed;
    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_5a817c840c9f9d8a8a0880b297b4e4ed>& showingCompanionMenu;
    BSTCachedCalculation<lambda_4fb85a08f9654f1b5e6f6ea5af460f37>& dialogueRefUsed;
    BSTCachedCalculation<lambda_34357358392e405b1fc4c5107cadc693>& useMultiActivateButtons;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_d446bb1e501fc3edb675fd42c15d57eb>& suppressCommandText;
    BSTCachedCalculation<lambda_f869debaeec46f69b86f8ad22d64165d>& useActivateText;
    BSTCachedCalculation<lambda_4a847f2b1b62f6b42ea0048b4261237a>& useAutoLoadDoorText;
};

template <>
class BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_f9cf8c49_op_call(&Functor));
        return this->QValue();
    }
    lambda_f9cf8c493007a86a599fa5a389cc1725 Functor;
};

class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
};

template <>
class BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }
    lambda_ffd5fc989af2362490fe5078ce0c7b78 Functor;
};

bool lambda_cbd5779d_op_call(const lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak;
};

template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_cbd5779d_op_call(&Functor));
        return this->QValue();
    }
    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor;
};

bool lambda_46d9b811_op_call(const lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent;
};

template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_46d9b811_op_call(&Functor));
        return this->QValue();
    }
    lambda_46d9b811a0317e3fbecbfe2986656634 Functor;
};

bool lambda_b9f595b1_op_call(const lambda_b9f595b149132af044412d54a73e03d1* apClosure);

class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;
};

template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_b9f595b1_op_call(&Functor));
        return this->QValue();
    }
    lambda_b9f595b149132af044412d54a73e03d1 Functor;
};

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    uint8_t unknown00C[0x4];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int QIndex() const { return uiIndex; }
private:
    unsigned int uiIndex;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        bool GetFlags(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
        uint8_t unknown010[0x100];
        unsigned int uiFlags;
        uint8_t unknown114[0x23];
        char eType;
    };
    uint8_t unknown068[0x130];
    InstanceData WeaponData;
};

enum WEAPON_STATE
{
    WEAPON_SHEATHED = 0,
    WEAPON_WANT_TO_DRAW = 1,
    WEAPON_DRAWING = 2,
    WEAPON_DRAWN = 3,
    WEAPON_WANT_TO_SHEATH = 4,
    WEAPON_SHEATHING = 5,
    WEAPON_STATE_COUNT = 6
};

enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

class ActorState
{
public:
    WEAPON_STATE GetWeaponState() const { return WEAPON_STATE(nWeaponState); }
    GUN_STATE QGunState() const { return GUN_STATE(nGunState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t unknown008[0x10];
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter : public Actor
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class lambda_8022aa1ecef21b90f81b2e7ef14cf80a
{
public:
    CrosshairMode operator()() const;

    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725>& showRollover;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
};

// src: PC_PDB_2019 0x140abcec0
CrosshairMode lambda_8022aa1ecef21b90f81b2e7ef14cf80a::operator()() const
{
    CrosshairMode mode = ACTIVATE;
    if (pickRefIsQuickContainer())
    {
        mode = ACTIVATE;
    }
    else if (showRollover())
    {
        if (useCommandText() && hasActorDoingPlayerCommand() && (!playerShouldActivate() || inRoboticsExpertCommandMode()))
        {
            mode = COMMAND;
        }
        else
        {
            mode = ACTIVATE;
        }
    }
    else
    {
        BGSObjectInstanceT<TESObjectWEAP> weaponInstance = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        const WEAPON_STATE state = pPlayer->GetWeaponState();
        // Q14: Bind the base pointer after the first state read so VC11
        // reloads the packed state only on the ranged crosshair path.
        const ActorState* playerState = pPlayer.m_pObject;
        if (state != WEAPON_WANT_TO_DRAW && state != WEAPON_DRAWING && state != WEAPON_DRAWN)
        {
            mode = HOLSTERED;
        }
        else
        {
            TESObjectWEAP* pWeapon = weaponInstance.QObject();
            if (!pWeapon)
            {
                mode = HAND_TO_HAND;
            }
            else if (static_cast<unsigned int>(pWeapon->WeaponData.eType + 1) <= 7)
            {
                mode = MELEE;
            }
            else
            {
                const bool sighted = playerState->QGunState() == GUN_STATE_SIGHTED ||
                                     playerState->QGunState() == GUN_STATE_FIRING_SIGHTED;
                if (sighted)
                {
                    const TESObjectWEAP::InstanceData* pInstanceData = weaponInstance.QInstanceData();
                    mode = (pInstanceData ? pInstanceData->GetFlags(0x200000)
                                          : pWeapon->WeaponData.GetFlags(0x200000)) ? ADS : ADS_NO_SCOPE;
                }
                else
                {
                    mode = GUN;
                }
            }
        }
    }
    return mode;
}
}   // namespace f4m_140abcec0

// @f4 0x140ac6410
// BSTCachedCalculation<<lambda_074410dcc3ce31d6802da231c5da58b1> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6420 {
// addr: 0x140a9e540
// src: reasoned from disassembly; PC_PDB_2019 0x140a9e540 (cached calculation call operator)

struct BSHandleRefObject_140a9e540 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140a9e540 {
    char pad00[0x20];
    BSHandleRefObject_140a9e540 handleRef;
};

struct NiPointer_140a9e540 {
    TESObjectREFR_140a9e540* m_pObject;
};

struct CachedHandle_140a9e540 {
    uint32_t value;
    bool valid;
    void* source;
};

struct CachedCalc_140a9e540 {
    NiPointer_140a9e540 result;
    bool initialized;
    CachedHandle_140a9e540* cache;
};

uint32_t lambda_f68d4242_op_call(void* source, uint32_t* out) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer(CachedHandle_140a9e540* handle, NiPointer_140a9e540& out) throw();

CachedCalc_140a9e540* BSTCachedCalculation_op_call_7(CachedCalc_140a9e540* self)
{
    if (!self->initialized) {
        CachedHandle_140a9e540* c = self->cache;
        if (!c->valid) {
            uint32_t v;
            lambda_f68d4242_op_call(c->source, &v);
            uint8_t* raw = reinterpret_cast<uint8_t*>(c);
            if (!raw[4]) {
                c->value = v;
                raw[4] = 1;
            } else {
                c->value = v;
            }
        }
        NiPointer_140a9e540 np;
        np.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(c, np);
        if (self->initialized) {
            TESObjectREFR_140a9e540* old = self->result.m_pObject;
            if (old != np.m_pObject) {
                if (np.m_pObject)
                    _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
                self->result.m_pObject = np.m_pObject;
                if (old) {
                    BSHandleRefObject_140a9e540* r = &old->handleRef;
                    if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
        } else {
            self->result.m_pObject = np.m_pObject;
            if (np.m_pObject)
                _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
            self->result.m_pObject = np.m_pObject;
            self->initialized = true;
        }
        if (np.m_pObject) {
            BSHandleRefObject_140a9e540* r = &np.m_pObject->handleRef;
            if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                r->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140ac6420

// @f4 0x140ac8160
// BSTCachedCalculation<<lambda_b74c8fcc508ca4ea192195472335efb7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8170 {
// _lambda_b74c8fcc508ca4ea192195472335efb7_: computes the value (its type has no name in C++).
struct Calculationb74c8fcc508ca4ea192195472335efb7 {
    void* owner;  // the captured object

    // _lambda_b74c8fcc508ca4ea192195472335efb7_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_b74c8fcc_op_call();
};

// BSTCachedCalculation<_lambda_b74c8fcc508ca4ea192195472335efb7_>: a value computed on first use.
struct CachedCalculationb74c8fcc508ca4ea192195472335efb7 {
    bool value;
    bool cached;
    Calculationb74c8fcc508ca4ea192195472335efb7 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_78();
};

// Computes the value the first time and returns it.
bool& CachedCalculationb74c8fcc508ca4ea192195472335efb7::BSTCachedCalculation_op_call_78()
{
    if (!cached) {
        value = calculation.lambda_b74c8fcc_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140ac8170

// @f4 0x140ac81a0
// BSTCachedCalculation<<lambda_b9f595b149132af044412d54a73e03d1> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac81b0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_79();
};

uint8_t lambda_b9f595b1_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_79()
{
    if (!ready) {
        value = lambda_b9f595b1_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac81b0

// @f4 0x140ac81e0
// BSTCachedCalculation<<lambda_bb72c6e1fe0f1443b9bb903d69141079> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac81f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_80();
};

uint8_t lambda_bb72c6e1_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_80()
{
    if (!ready) {
        value = lambda_bb72c6e1_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac81f0

// @f4 0x140ac8220
// BSTCachedCalculation<<lambda_bca777f3c00622c7e7aaadeb627bd563> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8230 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_81();
};

uint8_t lambda_bca777f3_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_81()
{
    if (!ready) {
        value = lambda_bca777f3_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8230

// @f4 0x140ac8300
// BSTCachedCalculation<<lambda_bda0d8e55fea561367ddbfd65363851c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8310 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_84();
};

uint8_t lambda_bda0d8e5_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_84()
{
    if (!ready) {
        value = lambda_bda0d8e5_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8310

// @f4 0x140ac84a0
// BSTCachedCalculation<<lambda_cbd5779dc508b30efb9b5e3d90f1c272> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac84b0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_88();
};

uint8_t lambda_cbd5779d_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_88()
{
    if (!ready) {
        value = lambda_cbd5779d_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac84b0

// @f4 0x140ac8770
// BSTCachedCalculation<<lambda_d0d58322d3b4799b11583f63f6222ee9> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8780 {
extern "C" uint32_t lambda_f68d4242_op_call(void* self, uint32_t* out);

struct Cls_140a9eec0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls_140a9eec0* BSTCachedCalculation_op_call_91(Cls_140a9eec0* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        lambda_f68d4242_op_call(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac8780

// @f4 0x140ac87f0
// BSTCachedCalculation<<lambda_d446bb1e501fc3edb675fd42c15d57eb> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8800 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_93();
};

uint8_t lambda_d446bb1e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_93()
{
    if (!ready) {
        value = lambda_d446bb1e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8800

// @f4 0x140ac8ac0
// BSTCachedCalculation<<lambda_e3d1ba53a9d64074add6ec78ca67f6ae> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8ad0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_96();
};

uint8_t lambda_e3d1ba53_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_96()
{
    if (!ready) {
        value = lambda_e3d1ba53_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8ad0

// @f4 0x140ac8b50
// BSTCachedCalculation<<lambda_ea3ec6694dec976227db15d9208de618> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8b60 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_98();
};

uint8_t lambda_ea3ec669_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_98()
{
    if (!ready) {
        value = lambda_ea3ec669_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8b60

// @f4 0x140ac8b90
// BSTCachedCalculation<<lambda_ea7887a4a5a5b7f81780546e0fc515d0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8ba0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_99();
};

uint8_t lambda_ea7887a4_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_99()
{
    if (!ready) {
        value = lambda_ea7887a4_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8ba0

// @f4 0x140ac9000
// BSTCachedCalculation<<lambda_f36bc0b57b0f34e66cffe948de5f22ad> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9010 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_102();
};

uint8_t lambda_f36bc0b5_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_102()
{
    if (!ready) {
        value = lambda_f36bc0b5_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9010

// @f4 0x140ac9040
// BSTCachedCalculation<<lambda_f4087031aa2597e0d7c431c310137444> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9050 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_103();
};

uint8_t lambda_f4087031_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_103()
{
    if (!ready) {
        value = lambda_f4087031_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9050

// @f4 0x140ac9080
// BSTCachedCalculation<<lambda_f869debaeec46f69b86f8ad22d64165d> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9090 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_104();
};

uint8_t lambda_f869deba_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_104()
{
    if (!ready) {
        value = lambda_f869deba_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9090

// @f4 0x140ac90c0
// BSTCachedCalculation<<lambda_f9cf8c493007a86a599fa5a389cc1725> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac90d0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_105();
};

uint8_t lambda_f9cf8c49_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_105()
{
    if (!ready) {
        value = lambda_f9cf8c49_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac90d0

// @f4 0x140ac91b0
// BSTCachedCalculation<<lambda_ffd5fc989af2362490fe5078ce0c7b78> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac91c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_108();
};

uint8_t lambda_ffd5fc98_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_108()
{
    if (!ready) {
        value = lambda_ffd5fc98_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac91c0

// @f4 0x142a81500
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a81510 {
// A 3x4 orientation transform stored as three rows of four floats.
struct Transform {
    float r0c0, r0c1, r0c2, r0c3;
    float r1c0, r1c1, r1c2, r1c3;
    float r2c0, r2c1, r2c2, r2c3;
};

extern "C" {
extern Transform Render_Matrix3x4_Identity;
}

// Reset the transform to the identity orientation.  // src: RTTI of the global transform object
void init_Identity()
{
    uint64_t z = 0;
    *(uint64_t*)&Render_Matrix3x4_Identity.r0c0 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r1c0 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r2c2 = z;
    Render_Matrix3x4_Identity.r0c0 = 1.0f;
    Render_Matrix3x4_Identity.r1c1 = 1.0f;
    Render_Matrix3x4_Identity.r2c2 = 1.0f;
    *(uint64_t*)&Render_Matrix3x4_Identity.r0c2 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r1c2 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r2c0 = z;
}
}   // namespace f4m_142a81510

// @f4 0x142a815a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a815b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a815b0

// @f4 0x142bcb0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcb0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bcb0b0
