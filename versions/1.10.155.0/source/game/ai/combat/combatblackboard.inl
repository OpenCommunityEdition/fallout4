#include <new>
#include <string.h>
#include <type_traits>
#include "bscore/bsassert.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/combatobject.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "shared/misc/handlemanager.h"
#endif
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatBlackboard.inl"

template <class T>
void CombatBlackboard::Set(const CombatBlackboardKey<T> &arKey, const T &arData) {
    unsigned int uiOffset = static_cast<unsigned int>(-1);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    if (!Map.GetAt(&arKey, uiOffset) || !IsOffsetValid(uiOffset)) {
        if (uiOffset != static_cast<unsigned int>(-1))
            uiOffset &= ~REMOVED_FLAG;
        else
            uiOffset = Stack.AllocateObject(arKey.GetObjectSize()).QPosition();
        arKey.CreateObject(Stack.GetObjectA<T>(uiOffset));
        Map.SetAt(&arKey, uiOffset);
    }

    *Stack.GetObjectA<T>(uiOffset) = arData;
}

template <class T>
bool CombatBlackboard::Get(const CombatBlackboardKey<T> &arKey, T &arData) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    unsigned int uiOffset = static_cast<unsigned int>(-1);
    if (Map.GetAt(&arKey, uiOffset) && IsOffsetValid(uiOffset))
        arData = *Stack.GetObjectA<T>(uiOffset);
    return IsOffsetValid(uiOffset);
}

template <class T>
T *CombatBlackboard::Get(const CombatBlackboardKey<T> &arKey) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    unsigned int uiOffset;
    T *pData = 0;
    if (Map.GetAt(&arKey, uiOffset) && IsOffsetValid(uiOffset))
        pData = Stack.GetObjectA<T>(uiOffset);
    return pData;
}

template <class T>
T CombatBlackboard::GetValue(const CombatBlackboardKey<T> &arKey) const {
    unsigned int uiOffset;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    char pBuffer[sizeof(T)];
    memset(pBuffer, 0, sizeof(T));
    return Map.GetAt(&arKey, uiOffset) && IsOffsetValid(uiOffset) ? *Stack.GetObjectA<T>(uiOffset) : *new (pBuffer) T;
}

template <class T>
T &CombatBlackboard::GetData(const CombatBlackboardKey<T> &arKey) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    unsigned int uiOffset = 0;
    if (!Map.GetAt(&arKey, uiOffset) || !IsOffsetValid(uiOffset)) {
        unsigned int uiObjectSize = arKey.GetObjectSize();
        CombatBehaviorStack::ObjectPtr objectPtr = IsOffsetValid(uiOffset)
                                                       ? Stack.AllocateObject(uiObjectSize)
                                                       : CombatBehaviorStack::ObjectPtr(&Stack, uiOffset & ~REMOVED_FLAG);
        uiOffset = objectPtr.QPosition();
        T *pObject = objectPtr.GetObjectA<T>();
        memset(pObject, 0, uiObjectSize);
        arKey.CreateObject(pObject);
        Map.SetAt(&arKey, uiOffset);
    }

    return *Stack.GetObjectA<T>(uiOffset);
}

template <class T>
void CombatBlackboard::Remove(const CombatBlackboardKey<T> &arKey) {
    unsigned int uiOffset;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    if (Map.GetAt(&arKey, uiOffset) && IsOffsetValid(uiOffset)) {
        arKey.DestroyObject(Stack.GetObjectA<T>(uiOffset));
        Map.SetAt(&arKey, uiOffset | REMOVED_FLAG);
    }
}

template <class T>
bool CombatBlackboard::HasData(const CombatBlackboardKey<T> &arKey) const {
    unsigned int uiOffset;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    return Map.GetAt(&arKey, uiOffset) && IsOffsetValid(uiOffset);
}

template <class T, class U>
void CombatBlackboard::Add(const CombatBlackboardKey<BSTSet<T> > &arKey, const U &arData) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    GetData(arKey).AddElement(arData);
}

template <class T, class U>
bool CombatBlackboard::HasData(const CombatBlackboardKey<BSTSet<T> > &arKey, const U &arData) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    BSTSet<T> *pSet = Get(arKey);
    return pSet && pSet->GetIsElement(arData);
}

