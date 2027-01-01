#pragma once

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { namespace ASUtils { namespace AS3 { class Formatter; }}}}

namespace Scaleform {

namespace GFx {

namespace ASUtils {

namespace AS3 {

class Formatter {
public:
    Formatter();
    void EscapeWithMask(const char *, unsigned __int64, Scaleform::String &, const unsigned int *, bool);
    bool Unescape(const char *, unsigned __int64, Scaleform::String &, bool);
private:
    static bool InMask(int, const unsigned int *);
    void WriteHexNibble(unsigned char);
    unsigned char ReadHexNibble(const char *&, const char *);
    void WriteHexByte(unsigned char);
    unsigned char ReadHexByte(const char *&, const char *);
    void WriteHexWord(unsigned short);
    unsigned short ReadHexWord(const char *&, const char *);
    static bool IsHexDigit(char);
    unsigned short ReadHex(const char *&, const char *, unsigned char);
    Scaleform::GFx::ASUtils::AS3::Formatter & operator=(const Scaleform::GFx::ASUtils::AS3::Formatter &);
    char Buf[512];  // 0x0
    char * const Endp;  // 0x200
    char * pBuf;  // 0x208
};

}  // namespace AS3

}  // namespace ASUtils

}  // namespace GFx

}  // namespace Scaleform
