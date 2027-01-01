#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14235e740
// XML_ParserCreate_MM
namespace f4m_14235e750 {
void FUN_14235e170(void*, void*, void*, int);

void XML_ParserCreate_MM_f(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14235e170(apArg1, apArg2, apArg3, 0);
}
}   // namespace f4m_14235e750

// @f4 0x14235e750
// XML_ParserCreate
namespace f4m_14235e760 {
void XML_ParserCreate_MM_f(void*, int, int);

void XML_ParserCreate_f(void* apArg1)
{
    XML_ParserCreate_MM_f(apArg1, 0, 0);
}
}   // namespace f4m_14235e760

// @f4 0x14235e760
// XML_ParserCreateNS
namespace f4m_14235e770 {
// Reasoned: XML_ParserCreate_MM_f with no first value and the byte passed by address.
struct FUN_14235e770_Object
{
    void* XML_ParserCreate_MM_f(void* first, const uint8_t* value);
    void* XML_ParserCreateNS_f(uint8_t value);
};

void* FUN_14235e770_Object::XML_ParserCreateNS_f(uint8_t value)
{
    uint8_t copy = value;
    return XML_ParserCreate_MM_f(NULL, &copy);
}
}   // namespace f4m_14235e770
