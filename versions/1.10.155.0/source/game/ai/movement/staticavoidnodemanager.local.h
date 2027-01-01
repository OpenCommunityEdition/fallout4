#pragma once

struct StaticAvoidNode;

namespace `anonymous-namespace' {

struct FindCloseAvoidNode {
private:
    FindCloseAvoidNode(const `anonymous-namespace'::FindCloseAvoidNode &);
public:
    FindCloseAvoidNode(float);
    bool operator()(const StaticAvoidNode &, const StaticAvoidNode &) const;
private:
    const `anonymous-namespace'::FindCloseAvoidNode & operator=(const `anonymous-namespace'::FindCloseAvoidNode &);
    const float fSqrTolerance;  // 0x0
};

}  // namespace `anonymous-namespace'
