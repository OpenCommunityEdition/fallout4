#pragma once

namespace bnet {

namespace _impl {

class AsyncOperation {
public:
    virtual void Cancel() = 0;
    virtual float GetProgress() const = 0;
protected:
    virtual ~AsyncOperation();
public:
    AsyncOperation();
    unsigned __int64 GetOperationId() const;
protected:
    unsigned __int64 m_operationId;  // 0x8
};

}  // namespace _impl

}  // namespace bnet
