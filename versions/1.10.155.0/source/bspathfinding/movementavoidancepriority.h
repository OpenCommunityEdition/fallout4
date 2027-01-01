#pragma once

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementAvoidancePriority;

class MovementAvoidancePriority {
public:
    MovementAvoidancePriority(const MovementAvoidancePriority & arPriority);
    MovementAvoidancePriority(unsigned int aiPriority, unsigned int aiTieBreaker);
    MovementAvoidancePriority();
    ~MovementAvoidancePriority();
    const MovementAvoidancePriority & operator=(const MovementAvoidancePriority & arPriority);
    void Set(unsigned int aiPriority, unsigned int aiTieBreaker) {
        iPriority = aiPriority;
        iTieBreaker = aiTieBreaker;
    }
    bool operator==(const MovementAvoidancePriority &) const;
    bool operator!=(const MovementAvoidancePriority &) const;
    bool operator>(const MovementAvoidancePriority & arPriority) const;
    bool operator<(const MovementAvoidancePriority &) const;
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    static const MovementAvoidancePriority MaxPrioritySC;
    static const MovementAvoidancePriority MinPrioritySC;
    static const MovementAvoidancePriority StaticPrioritySC;
private:
    unsigned int iPriority;  // 0x0
    unsigned int iTieBreaker;  // 0x4
};
