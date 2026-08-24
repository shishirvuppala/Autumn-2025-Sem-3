// DO NOT MODIFY ANYTHING IN THIS FILE

#include "skip-list.h"

#include <iostream>
#include <ctime>
#include <chrono>
#include <cstdlib>

using namespace chrono;
using namespace std;

int Node::accessCounter = 0;

skipList:: skipList(int max_level) 
{
    MAX_LEVEL = max_level;
    head = new Node(0, MAX_LEVEL);
    Level = 0;
}

int skipList::coin_flip(){
    return rand()%2;
}


/*
Function to display the skip list level-wise
*/
void skipList::display() 
{

    vector<vector<int> > DATA(Level+1);

    cout << "skip-list:"<< endl;
    for(int i=0;i<=Level;i++){
        Node* current = head->next[i];
        while(current){
            DATA[i].push_back(current->getDataWithoutCounter());
            current = current->next[i];
        }
    }
    unsigned total_elements = DATA[0].size();
    for(int level=Level;level>=0;level--){
        cout << "Level " << level << ": ";
        unsigned level_pointer = 0;
        for(unsigned data = 0;data<total_elements;data++){
            if(level_pointer < DATA[level].size() and DATA[level][level_pointer] == DATA[0][data]){
                cout << DATA[0][data] << "\t->";
                level_pointer++;
            }
            else{
                cout << "\t->";
            }
        }
        cout << "nullptr\n";
        
    }
    cout << "Number of accesses of Node data: " <<Node::getAccessCounter() <<endl;
}
