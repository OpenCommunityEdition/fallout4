#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.local.h"

namespace GameScript { namespace {

FindTimerItemWithObjectAndIDFunctor::FindTimerItemWithObjectAndIDFunctor(unsigned int auiTimerID, const BSScript::Object &aTargetObj) :
                                                                         TargetObj(aTargetObj), uiTimerID(auiTimerID), bFound(false) {}

RemoveTimerItemWithObjectFunctor::RemoveTimerItemWithObjectFunctor(const BSScript::Object &aTargetObj) : TargetObj(aTargetObj) {}

BSContainer::ForEachResult RemoveTimerItemWithObjectFunctor::operator()(const BSTSmartPointer<Internal::ScriptTimer,
                                                                      BSTSmartPointerIntrusiveRefCount> &apObj, bool &arbRemove) const {
    arbRemove = apObj->pObject == &TargetObj;
    return BSContainer::Continue;
}

}}  // namespace GameScript

namespace GameScript {

TimerEventHandler::~TimerEventHandler() {}

bool TimerEventHandler::ScriptTimerCompare::operator()(const BSTSmartPointer<Internal::ScriptTimer,
                                                     BSTSmartPointerIntrusiveRefCount> &arElement1,
                                                     const BSTSmartPointer<Internal::ScriptTimer,
                                                     BSTSmartPointerIntrusiveRefCount> &arElement2) {
    return !arElement1 || !arElement2 || arElement1->uiTargetTime > arElement2->uiTargetTime;
}

}  // namespace GameScript
