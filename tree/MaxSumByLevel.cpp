#include <iostream>
#include <vector>
#include <map>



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

void Input(vector<int> &v)
{
	int tmp;
	cin >> tmp;
	while (tmp > 0) {
		v.push_back(tmp);
		cin >> tmp;
	}
}


int MaxLevel(TREE t)
{
    int maxsum = 0;
    int MaxSumbyLevel = 0;
    int curLevel = 0;
    if(t == nullptr)
        return -1;

    vector<TNode*> v;
    v.push_back(t);

    while(!v.empty())
    {
        int levelSum = 0;
        int levelSize = v.size();
        for(int i = 0; i < levelSize; i++)
        {
            TNode* curNode = v.front();
            levelSum += curNode->key;
            v.erase(v.begin());

            if(curNode->left)
                v.push_back(curNode->left);
            if(curNode->right)
                v.push_back(curNode->right);
        }
        
        if(levelSum > maxsum)
        {   
            maxsum = levelSum;
            MaxSumbyLevel = curLevel;
        }
        curLevel++;
    }
    return MaxSumbyLevel;
}

int main() {
    vector<int> nlr, lnr;
    int n, key, m, lvl;

    Input(nlr);
    Input(lnr);


    TREE r = CreateTree(nlr, lnr, 0, nlr.size()-1, 0, lnr.size()-1);

    cout << MaxLevel(r) << endl;

    return 0;
}

	
