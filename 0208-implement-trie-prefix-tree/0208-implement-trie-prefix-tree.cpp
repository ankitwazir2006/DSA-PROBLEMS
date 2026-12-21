class trienode {
public:
    char data;
    bool isTerminal;
    trienode* children[26];
    trienode(char ch) {
        this->data = ch;
        for (int i = 0; i < 26; i++) {
            children[i] = NULL;
        }
        isTerminal = false;
    }
};
class Trie {
public:
    trienode* root;
    Trie() { root = new trienode('\0'); }
    void insertit(string word, trienode* root) {
        if (word.length() == 0) {
            root->isTerminal = true;
            return;
        }
        int index = word[0] - 'a';
        trienode* child;
        if (root->children[index]!= NULL) {
            // hai yaha par already node
            child = root->children[index];

        } else {
            // yaha koi node present nhi hai
            child = new trienode(word[0]);
            root->children[index] = child;
        }
        //recursion
        insertit(word.substr(1),child);
    }

    void insert(string word) {
        insertit(word,root);
    }
     bool searchit(trienode*root,string word){
        //base case
        if (word.length()==0){
            return root->isTerminal;

        }
        int index=word[0]-'a';
        trienode*child;
        if(root->children[index]!=NULL){
            child=root->children[index];

        }
        else{
            return false;
        }
        //recurion
        return searchit(child,word.substr(1));

    }

    bool search(string word) {
        return searchit(root,word);
    }
     bool prefixit(trienode*root,string word){
        //base case
        if (word.length()==0){
            return true;

        }
        int index=word[0]-'a';
        trienode*child;
        if(root->children[index]!=NULL){
            child=root->children[index];

        }
        else{
            return false;
        }
        //recurion
        return prefixit(child,word.substr(1));

    }
    bool startsWith(string prefix) {
        return prefixit(root,prefix);
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */