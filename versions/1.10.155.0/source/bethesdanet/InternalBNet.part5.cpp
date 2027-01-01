// @f4 0x1425fb350
// ?SetNewGameSession@InternalBNet@bnet@@QEAAXPEBD@Z
#include "f4_common.h"
#include <utility>

namespace bnet { namespace _impl { template<class T> class StdAllocator; } }
namespace std {
    template<class T, class Allocator> class vector {
    public:
        vector& operator=(vector&&);
        T* first;
        T* last;
        T* limit;
    };
}
extern void (*DAT_1465a34c0)(void*);
struct FixedText40;
void detail_FixedString_Append(FixedText40*, const char*, size_t);

struct FixedText40 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t length;
    char local[40];
    ~FixedText40() {
        if (heap.first) DAT_1465a34c0(heap.first);
    }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    void operator=(FixedText40&& src) {
        Clear();
        if ((src.heap.limit - src.heap.first) != 0) {
            heap = std::move(src.heap);
            length = src.length;
        } else {
            detail_FixedString_Append(this, src.local, src.length);
        }
        src.Clear();
    }
};
FixedText40 bnet_Utilities_GenerateUUID();

struct InlineText {
    unsigned char prefix[8];
    size_t length;
    char local[1];
    void detail_FixedString_Append_2(const char* text);
    void Assign(const char* text) {
        length = 0;
        local[0] = 0;
        detail_FixedString_Append_2(text);
    }
};

struct TextState {
    unsigned char prefix[0x1a6e0];
    InlineText text;
    unsigned char remaining[0x2090 - sizeof(InlineText)];
    FixedText40 generatedGuid;
};

void bnet_InternalBNet_SetNewGameSession(TextState* state, const char* text) {
    state->generatedGuid = bnet_Utilities_GenerateUUID();
    state->text.Assign(text);
}
