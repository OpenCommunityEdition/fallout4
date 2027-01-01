#pragma once

class BSFixedString;
struct IMovementInterface;

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual bool RegisterInterface(const BSFixedString &, IMovementInterface &) = 0;
    virtual IMovementInterface * GetInterface(const BSFixedString &) = 0;
    virtual const IMovementInterface * GetInterface(const BSFixedString &) const = 0;
    virtual void UnregisterInterface(const BSFixedString &) = 0;

    // T names itself in TypeString.
    template <class T>
    T *GetInterface() {
        return static_cast<T *>(GetInterface(T::TypeString));
    }
};
