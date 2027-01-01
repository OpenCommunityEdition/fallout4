#pragma once
#include "scaleform/gfx/as3/as3_value.h"

namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class VSBase {
public:
    typedef Scaleform::GFx::AS3::Value ValueType;
    VSBase(Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::Value * GetCurrent() const { return pCurrent; }
    unsigned __int64 GetSize() const;
    Scaleform::GFx::AS3::Value & Top0() const { return *pCurrent; }
    Scaleform::GFx::AS3::Value & Top1() const;
    Scaleform::GFx::AS3::Value & TopN(unsigned short) const;
    Scaleform::GFx::AS3::Value & Back() { return *pCurrent; }
    const Scaleform::GFx::AS3::Value & Back() const;
    void PushBack(unsigned int);
    void PushBack(const Scaleform::GFx::AS3::Value &);
    void PushBack();
    void PickPushBack(Scaleform::GFx::AS3::Value &);
    void PushBackNRC(Scaleform::GFx::AS3::Value &);
    void PopBack(unsigned int);
    void PopBack();
    void PopBack2();
    void PopBack3();
    void Release0();
    void ReleaseN(unsigned __int64);
    void Acquire1();
    void SwapTop();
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
    VRFBase(Scaleform::GFx::AS3::Value *, unsigned short);
    Scaleform::GFx::AS3::Value & operator[](unsigned __int64);
    const Scaleform::GFx::AS3::Value & operator[](unsigned __int64) const;
    Scaleform::GFx::AS3::Value & At(unsigned __int64);
    const Scaleform::GFx::AS3::Value & At(unsigned __int64) const;
protected:
    unsigned short ReservedNum;  // 0x0
    Scaleform::GFx::AS3::Value * pRF;  // 0x8
};

class ValueRegisterFile : public Scaleform::GFx::AS3::VRFBase {
public:
    struct Page {
        unsigned short PopSize();
        void PushSize(unsigned short);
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
    unsigned short GetSize() const;
private:
    Scaleform::GFx::AS3::ValueRegisterFile::Page * AllocPage(unsigned short);
    Scaleform::GFx::AS3::ValueRegisterFile::Page * NewPage(unsigned short);
    unsigned short MaxReservedPageSize;  // 0x10
    unsigned short MaxAllocatedPageSize;  // 0x12
    Scaleform::GFx::AS3::ValueRegisterFile::Page * pCurrentPage;  // 0x18
    Scaleform::GFx::AS3::ValueRegisterFile::Page * pReserved;  // 0x20
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
