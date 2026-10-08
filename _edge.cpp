#include <bits/stdc++.h>
using namespace std;
struct TreeNode{int val;TreeNode*left;TreeNode*right;TreeNode(int x):val(x),left(NULL),right(NULL){}};
TreeNode *deserialize(vector<int> &arr){ if(arr.empty()) return NULL; TreeNode *root=new TreeNode(arr[0]); queue<TreeNode*> q; q.push(root); int i=1; while(!q.empty() && i<(int)arr.size()){ TreeNode*curr=q.front(); q.pop(); if(arr[i]!=-1){ curr->left=new TreeNode(arr[i]); q.push(curr->left);} i++; if(i>=(int)arr.size()) break; if(arr[i]!=-1){ curr->right=new TreeNode(arr[i]); q.push(curr->right);} i++; } return root; }
vector<int> serialize(TreeNode *root){ if(root==NULL) return {}; vector<int> ans; queue<TreeNode*> q; q.push(root); while(!q.empty()){ TreeNode*curr=q.front(); q.pop(); if(curr==NULL) ans.push_back(-1); else { ans.push_back(curr->val); q.push(curr->left); q.push(curr->right); } } while(!ans.empty() && ans.back()==-1) ans.pop_back(); return ans; }
int main(){ vector<int> a1{}; auto t1=deserialize(a1); auto s1=serialize(t1); cout<<s1.size()<<'\n'; vector<int> a2{-1}; auto t2=deserialize(a2); auto s2=serialize(t2); cout<<s2.size()<<'\n'; }
