#include <type_traits>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatEvent.inl"

namespace CombatEventUtilities {

template <class T>
unsigned int GetEventID() {
    return std::remove_const<T>::type::QEventID();
}

}  // namespace CombatEventUtilities

template <class T>
unsigned int CombatEventT<T>::uiEventID = CombatEvent::GenerateEventID();

inline unsigned int CombatEvent::GenerateEventID() {
    static unsigned int uiEventTypeCounter = 0;
    BSASSERT(30, uiEventTypeCounter < 32, "Too many CombatEvents, size of uiRegisteredEvents needs to be increased");
    return uiEventTypeCounter++;
}

inline CombatEventSource::CombatEventSource() : uiRegisteredEvents(0), uiModifiedCount(0) {}

inline CombatEventSource::~CombatEventSource() {
    BSContainer::ClearHashMap(Map);
}

template <class T>
void CombatEventSource::Register(const CombatDelegate<void(T &)> &arDelegate) {
    Register(CombatEventUtilities::GetEventID<T>(), arDelegate);
}

template <class T>
void CombatEventSource::Register(const CombatDelegate<void(const T &)> &arDelegate) {
    Register(CombatEventUtilities::GetEventID<T>(), arDelegate);
}

template <class T>
void CombatEventSource::Unregister(const CombatPtr &arObjectPtr) {
    Unregister(CombatEventUtilities::GetEventID<T>(), arObjectPtr);
}

inline void CombatEventSource::Register(unsigned int auiEventID, const CombatDelegateBase &arDelegate) {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
    DelegateArray *pArray = 0;
    if (!Map.GetAt(auiEventID, pArray)) {
        pArray = new DelegateArray;
        Map.SetAt(auiEventID, pArray);
        uiRegisteredEvents |= 1 << auiEventID;
    }

    pArray->Add(arDelegate);
}

inline void CombatEventSource::Unregister(unsigned int auiEventID, const CombatPtr &arObjectPtr) {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
    DelegateArray *pArray = 0;
    unsigned int uiCount = 0;
    if (Map.GetAt(auiEventID, pArray) && pArray)
        uiCount = RemoveAllEqual(*pArray, arObjectPtr);

    BSASSERT(101, uiCount > 0, "CombatEventSource::Unregister was called for an object that was not registered");
    if (uiCount > 0) {
        if (pArray->QEmpty()) {
            Map.Remove(auiEventID);
            delete pArray;
            uiRegisteredEvents &= ~(1 << auiEventID);
        }
        uiModifiedCount++;
    }
}

template <class T>
bool CombatEventSource::IsEventRegistered() const {
    return (uiRegisteredEvents & (1 << CombatEventUtilities::GetEventID<T>())) > 0;
}

template <class T>
bool CombatEventSource::IsRegistered(const CombatDelegateBase &arDelegate) const {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
    bool bResult = false;
    DelegateArray *pArray;
    if (Map.GetAt(CombatEventUtilities::GetEventID<T>(), pArray))
        bResult = IsInArray(*pArray, arDelegate);
    return bResult;
}

// The delegates may register and unregister others, so this goes through a copy, and looks whether each is still there once that
// has happened.
template <class T>
bool CombatEventSource::NotifyInternal(T &arEvent) {
    bool bResult = false;
    if (IsEventRegistered<T>()) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
        unsigned int uiCurrentModifiedCount = uiModifiedCount;
        DelegateArray *pArray;
        if (Map.GetAt(CombatEventUtilities::GetEventID<T>(), pArray)) {
            BSTSmallArray<CombatDelegateBase, 16> delegateArray;
            pArray->CopyTo(delegateArray);
            for (unsigned int i = 0; i < delegateArray.QSize(); i++) {
                const CombatDelegate<void(T &)> &delegate = static_cast<const CombatDelegate<void(T &)> &>(delegateArray[i]);
                if (uiModifiedCount == uiCurrentModifiedCount || IsRegistered<T>(delegate)) {
                    delegate(arEvent);
                    bResult = true;
                }
            }
        }
    }

    return bResult;
}
