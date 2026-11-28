class node{
    public:
    int data;
    int col;
    int row;

     node(int d , int r ,int c){
        this->data=d;
        this->col=c;
        this->row=r;
    }
};
class compare{
    public:
    bool operator()(node*a ,node*b){
        return a->data>b->data;
    }
};
class Solution {

public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        int mini= INT_MAX,maxi=INT_MIN;
        int k=nums.size();
        int n=nums[0].size();
        priority_queue<node*,vector<node*>,compare>minheap;
    
    //creating min heap for starting element also tracking min and max element for all k list
    for (int i = 0; i<k ; i++){
         maxi= max(maxi , nums[i][0]);
         mini=min(mini,nums[i][0]);
        minheap.push(new node(nums[i][0],i,0));

    }
    int start=mini;
    int end=maxi;
  //process ranges
    while(!minheap.empty()){
      node * temp=minheap.top();
      minheap.pop();
       mini=temp->data;

      //range updataion
      if(maxi-mini<end-start){
        start=mini;
        end=maxi;
      }
      //if next element exists
      if(temp->col+1<nums[temp->row].size()){
        maxi=max(maxi,nums[temp->row][temp->col+1]);
        minheap.push(new node (nums[temp->row][temp->col+1],temp->row,temp->col+1));

      }
      else{
        break;
      }
    }
    vector<int> ans;
    ans.push_back(start);
    ans.push_back(end);
    return ans;
    }

};