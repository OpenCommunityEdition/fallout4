#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class Actor;
class BSAnimationGraphChannel;
class BSFixedString;

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();
private:
    virtual void PollChannelUpdateImpl(const bool) = 0;
    virtual void ResetImpl() = 0;
    BSAnimationGraphChannel(const BSAnimationGraphChannel & arChannelName);
public:
    BSAnimationGraphChannel(const BSFixedString & arChannelName);
    void PollChannelUpdate(const bool abAllowEventQueuesC);
    void Reset();
    const BSFixedString & QChannelName() const;
private:
    BSAnimationGraphChannel & operator=(const BSAnimationGraphChannel &);
    const BSFixedString ChannelName;  // 0x10
    unsigned int iValue;  // 0x18
};

template <class T, class U, template <class, class> class V>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, private V<Actor, U> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString & arChannelName, const Actor & arObject, const U & arInitialVal);
private:
    virtual void PollChannelUpdateImpl(const bool abAllowEventQueuesC);
    virtual void ResetImpl();
    const Actor & rotObject;
};
