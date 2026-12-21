class trienode {
public:
    char data;
    trienode* childern[26];
    bool isTerminal;
    int childcount;

    trienode(char ch) {
        this->data = ch;
        for (int i = 0; i < 26; i++) {
            childern[i] = NULL;
        }
        isTerminal = false;
        childcount=0;
    }
};

class trie {
public:
    trienode* root;
    trie() { root = new trienode('\0'); }
    void insert(trienode* root, string word) {
        if (word.length() == 0) {
            root->isTerminal = true;
            return;
        }
        int index = word[0] - 'a';
        trienode* child;
        if (root->childern[index] != NULL) {
            // hai yaha par already node
            child = root->childern[index];
         

        } else {
            // yaha koi node present nhi hai
            child = new trienode(word[0]);
            root->childcount++;
            root->childern[index] = child;
           
        }
        // recurison
        insert(child, word.substr(1));
    }
    void insertword(string word) { insert(root, word); }
    void lcp(string str,string & ans ){
        for(int i = 0 ; i< str.length(); i++){
            char ch = str[i];
            if(root->childcount==1){
                ans.push_back(str[i]);
                int index=str[i]-'a';
                root=root->childern[index];
            }
            else{
                break;
            }
            if(root->isTerminal){
            break;
        }
        }
        
        
    }
};
class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        trie*t=new trie();
           string ans="";
        for(int i = 0 ; i<strs.size();i++){
            if(strs[i].empty()){
                return ans;
            }
            t->insertword(strs[i]);
        }
     
        string first=strs[0];
        t->lcp(first,ans);
        return ans;
    }
};