// How the types of values are saved, loaded and merged: a reference to a form by the ID of the form, an object of the combat AI through its manager,
// and anything else by itself.
namespace CombatBlackboardUtilities {

enum VALUE_TYPE {
    VT_OBJECT,
    VT_FORM,
    VT_COMBAT_OBJECT,
    VT_TUPLE,
    VT_SET,
};

template <class T>
struct ValueType {
    static const VALUE_TYPE eType = VT_OBJECT;
};

template <class T>
struct ValueType<const T> : public ValueType<T> {};

template <class T>
struct ValueType<T *> {
    static const VALUE_TYPE eType = std::is_base_of<TESForm, T>::value ? VT_FORM : VT_COMBAT_OBJECT;
};

template <class T, class U>
struct ValueType<BSPointerHandle<T, U> > {
    static const VALUE_TYPE eType = VT_FORM;
};

template <class T>
struct ValueType<NiPointer<T> > {
    static const VALUE_TYPE eType = VT_COMBAT_OBJECT;
};

template <class T, class U>
struct ValueType<BSTTuple<T, U> > {
    static const VALUE_TYPE eType = VT_TUPLE;
};

template <class T>
struct ValueType<BSTSet<T> > {
    static const VALUE_TYPE eType = VT_SET;
};

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_OBJECT>::type SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, T &arObject) {
    arObject.SaveGame(apSaveGameBuffer);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_OBJECT>::type LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, T &arObject) {
    arObject.LoadGame(apLoadGameBuffer);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_FORM>::type SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, T &arObject) {
    apSaveGameBuffer->SaveFormID(arObject, 0);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_FORM>::type LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, T &arObject) {
    apLoadGameBuffer->LoadFormID(arObject);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_TUPLE>::type SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, T &arObject) {
    SaveObject(apSaveGameBuffer, arObject.First);
    SaveObject(apSaveGameBuffer, arObject.Second);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_TUPLE>::type LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, T &arObject) {
    LoadObject(apLoadGameBuffer, arObject.First);
    LoadObject(apLoadGameBuffer, arObject.Second);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_SET>::type SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, T &arObject) {
    const T *pset = &arObject;
    unsigned int isaveGameCount = pset ? pset->QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(isaveGameCount);
    arObject.ForEach([&](const typename T::ElemType &arElement) -> BSContainer::ForEachResult {
        SaveObject(apSaveGameBuffer, arElement);
        return BSContainer::Continue;
    });
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_SET>::type LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, T &arObject) {
    unsigned int isaveGameCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < isaveGameCount; i++) {
        typename T::ElemType data;
        LoadObject(apLoadGameBuffer, data);
        arObject.AddElement(data);
    }
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_COMBAT_OBJECT>::type SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, T &arObject) {
    arObject->Save(apSaveGameBuffer, arObject);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_COMBAT_OBJECT>::type LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, T &arObject) {
    arObject->Load(apLoadGameBuffer, arObject);
}

