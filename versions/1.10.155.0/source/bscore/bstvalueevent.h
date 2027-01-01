#pragma once
#include "bscore/bscoreenums.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"

template <class T> class BSTEventSource;
template <class T> class BSTValueEventSink;
template <class T> class BSTValueRequestEvent;

enum BSTValueEventFlag {
    CLEAR_EVENT_VALUE,
};

enum CopyEventDataAction {
    DO_NOT_CLEAR,
    CLEAR_EVENT_RECEIVED_FLAG,
    CLEAR_EVENT_VALUE,
    CLEAR_FLAG_AND_VALUE,
};

template <class T>
class BSTValueEvent {
public:
    typedef T ValueType;
    BSTValueEvent(T && arEventValue);
    BSTValueEvent(const T & arEventValue);
    BSTValueEvent();
    const BSTOptional<T> & QEventValue() const;
private:
    BSTOptional<T> OptionalValue;
};

template <class T>
class BSTValueRequestEvent {
    BSTValueRequestEvent(const BSTValueRequestEvent<T> & arValueEventSink);
public:
    BSTValueRequestEvent(BSTValueEventSink<T> & arValueEventSink);
private:
    BSTValueRequestEvent<T> & operator=(const BSTValueRequestEvent<T> &);
public:
    BSTValueEventSink<T> & rValueEventSink;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData();
        const typename T::ValueType & QValue() const;
        bool QHasValue() const;
        bool QEventReceived() const;
    private:
        BSTOptional<typename T::ValueType> OptionalValue;
        bool EventReceived;
    };
    typedef typename T::ValueType ValueType;
    typedef typename BSTValueEventSink<T>::BSTEventValueData EventData;
    BSTValueEventSink();
    virtual ~BSTValueEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *);
    typename BSTValueEventSink<T>::BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);
    typename BSTValueEventSink<T>::BSTEventValueData CopyEventData() const;
    bool HasValueAndValueIs(const typename T::ValueType & arVal) const;
    bool GetEventReceived() const;
    bool GetEventReceived(GetEventReceivedAction eActionFlag);
    void ClearEventData();
    BSSpinLock & QDataLock() const;
private:
    void OnEventReceived(const typename T::ValueType & arRHS);
    void OnEventReceived(const BSTOptional<typename T::ValueType> & arRHS);
    typename BSTValueEventSink<T>::BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    typedef typename T::ValueType ValueType;
    BSTValueEventSource(const typename T::ValueType & arValue);
    BSTValueEventSource();
    virtual ~BSTValueEventSource();
    bool SetValueIfDifferent(const typename T::ValueType & arValue);
    void SetValue(const typename T::ValueType & arValue);
    const typename T::ValueType & QValue() const;
    bool QHasValue() const;
    void ClearValue();
    void ClearValueIfHasValue();
    void BroadcastEvent();
    BSSpinLock & QDataLock() const;
private:
    virtual BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<T> &, BSTEventSource<BSTValueRequestEvent<T> > *);
    BSTOptional<typename T::ValueType> OptionalValue;
    BSSpinLock DataLock;
};
