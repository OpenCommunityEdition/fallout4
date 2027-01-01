#pragma once

class BSPathingSearchParameters;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSPathingSearchParameters {
public:
    enum FLAGS {
        ALLOW_INCOMPLETE_PATH = 1,
        GO_DIRECT_IF_PATHING_FAILS,
        IGNORE_SMOOTHING_IF_FAILS = 4,
        USE_PREFERRED_PATH = 8,
        REQUIRES_HAVOK = 16,
        AVOID_PREFERRED_PATH = 32,
        MUST_QUEUE = 64,
        CAN_SHORTCUT = 128,
        ALLOW_UNATTACHED_CELL = 256,
        PROCESS_SYNCHRONOUSLY = 512,
        RESOLVE_GOAL_TO_CLOSEST = 0x400,
    };
    BSPathingSearchParameters(const BSPathingSearchParameters &);
    BSPathingSearchParameters();
    ~BSPathingSearchParameters() {}
    const BSPathingSearchParameters & operator=(const BSPathingSearchParameters & arParameters) {
        fPreferredCostFactor = arParameters.fPreferredCostFactor;
        fTangentSmoothingFactor = arParameters.fTangentSmoothingFactor;
        uiRetryCount = arParameters.uiRetryCount;
        uiFlags = arParameters.uiFlags;
        return *this;
    }
    unsigned short QFlags() const;
    bool QFlag(BSPathingSearchParameters::FLAGS aeFlag) const { return (aeFlag & uiFlags) != 0; }
    void SetFlag(BSPathingSearchParameters::FLAGS aeFlag) { uiFlags |= aeFlag; }
    void ClearFlag(BSPathingSearchParameters::FLAGS aeFlag) { uiFlags &= ~aeFlag; }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    float fPreferredCostFactor;  // 0x0
    float fTangentSmoothingFactor;  // 0x4
    unsigned short uiRetryCount;  // 0x8
private:
    unsigned short uiFlags;  // 0xa
};
