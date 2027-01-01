#include "bshavok/bhkstream.h"

namespace { extern bhkStream::SaveBinaryLayout CurrentLayout; }

namespace bhkStream {

void SetSaveTargetLayout(SaveBinaryLayout aLayout) {
    CurrentLayout = aLayout;
}

SaveBinaryLayout GetSaveTargetLayout() {
    return CurrentLayout;
}

}  // namespace bhkStream
