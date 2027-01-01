#pragma once

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementAvoidancePriority;

class MovementAvoidancePriority {
public:
    MovementAvoidancePriority(const MovementAvoidancePriority & arPriority) :
        iPriority(arPriority.iPriority),
        iTieBreaker(arPriority.iTieBreaker) {
    }
    MovementAvoidancePriority(unsigned int aiPriority, unsigned int aiTieBreaker) : iPriority(aiPriority), iTieBreaker(aiTieBreaker) {}
    MovementAvoidancePriority() : iPriority(0xFFFFFFFF), iTieBreaker(0) {}
    ~MovementAvoidancePriority() {}
    const MovementAvoidancePriority & operator=(const MovementAvoidancePriority & arPriority) {
        iPriority = arPriority.iPriority;
        iTieBreaker = arPriority.iTieBreaker;
        return *this;
    }
    void Set(unsigned int aiPriority, unsigned int aiTieBreaker) {
        iPriority = aiPriority;
        iTieBreaker = aiTieBreaker;
    }
    bool operator==(const MovementAvoidancePriority &) const;
    bool operator!=(const MovementAvoidancePriority &) const;
    bool operator>(const MovementAvoidancePriority & arPriority) const {
        return iPriority > arPriority.iPriority || (iPriority == arPriority.iPriority && iTieBreaker > arPriority.iTieBreaker);
    }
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
