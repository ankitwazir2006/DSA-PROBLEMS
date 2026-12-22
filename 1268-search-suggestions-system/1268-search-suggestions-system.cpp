class trienode{
    public:
    char data;
    trienode*childern[26];
    bool isTerminal;

    trienode(char ch ){
        this->data=ch;
        for(int i = 0 ; i<26 ; i++){
            childern[i]=NULL;
        }
        isTerminal=false;
    }
};

class trie{
    public:
    trienode*root;
    trie(){
        root=new trienode('\0');
    }
    void insert(trienode*root,string word){
        if (word.length()==0){
            root->isTerminal=true;
            return ;

        }
        int index=word[0]-'a';
        trienode *child;
        if(root->childern[index]!=NULL){
            //hai yaha par already node
            child=root->childern[index];
            

        }
        else{
            //yaha koi node present nhi hai
            child=new trienode(word[0]);
            root->childern[index]=child;

        }
        //recurison
        insert(child,word.substr(1));
    }
    void insertword(string word){
        insert(root,word);
    }
    void print_suggestion(trienode*curr,vector<string>&temp,string prefix){
        if(temp.size() == 3) {
            return;
        }
        if(curr->isTerminal){
            temp.push_back(prefix);
        }
        for(char ch = 'a'; ch<='z';ch++){
            if(temp.size() == 3) {
            return;
        }
            trienode*next=curr->childern[ch-'a'];
            if(next!=NULL){
                prefix.push_back(ch);
                print_suggestion(next,temp,prefix);
                prefix.pop_back();
            }
        }
    }
    vector<vector<string>>find_suggestion( string word){
        trienode*prev=root;
        vector<vector<string>>output;
        string prefix="";
        bool notFound=false;
        for(int i = 0 ; i<word.length();i++){
            char lastch=word[i];
            prefix.push_back(lastch);
             if(notFound) {
                output.push_back({});
                continue;
            }
            //check for last character
            trienode*curr=prev->childern[lastch-'a'];
           

            //if not found
            if(curr==NULL){
                notFound=true;
                output.push_back({});
                continue;
            }
            vector<string> temp;

            print_suggestion(curr,temp,prefix);
            output.push_back(temp);
            temp.clear();
            prev=curr;
        }
        return output;
    }

};

class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        trie *t = new trie();
        for(int i = 0 ; i<products.size();i++){
            t->insertword(products[i]);
        }

        return t->find_suggestion(searchWord);

    }
};