#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"

// A red-black tree whose links are in the nodes themselves. Access knows where: it has the static functions QKey, QMaxKeyValue, QParent,
// QLeftChild, QRightChild, QRootPtr, IsBlack, IsRed and those that set them. QKey of nullptr is the greatest key.
template <class T, class Key, class Access>
class BSTIntrusiveRBTree : protected Access {
public:
    struct RightLeft;

    // The two directions, so that each algorithm is written once for both.
    struct LeftRight {
        typedef RightLeft Flipped;
        static T *QThisSide(const T *apNode) { return Access::QLeftChild(apNode); }
        static T *QOtherSide(const T *apNode) { return Access::QRightChild(apNode); }
        static void SetThisSide(T *apNode, T *apChild) { Access::SetLeftChild(apNode, apChild); }
        static void SetOtherSide(T *apNode, T *apChild) { Access::SetRightChild(apNode, apChild); }
    };

    struct RightLeft {
        typedef LeftRight Flipped;
        static T *QThisSide(const T *apNode) { return Access::QRightChild(apNode); }
        static T *QOtherSide(const T *apNode) { return Access::QLeftChild(apNode); }
        static void SetThisSide(T *apNode, T *apChild) { Access::SetRightChild(apNode, apChild); }
        static void SetOtherSide(T *apNode, T *apChild) { Access::SetLeftChild(apNode, apChild); }
    };

private:
    // The next node in the order of the keys, or the one before.
    template <class Direction>
    static T *Iterate(T *apNode) {
        T *pNext = nullptr;
        if (apNode) {
            if (Direction::QOtherSide(apNode)) {
                pNext = Direction::QOtherSide(apNode);
                while (Direction::QThisSide(pNext))
                    pNext = Direction::QThisSide(pNext);
            } else {
                T *pParent = Access::QParent(apNode);
                while (pParent && !pNext) {
                    if (Direction::QThisSide(pParent) == apNode) {
                        pNext = pParent;
                    } else {
                        apNode = pParent;
                        pParent = Access::QParent(pParent);
                    }
                }
            }
        }
        return pNext;
    }

public:
    BSTIntrusiveRBTree();
    ~BSTIntrusiveRBTree();

    static void Insert(T *&arpRoot, T *apNode) {
        T *pFound;
        Insert(arpRoot, apNode, pFound);
    }

    // arpFound is the node in the tree with the key: apNode, unless there was one already. Then apNode is not inserted.
    static void Insert(T *&arpRoot, T *apNode, T *&arpFound) {
        if (!arpRoot) {
            Access::SetParent(apNode, nullptr);
            Access::SetBlack(apNode, true);
            Access::SetRootPtr(apNode, &arpRoot);
            Access::SetLeftChild(apNode, nullptr);
            Access::SetRightChild(apNode, nullptr);
            arpRoot = apNode;
            arpFound = apNode;
            return;
        }

        const Key key = Access::QKey(apNode);
        bool bFound = false;
        T *pParent;
        T *pCurrent = arpRoot;
        do {
            pParent = pCurrent;
            const Key currentKey = Access::QKey(pCurrent);
            if (key < currentKey) {
                pCurrent = Access::QLeftChild(pCurrent);
            } else if (key > currentKey) {
                pCurrent = Access::QRightChild(pCurrent);
            } else {
                arpFound = pCurrent;
                bFound = true;
            }
        } while (pCurrent && !bFound);

        if (!bFound) {
            T *pNode = apNode;
            Access::SetLeftChild(pNode, nullptr);
            Access::SetRightChild(pNode, nullptr);
            Access::SetParent(pNode, pParent);
            Access::SetBlack(pNode, false);
            Access::SetRootPtr(pNode, &arpRoot);
            if (key < Access::QKey(pParent))
                Access::SetLeftChild(pParent, pNode);
            else
                Access::SetRightChild(pParent, pNode);

            if (Access::IsRed(pParent)) {
                bool bDone;
                do {
                    T *pGrandParent = Access::QParent(pParent);
                    if (pParent == Access::QLeftChild(pGrandParent))
                        bDone = ResolveInsertUpwards<LeftRight>(arpRoot, pNode, pParent, pGrandParent);
                    else
                        bDone = ResolveInsertUpwards<RightLeft>(arpRoot, pNode, pParent, pGrandParent);
                } while (!bDone);
            }
            arpFound = apNode;
        }
    }

