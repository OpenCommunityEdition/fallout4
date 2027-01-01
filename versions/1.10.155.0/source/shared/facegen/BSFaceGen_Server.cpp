#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

namespace HTMLCallbackHash { extern const void *SUCCESS; }
namespace BSSystemFileStreamer { void UncacheAll(bool); }
extern SettingT<INISettingCollection> sFaceEmotionalIdlesAsset;
namespace FaceEmotionalIdles { void ReadFromFilename(const char *); }

namespace {

const void *GetMorphTypes(int (*apValue)(const char *, ...), unsigned int (*apValue2)(char *, unsigned int), const char *apString) {
    apValue("{ \"types\" : [ \"morphs\" ] }");
    return HTMLCallbackHash::SUCCESS;
}

const void *ReloadFaceEmotionalStateFile(int (*apValue)(const char *, ...), unsigned int (*apValue2)(char *, unsigned int),
                                         const char *apString) {
    BSSystemFileStreamer::UncacheAll(true);
    FaceEmotionalIdles::ReadFromFilename(sFaceEmotionalIdlesAsset.String());
    return HTMLCallbackHash::SUCCESS;
}

}  // namespace
