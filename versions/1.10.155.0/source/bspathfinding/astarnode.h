#pragma once

template <class T, class U> class AStarNode;

template <class T, class U>
class AStarNode {
public:
    typedef T NodeType;
    typedef U NodeLinkType;
private:
    AStarNode(const AStarNode<T, U> & arNodeData);
public:
    AStarNode(const T & arNodeData);
    AStarNode();
    ~AStarNode();
    AStarNode<T, U> * QParentNode() const;
    void SetParentNode(AStarNode<T, U> * apNode);
    T & QNodeData();
    const T & QNodeData() const;
    void SetNodeData(const T & aNodeData);
    U & QParentLink();
    const U & QParentLink() const;
    void SetParentLink(const U & aLink);
    float QCost() const;
    void SetCost(float afCost);
    float QHeuristic() const;
    void SetHeuristic(float afHeuristic);
    float QFitness() const;
    unsigned __int64 QKey() const;
private:
    const AStarNode<T, U> & operator=(const AStarNode<T, U> &);
    float fCost;
    float fHeuristic;
    T NodeData;
    U ParentLink;
    unsigned __int64 iKey;
    AStarNode<T, U> * pParentAStarNode;
    AStarNode<T, U> ** ppPrevNode;
    AStarNode<T, U> * pNextNode;
};
