#include <iostream>
#include <vector>
#include <unordered_set>
#include <map>
#include <algorithm>

using namespace std;

//bang bam dia chi mo
struct HashTable {
    int M;                                  
    vector<int> table;     
    map<int, int> collision;                

    // Constructor khởi tạo bảng kích thước M
    HashTable(int m) : M(m), table(m, 0) {}

    // Hàm băm 
    int HashFunction(int key) const {
        return ((key % M) + M) % M;
    }

    //ham bam lai
    int HashAgainFunction(int hkey, int i)
    {
        return (hkey + i) % M;
    }

    // Chèn phần tử vào bảng băm
    bool Insert(int value) {
        int h0 = HashFunction(value);

        // Thăm dò từ i = 0 (lần đầu) 
        for (int i = 0; i < M; i++) {
            int idx = HashAgainFunction(h0, i);

            if (table[idx] == 0) {
                // Tìm thấy ô trống -> lưu value đúng vào ô idx này và kết thúc
                table[idx] = value;
                return true;
            }

            if (table[idx] == value) {
                // Khóa đã tồn tại sẵn trong bảng -> bỏ qua, không tính đụng độ
                return false;
            }

            // Ô idx đã bị một khóa khác chiếm -> xảy ra đụng độ tại idx
            collision[idx]++;
        }

        // Bảng đã đầy sau M lần thử
        return false;
    }

    // Tìm và in ra các vị trí có số lần đụng độ lớn nhất
    void PrintMaxCollisionIndices() const {
        if (collision.empty()) 
        {
            return;
        }

        // Tìm số lần đụng độ lớn nhất
        int maxCol = 0;
        for (const auto& items : collision) 
        {
            maxCol = max(maxCol, items.second);
        }

        // In ra các vị trí idx đạt maxCol 
        for (const auto& items : collision) {
            if (items.second == maxCol) {
                cout << items.first << " "; 
            }
        }
    }
};

int main() {
    int n, M;
    cin >> n >> M;

    HashTable ht(M);

    for (int i = 0; i < n; i++) {
        int temp;
        cin >> temp;
        ht.Insert(temp);
    }

    ht.PrintMaxCollisionIndices();

    return 0;
}