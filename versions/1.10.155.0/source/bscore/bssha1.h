#pragma once
#include <string.h>

namespace BSSHA1 { class Value; }

namespace BSSHA1 {

class Value {
public:
    Value(const BSSHA1::Value & aRhs);
    Value(const void * apData, unsigned __int64 aLen);
    Value() { memset(MD, 0, sizeof(MD)); }
    const BSSHA1::Value & operator=(const BSSHA1::Value & aRhs);
    bool operator==(const BSSHA1::Value & aRhs) const { return memcmp(MD, aRhs.MD, sizeof(MD)) == 0; }
    bool operator!=(const BSSHA1::Value &) const;
    bool operator<(const BSSHA1::Value &) const;
    bool operator>(const BSSHA1::Value & aRhs) const;
    bool operator<=(const BSSHA1::Value & aRhs) const;
    bool operator>=(const BSSHA1::Value &) const;
private:
    static const unsigned int DigestByteLengthC;
    unsigned char MD[20];  // 0x0
};

}  // namespace BSSHA1
