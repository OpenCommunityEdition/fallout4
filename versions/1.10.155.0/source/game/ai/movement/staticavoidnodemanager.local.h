#pragma once

struct StaticAvoidNode;

namespace {

struct FindCloseAvoidNode {
private:
    FindCloseAvoidNode(const FindCloseAvoidNode &);
public:
    FindCloseAvoidNode(float);
    bool operator()(const StaticAvoidNode &, const StaticAvoidNode &) const;
private:
    const FindCloseAvoidNode & operator=(const FindCloseAvoidNode &);
    const float fSqrTolerance;  // 0x0
};

}  // namespace
