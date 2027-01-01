// @f4 0x1405545f0
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::_Tidy   sstream:342
#include "f4_common.h"
#include "MemoryManager.h"

namespace std {
    template<class T> struct char_traits;
    template<class C, class Traits> struct __declspec(dllimport) basic_streambuf;
}

typedef std::basic_streambuf<char, std::char_traits<char> > StreamBuffer140554600;

void std_basic_stringbuf_Tidy(StreamBuffer140554600* stream);

namespace std {
    template<class T> struct char_traits {};

    template<class C, class Traits> struct __declspec(dllimport) basic_streambuf {
        friend void ::std_basic_stringbuf_Tidy(::StreamBuffer140554600* stream);
    protected:
        C* pptr() const;
        C* epptr() const;
        C* egptr() const;
        C* eback() const;
        void setg(C* first, C* next, C* last);
        void setp(C* first, C* last);
    public:
        uint8_t unk00[0x68];
        uint64_t buffer;
        uint32_t flags;
    };
}

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

void std_basic_stringbuf_Tidy(StreamBuffer140554600* stream)
{
    if (stream->flags & 1)
    {
        char* put = stream->pptr();
        char* edge = put ? stream->epptr() : stream->egptr();
        char* old = stream->eback();
        char* block = stream->eback();

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
    }

    stream->setg(0, 0, 0);
    stream->setp(0, 0);
    stream->flags &= ~1u;
    stream->buffer = 0;
}
