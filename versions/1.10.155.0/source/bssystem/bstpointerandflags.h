#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include <new>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSTPointerAndFlags.h"

// A smart pointer with iFlagCount flags in the lowest bits, which the alignment of the object leaves free. Derived classes name the flags.
template <class PointerType, int iFlagCount>
class BSTPointerAndFlags {
public:
    typedef typename PointerType::ObjectType ObjectType;

    ~BSTPointerAndFlags() {
        uiPtrAndFlagsStorage &= uiPtrMaskC;
        Pointer().~PointerType();
    }

    ObjectType *QPtr() const { return reinterpret_cast<ObjectType *>(uiPtrAndFlagsStorage & uiPtrMaskC); }

    void SetPtr(const PointerType &aPtr) { SetPtr(GetPtr(aPtr)); }
    void SetPtr(ObjectType *apPtr) {
        unsigned __int64 uiFlags = uiPtrAndFlagsStorage & uiFlagMaskC;
        uiPtrAndFlagsStorage &= uiPtrMaskC;
        Pointer() = apPtr;
        uiPtrAndFlagsStorage |= uiFlags;
    }

    BSTPointerAndFlags<PointerType, iFlagCount> &operator=(const BSTPointerAndFlags<PointerType, iFlagCount> &arOther) {
        unsigned __int64 uiOther = arOther.uiPtrAndFlagsStorage;
        uiPtrAndFlagsStorage &= uiPtrMaskC;
        Pointer() = reinterpret_cast<ObjectType *>(uiOther & uiPtrMaskC);
        uiPtrAndFlagsStorage = uiOther;
        return *this;
    }

    ObjectType &operator*() const {
        BSASSERT(111, QPtr(), "Dereferencing a nullptr pointer");
        return *QPtr();
    }

    ObjectType *operator->() const {
        BSASSERT(120, QPtr(), "Dereferencing a nullptr pointer");
        return QPtr();
    }

    operator ObjectType *() const { return QPtr(); }

protected:
    BSTPointerAndFlags() : uiPtrAndFlagsStorage(0) {}

    BSTPointerAndFlags(ObjectType *apOther) {
        new (&uiPtrAndFlagsStorage) PointerType(apOther);
        BSASSERT(143, (uiPtrAndFlagsStorage & uiFlagMaskC) == 0, "Pointer has alignment that overlaps with flags");
    }

    BSTPointerAndFlags(const PointerType &arOther) {
        new (&uiPtrAndFlagsStorage) PointerType(arOther);
        BSASSERT(150, (uiPtrAndFlagsStorage & uiFlagMaskC) == 0, "Pointer has alignment that overlaps with flags");
    }

    BSTPointerAndFlags(const BSTPointerAndFlags<PointerType, iFlagCount> &arOther) {
        new (&uiPtrAndFlagsStorage) PointerType(arOther.QPtr());
        uiPtrAndFlagsStorage = arOther.uiPtrAndFlagsStorage;
    }

    void SetFlag(unsigned int auiFlagIndex, bool abValue) {
        BSASSERT(166, auiFlagIndex < iFlagCount, "Flag value out of range");
        uiPtrAndFlagsStorage =
            (uiPtrAndFlagsStorage & ~(1ULL << auiFlagIndex)) | (static_cast<unsigned __int64>(abValue) << auiFlagIndex);
    }

    bool QFlag(unsigned int auiFlagIndex) const {
        BSASSERT(174, auiFlagIndex < iFlagCount, "Flag value out of range");
        return (uiPtrAndFlagsStorage & (1ULL << auiFlagIndex)) != 0;
    }

private:
    PointerType &Pointer() { return *reinterpret_cast<PointerType *>(&uiPtrAndFlagsStorage); }

    static const unsigned __int64 uiFlagMaskC = (1ULL << iFlagCount) - 1;
    static const unsigned __int64 uiPtrMaskC = ~uiFlagMaskC;

    unsigned __int64 uiPtrAndFlagsStorage;
};
