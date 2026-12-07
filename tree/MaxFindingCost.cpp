/*
Hãy hoàn thành hàm MaxFindingCost(TREE) để in ra các khóa có chi phí tìm kiếm lớn nhất trên cây nhị phân tìm kiếm theo thứ tự tăng dần. Các khóa được in ra trên 1 dòng và cách nhau bằng một khoảng trắng.
Lưu ý:
1) Chỉ cài đặt hàm MaxFindingCost và các hàm liên quan (nếu cần) để in ra các khóa theo yêu cầu của đề bài.
2) Kiểu dữ liệu và một số hàm liên quan đã được cài đặt sẵn. Sinh viên có thể đọc để sử dụng.
3) Đầu vào và đầu ra đã được xử lý sẵn và phù hợp với định dạng nhập/xuất.
Ví dụ: với cây nhị phân tìm kiếm như bên dưới, thì kết quả là:
1 12 18 23Hãy hoàn thành hàm MaxFindingCost(TREE) để in ra các khóa có chi phí tìm kiếm lớn nhất trên cây nhị phân tìm kiếm theo thứ tự tăng dần. Các khóa được in ra trên 1 dòng và cách nhau bằng một khoảng trắng.
Lưu ý:
1) Chỉ cài đặt hàm MaxFindingCost và các hàm liên quan (nếu cần) để in ra các khóa theo yêu cầu của đề bài.
2) Kiểu dữ liệu và một số hàm liên quan đã được cài đặt sẵn. Sinh viên có thể đọc để sử dụng.
3) Đầu vào và đầu ra đã được xử lý sẵn và phù hợp với định dạng nhập/xuất.
Ví dụ: với cây nhị phân tìm kiếm như bên dưới, thì kết quả là:
1 12 18 23
*/
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
struct TNode {
    int key;
    TNode *left, *right;
};

typedef TNode * TREE;

void CreateTree(TREE &t) {
    t = NULL;
}

TNode * CreateTNode(int x) {
    TNode * p = new TNode;
    if (p == NULL) return NULL;
    p->left = p->right = NULL;
    p->key = x;
    return p;
}

void InsertNode(TREE &t, int x) {
    TNode *p = CreateTNode(x);

    if (t == NULL) {
        t = p;
        return;
    }
    TREE q = t;
    while (q != NULL) {
        if (x == q->key) return;
        if (x > q->key) {
            if (q->right == NULL) {
                q->right = p;
                return;
            }
            q = q->right;
        }
        else {
            if (q->left == NULL) {
                q->left = p;
                return;
            }
            q = q->left;
        }
    }
}

void LoadTree(TREE &t) {
    int n, k;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> k;
        InsertNode(t, k);
    }
}

void MaxFindingCost(TREE t)
{
    if(t == nullptr)
        return;

    vector<TNode*> v;
    vector<vector<TNode*>> levels;
    v.push_back(t);
    while(!v.empty())
    {
        int levelSize = v.size();
        vector<TNode*> level;
        for(int i = 0; i < levelSize; i++)
        {
            TNode* curNode = v.front();
            level.push_back(curNode);
            v.erase(v.begin());

            if(curNode->left)
                v.push_back(curNode->left);
            if(curNode->right)
                v.push_back(curNode->right);
        }
        levels.push_back(level);
    }

    //in ra cac phan tu o tang cuoi cung (co chi phi tim kiem lon nhat)
    for(TNode* p : levels.back())
        cout << p->key << " ";
}

int main()
{
    vector<int> keys;
    TREE t;
    CreateTree(t);
    LoadTree(t);
    MaxFindingCost(t);
    return 0;
}

	
