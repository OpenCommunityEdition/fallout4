#pragma once

class MovementStateProxy;
struct IMovementState;

class MovementStateProxy {
    MovementStateProxy(const MovementStateProxy &);
public:
    MovementStateProxy();
    void SetMovementState(const IMovementState &);
    const IMovementState & QMovementState() const;
private:
    const MovementStateProxy & operator=(const MovementStateProxy &);
    const IMovementState * pMovementState;  // 0x0
};
