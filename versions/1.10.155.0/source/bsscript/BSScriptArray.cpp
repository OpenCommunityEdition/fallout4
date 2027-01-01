#include "bsscript/bsscriptarray.h"
#include "bssystem/bsstorage.h"

namespace BSScript {

bool Array::SaveEmptyArray(BSStorage &arStorage, const IVMSaveLoadInterface &arIVMSaveLoadInterface) {
    return true;
}

}  // namespace BSScript
