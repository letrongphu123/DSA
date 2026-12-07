/*
Viết chương trình nhập vào n thông tin học sinh và tạo cây nhị phân tìm kiếm từ các thông tin nhập vào. Sau đó, in ra kết quả duyệt LNR của cây nhị phân tìm kiếm vừa tạo được. Biết: - Thứ tự thêm các nút vào cây là thứ tự nhập thông tin học sinh. - Thứ tự trên cây nhị phân tìm kiếm là thứ tự tăng dần của trường Ten học sinh. Nếu trường Ten trùng nhau thì xét thứ tự tăng dần của trường Hodem. - Nếu thông tin Ten và Hodem đã có trên cây thì không thêm vào nữa.
Đầu vào:
- Số nguyên dương n, cho biết có n thông tin học sinh.
- n khối kế tiếp, mỗi khối là toàn bộ thông tin của một học sinh, được đọc bằng hàm InputElement(Hocsinh &) đã được cài đặt sẵn.
Đầu ra: Kết quả duyệt LNR của cây nhị phân tìm kiếm vừa được tạo, gồm k dòng. Mỗi dòng là một thông tin của học sinh. Hãy dùng hàm OutputElement để kết xuất thông tin của một học sinh(đã kèm theo dấu xuống dòng).
*/

#include <iostream>

using namespace std;

struct Hocsinh{
    string Hodem, Ten;
    bool Gioitinh;
    int Ngay, Thang, Nam;
    double Toan, Van, Ly, Hoa, Anh, Sinh;
};

void InputElement(Hocsinh &x) {
    getline(cin>>ws, x.Hodem);
    getline(cin>>ws, x.Ten);
    cin >> x.Gioitinh;
    cin >> x.Ngay >> x.Thang >> x.Nam;
    cin >> x.Toan >> x.Van >> x.Ly >> x.Hoa >> x.Anh >> x.Sinh;
}

void OutputElement(Hocsinh hs) {
    cout << hs.Hodem
            << ' ' << hs.Ten
            << '\t' << hs.Gioitinh
            << '\t' << hs.Ngay
            << '/' << hs.Thang
            << '/' << hs.Nam
            << '\t' << hs.Toan
            << '\t' << hs.Van
            << '\t' << hs.Ly
            << '\t' << hs.Hoa
            << '\t' << hs.Anh
            << '\t' << hs.Sinh << endl;
}

struct TNode {
    Hocsinh data;
    TNode * left, * right;
};

typedef TNode * TREE;

void CreateTree(TREE &r) {
    r = NULL;
}

TNode * CreateTNode(Hocsinh x) {
    TNode * p = new TNode;
    if (p == NULL) exit(1);
    p->data = x;
    p->left = NULL;
    p->right = NULL;
    return p;
}

bool Insert_Tree(TREE &t, TNode *p)
{
    if(t != nullptr)
    {
        if(p->data.Ten < t->data.Ten)
            return Insert_Tree(t->left, p);
        if(p->data.Ten == t->data.Ten && p->data.Hodem < t->data.Hodem)
            return Insert_Tree(t->left, p);    
        if(p->data.Ten == t->data.Ten && p->data.Hodem == t->data.Hodem)
            return 0;
        return Insert_Tree(t->right, p);
    }
    t = p;
    return 1;
}

void PrintLNR(const TREE &t)
{
    if(t != nullptr)
    {
        PrintLNR(t->left);
        OutputElement(t->data);
        PrintLNR(t->right);
    }
}

int main()
{
    int n;
    cin >> n;
    TREE t;
    CreateTree(t);
    for(int i = 0; i < n; i++)
    {
        Hocsinh temp;
        InputElement(temp);
        Insert_Tree(t, CreateTNode(temp));
    }
    PrintLNR(t);
    return 0;
}