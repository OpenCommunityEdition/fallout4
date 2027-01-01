#pragma once

namespace StackTrace { class CallStackBuffer; }

namespace StackTrace {

class CallStackBuffer {
public:
    void SetCallStackBuffer(const unsigned __int64 *, const int);
    CallStackBuffer(const StackTrace::CallStackBuffer &);
    CallStackBuffer();
    ~CallStackBuffer();
    StackTrace::CallStackBuffer &operator=(const StackTrace::CallStackBuffer &);
    bool operator==(const StackTrace::CallStackBuffer &) const;
    bool operator!=(const StackTrace::CallStackBuffer &) const;
    int GetCount() const;
    const unsigned __int64 *GetData() const;
private:
    unsigned __int64 *pAddressBuffer;
    int iCount;
};

}  // namespace StackTrace
