#include "f4_common.h"


// 1.10.163: 0x14141a550
namespace f4m_14141a550 {
// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char DAT_142db0ea8[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl_14141a550 {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl_14141a550(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl_14141a550::FuncImpl_14141a550(const Lambda& callee)
    : m_pVTable(DAT_142db0ea8), m_callee(callee)
{
}
}   // namespace f4m_14141a550

// 1.10.163: 0x14141a840
namespace f4m_14141a840 {
void FUN_141b41d70(void*);
void* FUN_14141a840(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14141a840

// 1.10.163: 0x14141a870
namespace f4m_14141a870 {
void FUN_141b41d70(void*);
void* FUN_14141a870(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14141a870

// 1.10.163: 0x14141a8a0
namespace f4m_14141a8a0 {
// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char DAT_142db0ea8[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl::FuncImpl(const Lambda& callee)
    : m_pVTable(DAT_142db0ea8), m_callee(callee)
{
}
}   // namespace f4m_14141a8a0

// 1.10.163: 0x14141ace0
namespace f4m_14141ace0 {
void FUN_14141c3c0(void* apThis);

void* FUN_14141ace0(void* apThis)
{
	FUN_14141c3c0(apThis);
	return apThis;
}
}   // namespace f4m_14141ace0

// 1.10.163: 0x14141ade0
namespace f4m_14141ade0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char DAT_142db0ea8[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl_14141ade0 {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl_14141ade0(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl_14141ade0::FuncImpl_14141ade0(const Lambda& callee)
    : m_pVTable(DAT_142db0ea8), m_callee(callee)
{
}
}   // namespace f4m_14141ade0
