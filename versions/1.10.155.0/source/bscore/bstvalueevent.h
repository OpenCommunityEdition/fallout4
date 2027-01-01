#pragma once
#include "bscore/bscoreenums.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"

// Global events that carry a value, which lasts: a source keeps the current value, and a sink has a copy of it from its construction on.
//
//     class IsPipboyActiveEvent : public BSTValueEvent<bool> { ... };
//     BSTValueEventSource<IsPipboyActiveEvent> and BSTValueEventSink<IsPipboyActiveEvent>

template <class T>
class BSTValueEventSink;

enum class BSTValueEventFlag {
    CLEAR_EVENT_VALUE,
};

enum class CopyEventDataAction {
    DO_NOT_CLEAR = 0,
    CLEAR_EVENT_RECEIVED_FLAG = 1,
    CLEAR_EVENT_VALUE = 2,
    CLEAR_FLAG_AND_VALUE = CLEAR_EVENT_RECEIVED_FLAG | CLEAR_EVENT_VALUE,
};

inline unsigned int operator&(CopyEventDataAction aeLeft, CopyEventDataAction aeRight) {
    return static_cast<unsigned int>(aeLeft) & static_cast<unsigned int>(aeRight);
}

template <class T>
class BSTValueEvent {
public:
    typedef T ValueType;

    BSTValueEvent() {}
    BSTValueEvent(const T &arEventValue) : OptionalValue(arEventValue) {}
    BSTValueEvent(T &&arEventValue) : OptionalValue(std::move(arEventValue)) {}

    const BSTOptional<T> &QEventValue() const { return OptionalValue; }

private:
    BSTOptional<T> OptionalValue;
};

// Asks the source for the current value, which it sends to the sink alone.
template <class T>
class BSTValueRequestEvent {
    BSTValueRequestEvent(const BSTValueRequestEvent<T> &arValueEventSink);

public:
    BSTValueRequestEvent(BSTValueEventSink<T> &arValueEventSink) : rValueEventSink(arValueEventSink) {}

private:
    BSTValueRequestEvent<T> &operator=(const BSTValueRequestEvent<T> &);

public:
    BSTValueEventSink<T> &rValueEventSink;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    typedef typename T::ValueType ValueType;

    class BSTEventValueData {
        friend class BSTValueEventSink<T>;

    public:
        BSTEventValueData() : EventReceived(false) {}

        const ValueType &QValue() const { return OptionalValue.QValue(); }
        bool QHasValue() const { return OptionalValue.QHasValue(); }
        bool QEventReceived() const { return EventReceived; }

    private:
        BSTOptional<ValueType> OptionalValue;
        bool EventReceived;
    };

    typedef BSTEventValueData EventData;

    BSTValueEventSink() {
        BSTGlobalEvent::RegisterSink<T>(this);
        BSTGlobalEvent::Notify(BSTValueRequestEvent<T>(*this));
    }

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<T>(this); }

    virtual BSEventNotifyControl ProcessEvent(const T &arEvent, BSTEventSource<T> *apSource) {
        OnEventReceived(arEvent.QEventValue());
        return Continue;
    }

    EventData CopyEventData() const {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return EventDataStruct;
    }

    bool HasValueAndValueIs(const ValueType &arVal) const {
        BSAutoLock<BSSpinLock> lock(DataLock);
        bool bIsValue = false;
        if (EventDataStruct.QHasValue())
            bIsValue = EventDataStruct.QValue() == arVal;
        return bIsValue;
    }

    EventData CopyEventData(CopyEventDataAction eActionFlag) {
        BSAutoLock<BSSpinLock> lock(DataLock);
        EventData data(EventDataStruct);
        if (0 != (eActionFlag & CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG))
            EventDataStruct.EventReceived = false;
        if (0 != (eActionFlag & CopyEventDataAction::CLEAR_EVENT_VALUE))
            EventDataStruct.OptionalValue.ClearValue();
        return data;
    }

    bool GetEventReceived() const {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return EventDataStruct.QEventReceived();
    }

    bool GetEventReceived(GetEventReceivedAction eActionFlag) {
        BSAutoLock<BSSpinLock> lock(DataLock);
        const bool bReceived = EventDataStruct.QEventReceived();
        if (eActionFlag == GetEventReceivedAction::CLEAR_EVENT_RECEIVED_FLAG)
            EventDataStruct.EventReceived = false;
        return bReceived;
    }

    void ClearEventData() {
        BSAutoLock<BSSpinLock> lock(DataLock);
        EventDataStruct.OptionalValue.ClearValue();
        EventDataStruct.EventReceived = false;
    }

    BSSpinLock &QDataLock() const { return DataLock; }

