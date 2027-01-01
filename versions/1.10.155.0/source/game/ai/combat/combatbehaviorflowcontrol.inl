#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"

template <class T>
void CombatBehaviorChildSelector<T>::Enter() {
    unsigned int uiChildIndex = T::SelectChild(GetNode(), static_cast<unsigned int>(-1));
    if (uiChildIndex != static_cast<unsigned int>(-1)) {
        Descend(uiChildIndex);
    } else {
        SetFailed(true);
        Finish();
    }
}

template <class T>
void CombatBehaviorChildSelector<T>::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    T::SaveGame(apSaveGameBuffer);
}

template <class T>
void CombatBehaviorChildSelector<T>::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    T::LoadGame(apLoadGameBuffer);
}

template <class T>
bool CombatBehaviorChildSelector<T>::Validate(const CombatBehaviorTreeNode *apNode) {
    bool bResult = CombatBehaviorNode::Validate(apNode);
    if (!T::Validate(apNode))
        bResult = false;
    return bResult;
}

template <class T>
void CombatBehaviorFallbackSelector<T>::Enter() {
    uiCurrentChild = T::SelectChild(GetNode(), uiCurrentChild);
    if (uiCurrentChild != static_cast<unsigned int>(-1)) {
        Descend(uiCurrentChild);
    } else {
        SetFailed(true);
        Finish();
    }
}

template <class T>
void CombatBehaviorFallbackSelector<T>::Update() {
    if (!GetFailed()) {
        Finish();
    } else {
        SetFailed(false);
        Enter();
    }
}

template <class T>
void CombatBehaviorFallbackSelector<T>::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    T::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&uiCurrentChild, sizeof(uiCurrentChild), 0);
}

template <class T>
void CombatBehaviorFallbackSelector<T>::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    T::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&uiCurrentChild, sizeof(uiCurrentChild));
}

template <class T>
bool CombatBehaviorFallbackSelector<T>::Validate(const CombatBehaviorTreeNode *apNode) {
    bool bResult = CombatBehaviorNode::Validate(apNode);
    if (!T::Validate(apNode))
        bResult = false;
    return bResult;
}

template <class T>
void CombatBehaviorImmediateFallbackSelector<T>::Update() {
    if (GetFailed() && Timer.RemainingTime() < 0.0f)
        Fail();
    else
        CombatBehaviorFallbackSelector<T>::Update();
}

template <class T>
void CombatBehaviorImmediateFallbackSelector<T>::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorFallbackSelector<T>::SaveGame(apSaveGameBuffer);
    Timer.SaveGame(apSaveGameBuffer);
}

template <class T>
void CombatBehaviorImmediateFallbackSelector<T>::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorFallbackSelector<T>::LoadGame(apLoadGameBuffer);
    Timer.LoadGame(apLoadGameBuffer);
}

template <class T>
void CombatBehaviorLoopFallbackSelector<T>::Update() {
    if (!GetFailed()) {
        Restart();
    } else {
        SetFailed(false);
        Enter();
    }
}

template <class T>
CombatBehaviorDynamicSelector<T>::CombatBehaviorDynamicSelector(float afInterval)
    : pChildThread(0), uiCurrentChild(static_cast<unsigned int>(-1)), fInterval(afInterval) {
    UpdateTimer.Reset(fInterval);
}

template <class T>
CombatBehaviorDynamicSelector<T>::~CombatBehaviorDynamicSelector() {
    delete pChildThread;
}

template <class T>
void CombatBehaviorDynamicSelector<T>::Enter() {
    uiCurrentChild = T::SelectChild(GetNode(), static_cast<unsigned int>(-1));
    if (uiCurrentChild != static_cast<unsigned int>(-1))
        pChildThread = CreateChildThread(uiCurrentChild, true);
    else
        Fail();
}

template <class T>
void CombatBehaviorDynamicSelector<T>::Update() {
    if (pChildThread->QCompleted()) {
        if (pChildThread->QAborted()) {
            // It was aborted because of another child, which can start now.
            if (uiCurrentChild != static_cast<unsigned int>(-1)) {
                StartChildThread(pChildThread, uiCurrentChild, true);
                UpdateTimer.Reset(fInterval);
            } else {
                Fail();
            }
        } else {
            if (pChildThread->QFailed())
                SetFailed(true);
            Finish();
        }
    } else if (UpdateTimer.Check() && !pChildThread->QAborted()) {
        unsigned int uiNewChild = T::SelectChild(GetNode(), static_cast<unsigned int>(-1));
        if (uiNewChild != uiCurrentChild) {
            uiCurrentChild = uiNewChild;
            pChildThread->Abort();
            GetThread()->Pause();
        } else {
            UpdateTimer.Reset(fInterval);
        }
    }
}

