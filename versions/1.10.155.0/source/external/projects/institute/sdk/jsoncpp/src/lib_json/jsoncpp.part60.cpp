
#include <deque>
#include <string>

// @f4 0x141484da0
// std::_Move_backward<std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >,std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> >    xutility:2592
namespace f4m_141484db0 {
namespace Json {
    typedef const char* Location;

    // src: PC_PDB_2019 (class names); layout from jsoncpp's reader (public source)
    class Reader {
    public:
        enum TokenType {
            tokenEndOfStream = 0
        };

        class Token {
        public:
            TokenType type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };
    };
}

typedef std::deque<Json::Reader::ErrorInfo>::iterator ErrorInfoIterator;

// src: PC_PDB_2019 0x141484db0
template ErrorInfoIterator std::_Move_backward(ErrorInfoIterator _First, ErrorInfoIterator _Last, ErrorInfoIterator _Dest);
}   // namespace f4m_141484db0
