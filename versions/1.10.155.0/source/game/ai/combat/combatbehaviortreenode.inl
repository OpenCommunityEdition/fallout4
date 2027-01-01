#include <string.h>
#include <typeinfo>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bsstring.h"

template <class Functor>
void CombatBehaviorTreeNode::Visit(Functor &arFunctor) const {
    arFunctor(this);
    for (unsigned int i = 0; i < uiChildCount; i++)
        pChildArray[i]->Visit(arFunctor);
}

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Exit(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->Exit();
    apThread->QStack()->template Deallocate<T>();
}

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Update(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->Update();
}

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Abort(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->Abort();
}

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const {
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->SaveGame(apSaveGameBuffer);
}

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const {
    apThread->QStack()->template Allocate<T>();
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->LoadGame(apLoadGameBuffer);
}

#ifdef BETAVERSION
template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::DisplayDebugText(const CombatBehaviorThread *apThread, const CombatDebugText &arDebugText) const {
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->DisplayDebugText(arDebugText);
}
#endif

template <class T>
void CombatBehaviorTreeNodeObject<T>::Enter(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template Allocate<T>();
    T *pObject = apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition());
    pObject->Enter();
}

template <class T, class U>
void CombatBehaviorTreeNodeObject1<T, U>::Enter(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template Allocate<T>(Data1);
    T *pObject = apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition());
    pObject->Enter();
}

template <class T, class U, class V>
void CombatBehaviorTreeNodeObject2<T, U, V>::Enter(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template Allocate<T>(Data1, Data2);
    T *pObject = apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition());
    pObject->Enter();
}

template <class T, class U, class V, class W>
void CombatBehaviorTreeNodeObject3<T, U, V, W>::Enter(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template Allocate<T>(Data1, Data2, Data3);
    T *pObject = apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition());
    pObject->Enter();
}

template <class T>
void CombatBehaviorTreeNodeCondition<T>::Enter(CombatBehaviorThread *apThread) const {
    if (!static_cast<bool>(Condition))
        apThread->SetStatus(CombatBehaviorThread::FAILED);
    apThread->Ascend();
}

// The function may have moved the thread to another node.
template <class T>
void CombatBehaviorTreeNodeUpdateFunction<T>::Update(CombatBehaviorThread *apThread) const {
    const CombatBehaviorTreeNode *pCurrentNode = apThread->QCurrentNode();
    if (!static_cast<bool>(Func) && pCurrentNode == apThread->QCurrentNode())
        apThread->Ascend();
}

template <class T>
void CombatBehaviorTreeNodeEvaluateFunction<T>::Update(CombatBehaviorThread *apThread) const {
    const CombatBehaviorTreeNode *pCurrentNode = apThread->QCurrentNode();
    bool bResult = static_cast<bool>(Func);
    if (!bResult)
        apThread->SetStatus(CombatBehaviorThread::FAILED);
    if (pCurrentNode == apThread->QCurrentNode())
        apThread->Ascend();
}

template <class T>
void CombatBehaviorTreeNodeExecuteFunction<T>::Update(CombatBehaviorThread *apThread) const {
    const CombatBehaviorTreeNode *pCurrentNode = apThread->QCurrentNode();
    Func();
    if (pCurrentNode == apThread->QCurrentNode())
        apThread->Ascend();
}

template <class T>
void CombatBehaviorTreeConditionalNode<T>::Enter(CombatBehaviorThread *apThread) const {
    if (static_cast<bool>(Condition)) {
        apThread->Descend(0u);
    } else {
        if (bFail)
            apThread->SetStatus(CombatBehaviorThread::FAILED);
        apThread->Ascend();
    }
}

template <class T>
bool CombatBehaviorTreeConditionalNode<T>::Validate(const CombatBehaviorTreeNode *apNode) const {
    if (apNode->QChildCount() != 1)
        BSWARNING(WARN_COMBAT, "Conditional node '%s' has %u children", this->GetDisplayName(), apNode->QChildCount());

    return apNode->QChildCount() == 1;
}

template <class T>
const BSFixedString &CombatBehaviorTreeValueNode<T>::GetClassType() {
    static BSFixedString type;
    if (BSstrempty(type)) {
        char pType[MAX_PATH] = "CombatBehaviorTreeValueNode - ";
        strcat_s(pType, MAX_PATH, typeid(T).name());
        type = BSFixedString(pType);
    }

    return type;
}

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Enter(CombatBehaviorThread *apThread) const {
    CombatBehaviorStack::ObjectPtr contextPtr = apThread->QStack()->template Allocate<T>();
    EnterContext(apThread, contextPtr);
}

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::UpdateContext(CombatBehaviorThread *apThread, CombatBehaviorContextBase *apContext) const {
    CombatBehaviorThread *pPreviousThread = CombatBehaviorController::SetCurrentThread(apThread);
    static_cast<T *>(apContext)->Update();
    CombatBehaviorController::SetCurrentThread(pPreviousThread);
}

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Abort(CombatBehaviorThread *apThread) const {
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->Abort();
}

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Exit(CombatBehaviorThread *apThread) const {
    CombatBehaviorThread::ObjectPtr previousContextPtr;
    apThread->QStack()->RetrieveData(previousContextPtr);

    CombatBehaviorThread::ObjectPtr contextPtr = apThread->QContext();
    contextPtr.template GetObjectA<T>()->Exit();
    apThread->QStack()->template Deallocate<T>();
    apThread->SetContext(previousContextPtr);
}

template <class T>
bool CombatBehaviorTreeCreateContextNode<T>::Validate(const CombatBehaviorTreeNode *apNode) const {
    if (apNode->QChildCount() != 1)
        BSWARNING(WARN_COMBAT, "Create context node '%s' has %u children", this->GetDisplayName(), apNode->QChildCount());

    return apNode->QChildCount() == 1;
}

// The context that the thread had before is kept above the new one.
template <class T>
void CombatBehaviorTreeCreateContextNode<T>::EnterContext(CombatBehaviorThread *apThread,
                                                          CombatBehaviorStack::ObjectPtr apContextPtr) const {
    apThread->QStack()->StoreData(apThread->QContext());

    const CombatBehaviorTreeNode *pCurrentNode = apThread->QCurrentNode();
    apThread->SetContext(apThread->QCurrentObject());

    T *pContext = apContextPtr.template GetObjectA<T>();
    pContext->Enter();
    if (pCurrentNode == apThread->QCurrentNode()) {
        pContext->Update();
        if (!apThread->QFailed())
            apThread->Descend(0u);
    }
}

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const {
    apThread->QStack()->template GetObjectA<T>(apThread->QStackPosition())->SaveGame(apSaveGameBuffer);
}

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const {
    CombatBehaviorStack::ObjectPtr contextPtr = apThread->QStack()->template Allocate<T>();
    contextPtr.template GetObjectA<T>()->LoadGame(apLoadGameBuffer);
    apThread->QStack()->StoreData(apThread->QContext());
    apThread->SetContext(apThread->QCurrentObject());
}

template <class T, class U>
void CombatBehaviorTreeCreateContextNode1<T, U>::Enter(CombatBehaviorThread *apThread) const {
    CombatBehaviorStack::ObjectPtr contextPtr = apThread->QStack()->template Allocate<T>(Data1);
    EnterContext(apThread, contextPtr);
}

template <class T, class U, class V>
void CombatBehaviorTreeCreateContextNode2<T, U, V>::Enter(CombatBehaviorThread *apThread) const {
    CombatBehaviorStack::ObjectPtr contextPtr = apThread->QStack()->template Allocate<T>(Data1, Data2);
    EnterContext(apThread, contextPtr);
}
