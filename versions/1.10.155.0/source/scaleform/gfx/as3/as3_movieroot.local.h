#pragma once
#include "scaleform/kernel/sf_string.h"

namespace Scaleform {

namespace GFx {

namespace AS3 {

class PathTokenizer {
public:
    PathTokenizer(const char *);
    bool HasToken() const;
    const Scaleform::StringDataPtr & NextToken() const;
private:
    Scaleform::StringDataPtr Path;  // 0x0
    Scaleform::StringDataPtr Token;  // 0x10
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
