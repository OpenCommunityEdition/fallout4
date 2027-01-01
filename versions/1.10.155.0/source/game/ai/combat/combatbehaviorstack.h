#pragma once

class CombatBehaviorStack;

class CombatBehaviorStack {
public:
    class ObjectPtr {
    public:
        ObjectPtr(const CombatBehaviorStack * apStack, unsigned int auiPosition);
        ObjectPtr();
        const CombatBehaviorStack * QStack() const;
        unsigned int QPosition() const;
    protected:
        const CombatBehaviorStack * pStack;  // 0x0
        unsigned int uiPosition;  // 0x8
    };
    CombatBehaviorStack();
    ~CombatBehaviorStack();
    CombatBehaviorStack::ObjectPtr AllocateObject(unsigned int auiSize);
    void DeallocateObject(unsigned int auiSize);
    void CheckBuffer(unsigned int auiSize);
    void Clear();
    unsigned int QSize() const;
    unsigned int QBufferSize() const;
    unsigned int QObjectPosition(const void * apObject) const;
protected:
    unsigned char * pBuffer;  // 0x0
    unsigned int uiBufferSize;  // 0x8
    unsigned int uiSize;  // 0xc
};
