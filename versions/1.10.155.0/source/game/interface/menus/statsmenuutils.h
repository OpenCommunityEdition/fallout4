#pragma once

namespace nsStatsMenuUtils { class ConditionBoyFunctor; }

namespace nsStatsMenuUtils {

enum ConditionBoyBody {
    CBB_NO_HARM,
    CBB_LEFT_ATTACK,
    CBB_RIGHT_ATTACK,
    CBB_LEFT_LEG = 4,
    CBB_RIGHT_LEG = 8,
};

enum ConditionBoyHead {
    CBH_NO_HARM,
    CBH_CRIPPLED_LIMB,
    CBH_DRUGGED,
    CBH_ADDICTED = 4,
    CBH_IRRADIATED = 8,
    CBH_PERCEPTION = 16,
};

class ConditionBoyFunctor {
public:
    ConditionBoyFunctor();
    unsigned int QBodyFlags() const { return BodyFlags; }
    unsigned int QHeadFlags() const { return HeadFlags; }
    bool operator==(const nsStatsMenuUtils::ConditionBoyFunctor & arRHS) const;
private:
    unsigned int BodyFlags;  // 0x0
    unsigned int HeadFlags;  // 0x4
};

}  // namespace nsStatsMenuUtils
