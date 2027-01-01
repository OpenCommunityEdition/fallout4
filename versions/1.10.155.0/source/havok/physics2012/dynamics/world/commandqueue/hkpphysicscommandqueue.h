#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpPhysicsCommand;

template <class T>
class hkpRelativePointer32 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRelativePointer32);
    hkpRelativePointer32();
    ~hkpRelativePointer32();
    void set(T *);
    operator T *() const;
    T *val() const;
    unsigned int m_relativeAddress;
};

class hkpPhysicsCommandQueue {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPhysicsCommandQueue);
    hkpPhysicsCommandQueue();
    hkpPhysicsCommandQueue(hkpPhysicsCommand *, int);
    ~hkpPhysicsCommandQueue();
    void init(hkpPhysicsCommand *, int);
    hkpRelativePointer32<hkpPhysicsCommand> m_start;
    unsigned int m_size;
    unsigned int m_capacity;
};
