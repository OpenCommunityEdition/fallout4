#pragma once
#include <atomic>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/memory.h"

namespace bnet {

namespace _impl {

class RefCount {
    friend class Memory;

protected:
    virtual ~RefCount();

public:
    void AddRef() {
        ++m_counter;
    }

    void Release() {
        if (--m_counter <= 0)
            Memory::Delete(this);
    }

protected:
    RefCount();

private:
    std::atomic<int> m_counter;
};

}  // namespace _impl

}  // namespace bnet
