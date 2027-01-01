#include "f4_common.h"


// @f4 0x141c47d80
// BSAnimNote::IsEqual   bsanimnote.cpp:117
namespace f4m_141c47d90 {
bool NiObject_IsEqual(void* self, void* other);

struct BSAnimNote_141c47d90
{
    char pad[0x10];
    int type;
    float time;

    bool BSAnimNote_IsEqual(BSAnimNote_141c47d90* other);
};

bool BSAnimNote_141c47d90::BSAnimNote_IsEqual(BSAnimNote_141c47d90* other)
{
    if (NiObject_IsEqual(this, other) && type == other->type && time == other->time)
        return true;
    return false;
}
}   // namespace f4m_141c47d90
