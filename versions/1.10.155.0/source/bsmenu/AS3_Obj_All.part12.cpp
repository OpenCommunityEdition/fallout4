#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>

// @f4 0x142169c00
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::ASString const &>::~UnboxArgV1<double,Scaleform::GFx::ASString const &>
namespace f4m_142169c10 {
namespace Scaleform { namespace GFx {
class ASStringNode { public: void Release() { if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); uint64_t unk00; uint64_t unk08; uint64_t unk10; int RefCount; };
class ASString { public: ~ASString() { pNode->Release(); } ASStringNode* pNode; };
namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3, kNumber = 4 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(double v) { VNumber = v; }
        double VNumber;
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void SetNumber(double v) {
        Flags = (Flags & ~kKindMask) | kNumber;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
double GFx_NumberUtil_NaN();   // NumberUtil::POSITIVE_INFINITY (folded)
namespace Instances { namespace fl {
class Date { public: virtual ~Date(); };
}}
namespace Instances { namespace fl_events {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class KeyboardEvent : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r() {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
template <>
class UnboxArgV0<double> {
public:
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetNumber(r);
    }
    VM& vm;
    Value& result;
    double r;
};
template <class T, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<double, const ASString&> : public UnboxArgV0<double> {
public:
    ~UnboxArgV1();
    ASString a0;   // 18
};

// src: PC_PDB_2019 0x142169c10
UnboxArgV1<double, const ASString&>::~UnboxArgV1() {
}
}   // namespace f4m_142169c10