    static void Remove(T *apNode) {
        T *&rpRoot = *Access::QRootPtr(apNode);
        bool bBlack = Access::IsBlack(apNode);
        T *pLeft = Access::QLeftChild(apNode);
        T *pRight = nullptr;
        T *pReplacement = apNode;
        T *pChild;
        T *pParent;
        if (!pLeft) {
            pChild = Access::QRightChild(apNode);
        } else {
            pRight = Access::QRightChild(apNode);
            if (!pRight) {
                pChild = pLeft;
            } else {
                pReplacement = pRight;
                while (Access::QLeftChild(pReplacement))
                    pReplacement = Access::QLeftChild(pReplacement);
                pChild = Access::QRightChild(pReplacement);
            }
        }

        if (pReplacement == apNode) {
            pParent = Access::QParent(apNode);
            if (pChild)
                Access::SetParent(pChild, pParent);
            if (pParent) {
                if (apNode == Access::QLeftChild(pParent))
                    Access::SetLeftChild(pParent, pChild);
                else
                    Access::SetRightChild(pParent, pChild);
            } else {
                rpRoot = pChild;
            }
        } else {
            Access::SetParent(pLeft, pReplacement);
            Access::SetLeftChild(pReplacement, pLeft);
            if (pRight == pReplacement) {
                pParent = pReplacement;
            } else {
                pParent = Access::QParent(pReplacement);
                if (pChild)
                    Access::SetParent(pChild, pParent);
                Access::SetLeftChild(pParent, pChild);
                Access::SetRightChild(pReplacement, pRight);
                Access::SetParent(pRight, pReplacement);
            }

            T *pNodeParent = Access::QParent(apNode);
            if (pNodeParent) {
                if (apNode == Access::QLeftChild(pNodeParent))
                    Access::SetLeftChild(pNodeParent, pReplacement);
                else
                    Access::SetRightChild(pNodeParent, pReplacement);
            } else {
                rpRoot = pReplacement;
            }
            Access::SetParent(pReplacement, pNodeParent);

            bool bReplacementBlack = Access::IsBlack(pReplacement);
            Access::SetBlack(pReplacement, bBlack);
            bBlack = bReplacementBlack;
        }

        if (bBlack) {
            bool bDone;
            do {
                if (pChild == rpRoot || (pChild && !Access::IsBlack(pChild)))
                    break;
                if (pChild == Access::QLeftChild(pParent))
                    bDone = RebalanceAfterRemove<LeftRight>(rpRoot, pChild, pParent);
                else
                    bDone = RebalanceAfterRemove<RightLeft>(rpRoot, pChild, pParent);
            } while (!bDone);
            if (pChild)
                Access::SetBlack(pChild, true);
        }
    }

    // The node with the key, or else the one with the next greater key, or nullptr.
    static T *Search(T *apRoot, const Key &arKey) {
        T *pBest = nullptr;
        Key bestKey = Access::QMaxKeyValue();
        T *pCurrent = apRoot;
        while (pCurrent && bestKey != arKey) {
            const Key currentKey = Access::QKey(pCurrent);
            if (currentKey >= arKey && currentKey < bestKey) {
                pBest = pCurrent;
                bestKey = currentKey;
            }
            if (arKey < currentKey)
                pCurrent = Access::QLeftChild(pCurrent);
            else if (arKey > currentKey)
                pCurrent = Access::QRightChild(pCurrent);
        }
        return pBest;
    }

    static T *GetPredecessor(T *apNode) { return Iterate<RightLeft>(apNode); }
    static T *GetSuccessor(T *apNode) { return Iterate<LeftRight>(apNode); }

