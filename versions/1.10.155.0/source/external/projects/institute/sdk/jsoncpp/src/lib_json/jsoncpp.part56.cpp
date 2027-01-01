
#include <deque>
#include <string>

// @f4 0x1414846e0
// std::_Move<std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >,std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > > >   xutility:2485
namespace f4m_1414846f0 {
namespace Json {
    typedef const char* Location;

    // src: PC_PDB_2019 (class names); layout from jsoncpp's reader (public source)
    class OurReader {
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

typedef std::deque<Json::OurReader::ErrorInfo>::iterator ErrorInfoIterator;

// src: PC_PDB_2019 0x1414846f0
template ErrorInfoIterator std::_Move(ErrorInfoIterator _First, ErrorInfoIterator _Last, ErrorInfoIterator _Dest);
}   // namespace f4m_1414846f0
