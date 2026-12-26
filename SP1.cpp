#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <string>

//  https://www.geeksforgeeks.org/how-to-remove-an-element-from-vector-in-cpp/

// IDENTIFIED BUG:
// DELAY REGARDING UNBLOCKING AND UNBLOCKING NODES

using namespace std;

class DungeonNode{ 
    private: 
        int maxchild; 
        int data;
        int depth;
        bool blocked;
    public: 
        DungeonNode *head;
        vector <DungeonNode*> children; 
        DungeonNode(int data, int maxchild){
            this->blocked = false;
            this->data = data;
            this->maxchild = maxchild;
            this->head = nullptr;
            for(int i = 0; i < maxchild; i++){
                children.push_back(nullptr);
            }
        }; 
        DungeonNode* getchildren(int idx); // I do not see this as essential.

        int getdata(){
            return this->data;
        } 
        void changedata(int newdata); 
        friend class Dungeon; 
};

class Dungeon{ 
    private: 
        int size; 
        int maxchild;
        vector <int> datalist; // Used in traverse;
        vector <DungeonNode*> addlist; //Stores all of the node's addresses.
        vector <int> datalist2; // Reserved (I can sense a future purpose)
        vector <int> datalist3; // Reserved
    public: 
        DungeonNode *head;
        Dungeon(int maxchild, int headvalue){
            head = new DungeonNode(headvalue,maxchild);
            addlist.push_back(head);
            this->maxchild = maxchild;
            size = 1;
        }

