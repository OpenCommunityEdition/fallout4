#pragma once

template <class T, class U, class V>
class BSTIntrusiveRBTree : protected DEPENDENT {
public:
    struct LeftRight {
        typedef typename BSTIntrusiveRBTree<T, U, V>::RightLeft Flipped;
        // TODO QThisSide: DEPENDENT * QThisSide(const DEPENDENT *)
        // TODO QOtherSide: DEPENDENT * QOtherSide(const DEPENDENT *)
        // TODO SetThisSide: void SetThisSide(DEPENDENT *, DEPENDENT *)
        // TODO SetOtherSide: void SetOtherSide(DEPENDENT *, DEPENDENT *)
    };
    struct RightLeft {
        typedef typename BSTIntrusiveRBTree<T, U, V>::LeftRight Flipped;
        // TODO QThisSide: DEPENDENT * QThisSide(const DEPENDENT *)
        // TODO QOtherSide: DEPENDENT * QOtherSide(const DEPENDENT *)
        // TODO SetThisSide: void SetThisSide(DEPENDENT *, DEPENDENT *)
        // TODO SetOtherSide: void SetOtherSide(DEPENDENT *, DEPENDENT *)
    };
    BSTIntrusiveRBTree();
    ~BSTIntrusiveRBTree();
    // TODO Insert: void Insert(DEPENDENT *&, DEPENDENT *)
    // TODO Insert: void Insert(DEPENDENT *&, DEPENDENT *, DEPENDENT *&)
    // TODO Remove: void Remove(DEPENDENT *)
    // TODO Search: DEPENDENT * Search(DEPENDENT *, const U &)
    // TODO GetPredecessor: DEPENDENT * GetPredecessor(DEPENDENT *)
    // TODO GetSuccessor: DEPENDENT * GetSuccessor(DEPENDENT *)
    // TODO ReplaceTreeNode: void ReplaceTreeNode(DEPENDENT *&, DEPENDENT *, DEPENDENT *)
};
