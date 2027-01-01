// @f4 0x141482ee0
// std::_Tree_buy<std::pair<Json::Value::CZString const ,Json::Value>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> > >::_Buynode<std::pair<Json::Value::CZString const ,Json::Value>    xtree:945
// src: PC_PDB_2019 0x141482ef0
#include "f4_common.h"
#include <xtree>

namespace Json {
class Value {
public:
    class CZString {
    public:
        void* _p;
        size_t _n;
        CZString(const CZString&);
        ~CZString();
    };
    void* _p;
    char _pad[32];
    Value(const Value&);
    ~Value();
};
}

typedef std::pair<const Json::Value::CZString, Json::Value> MyVal;
typedef MyVal& MyValArg;
typedef std::_Tree_buy<MyVal, std::allocator<MyVal> > Buy;

template<>
Buy::_Nodeptr Buy::_Buynode0();

template Buy::_Nodeptr Buy::_Buynode<MyValArg>(MyValArg&&);