        bool insertcell(int data, int depth, int done, DungeonNode* node){ // DONE - WORKS FOR CHILDLESS TREES
            for(int a=0;a<node->maxchild;a++){
                if(depth > 0){
                    if(node->children[a] == nullptr){
                        DungeonNode *newnode = new DungeonNode(data,this->maxchild);
                        newnode->head = node;
                        newnode->depth = depth;
                        addlist.push_back(newnode);
                        node->children[a] = newnode;
                        size++;
                        return true;
                    } else if(node->children[a] != nullptr){
                        if(insertcell(data,(depth-1),done,node->children[a]) == true){
                            return true;
                        }
                    } else{
                        continue;
                    }
                } 
            }
            return false;
        }
        DungeonNode *gethead();
        void traverse(DungeonNode* node){ // DONE (DOESNT TAKE BLOCKED INTO ACCOUNT) - WORKS FOR CHILDLESS NODES
            if (node == nullptr || node->children.empty() || node->children[0] == nullptr){
                cout << node->getdata() << "|" << endl;
                return;
            }
        
            int depth = node->children[0]->depth;
            datalist.clear();
        
            datalist = getnodelisthelper(node, datalist, depth);
            sort(datalist.begin(), datalist.end());
        
            for (size_t b = 0; b < datalist.size(); b++){
                cout << datalist[b] << "|";
            }
            cout << "" << endl;
        }
        void traverse2(DungeonNode* node){ // Done (TAKES BLOCKED PASSAGES INTO ACCOUNT) - WORKS FOR CHILDLESS NODES
            if (node == nullptr || node->children.empty() || node->children[0] == nullptr) {
                if (node != nullptr) cout << node->getdata() << "|" << endl;
                return;
            }

            int depth = node->children[0]->depth;
            //int currdepth = 0;
            //int maxchild = node->maxchild;
            datalist.clear();

            datalist = neg_getnodelisthelper(node,datalist,depth);
            sort(datalist.begin(),datalist.end());

            for(size_t b =0;b<datalist.size();b++){
                cout << datalist[b] << "|";
            }
            cout << "" << endl;
        }
        void displayTree(DungeonNode* node, vector<int> v1){ // Done (DOESNT TAKE BLOCKED INTO ACCOUNT) - WORKS FOR CHILDLESS NODES
            if(node->children[0] == nullptr){ // Indicates that the node has no kids hence nothing to traverse. 
                cout << node->getdata() << "|" << endl;
                return;
            }
            int depth = node->children[0]->depth;
            //int maxchild = node->maxchild;
            v1 = getnodelisthelper2(node,v1,depth);
        }
        void displayTree2(DungeonNode* node, vector<int> v1){ // Done (TAKES BLOCKED PASSAGES INTO ACCOUNT) - WORKS FOR CHIDLESS NODES
            if (node == nullptr || node->children.empty() || node->children[0] == nullptr) {
                if (node != nullptr) cout << node->getdata() << "|" << endl;
                return;
            }
            
            int depth = node->children[0]->depth;
            //int maxchild = node->maxchild;
            v1 = neg_getnodelisthelper2(node,v1,depth);
        }
        vector <int> getnodelist(DungeonNode* node, vector <int> temp, int currdepth, int depthtoget){ // Unmodified for NoBlock
            if(depthtoget == currdepth){
                temp.push_back(node->data);
            } 
            for(int i = 0;i <this->maxchild; i++){ 
                if(node->children[i] != nullptr){ 
                    temp = this->getnodelist(node->children[i], temp, currdepth + 1, depthtoget); 
                }
            }
            return temp;
        }
        vector <int> neg_getnodelist(DungeonNode* node, vector <int> temp, int currdepth, int depthtoget){ // Modified to be Used for Blocked Passages - WORKS FOR CHIDLESS NODES
            if(depthtoget == currdepth){
                if(node->head != nullptr){
                    if(node->head->blocked == true){
                        temp.push_back(-1);
                    } else{
                        temp.push_back(node->data);
                    }
                }else if(node->head == nullptr){
                    temp.push_back(node->data);
                }
            } 
            for(int i = 0;i <node->maxchild; i++){ 
                if(node->children[i] != nullptr && node->data != -1 && node->head != nullptr){ // Standard Not Head Node (Determine if blocked or nah)
                    if(node->head->blocked == false){ // Not Blocked
                        node->blocked = false;
                        temp = this->neg_getnodelist(node->children[i], temp, currdepth + 1, depthtoget); 
                    } else if(node->head->blocked == true){ // Blocked
                        node->blocked = true;
                        temp = this->neg_getnodelist(node->children[i], temp, currdepth + 1, depthtoget);
                    }
                } else if(node->children[i] != nullptr && node->data == -1){ // Blocker
                    //cout << "Blocker" << endl;
                    node->blocked = true;
                    temp = this->neg_getnodelist(node->children[i], temp, currdepth + 1, depthtoget);
                } else if(node->children[i] != nullptr && node->data != -1 && node->head == nullptr){ // Head that functions well.
                    //cout << "standard head" << endl;
                    node->blocked = false;
                    temp = this->neg_getnodelist(node->children[i], temp, currdepth + 1, depthtoget); 
                }
            }
            return temp;
        }
        vector <int> getnodelisthelper(DungeonNode* node, vector <int> temp, int maxdepth){ // Untouched Used for Normal Traverse - WORKS FOR CHIDLESS NODES
            for(int i = 0; i <= maxdepth; i++){ 
                temp = getnodelist(node, temp, 0, i); 
            } 
            return temp;
        }
        vector <int> getnodelisthelper2(DungeonNode* node, vector <int> temp, int maxdepth){ // Edited Type Used for Normal DisplayTree - WORKS FOR CHIDLESS NODES
            for(int i = 0; i <= maxdepth; i++){ 
                temp = getnodelist(node, temp, 0, i);
                for(size_t b = 0 ;b<temp.size(); b++){
                cout << temp[b] << "|";
                }
                cout << "" << endl;
                temp.clear();
            } 
            return temp;
        }
        vector <int> neg_getnodelisthelper(DungeonNode* node, vector <int> temp, int maxdepth){ // Untouched Used for Blocked Traverse - WORKS FOR CHIDLESS NODES
            for(int i = 0; i <= maxdepth; i++){ 
                temp = neg_getnodelist(node, temp, 0, i); 
            } 
            return temp;
        }
        vector <int> neg_getnodelisthelper2(DungeonNode* node, vector <int> temp, int maxdepth){ // Edited Type Used for Blocked DisplayTree - WORKS FOR CHIDLESS NODES
            for(int i = 0; i <= maxdepth; i++){ 
                temp = neg_getnodelist(node, temp, 0, i);
                for(size_t b = 0 ;b<temp.size(); b++){
                cout << temp[b] << "|";
                }
                cout << "" << endl;
                temp.clear();
            } 
            return temp;
        }
        int getsize(){ // DONE - WORKS FOR CHILDLESS TREES
            return this->size;
        }
        void editnode(DungeonNode* node, vector <int> path, int newdata){ // ONGOING - WORKS FOR CHILDLESS TREES
            // I HAVE TO FIND A WAY TO AUTOMATICALLY DETECT IF A NODE IS A CHILD OF A BLOCKED NODE
            // SOLUTION: FIND A WAY SUCH THAT MAKING SOMETHING A BLOCKED NODE WILL
            int step;
            DungeonNode *child;
            child = nullptr;
            // ENSURE NOTHING HAPPENS WHEN THAT KID IS A NULL POINTER
            if(path.size() != 0 && path[0] < node->children.size() && node->children[path[0]] != nullptr){
                child = node->children[path[0]];
            }
            if(path.size() > 1 && child != nullptr){
                step = path[0];
                path.erase(path.begin());
                editnode(child,path,newdata);
            } else if(path.size() == 1 && child != nullptr){
                if(child->data == -1){
                    child->blocked = false;
                } else if(newdata == -1){
                    child->blocked = true;
                }
                child->data = newdata;
            } else if(path.size() == 0){
                node->data = newdata;
            }
        }
        void largesttreasure(){ // DONE - WORKS FOR CHILDLESS TREES
            if(this->addlist.size() == 1){
                cout << "|=>" << this->head->getdata() << endl;
                return;
            }
            // Find the largest value that is not blocked:
            int largestvalue;
            largestvalue = this->head->getdata();
            DungeonNode* addoflargestvalue = nullptr;
            for(int i =1; i<addlist.size();i++){
                if(addlist[i]->data >= largestvalue && addlist[i]->head->blocked == false){
                    largestvalue = addlist[i]->data;
                    addoflargestvalue = addlist[i];
                }
            }
            //Find an "address path"
            //cout << "finding address" << endl;
            vector <DungeonNode*> addpath;
            addpath.push_back(addoflargestvalue);
            //cout << largestvalue << endl;
            if(largestvalue == this->head->getdata()){
                cout << "|=>" << this->head->getdata() << endl;
                return;
            }
            for(int i=0;i<this->head->depth;i++){
                if(addpath[i]->head != nullptr){
                    addpath.push_back(addpath[i]->head);
                } else{
                    break;
                }
            }
            // Now we got the address path, now find the path to the node.
            vector<int> path;
            // Start from the "top node".
            //cout << "run" << endl;
            for(size_t i = addpath.size()-1;i>0;i--){
                for(int j =0;j<this->maxchild;j++){
                    if(addpath[i]->children[j] == addpath[i-1]){
                        path.push_back(j);
                        break;
                    }
                }
            }
            // Now, we have the path. Let's display it.
            for(size_t i = 0;i< path.size();i++){
                cout << path[i] << "|";
            }
                cout << "=>" << largestvalue << endl;
            
        }
        void bestpath(){ // ONGOING
            // Check for special cases, either root node only or everything else is blocked.
            if(this->addlist.size() == 1){
                cout << "==>" << this->head->getdata() << endl;
                return;
            }

            // Find all bottom nodes.
            vector <DungeonNode*> bottomnodes;
            for(size_t i = 1; i < this->addlist.size(); i++){
                if(addlist[i] != nullptr && !addlist[i]->children.empty() &&addlist[i]->children[0] == nullptr &&
                    (addlist[i]->head == nullptr || addlist[i]->head->blocked == false)) {
                     bottomnodes.push_back(addlist[i]);
                 }
            }
            //cout << bottomnodes.size() << endl;

            // Repetitively find their "paths" to the top and compare their values to get best path.

            vector<DungeonNode*> addpath_temp;
            int pathvalue;
            int temp_pathvalue;
            pathvalue = this->head->getdata(); // Root Node is baseline.
            temp_pathvalue = 0;
            vector<int> temp_path;
            vector<int> actual_path;

            for(size_t i = 0;i<bottomnodes.size();i++){
                addpath_temp.clear();
                addpath_temp.push_back(bottomnodes[i]);
                temp_pathvalue = 0;
                temp_path.clear();
                for(int j =1;j<this->head->depth;j++){
                    if(addpath_temp[j]->head != nullptr){
                        addpath_temp.push_back(addpath_temp[j]->head);
                        temp_pathvalue = temp_pathvalue + addpath_temp[j]->getdata();
                    } else{
                        break;
                    }
                }
                
                for(int k=addpath_temp.size()-1;k>0;k--){
                    for(int f=0;f<this->maxchild;f++){
                        if(addpath_temp[k]->children[f] == addpath_temp[k-1]){
                            temp_path.push_back(f);
                        }
                    }
                }
                if(temp_pathvalue > pathvalue){
                    pathvalue = temp_pathvalue;
                    actual_path = temp_path;
                    temp_pathvalue = 0;
                }
            }

            for(size_t l=0;l<actual_path.size();l++){
                cout << actual_path[l] << "|";
            }
            cout << "==>" << pathvalue << endl;
            cout << endl;
        }
}; 



