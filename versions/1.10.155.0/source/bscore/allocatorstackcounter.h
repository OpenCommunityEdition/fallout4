#pragma once

class AllocatorStackCounter {
public:
    static unsigned int GetCount();
    AllocatorStackCounter();
    ~AllocatorStackCounter();
private:
    static unsigned int uiCountS;
};
