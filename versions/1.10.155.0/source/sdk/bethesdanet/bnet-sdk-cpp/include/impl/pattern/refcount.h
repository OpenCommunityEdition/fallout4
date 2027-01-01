#pragma once
#include <xxatomic>

namespace bnet {

namespace _impl {

class RefCount {
protected:
    virtual ~RefCount();
public:
    void AddRef();
    void Release();
protected:
    RefCount();
private:
    std::atomic<int> m_counter;  // 0x8
};

}  // namespace _impl

}  // namespace bnet
