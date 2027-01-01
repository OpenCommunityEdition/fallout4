#pragma once

namespace bnet { class Allocator; }

namespace bnet {

class Allocator {
public:
    typedef void * (*MallocFct)(unsigned __int64);
    typedef void (*FreeFct)(void *);
    Allocator(void * (*)(unsigned __int64), void (*)(void *));
    Allocator(const bnet::Allocator &);
    Allocator();
    bool IsSet() const;
    bnet::Allocator & operator=(const bnet::Allocator &);
    bool operator==(const bnet::Allocator &);
    void * Allocate(unsigned __int64 size) const;
    void Deallocate(void * ptr) const;
    void Reset();
private:
    void * (*allocate)(unsigned __int64);  // 0x0
    void (*deallocate)(void *);  // 0x8
};

}  // namespace bnet
