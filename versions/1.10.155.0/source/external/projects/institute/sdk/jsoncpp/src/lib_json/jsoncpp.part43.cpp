// @f4 0x1414823b0
// std::pair<Json::Value::CZString const ,Json::Value>::pair<Json::Value::CZString const ,Json::Value><Json::Value::CZString,Json::Value>   utility:182
#include "f4_common.h"

namespace Json {
class Value {
public:
    class CZString {
    public:
        CZString(const CZString&);
        ~CZString();
    private:
        const char* text;
        unsigned int index;
    };
    Value(const Value&);
    ~Value();
private:
    uint64_t payload;
    unsigned int typeAndFlags;
    void* comments;
};
}

#include <utility>
typedef Json::Value::CZString Key;
template std::pair<const Key, Json::Value>::pair(std::pair<Key, Json::Value>&&, void**);