int main(){
    int levels;
    int n_ary;
    int m_com;
    //int temp;
    int t2;
    string t3;
    string toins;
    
    vector <int> toinsert{};
    vector <int> commands{};
    
    cin >> levels;
    cin >> n_ary;
    cin >> toins;
    cin >> m_com;
    if(0==1){
        cout << "L is "<< levels<< endl;
        cout << "N is "<< n_ary<< endl;
        cout << "toins is "<< toins<< endl;
        cout << "M is "<< m_com<< endl;
    }
    t2 = toins.find(",");
    while(t2 != -1){
        t3 = toins.substr(0, t2);
        toinsert.push_back(stoi(t3));
        toins = toins.substr(t2+1, toins.length());//skip the comma
        //cout <<t3<<"|"<<t2<<"|"<<t4<<"|"<<toins<<"T3"<<endl;
        t2 = toins.find(",");
    }
    toinsert.push_back(stoi(toins));

    Dungeon accdungeon(n_ary,toinsert[0]);
    for(size_t i=1;i<toinsert.size();i++){
        accdungeon.insertcell(toinsert[i],levels-1,0,accdungeon.head);
    }
    int command;
    for(int j=0;j<m_com;j++){
        cin >> command;
        if(command == 0){
            vector <int> temp;
            temp = accdungeon.getnodelisthelper(accdungeon.head,temp,levels-1);
            for(size_t i=0;i<temp.size();i++){
                cout << temp[i] << "|";
            }
            cout << endl;
        } else if(command == 1){
            accdungeon.traverse(accdungeon.head);

        } else if(command == 2){
            vector <int> randomass;
            accdungeon.displayTree(accdungeon.head,randomass);
        } else if(command == 3){
            string pathtoins;
            cin >> pathtoins;
            vector <int> path;
            int t4;
            string t5;
            t4 = pathtoins.find(",");
            while(t4 != -1){
                t5 = pathtoins.substr(0, t4);
                path.push_back(stoi(t5));
                pathtoins = pathtoins.substr(t4+1, pathtoins.length());
                t4 = pathtoins.find(",");
            }
            path.push_back(stoi(pathtoins));

            int newval;
            cin >> newval;
            accdungeon.editnode(accdungeon.head,path,newval);
        }else if(command == 4){
            vector<int> randomass;
            accdungeon.displayTree2(accdungeon.head,randomass);
        }else if(command == 5){
            accdungeon.largesttreasure();
        }else if(command == 6){
            accdungeon.bestpath();
        }
    }
    return 0;
}
