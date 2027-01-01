#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

// A value of the game that an animation graph reads each frame, such as the speed of an actor.
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    BSAnimationGraphChannel(const BSFixedString &arChannelName) : ChannelName(arChannelName), iValue(0) {}
    virtual ~BSAnimationGraphChannel() {}

    void PollChannelUpdate(const bool abAllowEventQueuesC) { PollChannelUpdateImpl(abAllowEventQueuesC); }
    void Reset() { ResetImpl(); }
    const BSFixedString &QChannelName() const { return ChannelName; }

    template <class T>
    void SetValue(const T &arValue) {
        union {
            T Value;
            unsigned int iBits;
        };
        Value = arValue;
        iValue = iBits;
    }

    template <>
    void SetValue<bool>(const bool &arValue) { iValue = arValue; }

    template <class T>
    T GetValue() const;

    template <>
    int GetValue<int>() const { return iValue; }

private:
    virtual void PollChannelUpdateImpl(const bool abAllowEventQueuesC) = 0;
    virtual void ResetImpl() = 0;

    BSAnimationGraphChannel(const BSAnimationGraphChannel &);
    BSAnimationGraphChannel &operator=(const BSAnimationGraphChannel &);

    const BSFixedString ChannelName;
    unsigned int iValue;
};

// A channel whose value Poll gets from an object: Poll<Object, T> has operator()(name, allow event queues, object, value).
template <class Object, class T, template <class, class> class Poll>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, private Poll<Object, T> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString &arChannelName, const Object &arObject, const T &arInitialVal)
        : BSAnimationGraphChannel(arChannelName), rotObject(arObject) {
        SetValue(arInitialVal);
    }

private:
    virtual void PollChannelUpdateImpl(const bool abAllowEventQueuesC) {
        T Value;
        Poll<Object, T>::operator()(QChannelName(), abAllowEventQueuesC, rotObject, Value);
        SetValue(Value);
    }

    virtual void ResetImpl() {}

    const Object &rotObject;
};
