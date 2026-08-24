// DO NOT MODIFY ANYTHING IN THIS FILE

#include "common.h"

class Node 
{
private: 
    static int accessCounter;
    int data;
public:
    vector<Node*> next;
    // To maintain the levels of the skip list
    // next[i] = pointer to the next node at level i
    
    Node(int data, int Level) : data(data), next(Level + 1, nullptr) {}
    
    int getData(){
        accessCounter++;
        return data;
    }
    
    static int getAccessCounter(){
        return accessCounter;
    }
    // WARNING: DO NOT USE THE FOLLOWING FUNCTION IN YOUR CODE
    int getDataWithoutCounter(){
      return data;
    }
};

class skipList 
{
private:
    Node* head; 
    int Level; // current number of levels in the skip list
    int MAX_LEVEL;
public:
  skipList(int max_level); // Implemented in utils.cpp

    bool insert(int data);
    bool remove(int data);
    bool search(int data);
    // Utility functions available in utils.cpp
    void display();
  int coin_flip(); // Coin flip function needed for implementing insert
};
