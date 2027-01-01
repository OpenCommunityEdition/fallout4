#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstring>

// @f4 0x1421c35d0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,bool>::~DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,bool>
namespace f4m_1421c35e0 {
// src: PC_PDB_2019 0x1421c35e0

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    ASStringNode* pPrev;    // 0x00
    ASStringNode* pNext;    // 0x08
    char*         pData;    // 0x10
    int           RefCount; // 0x18

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;    // 0x00

    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

template <class A1, class A2, class A3>
class DefArgs3
{
public:
    ASString Arg1;  // 0x00
    ASString Arg2;  // 0x08

    ~DefArgs3();
};

template <class A1, class A2, class A3>
DefArgs3<A1, A2, A3>::~DefArgs3()
{
}

template class DefArgs3<ASString const&, ASString const&, bool>;

} } }
}   // namespace f4m_1421c35e0

// @f4 0x1421c3650
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>::~DefArgs3<Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>
namespace f4m_1421c3660 {
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() {
        ASStringNode* pnode = pNode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
template <class T> struct ArgType { typedef T type; };
template <class T> struct ArgType<const T&> { typedef T type; };
template <class T1, class T2, class T3>
struct DefArgs3 {
    ~DefArgs3();
    typename ArgType<T1>::type _1;   // 00
    typename ArgType<T2>::type _2;   // 08
    typename ArgType<T3>::type _3;   // 10
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421c3660
template <>
AS3::DefArgs3<const ASString&, bool, const AS3::Value&>::~DefArgs3() {
}
}   // namespace f4m_1421c3660

// @f4 0x1421c3dc0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASSt
namespace f4m_1421c3dd0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1() {}

private:
    unsigned char m_pad[0x10];
    ASString m_value;   // +0x10
};

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2() {}

private:
    ASString m_value;   // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3dd0
template class Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::Value const*,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>;
}   // namespace f4m_1421c3dd0
