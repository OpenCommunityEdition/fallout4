#pragma once
#include "sdk/sdkenums.h"

namespace bnet {

const char *CountryEnumToString(Country country);
Country CountryStringToEnum(const char *country);

}  // namespace bnet
