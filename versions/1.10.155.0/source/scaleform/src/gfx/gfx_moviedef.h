#pragma once

namespace Scaleform {

namespace GFx {

namespace ActionPriority {

enum Priority {
    AP_Highest,
    AP_Initialize,
    AP_InitClip,
    AP_Construct,
    AP_Frame,
    AP_Normal = 4,
    AP_Load,
    AP_Count,
};

}  // namespace ActionPriority

}  // namespace GFx

}  // namespace Scaleform