// What both blackboards have keeps the first value, except times, where the later one wins. True if the second value was taken.
inline bool MergeObjects(...) {
    return false;
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_COMBAT_OBJECT && !std::is_pointer<T>::value, bool>::type MergeObjects(T &arObject1, const T &arObject2) {
    return false;
}

template <class T>
typename std::enable_if<std::is_same<T, AITimer>::value, bool>::type MergeObjects(T &arObject1, const T &arObject2) {
    bool bResult = arObject1.QEndTime() > arObject2.QEndTime();
    arObject1 = bResult ? arObject2 : arObject1;
    return bResult;
}

template <class T>
typename std::enable_if<std::is_same<T, AITimeStamp>::value, bool>::type MergeObjects(T &arObject1, const T &arObject2) {
    bool bResult = arObject1 < arObject2;
    arObject1 = bResult ? arObject2 : arObject1;
    return bResult;
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_TUPLE, bool>::type MergeObjects(T &arObject1, const T &arObject2) {
    return MergeObjects(arObject1.First, arObject2.First) | MergeObjects(arObject1.Second, arObject2.Second);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_SET, bool>::type MergeObjects(T &arObject1, const T &arObject2) {
    arObject2.ForEach([&](const typename T::ElemType &arElement) -> BSContainer::ForEachResult {
        arObject1.AddElement(arElement);
        return BSContainer::Continue;
    });
    return true;
}

#ifdef BETAVERSION
inline void DisplayDebugText(const CombatDebugText &arDebugText, ...) {
    arDebugText.Print("Unknown");
}

template <class T>
typename std::enable_if<std::is_same<T, TESObjectREFR *>::value>::type DisplayDebugText(const CombatDebugText &arDebugText, const T &arObject) {
    arDebugText.Print("%s (%08X)", arObject ? arObject->GetFormEditorID() : "NONE", arObject ? arObject->GetFormID() : 0);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_FORM && !std::is_pointer<T>::value>::type DisplayDebugText(const CombatDebugText &arDebugText,
                                                                                                             const T &arObject) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(arObject);
    DisplayDebugText(arDebugText, static_cast<TESObjectREFR *>(spref));
}

template <class T>
typename std::enable_if<std::is_same<T, AITimer>::value>::type DisplayDebugText(const CombatDebugText &arDebugText, const T &arObject) {
    arDebugText.Print("%.2f/%.2f", arObject.DisplayElapsedTime(), arObject.QTargetTime());
}

template <class T>
typename std::enable_if<std::is_same<T, AITimeStamp>::value>::type DisplayDebugText(const CombatDebugText &arDebugText, const T &arObject) {
    arDebugText.Print("%.2fs", arObject.DisplayElapsedTime());
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_TUPLE>::type DisplayDebugText(const CombatDebugText &arDebugText, const T &arObject) {
    DisplayDebugText(arDebugText, arObject.First);
    arDebugText.Print(" ");
    DisplayDebugText(arDebugText, arObject.Second);
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_COMBAT_OBJECT && !std::is_pointer<T>::value>::type DisplayDebugText(const CombatDebugText &arDebugText,
                                                                                                                      const T &arObject) {
    arDebugText.Print("Unknown");
}

template <class T>
typename std::enable_if<ValueType<T>::eType == VT_SET>::type DisplayDebugText(const CombatDebugText &arDebugText, const T &arObject) {
    unsigned int uicount = 0;
    arDebugText.Indent(8);
    arObject.ForEach([&](const typename T::ElemType &arData) -> BSContainer::ForEachResult {
        arDebugText.FlushLine();
        arDebugText.Print("Element %u: ", uicount++);
        DisplayDebugText(arDebugText, arData);
        return BSContainer::Continue;
    });
    arDebugText.Indent(-8);
}
#endif

}  // namespace CombatBlackboardUtilities

template <class T, class U>
void CombatBlackboardMember<T, U>::MergeObjects(void *apObject1, const void *apObject2) const {
    CombatBlackboardUtilities::MergeObjects(*static_cast<U *>(apObject1), *static_cast<const U *>(apObject2));
}

#ifdef BETAVERSION
template <class T, class U>
void CombatBlackboardMember<T, U>::DisplayDebugText(const CombatDebugText &arDebugText, void *apObject) const {
    arDebugText.Print("%s: ", this->QName().QString());
    CombatBlackboardUtilities::DisplayDebugText(arDebugText, *static_cast<U *>(apObject));
    arDebugText.FlushLine();
}
#endif

template <class T, class U>
void CombatBlackboardMember<T, U>::SaveObject(BGSSaveGameBuffer *apSaveGameBuffer, void *apObject) const {
    CombatBlackboardUtilities::SaveObject(apSaveGameBuffer, *static_cast<U *>(apObject));
}

template <class T, class U>
void CombatBlackboardMember<T, U>::LoadObject(BGSLoadGameBuffer *apLoadGameBuffer, void *apObject) const {
    CombatBlackboardUtilities::LoadObject(apLoadGameBuffer, *static_cast<U *>(apObject));
}

template <class T>
CombatBlackboardKey<T>::CombatBlackboardKey(const char *apName) : CombatBlackboardMember<CombatBlackboardMemberBase, T>(apName) {
    AutoMemContext tempMemContext(MC_AI_COMBAT, true, BS_FILE, 514);
    CombatBlackboardManager::QInstance().AddMember(this);
}

template <class T, class U>
CombatStaticBlackboardMember<T, U>::CombatStaticBlackboardMember(const char *apName)
    : CombatBlackboardMember<CombatStaticBlackboardMemberBase, U>(apName) {
    T::AddMember(this);
}

// Members are aligned like what is on a stack.
template <class T>
template <class U>
void CombatStaticBlackboardMemberArray<T>::AddMember(CombatStaticBlackboardMember<T, U> *apMember, unsigned int auiOffset) {
    BSASSERT(542, !FindMember(apMember->QName()), "Duplicate member added to static blackboard");
    unsigned int uiEnd = uiMemberSize + auiOffset;
    unsigned int uiOffset = CombatBehaviorStackUtilities::AlignSize(uiEnd);
    apMember->SetOffset(uiOffset);
    MemberArray.Add(apMember);
    uiMemberSize += uiOffset - uiEnd + sizeof(U);
}

inline bool FindCombatBlackboardMember(const CombatBlackboardMemberBase *const apMember, const BSFixedString &arName) {
    return apMember->QName() == arName;
}

template <class T>
const CombatStaticBlackboardMemberBase *CombatStaticBlackboardMemberArray<T>::FindMember(const BSFixedString &arName) const {
    unsigned int uiIndex = Find(MemberArray, arName, 0, FindCombatBlackboardMember);
    return uiIndex != static_cast<unsigned int>(-1) ? MemberArray[uiIndex] : 0;
}

template <class T>
CombatStaticBlackboard<T>::CombatStaticBlackboard() {
    const CombatStaticBlackboardMemberArray<T> &memberArray = CombatStaticBlackboardMemberArray<T>::QInstance();
    if (memberArray.QMemberCount()) {
        AllocateBuffer(memberArray.QMemberSize());
        for (unsigned int i = 0; i < memberArray.QMemberCount(); i++) {
            const CombatStaticBlackboardMemberBase *pMember = memberArray.QMember(i);
            pMember->CreateObject(GetBuffer() + pMember->QOffset());
        }
    }
}

template <class T>
CombatStaticBlackboard<T>::~CombatStaticBlackboard() {
    const CombatStaticBlackboardMemberArray<T> &memberArray = CombatStaticBlackboardMemberArray<T>::QInstance();
    if (memberArray.QMemberCount()) {
        for (unsigned int i = 0; i < memberArray.QMemberCount(); i++) {
            const CombatStaticBlackboardMemberBase *pMember = memberArray.QMember(i);
            pMember->DestroyObject(GetBuffer() + pMember->QOffset());
        }
        DeallocateBuffer(memberArray.QMemberSize());
    }
}

// Each member is saved with its name and size, so that one that is not known any more can be left out.
template <class T>
void CombatStaticBlackboard<T>::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    const CombatStaticBlackboardMemberArray<T> &memberArray = CombatStaticBlackboardMemberArray<T>::QInstance();
    apSaveGameBuffer->SaveVariableSizedValue(memberArray.QMemberCount());
    for (unsigned int i = 0; i < memberArray.QMemberCount(); i++) {
        const CombatStaticBlackboardMemberBase *pMember = memberArray.QMember(i);
        apSaveGameBuffer->SaveString(pMember->QName(), 0);
        unsigned int uiSizePosition = apSaveGameBuffer->StartVariableSizedValue();
        unsigned int uiStartPosition = apSaveGameBuffer->GetBufferPosition();
        pMember->SaveObject(apSaveGameBuffer, GetBuffer() + pMember->QOffset());
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - uiStartPosition, uiSizePosition);
    }
}

template <class T>
void CombatStaticBlackboard<T>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    const CombatStaticBlackboardMemberArray<T> &memberArray = CombatStaticBlackboardMemberArray<T>::QInstance();
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uiCount; i++) {
        BSFixedString name;
        apLoadGameBuffer->LoadStringA(name);
        const CombatStaticBlackboardMemberBase *pMember = memberArray.FindMember(name);
        unsigned int uiSize = apLoadGameBuffer->LoadVariableSizedValue();
        unsigned int uiStartPosition = apLoadGameBuffer->QBufferPosition();
        if (pMember)
            pMember->LoadObject(apLoadGameBuffer, GetBuffer() + pMember->QOffset());
        if (apLoadGameBuffer->QBufferPosition() < uiStartPosition + uiSize)
            apLoadGameBuffer->AdvanceBuffer(uiStartPosition, uiSize);
    }
}