    // Puts apNewNode, which has the same key, in the place of apOldNode.
    static void ReplaceTreeNode(T *&arpRoot, T *apOldNode, T *apNewNode) {
        Access::SetBlack(apNewNode, Access::IsBlack(apOldNode));
        T *pParent = Access::QParent(apOldNode);
        Access::SetParent(apNewNode, pParent);
        if (!pParent)
            arpRoot = apNewNode;
        else if (Access::QLeftChild(pParent) == apOldNode)
            Access::SetLeftChild(pParent, apNewNode);
        else
            Access::SetRightChild(pParent, apNewNode);

        T *pLeft = Access::QLeftChild(apOldNode);
        Access::SetLeftChild(apNewNode, pLeft);
        if (pLeft)
            Access::SetParent(pLeft, apNewNode);

        T *pRight = Access::QRightChild(apOldNode);
        Access::SetRightChild(apNewNode, pRight);
        if (pRight)
            Access::SetParent(pRight, apNewNode);

        Access::SetRootPtr(apNewNode, &arpRoot);
    }

private:
    template <class Direction>
    static void Rotate(T *&arpRoot, T *apNode) {
        T *pPivot = Direction::QOtherSide(apNode);
        T *pParent = Access::QParent(apNode);
        T *pChild = Direction::QThisSide(pPivot);
        Direction::SetThisSide(pPivot, apNode);
        Access::SetParent(apNode, pPivot);
        Direction::SetOtherSide(apNode, pChild);
        if (pChild)
            Access::SetParent(pChild, apNode);

        if (!pParent)
            arpRoot = pPivot;
        else if (Direction::QThisSide(pParent) == apNode)
            Direction::SetThisSide(pParent, pPivot);
        else
            Direction::SetOtherSide(pParent, pPivot);
        Access::SetParent(pPivot, pParent);
    }

    // Returns whether the tree is in order again.
    template <class Direction>
    static bool ResolveInsertUpwards(T *&arpRoot, T *&arpNode, T *&arpParent, T *apGrandParent) {
        T *pUncle = Direction::QOtherSide(apGrandParent);
        if (pUncle && Access::IsRed(pUncle)) {
            Access::SetBlack(arpParent, true);
            Access::SetBlack(pUncle, true);
            arpParent = Access::QParent(apGrandParent);
            bool bDone;
            if (arpParent) {
                arpNode = apGrandParent;
                Access::SetBlack(apGrandParent, false);
                bDone = Access::IsBlack(arpParent);
            } else {
                bDone = true;
            }
            return bDone;
        }

        if (arpNode == Direction::QOtherSide(arpParent)) {
            Rotate<Direction>(arpRoot, arpParent);
            BSSwap(arpNode, arpParent);
        }
        Access::SetBlack(arpParent, true);
        Access::SetBlack(apGrandParent, false);
        Rotate<typename Direction::Flipped>(arpRoot, apGrandParent);
        return true;
    }

    template <class Direction>
    static bool RebalanceAfterRemove(T *&arpRoot, T *&arpChild, T *&arpParent) {
        T *pSibling = Direction::QOtherSide(arpParent);
        if (Access::IsRed(pSibling)) {
            Access::SetBlack(pSibling, true);
            Access::SetBlack(arpParent, false);
            Rotate<Direction>(arpRoot, arpParent);
            pSibling = Direction::QOtherSide(arpParent);
        }

        T *pNear = Direction::QThisSide(pSibling);
        T *pFar = Direction::QOtherSide(pSibling);
        bool bDone;
        if ((pNear && !Access::IsBlack(pNear)) || (pFar && !Access::IsBlack(pFar))) {
            if (!pFar || Access::IsBlack(pFar)) {
                Access::SetBlack(pNear, true);
                Access::SetBlack(pSibling, false);
                Rotate<typename Direction::Flipped>(arpRoot, pSibling);
                pSibling = Direction::QOtherSide(arpParent);
            }
            Access::SetBlack(pSibling, Access::IsBlack(arpParent));
            Access::SetBlack(arpParent, true);
            pFar = Direction::QOtherSide(pSibling);
            if (pFar)
                Access::SetBlack(pFar, true);
            Rotate<Direction>(arpRoot, arpParent);
            bDone = true;
        } else {
            Access::SetBlack(pSibling, false);
            arpChild = arpParent;
            arpParent = Access::QParent(arpParent);
            bDone = false;
        }
        return bDone;
    }
};
