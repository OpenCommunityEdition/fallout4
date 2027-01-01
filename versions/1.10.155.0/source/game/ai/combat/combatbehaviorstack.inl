#include <new>
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatBehaviorStack.inl"

inline CombatBehaviorStack::CombatBehaviorStack() : pBuffer(0), uiBufferSize(0), uiSize(0) {}

inline CombatBehaviorStack::~CombatBehaviorStack() {
    BSASSERT(20, uiSize == 0, "Stack is being deleted with data still in it");
    delete[] pBuffer;
}

inline void CombatBehaviorStack::CheckBuffer(unsigned int auiSize) {
    if (auiSize > uiBufferSize) {
        unsigned char *pOldBuffer = pBuffer;
        uiBufferSize = BSMAX(auiSize * 2, 16u);
        pBuffer = new unsigned char[uiBufferSize];
        if (pOldBuffer) {
            memcpy_s(pBuffer, uiBufferSize, pOldBuffer, uiSize);
            delete[] pOldBuffer;
        }
    }
}

inline CombatBehaviorStack::ObjectPtr CombatBehaviorStack::AllocateObject(unsigned int auiSize) {
    unsigned int uiNewSize = uiSize + CombatBehaviorStackUtilities::AlignSize(auiSize);
    CheckBuffer(uiNewSize);

    ObjectPtr objectPtr(this, uiSize);
    uiSize = uiNewSize;
    return objectPtr;
}

inline void CombatBehaviorStack::DeallocateObject(unsigned int auiSize) {
    uiSize -= CombatBehaviorStackUtilities::AlignSize(auiSize);
}

template <class T>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate() {
    unsigned int uiObjectSize = GetObjectSize<T>();
    ObjectPtr objectPtr = AllocateObject(uiObjectSize);
    new (pBuffer + objectPtr.QPosition()) T;
    return objectPtr;
}

template <class T, class U>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const U &arData1) {
    unsigned int uiObjectSize = GetObjectSize<T>();
    ObjectPtr objectPtr = AllocateObject(uiObjectSize);
    new (pBuffer + objectPtr.QPosition()) T(arData1);
    return objectPtr;
}

template <class T, class U, class V>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const U &arData1, const V &arData2) {
    unsigned int uiObjectSize = GetObjectSize<T>();
    ObjectPtr objectPtr = AllocateObject(uiObjectSize);
    new (pBuffer + objectPtr.QPosition()) T(arData1, arData2);
    return objectPtr;
}

template <class T, class U, class V, class W>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const U &arData1, const V &arData2, const W &arData3) {
    unsigned int uiObjectSize = GetObjectSize<T>();
    ObjectPtr objectPtr = AllocateObject(uiObjectSize);
    new (pBuffer + objectPtr.QPosition()) T(arData1, arData2, arData3);
    return objectPtr;
}

template <class T>
void CombatBehaviorStack::Deallocate() {
    unsigned int uiObjectSize = GetObjectSize<T>();
    GetObjectA<T>(uiSize - uiObjectSize)->~T();
    DeallocateObject(uiObjectSize);
}

template <class T>
void CombatBehaviorStack::StoreData(const T &arData) {
    T *pObject = AllocateObject(sizeof(T)).template GetObjectA<T>();
    *pObject = arData;
}

template <class T>
void CombatBehaviorStack::RetrieveData(T &arData) {
    T *pObject = GetObjectA<T>(uiSize - sizeof(T));
    arData = *pObject;
    DeallocateObject(sizeof(T));
}

template <class T>
T *CombatBehaviorStack::GetObjectA(unsigned int auiPosition) const {
    BSASSERT(172, auiPosition + GetObjectSize<T>() <= uiSize, "auiPosition + GetObjectSize< T >() <= uiSize");
    T *pObject = reinterpret_cast<T *>(pBuffer + auiPosition);
    return pObject;
}

inline void CombatBehaviorStack::Clear() {
    delete[] pBuffer;
    pBuffer = 0;
    uiBufferSize = 0;
    uiSize = 0;
}
