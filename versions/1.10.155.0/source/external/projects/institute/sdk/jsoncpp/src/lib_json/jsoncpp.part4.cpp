#include "f4_common.h"
#include <string>
#include <vector>
#include <memory>

// @f4 0x14148f6a0
// Json::Reader::addErrorAndRecover   jsoncpp.cpp:967
namespace f4m_14148f6b0 {
struct Entry_14148f6b0 {
    uint32_t id;
    uint8_t rest[0x1c];
};

struct Queue_14148f6b0 {
    uint8_t pad0[0x28];
    uint8_t list[0x20];     // 0x28
    int32_t cursor;         // 0x48

    bool Json_Reader_addErrorAndRecover(void* a, void* b, uint32_t target);
};

void Json_Reader_addError(Queue_14148f6b0* q, void* a, void* b, int zero);
bool Json_Reader_readToken(Queue_14148f6b0* q, Entry_14148f6b0* out);
void std_deque_resize(void* list, int64_t index);

bool Queue_14148f6b0::Json_Reader_addErrorAndRecover(void* a, void* b, uint32_t target)
{
    Json_Reader_addError(this, a, b, 0);
    int64_t index = cursor;
    Entry_14148f6b0 value;
    do {
        if (!Json_Reader_readToken(this, &value))
            std_deque_resize(list, index);
    } while (value.id != target && value.id != 0);
    std_deque_resize(list, index);
    return false;
}
}   // namespace f4m_14148f6b0
