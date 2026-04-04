#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> galeShapley(int n, const vector<vector<int>>& prefA, const vector<vector<int>>& prefB) {
    vector<int> matchingA(n, -1);
    vector<int> matchingB(n, -1);
    vector<int> nextProposal(n, 0);
    
    vector<vector<int>> rankB(n, vector<int>(n));
    for (int j = 0; j < n; j++) {
        for (int k = 0; k < n; k++) {
            rankB[j][prefB[j][k] - 1] = k;
        }
    }
    
    queue<int> freeA;
    for (int i = 0; i < n; i++) {
        freeA.push(i);
    }
    
    while (!freeA.empty()) {
        int a = freeA.front();
        freeA.pop();
        
        if (nextProposal[a] >= n) continue;
        
        int b = prefA[a][nextProposal[a]] - 1;
        nextProposal[a]++;
        
        if (matchingB[b] == -1) {
            matchingA[a] = b;
            matchingB[b] = a;
        } else {
            int currentA = matchingB[b];
            if (rankB[b][a] < rankB[b][currentA]) {
                matchingA[currentA] = -1;
                matchingA[a] = b;
                matchingB[b] = a;
                freeA.push(currentA);
            } else {
                freeA.push(a);
            }
        }
    }
    
    return matchingA;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    vector<vector<int>> prefA(n, vector<int>(n));
    vector<vector<int>> prefB(n, vector<int>(n));
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> prefA[i][j];
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> prefB[i][j];
    
    vector<int> originalMatching = galeShapley(n, prefA, prefB);
    
    int m;
    cin >> m;
    
    while (m--) {
        char X;
        int id;
        cin >> X >> id;
        id--;
        
        vector<int> newPref(n);
        for (int i = 0; i < n; i++)
            cin >> newPref[i];
        
        vector<int> newMatching;
        
        if (X == 'A') {
            vector<vector<int>> modifiedPrefA = prefA;
            modifiedPrefA[id] = newPref;
            newMatching = galeShapley(n, modifiedPrefA, prefB);
        } else {
            vector<vector<int>> modifiedPrefB = prefB;
            modifiedPrefB[id] = newPref;
            newMatching = galeShapley(n, prefA, modifiedPrefB);
        }
        
        bool changed = false;
        for (int i = 0; i < n; i++) {
            if (originalMatching[i] != newMatching[i]) {
                changed = true;
                break;
            }
        }
        
        if (changed) {
            cout << "LIE\n";
        } else {
            cout << "TRUTH\n";
        }
    }
    
    return 0;
}