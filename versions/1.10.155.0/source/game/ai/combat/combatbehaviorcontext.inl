#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"

template <class T, class U>
T *CombatBehaviorContextChild<T, U>::GetContext() const {
    return CombatBehaviorContext<T>::GetContext();
}

template <class T>
void CombatBehaviorContext<T>::Abort() {
    CombatBehaviorThread *pThread = GetThread();
    if (pThread->QContextAborted() && (!pThread->QParentThread() || !pThread->QParentThread()->QAborted()))
        pThread->ClearAborted();
    Fail();
}

template <class T>
void CombatBehaviorContext<T>::Fail() {
    CombatBehaviorThread *pThread = GetThread();
    if (pThread->QCurrentObject().template GetObjectA<CombatBehaviorContextBase>() == this)
        CombatBehaviorAccessors::Fail();
    else
        pThread->Abort();
}

template <class T>
T *CombatBehaviorContext<T>::GetClass(CombatBehaviorThread *apThread) {
    CombatBehaviorThread::ObjectPtr contextPtr = apThread->QContext();
    return contextPtr.template GetObjectA<T>();
}

template <class T>
T *CombatBehaviorContext<T>::GetContext() {
    CombatBehaviorThread *pThread = GetThread();
    return GetClass(pThread);
}

template <class T>
unsigned int CombatBehaviorContext<T>::GetObjectExtraSize() {
    unsigned int uiSize = CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase>::GetMemberSize();
    return CombatBehaviorStackUtilities::AlignSize(uiSize);
}

template <class T>
void CombatBehaviorContext<T>::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorStaticBlackboard<T, CombatBehaviorContextBase>::SaveGame(apSaveGameBuffer);
}

template <class T>
void CombatBehaviorContext<T>::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorStaticBlackboard<T, CombatBehaviorContextBase>::LoadGame(apLoadGameBuffer);
}
