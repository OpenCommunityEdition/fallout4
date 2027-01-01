// @f4 0x1425ad550
// ?SetAllRootPaths@ServerInfo@bnet@@AEAAX_N@Z
#include "f4_common.h"

struct StringTable_1425ad560;

namespace bnet {

enum LoggerSeverity { kSeverityError = 4 };
class BdkMemoryLogT;

class Logger {
public:
    template <class T> static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl {
template <class T> class StdAllocator;
namespace _detail {

template <class C, int Capacity, int Flag0, int Flag1, class Alloc>
class FixedString {
public:
    void Reset() { length = 0; text[0] = 0; }
    void* unknown00;
    size_t length;
    C text[Capacity];
    char pad[0x120];
private:
    void Append(const C* str, size_t n);
    friend struct ::StringTable_1425ad560;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];

const char* bnet_EndpointRootPath(unsigned int index, unsigned char flag);
size_t impl_StringUtil_CodePointLength(const char* s);

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char> > NameString_1425ad560;

struct StringTable_1425ad560 {
    char pad[0x110];
    NameString_1425ad560 names[20];

    void bnet_ServerInfo_SetAllRootPaths(unsigned char flag);
};

void StringTable_1425ad560::bnet_ServerInfo_SetAllRootPaths(unsigned char flag)
{
    for (size_t i = 0; i < 20; ++i)
    {
        const char* s = bnet_EndpointRootPath((unsigned int)i, flag);
        names[i].Reset();
        if (!s)
        {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        else
            names[i].Append(s, impl_StringUtil_CodePointLength(s));
    }
}