private:
    void OnEventReceived(const BSTOptional<ValueType> &arRHS) {
        BSAutoLock<BSSpinLock> lock(DataLock);
        EventDataStruct.OptionalValue = arRHS;
        EventDataStruct.EventReceived = true;
    }

    void OnEventReceived(const ValueType &arRHS) {
        BSAutoLock<BSSpinLock> lock(DataLock);
        EventDataStruct.OptionalValue.SetValue(arRHS);
        EventDataStruct.EventReceived = true;
    }

    EventData EventDataStruct;
    mutable BSSpinLock DataLock;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    typedef typename T::ValueType ValueType;

    BSTValueEventSource() {
        BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<T> >(this);
        BroadcastEvent();
    }

    BSTValueEventSource(const ValueType &arValue) : OptionalValue(arValue) {
        BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<T> >(this);
        BroadcastEvent();
    }

    virtual ~BSTValueEventSource() {
        BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<T> >(this);
        ClearValue();
    }

    bool SetValueIfDifferent(const ValueType &arValue) {
        BSAutoLock<BSSpinLock> lock(DataLock);
        bool bDifferent = OptionalValue.SetValueIfDifferent(arValue);
        if (bDifferent)
            BroadcastEvent();
        return bDifferent;
    }

    void SetValue(const ValueType &arValue) {
        BSAutoLock<BSSpinLock> lock(DataLock);
        OptionalValue.SetValue(arValue);
        BroadcastEvent();
    }

    const ValueType &QValue() const { return OptionalValue.QValue(); }

    bool QHasValue() const {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return OptionalValue.QHasValue();
    }

    void ClearValue() {
        BSAutoLock<BSSpinLock> lock(DataLock);
        OptionalValue.ClearValue();
        BroadcastEvent();
    }

    void ClearValueIfHasValue() {
        BSAutoLock<BSSpinLock> lock(DataLock);
        if (OptionalValue.QHasValue()) {
            OptionalValue.ClearValue();
            BroadcastEvent();
        }
    }

    void BroadcastEvent() {
        BSAutoLock<BSSpinLock> lock(DataLock);
        if (OptionalValue.QHasValue())
            BSTGlobalEvent::Notify(T(OptionalValue.QValue()));
        else
            BSTGlobalEvent::Notify(T(BSTValueEventFlag::CLEAR_EVENT_VALUE));
    }

    BSSpinLock &QDataLock() const { return DataLock; }

private:
    virtual BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<T> &arEvent, BSTEventSource<BSTValueRequestEvent<T> > *apSource) {
        BSAutoLock<BSSpinLock> lock(DataLock);
        BSTValueEventSink<T> &rSink = arEvent.rValueEventSink;
        if (OptionalValue.QHasValue())
            rSink.ProcessEvent(T(OptionalValue.QValue()), nullptr);
        else
            rSink.ProcessEvent(T(BSTValueEventFlag::CLEAR_EVENT_VALUE), nullptr);
        return Continue;
    }

    BSTOptional<ValueType> OptionalValue;
    mutable BSSpinLock DataLock;
};
