#include "f4_common.h"
#include <new>

// @f4 0x141b0caf0
// BSCompanionDirectListener::BSCompanionDirectListener   bscompaniondirectlistener.cpp:31
namespace f4m_141b0cb00 {
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
extern const void* DAT_142e0a838[];
extern const char DAT_142e0a848[];
extern unsigned int DAT_1438442c8;
extern unsigned int DAT_1438442e0;
extern unsigned int DAT_1438442f8;
extern void BSListenSocket_ctor(void* listener, const BSFixedString& name, unsigned short port,
    unsigned int options, unsigned int bufferSize, unsigned int timeout);
// src: RTTI and executable string BSCompanionDirectListener identify the constructor.
void* ConstructCompanionDirectListener(void* listener)
{
    *static_cast<const void**>(listener) = DAT_142e0a838;

    BSListenSocket_ctor(static_cast<char*>(listener) + 8, BSFixedString(DAT_142e0a848), 0x6978,
        DAT_1438442c8, DAT_1438442e0, DAT_1438442f8);
    return listener;
}
}   // namespace f4m_141b0cb00
