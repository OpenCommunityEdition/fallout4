#include "f4_common.h"


// @f4 0x141a8b880
// hknpCharacterProxyInternals::findContact   hknpcharacterproxy_manifold.cpp:457
namespace f4m_141a8b890 {
struct Candidate_141a8b890 {
    uint8_t unk00[0x40];
};

struct CandidateList_141a8b890 {
    Candidate_141a8b890* data;
    int32_t count;
};

struct Context_141a8b890 {
    uint8_t unk00[0x28];
    int32_t limit;
};

float hknpCharacterProxyInternals_compareContacts(void* a, Context_141a8b890* context, Candidate_141a8b890* candidate);

int32_t hknpCharacterProxyInternals_findContact(void* a, Context_141a8b890* context, CandidateList_141a8b890* list, float threshold)
{
    int32_t best = -1;
    if (context->limit != 0x7fffffff)
    {
        float bestValue = threshold;
        int32_t i = 0;
        while (i < list->count)
        {
            Candidate_141a8b890* candidate = &list->data[i];
            float value = hknpCharacterProxyInternals_compareContacts(a, context, candidate);
            if (value < bestValue)
            {
                bestValue = value;
                best = i;
            }
            ++i;
        }
    }
    return best;
}
}   // namespace f4m_141a8b890
