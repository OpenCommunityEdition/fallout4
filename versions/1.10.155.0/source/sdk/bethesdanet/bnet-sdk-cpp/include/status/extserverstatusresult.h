#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { template <class T> class ArrayView; }

namespace bnet {

namespace Status {

class ExtServerStatusResult {
public:
    class StatusEntry {
    public:
        enum Value {
            Up,
            Down,
            Unknown,
        };
        const char *GetName() const { return m_name.c_str(); }
        Status::ExtServerStatusResult::StatusEntry::Value GetValue() const { return m_value; }
        const char *GetValueRepresentation() const;
    private:
        _impl::FixedString<50> m_name;
        Status::ExtServerStatusResult::StatusEntry::Value m_value;
        _impl::FixedString<64> m_valueRepresentation;
    };
    ArrayView<Status::ExtServerStatusResult::StatusEntry> GetStatuses() const { return MakeView(m_statuses); }
private:
    _impl::FixedVector<Status::ExtServerStatusResult::StatusEntry, 4> m_statuses;
};

}  // namespace Status

}  // namespace bnet
