#pragma once

class BSPathingStreamRead;
class BSPathingStreamWrite;

namespace `anonymous-namespace' {

struct IdleThresholds {
    IdleThresholds();
    bool QValid() const;
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
    float fDirectionThreshold;  // 0x0
    float fSpeedThreshold;  // 0x4
    float fRotationSpeedThreshold;  // 0x8
};

}  // namespace `anonymous-namespace'
