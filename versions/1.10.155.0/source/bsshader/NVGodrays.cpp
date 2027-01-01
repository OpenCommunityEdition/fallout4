#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsshader/nvgodrays.local.h"

extern SettingT<INIPrefSettingCollection> bNVGodraysEnable;
namespace NVGodrays { extern bool override_disable; }
namespace NVGodrays { extern const QualityDesc *quality_settings; }

SettingT<INIPrefSettingCollection> bNVGodraysEnable("bVolumetricLightingEnable:Display", true);
SettingT<INIPrefSettingCollection> iNVGodraysQuality("iVolumetricLightingQuality:Display", 0);

namespace NVGodrays {

BSTPoint3<float, BSTPointDefaultOps<float> > absorption_color;

bool IsEnabled() {
    return bNVGodraysEnable.Bool() && !override_disable;
}

void GetBufferProperties(unsigned int *out_downsampleSteps, unsigned int *out_msaaSamples) {
    if (out_downsampleSteps)
        *out_downsampleSteps = quality_settings->buffer_size;
    if (out_msaaSamples)
        *out_msaaSamples = quality_settings->msaa_samples;
}

}  // namespace NVGodrays
