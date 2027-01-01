#pragma once

class InterfacedClass {
public:
    virtual ~InterfacedClass();
    virtual void * AllocateInterface(unsigned int) = 0;
};
