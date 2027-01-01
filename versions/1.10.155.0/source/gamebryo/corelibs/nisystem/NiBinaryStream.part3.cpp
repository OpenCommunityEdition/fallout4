#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3f280
// NiBinaryStream::PutS   nibinarystream.cpp:75
namespace f4m_141b3f290 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);

int64_t NiBinaryStream_PutS(int64_t *argument1,char *argument2)



{

  char value1;

  int64_t value2;

  int64_t value3;

  

  value3 = 0;

  value1 = *argument2;

  while( true ) {

    if (value1 == '\0') {

      return value3;

    }

    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(1));

    argument2 = argument2 + 1;

    argument1[1] = argument1[1] + value2;

    if (value2 != 1) break;

    value3 = value3 + 1;

    value1 = *argument2;

  }

  return value3;

}
}   // namespace f4m_141b3f290
