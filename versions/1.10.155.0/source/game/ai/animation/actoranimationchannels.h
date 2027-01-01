#pragma once

class Actor;
class BSFixedString;
template <class T, class U> class ActorMovementDeltaSmoothedChannel;

template <class T, class U>
class ActorSpeedChannel {
    // TODO ActorSpeedChannel: DEPENDENT ActorSpeedChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
protected:
    U LastSpeed;
    U fScale;
};

template <class T, class U>
class ActorPitchChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorRollChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorTurnDeltaChannel {
    // TODO ActorTurnDeltaChannel: DEPENDENT ActorTurnDeltaChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
protected:
    U LastTurnDelta;
};

template <class T, class U>
class ActorPitchDeltaChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorDirectionChannel {
    // TODO ActorDirectionChannel: DEPENDENT ActorDirectionChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
    // TODO bLastFrozen: its type differs between instantiations, such as bool
protected:
    U LastDirection;
};

template <class T, class U>
class ActorDirectionDegreesChannel {
    // TODO ActorDirectionDegreesChannel: DEPENDENT ActorDirectionDegreesChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
    // TODO bLastFrozen: its type differs between instantiations, such as bool
protected:
    U LastDirection;
};

template <class T, class U>
class ActorWeaponSpeedChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorLeftWeaponSpeedChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorWantBlockChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorTimeDeltaChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorWardHealthChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorCopyGraphVariableChannel {
protected:
    void operator()(const BSFixedString &, const bool, const Actor &, U &);
    void Reset(const Actor &);
};

template <class T, class U>
class ActorCCSuportChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const U, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorCCNormDotUpChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorCCOnStairsChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const U, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class ActorMovementDeltaSmoothedChannel {
    // TODO ~ActorMovementDeltaSmoothedChannel: DEPENDENT ~ActorMovementDeltaSmoothedChannel()
    virtual U GetCurrentMovementDelta(const T &) = 0;
    // TODO ActorMovementDeltaSmoothedChannel: DEPENDENT ActorMovementDeltaSmoothedChannel(const ActorMovementDeltaSmoothedChannel<T, U> &)
    // TODO ActorMovementDeltaSmoothedChannel: DEPENDENT ActorMovementDeltaSmoothedChannel(const U, const U, const U)
    // TODO ActorMovementDeltaSmoothedChannel: DEPENDENT ActorMovementDeltaSmoothedChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
protected:
    const U & QLastMovementDelta() const;
private:
    ActorMovementDeltaSmoothedChannel<T, U> & operator=(const ActorMovementDeltaSmoothedChannel<T, U> &);
    U LastMovementDelta;
    U ZeroOutMovementDeltaStart;
    U ZeroOutTime;
    const U DampenMaxSpeedC;
    const U DampenMaxAccelC;
    const U DampenBlendOutTimeC;
};

template <class T, class U>
class ActorTurnDeltaSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
    // TODO ActorTurnDeltaSmoothedChannel: DEPENDENT ActorTurnDeltaSmoothedChannel()
    // TODO ~ActorTurnDeltaSmoothedChannel: DEPENDENT ~ActorTurnDeltaSmoothedChannel()
    virtual U GetCurrentMovementDelta(const T & arActorC);
};

template <class T, class U>
class ActorSpeedSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
    // TODO ActorSpeedSmoothedChannel: DEPENDENT ActorSpeedSmoothedChannel()
    // TODO ~ActorSpeedSmoothedChannel: DEPENDENT ~ActorSpeedSmoothedChannel()
    // TODO Reset: DEPENDENT Reset(const T &)
    virtual U GetCurrentMovementDelta(const T & arActorC);
    U fScale;
};

template <class T, class U>
class PlayerFirstSpeedSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
    // TODO PlayerFirstSpeedSmoothedChannel: DEPENDENT PlayerFirstSpeedSmoothedChannel()
    // TODO ~PlayerFirstSpeedSmoothedChannel: DEPENDENT ~PlayerFirstSpeedSmoothedChannel()
    // TODO Reset: DEPENDENT Reset(const T &)
    virtual U GetCurrentMovementDelta(const T & arActorC);
    U fScale;
};

template <class T, class U>
class PlayerPitchDeltaSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
    // TODO PlayerPitchDeltaSmoothedChannel: DEPENDENT PlayerPitchDeltaSmoothedChannel()
    // TODO ~PlayerPitchDeltaSmoothedChannel: DEPENDENT ~PlayerPitchDeltaSmoothedChannel()
    virtual U GetCurrentMovementDelta(const T & arActorC);
};

template <class T, class U>
class PlayerDirectionSmoothedChannel {
    // TODO PlayerDirectionSmoothedChannel: DEPENDENT PlayerDirectionSmoothedChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
protected:
    U LastDirection;
};

template <class T, class U>
class PlayerControllerXSumChannel {
    // TODO PlayerControllerXSumChannel: DEPENDENT PlayerControllerXSumChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
protected:
    U XSum;
};

template <class T, class U>
class PlayerControllerYSumChannel {
    // TODO PlayerControllerYSumChannel: DEPENDENT PlayerControllerYSumChannel()
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
protected:
    U YSum;
};

template <class T, class U>
class PlayerControllerYSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
    // TODO PlayerControllerYSmoothedChannel: DEPENDENT PlayerControllerYSmoothedChannel()
    // TODO ~PlayerControllerYSmoothedChannel: DEPENDENT ~PlayerControllerYSmoothedChannel()
    virtual U GetCurrentMovementDelta(const T & arActorC);
};

template <class T, class U>
class PlayerControllerXSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, U> {
    // TODO PlayerControllerXSmoothedChannel: DEPENDENT PlayerControllerXSmoothedChannel()
    // TODO ~PlayerControllerXSmoothedChannel: DEPENDENT ~PlayerControllerXSmoothedChannel()
    virtual U GetCurrentMovementDelta(const T & arActorC);
};

template <class T, class U>
class PlayerControllerXRawChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};

template <class T, class U>
class PlayerControllerYRawChannel {
    // TODO operator(): DEPENDENT operator()(const BSFixedString &, const DEPENDENT, const T &, U &)
    // TODO Reset: DEPENDENT Reset(const T &)
};
