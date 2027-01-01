#pragma once

namespace bnet {

class Allocator {
public:
    typedef void *(*MallocFct)(unsigned __int64);
    typedef void (*FreeFct)(void *);

    Allocator(MallocFct allocFct, FreeFct freeFct);
    Allocator(const Allocator &other);
    Allocator();

    bool IsSet() const;
    Allocator &operator=(const Allocator &other);
    bool operator==(const Allocator &other);

    void *Allocate(unsigned __int64 size) const {
        return allocate(size);
    }

    void Deallocate(void *ptr) const {
        deallocate(ptr);
    }

    void Reset();

private:
    MallocFct allocate;
    FreeFct deallocate;
};

}  // namespace bnet
