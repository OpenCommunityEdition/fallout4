#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class IMovementQueryFlight;

class IMovementQueryFlight : public IMovementInterface {
    IMovementQueryFlight(const IMovementQueryFlight &);
public:
    IMovementQueryFlight() {}
    virtual ~IMovementQueryFlight() {}
    static const BSFixedString & QClassType() { return TypeString; }
private:
    const IMovementQueryFlight & operator=(const IMovementQueryFlight &);
public:
    static const BSFixedString TypeString;
};
