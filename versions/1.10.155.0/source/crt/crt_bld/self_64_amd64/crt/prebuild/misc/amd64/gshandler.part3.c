#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937680
// __GSHandlerCheck   gshandler.c:78
namespace f4m_142937690 {
struct Record_142937690 {
    char pad00[0x38];
    void* extra;  // 38
};
void GSHandlerCheckCommon(void* b, Record_142937690* record, void* extra);

// Runs GSHandlerCheckCommon for the record and answers 1.
uint32_t GSHandlerCheck(void* a, void* b, void* c, Record_142937690* record)
{
    GSHandlerCheckCommon(b, record, record->extra);
    return 1;
}
}   // namespace f4m_142937690