template <class T>
template <class U, class V>
void CombatStaticBlackboard<T>::SetMember(const CombatStaticBlackboardMember<T, U> &arMember, const V &arData) {
    GetMember(arMember) = U(arData);
}

template <class T>
template <class U>
U &CombatStaticBlackboard<T>::GetMember(const CombatStaticBlackboardMember<T, U> &arMember) {
    return *reinterpret_cast<U *>(GetBuffer() + arMember.QOffset());
}

template <class T, class U>
void CombatBehaviorStaticBlackboardBase<T, U>::AllocateBuffer(unsigned int auiSize) {
    memset(GetBuffer() + CombatBehaviorStackUtilities::AlignSize(sizeof(T)), 0, auiSize);
}

template <class T, class U>
void CombatBehaviorStaticBlackboardBase<T, U>::DeallocateBuffer(unsigned int auiSize) {}

template <class T, class U>
char *CombatBehaviorStaticBlackboardBase<T, U>::GetBuffer() const {
    return reinterpret_cast<char *>(const_cast<CombatBehaviorStaticBlackboardBase<T, U> *>(this));
}

template <class T, class U>
template <class V>
void CombatBehaviorStaticBlackboardBase<T, U>::AddMember(
    CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<T, U>, V> *apMember) {
    CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, U> >::QInstance().AddMember(
        apMember, CombatBehaviorStackUtilities::AlignSize(sizeof(T)));
}

template <class T, class U>
unsigned int CombatBehaviorStaticBlackboardBase<T, U>::GetMemberSize() {
    return CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, U> >::QInstance().QMemberSize();
}
