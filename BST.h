#ifndef BST_H
#define BST_H

#include <iostream>
using namespace std;

struct TNode {
    int item;
    TNode* left;
    TNode* right;
};

class BST {
private:
    TNode* root;

    void InsertItem(TNode*& curnode, int item);
    void DeleteItem(TNode*& curnode, int item);
    void DeleteNode(TNode*& curnode);
    void GetPredecessor(TNode* curnode, int& data);
    void PrintTree(TNode* curnode);
    void MakeEmpty(TNode*& curnode);

    int GetHeightHelper(TNode* curnode);
    void StoreInOrder(TNode* node, int arr[], int& index);
    void BuildBalancedTree(TNode*& node, int arr[], int start, int end);

public:
    BST();
    ~BST();

    void PutItem(int item);     
    void DeleteItem(int item);
    void PrintTree();
    void MakeEmpty();
    int GetHeight();
    void SplitBalance();
};

#endif

