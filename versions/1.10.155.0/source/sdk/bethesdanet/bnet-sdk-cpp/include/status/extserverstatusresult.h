#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { template <class T> class ArrayView; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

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
        const char * GetName() const;
        bnet::Status::ExtServerStatusResult::StatusEntry::Value GetValue() const;
        const char * GetValueRepresentation() const;
    private:
        bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0x0
        bnet::Status::ExtServerStatusResult::StatusEntry::Value m_value;  // 0x58
        bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_valueRepresentation;  // 0x60
    };
    bnet::ArrayView<bnet::Status::ExtServerStatusResult::StatusEntry> GetStatuses() const;
private:
    bnet::_impl::FixedVector<bnet::Status::ExtServerStatusResult::StatusEntry, 4, 1, bnet::_impl::StdAllocator<bnet::Status::ExtServerStatusResult::StatusEntry> > m_statuses;  // 0x0
};

}  // namespace Status

}  // namespace bnet
