#pragma once

class BSCompanionConnection;
class BSCompanionIListener;

class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener();
    virtual BSCompanionConnection * Accept(bool &) = 0;
    static BSCompanionIListener * Create();
};
