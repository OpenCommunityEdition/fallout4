#pragma once

class BSFixedString;

// What a BSTAnimationGraphDataChannel polls from an actor of class T, as a value of type U. Most are specialized for Actor.

template <class T, class U>
class ActorSpeedChannel {
protected:
    ActorSpeedChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    U LastSpeed;
    U fScale;
};

template <class T, class U>
class ActorPitchChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorRollChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorTurnDeltaChannel {
protected:
    ActorTurnDeltaChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    U LastTurnDelta;
};

template <class T, class U>
class ActorPitchDeltaChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorDirectionChannel {
protected:
    ActorDirectionChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    bool bLastFrozen;
    U LastDirection;
};

template <class T, class U>
class ActorDirectionDegreesChannel {
protected:
    ActorDirectionDegreesChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    bool bLastFrozen;
    U LastDirection;
};

template <class T, class U>
class ActorWeaponSpeedChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorLeftWeaponSpeedChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorWantBlockChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorTimeDeltaChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorWardHealthChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorCopyGraphVariableChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorCCSuportChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorCCNormDotUpChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorCCOnStairsChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class ActorMovementDeltaSmoothedChannel {
protected:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
    virtual U GetCurrentMovementDelta(const T &) = 0;
    ActorMovementDeltaSmoothedChannel(const U aDampenMaxSpeedC, const U aDampenMaxAccelC, const U aDampenBlendOutTimeC);
    ActorMovementDeltaSmoothedChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    const U &QLastMovementDelta() const { return LastMovementDelta; }
private:
    ActorMovementDeltaSmoothedChannel(const ActorMovementDeltaSmoothedChannel<T, U> &);
    ActorMovementDeltaSmoothedChannel<T, U> &operator=(const ActorMovementDeltaSmoothedChannel<T, U> &);
    U LastMovementDelta;
    U ZeroOutMovementDeltaStart;
    U ZeroOutTime;
    const U DampenMaxSpeedC;
    const U DampenMaxAccelC;
    const U DampenBlendOutTimeC;
};

template <class T, class U>
class ActorTurnDeltaSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
protected:
    ActorTurnDeltaSmoothedChannel();
    virtual ~ActorTurnDeltaSmoothedChannel() {}
    virtual U GetCurrentMovementDelta(const T &arActorC);
};

template <class T, class U>
class ActorSpeedSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
protected:
    ActorSpeedSmoothedChannel();
    virtual ~ActorSpeedSmoothedChannel() {}
    void Reset(const T &arActorC);
    virtual U GetCurrentMovementDelta(const T &arActorC);
    U fScale;
};

template <class T, class U>
class PlayerFirstSpeedSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
protected:
    PlayerFirstSpeedSmoothedChannel();
    virtual ~PlayerFirstSpeedSmoothedChannel() {}
    void Reset(const T &arActorC);
    virtual U GetCurrentMovementDelta(const T &arActorC);
    U fScale;
};

template <class T, class U>
class PlayerPitchDeltaSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
protected:
    PlayerPitchDeltaSmoothedChannel();
    virtual ~PlayerPitchDeltaSmoothedChannel() {}
    virtual U GetCurrentMovementDelta(const T &arActorC);
};

template <class T, class U>
class PlayerDirectionSmoothedChannel {
protected:
    PlayerDirectionSmoothedChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    U LastDirection;
};

template <class T, class U>
class PlayerControllerXSumChannel {
protected:
    PlayerControllerXSumChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    U XSum;
};

template <class T, class U>
class PlayerControllerYSumChannel {
protected:
    PlayerControllerYSumChannel();
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &arActorC);
    U YSum;
};

template <class T, class U>
class PlayerControllerYSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
protected:
    PlayerControllerYSmoothedChannel();
    virtual ~PlayerControllerYSmoothedChannel() {}
    virtual U GetCurrentMovementDelta(const T &arActorC);
};

template <class T, class U>
class PlayerControllerXSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
protected:
    PlayerControllerXSmoothedChannel();
    virtual ~PlayerControllerXSmoothedChannel() {}
    virtual U GetCurrentMovementDelta(const T &arActorC);
};

template <class T, class U>
class PlayerControllerXRawChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};

template <class T, class U>
class PlayerControllerYRawChannel {
protected:
    void operator()(const BSFixedString &arChannelName, const bool abAllowEventQueuesC, const T &arActorC, U &arValue);
    void Reset(const T &) {}
};
