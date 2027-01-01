#pragma once

struct SubgraphHandle;
struct SubgraphIdentifier;

struct SubgraphHandle {
    SubgraphHandle(const unsigned __int64 aulHandle);
    SubgraphHandle();
    SubgraphHandle & operator=(const SubgraphHandle & arHandle);
    bool operator==(const SubgraphHandle & arHandle) const;
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    bool QIsValid() const;
    void Clear();
private:
    unsigned __int64 ulHandle;  // 0x0
};

struct SubgraphIdentifier {
    SubgraphIdentifier(const unsigned __int64 aulIdentifier);
    SubgraphIdentifier();
    SubgraphIdentifier & operator=(const SubgraphIdentifier & arIdentifier);
    bool operator==(const SubgraphIdentifier & arIdentifier) const;
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    bool QIsValid() const;
    void Clear();
private:
    unsigned __int64 ulIdentifier;  // 0x0
};
