#include <iostream>

/*
In this exercise, we will implement heap as discussed in the class.
We need to implement the following functions.

ONLY THIS FILE MUST BE MODIFIED FOR SUBMISSION
*/


#include "heap.h"


// gives us the index of the parent for the element at index 'i'
int Heap::parent(int i) 
{
	return (i-1) >> 1;
}

// gives us the index of the left child for the element at index 'i'
int Heap::left(int i) 
{
  	return (i << 1) + 1;
}

// gives us the index of the right child for the element at index 'i'
int Heap::right(int i) 
{
  	return (i << 1) + 2;
}


// gives us the maximum element in the heap
int Heap::max() 
{
  	return store[0];
}

//swaps the elements at indices 'i' and 'j' in the store array
// Do not forget to increment the swap_count
void Heap::swap(int i, int j) 
{
	int v = store[i];
	store[i] = store[j];
	store[j] = v;
	swap_count += 1;
}

// inserts elements into the store array
void Heap::insert(int v) 
{
  	append(v);
}

// makes the subtree rooted at index 'i' follow the Max Heap property
// HINT: calls the swap and recusively goes down the subtree
void Heap::heapify(int i) 
{
  	if( i >= size() )
  	{
  		return;
  	}
  	
  	auto l = left(i);
  	auto r = right(i);
  	auto largest = i;
  	
  	if( l < size() ) 
  	{
  		largest = ( store[l] > store[i] ) ? l : i;
  	}
  	
  	if( r < size() ) 
  	{
  	  	largest = ( store[r] > store[largest] ) ? r : largest;
  	}
  	
  	
  	if( i == largest )
  	{
  		return;
  	} 
  	
  	swap(i,largest);
  	heapify(largest);
}


// deletes the maximum element and makes the remaining tree follow the max heap property
// HINT: calls the heapify
void Heap::deleteMax() 
{
  	swap( 0, size()-1 );
  	removeLast();
  	heapify(0);
}


// rearranges the array such that it follows the max heap property
// HINT: calls the heapify
// HINT: for efiicient building follow a bottom-up approach
void Heap::buildHeap() 
{
  	for( int i = size() -1; i >= 0; i-- ) 
  	{
    		heapify(i);
  	}
}


// used to arrange the elements in descending order
// The sorted elemendts must be stored in the 'store' array
// Can use a temporary vector to sort
// HINT: Since you are using a temporary vector to sort, make sure to apply the heapify logic on that temporary vector 
// and also increment the swap count whenever you perform a swap
void Heap::heapSort() 
{
    	buildHeap();  // max heap

    	std::vector<int> tempHeap = store; // working copy
    	std::vector<int> sorted;           // store sorted elements
    	unsigned tempSize = sz;

    	swap_count = 0; // reset swap counter for sorting

    	while (tempSize > 0) 
    	{
        	// max element is at root
        	sorted.push_back(tempHeap[0]);

        	// swap root with last element in temp heap
        	std::swap(tempHeap[0], tempHeap[tempSize - 1]);
        	swap_count++;

        	// reduce heap size
        	tempSize--;

        	// heapify root in tempHeap
        	unsigned i = 0;
        	while (true) 
        	{
            		unsigned l = (i << 1) + 1;
            		unsigned r = (i << 1) + 2;
            		unsigned largest = i;

            		if (l < tempSize && tempHeap[l] > tempHeap[largest])
                	{
                		largest = l;
            		}
            		
            		if (r < tempSize && tempHeap[r] > tempHeap[largest])
                	{
                		largest = r;
			}
			
            		if (largest == i)
                	{
                		break;
			}
			
            		std::swap(tempHeap[i], tempHeap[largest]);
            		
            		swap_count++;
            		
            		i = largest;
        	}
    	}

    	store = sorted; // copy sorted array back to store
}



