#include <iostream>
#include <vector>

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


int MaxGroup(TREE t)
{
    if(t == nullptr)
        return -1;

    int maxsum = 0;
    vector<TNode*> v;
    v.push_back(t);

    while(!v.empty())
    {
        int levelSize = v.size();
        for(int i = 0; i < levelSize; i++)
        {
            int termSum = 0;
            TNode* curNode = v.front();
            v.erase(v.begin());
            if(curNode->left)
            {
                v.push_back(curNode->left);
                termSum += curNode->left->key;
            }
            if(curNode->right)
            {
                v.push_back(curNode->right);
                termSum += curNode->right->key;
            }

            termSum += curNode->key;
            if(termSum > maxsum)
                 maxsum = termSum;
        }
    }
    return maxsum;
}

int main() {
    vector<int> nlr, lnr;
    int n, key;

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
    cout << MaxGroup(r);
    return 0;
}

	