template <class T>
void CombatBehaviorDynamicSelector<T>::Abort() {
    if (pChildThread->QCompleted()) {
        Finish();
    } else {
        pChildThread->Abort();
        GetThread()->Pause();
    }
}

template <class T>
const CombatBehaviorTreeNode *CombatBehaviorDynamicSelector<T>::GetSelectedNode() {
    CombatBehaviorThread *pThread = GetThread();
    return pThread->QChildThreadCount() ? pThread->QChildThread(0)->QStackNode(0) : 0;
}

#ifdef BETAVERSION
template <class T>
void CombatBehaviorDynamicSelector<T>::DisplayDebugText(const CombatDebugText &arDebugText) const {
    DisplayDebugTextHeader(arDebugText);
    arDebugText.PrintLine(" (%.2f/%.2f)", UpdateTimer.ElapsedTime(), UpdateTimer.QTargetTime());
}
#endif

template <class T>
void CombatBehaviorDynamicSelector<T>::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    T::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&uiCurrentChild, sizeof(uiCurrentChild), 0);
    apSaveGameBuffer->SaveData(&fInterval, sizeof(fInterval), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    CombatBehaviorThread::Save(apSaveGameBuffer, pChildThread);
}

template <class T>
void CombatBehaviorDynamicSelector<T>::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    T::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&uiCurrentChild, sizeof(uiCurrentChild));
    apLoadGameBuffer->LoadData(&fInterval, sizeof(fInterval));
    UpdateTimer.LoadGame(apLoadGameBuffer);

    CombatBehaviorThread *pCurrentThread = GetThread();
    pChildThread = new CombatBehaviorThread(pCurrentThread->QController(), pCurrentThread);
    pChildThread->Descend(pCurrentThread->QCurrentNode());
    CombatBehaviorThread::Load(apLoadGameBuffer, pChildThread);
}

template <class T>
bool CombatBehaviorDynamicSelector<T>::Validate(const CombatBehaviorTreeNode *apNode) {
    bool bResult = CombatBehaviorNode::Validate(apNode);
    if (!T::Validate(apNode))
        bResult = false;
    return bResult;
}

template <class T, class U>
void CombatBehaviorEventSink<T, U>::EvalBehaviorFunction(const CombatPtr &arObjectPtr, U &arEvent) {
    AutoSetCurrentCombatBehaviorThread autoSetCurrentThread(arObjectPtr.QThread());
    static_cast<T *>(arObjectPtr)->ProcessEvent(arEvent);
}

template <class T, class U>
CombatBehaviorEventSink<T, U>::CombatBehaviorEventSink() {
    CombatBehaviorThread *pThread = CombatBehaviorAccessors::GetThread();
    CombatDelegate<void(U &)> delegate(pThread, static_cast<T *>(this), EvalBehaviorFunction);
    pThread->QController()->QCombatController()->Register(delegate);
}

template <class T, class U>
CombatBehaviorEventSink<T, U>::~CombatBehaviorEventSink() {
    CombatBehaviorThread *pThread = CombatBehaviorAccessors::GetThread();
    pThread->QController()->QCombatController()->template Unregister<U>(CombatPtr(pThread, static_cast<T *>(this)));
}

template <class T, class U>
void CombatBehaviorWaitForEventBase<T, U>::Enter() {
    SetFlag(WAITING, true);
    GetThread()->Pause();
}

template <class T, class U>
void CombatBehaviorWaitForEventBase<T, U>::Update() {
    CombatBehaviorThread *pThread = GetThread();
    if (pThread->GetAscendingUpdate()) {
        // The child has finished. The flags say whether its result ends the waiting.
        bool bFailed = GetFailed();
        if ((bFailed && QFlag(FAILURE)) || (!bFailed && QFlag(SUCCESS))) {
            SetFailed(false);
            SetFlag(WAITING, true);
            pThread->Pause();
        } else {
            Finish();
        }
    } else {
        Descend(0u);
    }
}

template <class T, class U>
void CombatBehaviorWaitForEventBase<T, U>::ProcessEvent(const U &) {
    if (QFlag(WAITING)) {
        SetFlag(WAITING, false);
        GetThread()->Resume();
    }
}

template <class T, class U>
void CombatBehaviorWaitForEventBase<T, U>::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    Flags.SaveGame(apSaveGameBuffer);
}

template <class T, class U>
void CombatBehaviorWaitForEventBase<T, U>::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Flags.LoadGame(apLoadGameBuffer);
}
