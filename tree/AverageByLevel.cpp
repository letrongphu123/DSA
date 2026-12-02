#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

struct TNode {
    int key;
    TNode * left, * right;
};

typedef TNode * TREE;

TREE CreateTree(vector<int> pre, vector<int> in, int preB, int preE, int inB, int inE) {
	int i;
	TREE root;
	if (inE < inB) return NULL;
	root = new TNode;
	if (root != NULL) {
		root->key = pre[preB];
		for (i = inB; i <= inE; i++)
			if (in[i] == pre[preB]) break;
		root->left = CreateTree(pre, in, preB+1, preE, inB, i - 1);
		root->right = CreateTree(pre, in, preB+i-inB+1, preE, i+1,inE);
	} return root;
}


double AverageByLevel(TREE t, int level)
{
    if(t == nullptr)
        return 0;

    int curLevel = 0;
    vector<TNode*> v;
    v.push_back(t);

    while(!v.empty())
    {
        double sumbylevel = 0;
        int levelSize = v.size();
        for(int i = 0; i < levelSize; i++)
        {
            TNode* curNode = v.front();
            sumbylevel += curNode->key;
            v.erase(v.begin());

            if(curNode->left)
                v.push_back(curNode->left);
            if(curNode->right)
                v.push_back(curNode->right);
        }
        if(level == curLevel)
        {
            return sumbylevel / levelSize;
        }
        curLevel++;
    }

    return 0;
}

int main() {
    vector<int> nlr, lnr;
    int n, key, m, lvl;

    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> key;
        nlr.push_back(key);
    }

    for (int i = 0; i < n; i++) {
        cin >> key;
        lnr.push_back(key);
    }

    TREE r = CreateTree(nlr, lnr, 0, nlr.size()-1, 0, lnr.size()-1);

    cin >> m;

    cout << setprecision(2) << fixed;

    for (int i = 0; i < m; i++) {
        cin >> lvl;
        cout << AverageByLevel(r, lvl) << endl;
    }

    return 0;
}

	
