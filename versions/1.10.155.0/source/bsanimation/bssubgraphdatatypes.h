#pragma once

struct SubgraphHandle;
struct SubgraphIdentifier;

struct SubgraphHandle {
    SubgraphHandle(const unsigned __int64 aulHandle);
    SubgraphHandle();

    SubgraphHandle &operator=(const SubgraphHandle &arHandle) {
        ulHandle = arHandle.ulHandle;
        return *this;
    }

    bool operator==(const SubgraphHandle &arHandle) const { return ulHandle == arHandle.ulHandle; }
    operator const unsigned __int64() const { return ulHandle; }
    operator unsigned __int64() { return ulHandle; }
    bool QIsValid() const { return ulHandle != 0; }
    void Clear() { ulHandle = 0; }
private:
    unsigned __int64 ulHandle;
};

struct SubgraphIdentifier {
    SubgraphIdentifier(const unsigned __int64 aulIdentifier);
    SubgraphIdentifier();

    SubgraphIdentifier &operator=(const SubgraphIdentifier &arIdentifier) {
        ulIdentifier = arIdentifier.ulIdentifier;
        return *this;
    }

    bool operator==(const SubgraphIdentifier &arIdentifier) const { return ulIdentifier == arIdentifier.ulIdentifier; }
    operator const unsigned __int64() const { return ulIdentifier; }
    operator unsigned __int64() { return ulIdentifier; }
    bool QIsValid() const { return ulIdentifier != 0; }
    void Clear() { ulIdentifier = 0; }
private:
    unsigned __int64 ulIdentifier;
};

namespace SubgraphDataUtils {
static const SubgraphIdentifier EmptyIdentifierSC(0);
}
