#include <iostream>
#include <vector>

using namespace std;

struct Node{
    int key;
    Node* next;
};

Node* CreateNode(int value)
{
    Node* p = new Node;
    if(p == nullptr)
        exit(0);

    p->key = value;
    p->next = nullptr;
    return p;
}

struct LIST{
    Node *head = nullptr;
    Node *tail = nullptr;
};

void InsertTail(LIST &l, Node *p)
{
    if(l.head == nullptr)
        l.head = l.tail = p;

    else
    {
        l.tail->next = p;
        l.tail = p;
    }
}

struct HashTable{
    vector<LIST> hashtable;

   HashTable(int m) : hashtable(m){};
};

bool InsertHashTable(HashTable &h, int value)
{
    int M = h.hashtable.size();
    int idx = (value % M + M) % M;
    Node* curNode = h.hashtable[idx].head;
    while(curNode != nullptr)
    {
        if(curNode->key == value)
            return 0;
        curNode = curNode->next;
    }
    InsertTail(h.hashtable[idx], CreateNode(value));
    return 1;
}

void NhapBangBam(HashTable &h, int M, double Load, int N)
{
    int count = 1;
    for(int i = 0; i < N; i++)
    {
        int temp;
        cin >> temp;
        if((double)count / M <= Load)
        {
            if(InsertHashTable(h, temp))
                count++;
        }
    }
}

int FindKeyInHashTable(const HashTable &h, int x)
{
    int count = 0;
    int M = h.hashtable.size();
    int idx = (x % M + M) % M;
    if(h.hashtable[idx].head == nullptr)
        return -1;

    Node* curNode = h.hashtable[idx].head;
    while(curNode != nullptr)
    {
        count++;
        if(curNode->key == x)
            return count;
        curNode = curNode->next;
    }
    return -1;
}

int main()
{
    int M, N, x;
    double Load;
    cin >> M >> Load >> N;
    HashTable h(M);
    NhapBangBam(h, M, Load, N);
    cin >> x;
    for(int i = 0; i < x; i++)
    {
        int temp;
        cin >> temp;
        int kq = FindKeyInHashTable(h, temp);
        if(kq == -1)
            cout << "KHONG\n";
        else    
            cout << kq << "\n";
    }
    return 0;
}