#include "bsscript/bsscriptarray.h"
#include "bssystem/bsstorage.h"

namespace BSScript {

Array::~Array() {}

bool Array::SaveEmptyArray(BSStorage &arStorage, const IVMSaveLoadInterface &arIVMSaveLoadInterface) {
    return true;
}

}  // namespace BSScript
