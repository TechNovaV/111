#include <iostream>
using namespace std;

typedef int TYPEINFO;
struct Node{
    TYPEINFO data;
    Node* left;
    Node* right;
};
typedef Node* NodeTree;
typedef NodeTree BST;
NodeTree createNode(int x){
    NodeTree p;
    p = new Node;
    p->data = x;
    p->left = NULL;
    p->right = NULL;
    return p;
}
void init(BST &root){
    root = NULL;
}

// a. Them 1 node vao cay BST
void insertTree(BST &root, int x){
    if(root == NULL) root = createNode(x);
    else if(x < root->data) insertTree(root->left, x);
    else if(x > root->data) insertTree(root->right, x);
}

void createTree(BST &root){
    int x;
    while(1){
        cout << "\n Enter -99 to exit: ";
        cin >> x;
        if(x == -99)
            break;
        insertTree(root, x);
    }
}

// b. Dem so nut la chan
int countEvenLeaf(BST root){
    if(root == NULL) return 0;
    if(root->left == NULL && root->right == NULL)
        return root->data % 2 == 0;
    return countEvenLeaf(root->left) + countEvenLeaf(root->right);
}

int main(){
    BST root;
    init(root);
    createTree(root);
    cout << "So nut la chan: " << countEvenLeaf(root);
    return 0;
}
