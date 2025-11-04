#include "BST.h"
#include <algorithm> // for std::max

BST::BST() {
    root = NULL;
}

BST::~BST() {
    MakeEmpty();
}

void BST::InsertItem(int item) {
    InsertItem(root, item);
}

void BST::InsertItem(TNode*& curnode, int item) {
    if (curnode == NULL) {
        curnode = new TNode;
        curnode->item = item;
        curnode->left = NULL;
        curnode->right = NULL;
    } else if (item < curnode->item)
        InsertItem(curnode->left, item);
    else if (item > curnode->item)
        InsertItem(curnode->right, item);
    else
        cout << "Duplicate item ignored: " << item << endl;
}

void BST::DeleteItem(int item) {
    DeleteItem(root, item);
}

void BST::DeleteItem(TNode*& curnode, int item) {
    if (curnode == NULL)
        return;
    else if (item < curnode->item)
        DeleteItem(curnode->left, item);
    else if (item > curnode->item)
        DeleteItem(curnode->right, item);
    else
        DeleteNode(curnode);
}

void BST::DeleteNode(TNode*& curnode) {
    TNode* temp;
    int data;

    if (curnode->left == NULL && curnode->right == NULL) {
        delete curnode;
        curnode = NULL;
    }
    else if (curnode->left == NULL) {
        temp = curnode;
        curnode = curnode->right;
        delete temp;
    } else if (curnode->right == NULL) {
        temp = curnode;
        curnode = curnode->left;
        delete temp;
    }
    else {
        GetPredecessor(curnode->left, data);
        curnode->item = data;
        DeleteItem(curnode->left, data);
    }
}

void BST::GetPredecessor(TNode* curnode, int& data) {
    while (curnode->right != NULL)
        curnode = curnode->right;
    data = curnode->item;
}

void BST::PrintTree() {
    PrintTree(root);
    cout << endl;
}

void BST::PrintTree(TNode* curnode) {
    if (curnode != NULL) {
        PrintTree(curnode->left);
        cout << curnode->item << " ";
        PrintTree(curnode->right);
    }
}

void BST::MakeEmpty() {
    MakeEmpty(root);
    root = NULL;
}

void BST::MakeEmpty(TNode*& curnode) {
    if (curnode != NULL) {
        MakeEmpty(curnode->left);
        MakeEmpty(curnode->right);
        delete curnode;
        curnode = NULL;
    }
}

int BST::GetHeight() {
    return GetHeightHelper(root);
}

int BST::GetHeightHelper(TNode* curnode) {
    if (curnode == NULL)
        return -1; 
    int leftHeight = GetHeightHelper(curnode->left);
    int rightHeight = GetHeightHelper(curnode->right);
    return 1 + std::max(leftHeight, rightHeight);
}

void BST::SplitBalance() {
    if (root == NULL)
        return;

    int arr[10000];
    int index = 0;
    StoreInOrder(root, arr, index);

    MakeEmpty();

    BuildBalancedTree(root, arr, 0, index - 1);
}

void BST::StoreInOrder(TNode* node, int arr[], int& index) {
    if (node != NULL) {
        StoreInOrder(node->left, arr, index);
        arr[index++] = node->item;
        StoreInOrder(node->right, arr, index);
    }
}

void BST::BuildBalancedTree(TNode*& node, int arr[], int start, int end) {
    if (start > end)
        return;

    int mid = (start + end) / 2;
    node = new TNode;
    node->item = arr[mid];
    node->left = NULL;
    node->right = NULL;

    BuildBalancedTree(node->left, arr, start, mid - 1);
    BuildBalancedTree(node->right, arr, mid + 1, end);
}
