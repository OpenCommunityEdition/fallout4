#pragma once

template <class T, class U> class AStarNode;

template <class T, class U>
class AStarQueue {
public:
    typedef AStarNode<T, U> AStarNodeType;
    AStarQueue();
    ~AStarQueue();
    void SetMaxFitness(float afMaxFitness);
    void AddNode(AStarNode<T, U> * apNode);
    AStarNode<T, U> * PopFront();
    void RemoveNode(AStarNode<T, U> * apNode);
    void Clear();
    void CheckList();
    unsigned int GetBucketForNode(AStarNode<T, U> * apNode);
private:
    float fMaxFitness;
    AStarNode<T, U> * Buckets[20];
};
