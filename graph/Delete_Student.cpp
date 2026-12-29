
#include <iostream>


#define MAX 10000
#define EMPTY 0
#define NIL 0
#define DELETED -1

using namespace std;

struct Hocsinh {
    int MSHS;
    string HoTen;
    int Namsinh;
    char Gioitinh;
    double Toan, Ly, Hoa, Anh;
};


struct Hashtable {
    int M; // Kich thuoc bang bam
    int n; // so phan tu trong bang bam
    Hocsinh table[MAX];
};

void InputElement(Hocsinh &x) {
    cin >> x.MSHS; 
    if (x.MSHS > 0)
        getline(cin>>ws, x.HoTen);
    else {
        x.HoTen = "";
    }

    cin >> x.Namsinh; 
    if (x.MSHS > 0)
        cin >> x.Gioitinh;
    else
        x.Gioitinh = ' ';

    cin >> x.Toan; 
    cin >> x.Ly; 
    cin >> x.Hoa; 
    cin >> x.Anh; 
}

void OutputElement(Hocsinh x) {
    cout << x.MSHS << endl << x.HoTen << endl << x.Namsinh << endl << x.Gioitinh << endl
            << x.Toan << endl << x.Ly << endl << x.Hoa << endl << x.Anh << endl;
}

int Delete(Hashtable &, int);

int main()
{
    Hashtable ht;
    int m, n;

    cin >> m >> n;
    ht.n = n;
    ht.M = m;
    for (int i = 0; i < m; i++) {
        InputElement(ht.table[i]);
    }

    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> m;
        cout << m << ' ' << Delete(ht, m) << endl;
    }

    cout << ht.n << endl;
    for (int i = 0; i <ht.M; i++) {
        cout << ht.table[i].MSHS << endl;
    }
    return 0;
}

int Delete(Hashtable &ht, int ms) {
    if (ht.M == 0)
        return 0;

    int h = ((ms % ht.M) + ht.M) % ht.M;
    int k = 0;

    for (int i = 0; i < ht.M; i++) {
        int idx = (h + (1LL * i * i) % ht.M) % ht.M;
        k++;

        // Tìm thấy học sinh cần xóa -> đánh dấu DELETED, reset các trường dữ liệu và giảm ht.n
        if (ht.table[idx].MSHS == ms) {
            ht.table[idx].MSHS = DELETED;
            ht.table[idx].HoTen = "";
            ht.table[idx].Namsinh = 0;
            ht.table[idx].Gioitinh = ' ';
            ht.table[idx].Toan = 0;
            ht.table[idx].Ly = 0;
            ht.table[idx].Hoa = 0;
            ht.table[idx].Anh = 0;
            ht.n--;
            return k;
        }

        if (ht.table[idx].MSHS == EMPTY) {
            return -k;
        }
    }
    return -k;
}