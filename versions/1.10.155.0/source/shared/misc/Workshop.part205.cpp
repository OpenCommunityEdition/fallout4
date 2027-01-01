#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <utility>

// @f4 0x14022e360
// hkArrayUtil::construct<hknpBodyCinfo>   hkarrayutil.inl:15
namespace f4m_14022e370 {
void hknpBodyCinfo_ctor(uint64_t);

void hkArrayUtil_construct(int64_t argument1,uint32_t argument2)



{

  uint64_t value1;

  

  if (0 < (int)argument2) {

    value1 = (uint64_t)argument2;

    do {

      if (argument1 != 0) {

        hknpBodyCinfo_ctor((uint64_t)(argument1));

      }

      argument1 = argument1 + 0x60;

      value1 = value1 - 1;

    } while (value1 != 0);

  }

  return;

}
}   // namespace f4m_14022e370
