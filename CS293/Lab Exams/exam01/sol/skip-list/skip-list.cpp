#include "skip-list.h"


/* 
The insert function has been implemented as follows:
1. Randomly decide the number of levels for the new node(newLevel)
2. Now to search position for inserting it, we need to do in O(log n) average time complexity,
    for that, we go to highest level(as it has least num of nodes) and traverse through it till
    we find an element larger than the inserting element, then we go a level down after storing 
    the pointer to node just smaller than inserting element. We go down till we reach level = 0.
3. Now we have, at each level, the pointer to node just smaller than inserting element. Now 
    we insert this node in each level from 0 to newLevel.
*/
bool skipList::insert(int data) 
{
    int newLevel = 0; 
    while (newLevel < MAX_LEVEL and coin_flip()==1) // rand()%2 coin toss
    {
        newLevel++;
    } 

    // Resizing the head if the new level is greater than current initialized level
    if (Level < newLevel) 
    {
        head->next.resize(newLevel + 1, nullptr);
        
        Level = newLevel;
    }

    Node* current = head;


    vector<Node*> Update(Level + 1, nullptr); // To store pointers to nodes just smaller
                                              // than inserting element at each level


    for (int i = Level; i >= 0; i--) 
    {
        // Finding the place for the inserting value
        while (current->next[i] and current->next[i]->getData() < data) 
        {
            current = current->next[i];
        }

        // Updating the level accordingly
        Update[i] = current;

    }

    current = current->next[0];   // Moves the current to the next node at level 0 

    // it may be the case that the element is already present, in that case we don't 
    // insert it again, we just return. As current can be nullptr, we need to first check 
    // that and then dereference it to check the data, else it will give segmentation fault.
    if (current == nullptr or current->getData() != data)
    {
        Node* newNode = new Node(data, Level);

        for (int i = 0; i <= newLevel; i++) 
        {
            // a->c, insert b   =>   a->b->c
            newNode->next[i] = Update[i]->next[i];
            Update[i]->next[i] = newNode;

        }
        
        return true;
    }
    else
    {
        return false;
    }
}


/*
The remove function is implemented as follows:
1. Starting fromt he highest level, we traverse through the list to find the position
   of the node to be deleted, at each level we store the pointer to the node just smaller
   than the node to be deleted.
2. At level 0, we check whether the node to be deleted exists or not.
3. If it does exist, we delete it from each level that it exists on.
4. Finally, we do some cleanup, we remove the levels which don't have any nodes.
*/
bool skipList::remove(int data) 
{
    Node* current = head;

    vector<Node*> Update(Level + 1, nullptr); // Update vector to store the updated node at each level

    for (int i = Level; i >= 0; i--)         
    {
        while (current->next[i] and current->next[i]->getData() < data) 
        {
            current = current->next[i];  
        }

        Update[i] = current;
    }

    current = current->next[0];     // Set the current pointer to the next node at level 0.

    if (current != nullptr and current->getData() == data) // If the value is present then delete the value
                                                      // from each level
    {
        for (int i = 0; i <= Level; i++)
        {
            // As the data node may not be present at each level,
            // first check if the next node at that level is the data node or not
            if (Update[i]->next[i] != current)
            {
                break;
            }
            else
            {
                Update[i]->next[i] = current->next[i];
            }
        }

        delete current; // deleting the node, cleanup

        // This seems to be a bit overkill, would have to provide this piece
        // of code, decrement the level variable incase there is not any 
        // value at that level
        while (Level > 0 and head->next[Level] == nullptr)
        {
            Level--;
        }

        return true;
    }
    else
    {
        return false;
    }
}


/*
The search function is implemented as follows:
1. Starting from the highest level, we traverse through the list to find the position
   of the node to be searched.
2. At level 0, we check whether the node to be searched exists or not.
3. If it exists, we return true, else false.
*/
bool skipList::search(int data) 
{
    Node* current = head;

    for (int i = Level; i >= 0; i--)
    {
        while (current->next[i] and current->next[i]->getData() < data)
        {
            current = current->next[i];
        }
    }

    current = current->next[0]; // Move to the next of the node at level 0

    if (current != nullptr && current->getData() == data) // if value found
    {
        
        return true;
    }
    else
    {
        return false;
    }
}

