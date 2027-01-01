#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>


// 1.10.163: 0x1426c85b0
namespace f4m_1426c85b0 {
// True for white space or a square bracket.
bool FUN_1426c85b0(char c)
{
    return isspace(c) || c == '[' || c == ']';
}
}   // namespace f4m_1426c85b0

// 1.10.163: 0x1426c85e0
namespace f4m_1426c85e0 {
// True for white space, a backslash or a double quote.
bool FUN_1426c85e0(char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace f4m_1426c85e0

// 1.10.163: 0x1426c8610
namespace f4m_1426c8610 {
// True for white space or a comma.
bool FUN_1426c8610(char c)
{
    return isspace(c) || c == ',';
}
}   // namespace f4m_1426c8610

// 1.10.163: 0x1426c8640
namespace f4m_1426c8640 {
// True for white space, a backslash or a double quote.
bool FUN_1426c8640(char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace f4m_1426c8640
