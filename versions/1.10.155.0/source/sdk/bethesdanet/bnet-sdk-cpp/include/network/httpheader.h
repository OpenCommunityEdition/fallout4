#pragma once
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/networkstring.h"

namespace bnet {

template <class KeyT, class ValueT>
class HttpHeader {
public:
    template <class K, class V>
    HttpHeader(K &&key, V &&value) : m_key(std::forward<K>(key)), m_value(std::forward<V>(value)) {}

    HttpHeader(HttpHeader &&other) : m_key(std::move(other.m_key)), m_value(std::move(other.m_value)) {}

private:
    KeyT m_key;
    ValueT m_value;
};

}  // namespace bnet
