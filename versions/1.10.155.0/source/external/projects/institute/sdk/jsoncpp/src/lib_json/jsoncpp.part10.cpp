#include "f4_common.h"
#include <windows.h>

// @f4 0x141482270
// std::pair<Json::Value::CZString const ,Json::Value>::pair<Json::Value::CZString const ,Json::Value><Json::Value::CZString &,Json::Value const &>   utility:138
namespace f4m_141482280 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();
            char padding[0x10];
        };

        Value(const Value& other);
        ~Value();
        char padding[0x28];
    };
}

struct std_pair_ctor
{
    Json::Value::CZString first;
    Json::Value second;

    std_pair_ctor(const Json::Value::CZString& val1, Json::Value&& val2, void** formal);
};

std_pair_ctor::std_pair_ctor(const Json::Value::CZString& val1, Json::Value&& val2, void** formal)
    : first(val1), second(val2)
{
}
}   // namespace f4m_141482280
