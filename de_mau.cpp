#include <iostream>
using namespace std;

typedef int TYPEINFO;

// ================= CAU 1: DSLK =================
namespace DSLK{
struct Node{
    TYPEINFO data;
    Node *link;
};
typedef Node* NodePtr;
void init(NodePtr &list){ list = NULL; }
int isEmpty(NodePtr list){ return (list == NULL ? 1 : 0); }
NodePtr createNode(TYPEINFO x){
    NodePtr p = new Node;
    p->data = x; p->link = NULL;
    return p;
}
NodePtr addFirst(NodePtr &list, TYPEINFO x){
    NodePtr p = createNode(x);
    p->link = list; list = p;
    return p;
}
NodePtr addLast(NodePtr &list, TYPEINFO x){
    NodePtr p = createNode(x);
    if(list == NULL) list = p;
    else{
        NodePtr q = list;
        while(q->link) q = q->link;
        q->link = p;
    }
    return p;
}
void print(NodePtr list){
    for(NodePtr p = list; p; p = p->link) cout << p->data << " ";
    cout << endl;
}

// a. Tao DSLK n phan tu chan
void createList(NodePtr &list, int n){
    init(list);
    int x;
    for(int i = 0; i < n; i++){
        do{ cout << "Nhap so chan: "; cin >> x; } while(x % 2 != 0);
        addLast(list, x);
    }
}

// b. Gia tri tai vi tri n (tinh tu 1), khong co tra -1
int getAt(NodePtr list, int n){
    if(n < 1) return -1;
    for(int i = 1; list && i < n; i++) list = list->link;
    return list ? list->data : -1;
}

// c. Xoa so nguyen to dau tien
bool isPrime(int x){
    if(x < 2) return false;
    for(int i = 2; i * i <= x; i++) if(x % i == 0) return false;
    return true;
}
void delFirstPrime(NodePtr &list){
    NodePtr p = list, prev = NULL;
    while(p && !isPrime(p->data)){ prev = p; p = p->link; }
    if(!p) return;
    if(!prev) list = p->link;
    else prev->link = p->link;
    delete p;
}

// d. Tach: l1 chua x, l2 chua phan con lai
void split(NodePtr list, int x, NodePtr &l1, NodePtr &l2){
    init(l1); init(l2);
    for(NodePtr p = list; p; p = p->link)
        if(p->data == x) addLast(l1, p->data);
        else addLast(l2, p->data);
}
}

// ================= CAU 2: BST =================
namespace CAY{
struct Node{
    TYPEINFO data;
    Node* left;
    Node* right;
};
typedef Node* NodeTree;
typedef NodeTree BST;
NodeTree createNode(int x){
    NodeTree p = new Node;
    p->data = x; p->left = NULL; p->right = NULL;
    return p;
}
void init(BST &root){ root = NULL; }

// a. Them node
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
        if(x == -99) break;
        insertTree(root, x);
    }
}

// b. Dem nut la chan
int countEvenLeaf(BST root){
    if(root == NULL) return 0;
    if(!root->left && !root->right) return root->data % 2 == 0;
    return countEvenLeaf(root->left) + countEvenLeaf(root->right);
}
}

int main(){
    // Cau 1
    DSLK::NodePtr list, l1, l2;
    int n, x;
    cout << "===== CAU 1 =====\nn = "; cin >> n;
    DSLK::createList(list, n); DSLK::print(list);
    cout << "Vi tri: "; cin >> n;
    cout << "Gia tri: " << DSLK::getAt(list, n) << endl;
    DSLK::delFirstPrime(list); DSLK::print(list);
    cout << "x = "; cin >> x;
    DSLK::split(list, x, l1, l2);
    DSLK::print(l1); DSLK::print(l2);

    // Cau 2
    cout << "\n===== CAU 2 =====";
    CAY::BST root;
    CAY::init(root);
    CAY::createTree(root);
    cout << "So nut la chan: " << CAY::countEvenLeaf(root) << endl;
    return 0;
}
