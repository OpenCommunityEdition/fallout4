#pragma once
#include "scaleform/gfx/as3/as3_value.h"

namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class VSBase {
public:
    typedef Scaleform::GFx::AS3::Value ValueType;
    VSBase(Scaleform::GFx::AS3::Value * pstack) : pCurrent(pstack - 1), pStack(pstack) { }
    Scaleform::GFx::AS3::Value * GetCurrent() const { return pCurrent; }
    unsigned __int64 GetSize() const;
    Scaleform::GFx::AS3::Value & Top0() const { return *pCurrent; }
    Scaleform::GFx::AS3::Value & Top1() const { return *(pCurrent - 1); }
    Scaleform::GFx::AS3::Value & TopN(unsigned short n) const { return *(pCurrent - n); }
    Scaleform::GFx::AS3::Value & Back() { return *pCurrent; }
    const Scaleform::GFx::AS3::Value & Back() const { return *pCurrent; }
    void PushBack(unsigned int);
    void PushBack(const Scaleform::GFx::AS3::Value & v) {
        ++pCurrent;
        ::new (pCurrent) Value(v);
    }

    void PushBack();
    void PickPushBack(Scaleform::GFx::AS3::Value & v) {
        ++pCurrent;
        ::new (pCurrent) Value(v, PickValue);
    }

    void PushBackNRC(Scaleform::GFx::AS3::Value & v) {
        ++pCurrent;
        ::new (pCurrent) Value(v, Value::NotRefCounted);
    }

    void PopBack(unsigned int num) {
        while (num--)
            PopBack();
    }

    void PopBack() {
        pCurrent->Release();
        --pCurrent;
    }

    void PopBack2() {
        PopBack();
        PopBack();
    }

    void PopBack3() {
        PopBack();
        PopBack();
        PopBack();
    }

    void Release0() { --pCurrent; }
    void ReleaseN(unsigned __int64 n) { pCurrent -= n; }
    void Acquire1() {
        ++pCurrent;
        *reinterpret_cast<UInt64 *>(pCurrent) = Value::kUndefined;
    }

    void SwapTop() { Top0().Swap(Top1()); }
protected:
    Scaleform::GFx::AS3::Value * pCurrent;  // 0x0
    Scaleform::GFx::AS3::Value * pStack;  // 0x8
};

class ValueStack : public Scaleform::GFx::AS3::VSBase {
public:
    struct Page {
        unsigned short ReservationNum;  // 0x0
        unsigned short PageSize;  // 0x2
        Scaleform::GFx::AS3::Value * pFirst;  // 0x8
        Scaleform::GFx::AS3::Value * pCurrent;  // 0x10
        Scaleform::GFx::AS3::ValueStack::Page * pNext;  // 0x18
        Scaleform::GFx::AS3::ValueStack::Page * pPrev;  // 0x20
        Scaleform::GFx::AS3::Value Values[1];  // 0x28
    };
    typedef Scaleform::GFx::AS3::Value ValueType;
    ValueStack();
    ~ValueStack();
    void Reserve(unsigned short);
    void ReleaseReserved(Scaleform::GFx::AS3::Value *);
    void PopReserved(Scaleform::GFx::AS3::Value *, bool);
    Scaleform::GFx::AS3::Value * GetFirst() const { return pStack; }
private:
    Scaleform::GFx::AS3::ValueStack::Page * AllocPage(unsigned short);
    Scaleform::GFx::AS3::ValueStack::Page * NewPage(unsigned short);
    Scaleform::GFx::AS3::ValueStack::Page * pCurrentPage;  // 0x10
    Scaleform::GFx::AS3::ValueStack::Page * pReserved;  // 0x18
};

class VRFBase {
public:
    typedef Scaleform::GFx::AS3::Value ValueType;
    VRFBase(Scaleform::GFx::AS3::Value * prf, unsigned short reservedNum) : ReservedNum(reservedNum), pRF(prf) { }
    Scaleform::GFx::AS3::Value & operator[](unsigned __int64 ind) { return pRF[ind]; }
    const Scaleform::GFx::AS3::Value & operator[](unsigned __int64 ind) const { return pRF[ind]; }
    Scaleform::GFx::AS3::Value & At(unsigned __int64 ind) { return pRF[ind]; }
    const Scaleform::GFx::AS3::Value & At(unsigned __int64 ind) const { return pRF[ind]; }
protected:
    unsigned short ReservedNum;  // 0x0
    Scaleform::GFx::AS3::Value * pRF;  // 0x8
};

class ValueRegisterFile : public Scaleform::GFx::AS3::VRFBase {
public:
    struct Page {
        unsigned short PopSize() {
            --CurrPos;
            return reinterpret_cast<unsigned short *>(&Values[PageSize])[CurrPos];
        }

        void PushSize(unsigned short size) {
            reinterpret_cast<unsigned short *>(&Values[PageSize])[CurrPos] = size;
            ++CurrPos;
        }

        unsigned short CurrPos;  // 0x0
        unsigned short PageSize;  // 0x2
        unsigned short ReservedNum;  // 0x4
        Scaleform::GFx::AS3::Value * pCurrent;  // 0x8
        Scaleform::GFx::AS3::ValueRegisterFile::Page * pNext;  // 0x10
        Scaleform::GFx::AS3::ValueRegisterFile::Page * pPrev;  // 0x18
        Scaleform::GFx::AS3::Value Values[1];  // 0x20
    };
    typedef Scaleform::GFx::AS3::Value ValueType;
    ValueRegisterFile();
    ~ValueRegisterFile();
    void Reserve(unsigned short);
    void ReleaseReserved(unsigned short);
    unsigned short GetSize() const { return static_cast<unsigned short>(ReservedNum - (pRF - pCurrentPage->Values)); }
private:
    Scaleform::GFx::AS3::ValueRegisterFile::Page * AllocPage(unsigned short);
    Scaleform::GFx::AS3::ValueRegisterFile::Page * NewPage(unsigned short);
    unsigned short MaxReservedPageSize;  // 0x10
    unsigned short MaxAllocatedPageSize;  // 0x12
    Scaleform::GFx::AS3::ValueRegisterFile::Page * pCurrentPage;  // 0x18
    Scaleform::GFx::AS3::ValueRegisterFile::Page * pReserved;  // 0x20
};

inline void Value::PickUnsafe(VSBase &stack) {
    ::new (this) Value(stack.Top0(), NotRefCounted);
    stack.Release0();
}

inline void Value::Pick(VSBase &stack) {
    Release();
    PickUnsafe(stack);
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
