#pragma once

template <class T>
class DFALL {
public:
    class AllocNode {
    public:
        T m_element;
    };
    void * Allocate();
    void Deallocate(void * p);
};
