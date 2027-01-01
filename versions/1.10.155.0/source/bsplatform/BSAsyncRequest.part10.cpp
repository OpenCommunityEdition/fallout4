#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e5ff0
// BSPlatform::BSUploadRequest::operator=   bsasyncrequest.cpp:69
namespace f4m_1425e6000 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void BSPlatform_BSAsyncRequest_op_assign();
void std_unique_ptr_op_assign(uint64_t, uint64_t);

int64_t BSPlatform_BSUploadRequest_op_assign(int64_t argument1,int64_t argument2)



{

  int64_t *destination1;

  int64_t *destination2;

  uint64_t *value3;

  uint64_t *value4;

  

  if (argument1 != argument2) {

    BSPlatform_BSAsyncRequest_op_assign();

    destination1 = (int64_t *)(argument2 + 0x60);

    destination2 = (int64_t *)(argument1 + 0x60);

    if (destination2 != destination1) {

      value3 = (uint64_t *)*destination1;

      *destination1 = 0;

      value4 = (uint64_t *)*destination2;

      if (value3 != value4) {

        if (value4 != (uint64_t *)0x0) {

          (*reinterpret_cast<const StoredCallback1*>(*value4))((uint64_t)(value4), (uint64_t)(1));

        }

        *destination2 = (int64_t)value3;

      }

    }

    *(uint64_t *)(argument1 + 0x68) = *(uint64_t *)(argument2 + 0x68);

    *(uint64_t *)(argument2 + 0x68) = 0;

    std_unique_ptr_op_assign((uint64_t)(argument1 + 0x70),(uint64_t)(argument2 + 0x70));

    *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);

    *(uint64_t *)(argument2 + 0x78) = 0;

    *(uint64_t *)(argument1 + 0x80) = *(uint64_t *)(argument2 + 0x80);

    *(uint64_t *)(argument2 + 0x80) = 0;

    *(uint64_t *)(argument1 + 0x88) = *(uint64_t *)(argument2 + 0x88);

    *(uint64_t *)(argument2 + 0x88) = 0;

    *(uint64_t *)(argument1 + 0x90) = *(uint64_t *)(argument2 + 0x90);

    *(uint64_t *)(argument2 + 0x90) = 0;

  }

  return argument1;

}
}   // namespace f4m_1425e6000
