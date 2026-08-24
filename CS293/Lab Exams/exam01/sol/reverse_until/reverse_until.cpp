#include "linked-list.h"


// TODO: Implement the linked list reversal function
// Don't forget to set tail ptr correctly as well !

// DO NOT ALLOCATE ANY MEMORY


void LinkedList::reverse_until(int x) 
{
    // If empty or single node, nothing to do
    if (!head || !head->next) return;

    // Find the node containing x and the node after it (join point)
    ListNode* end = head;
    ListNode* join = nullptr;
    while (end && end->data != x) 
    {
        end = end->next;
    }
    if (!end) 
    {
        // x not found: leave list unchanged
        return;
    }
    join = end->next; // node after x (may be nullptr)

    // Reverse from head up to and including 'end'
    ListNode* prev = join;  // initialize to join to simplify linking at the end
    ListNode* curr = head;
    while (curr != join) 
    {
        ListNode* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        if (curr == end) break; // safety, though prev==end implies nxt==join
        curr = nxt;
    }

    // After reversal:
    // prev points to 'end' (new head of the prefix)
    // original head became the end of the reversed prefix and already points to join
    // Update head
    ListNode* old_head = head;
    head = prev;

    // Update tail only if we reversed through the original tail:
    // i.e., when join == nullptr
    if (join == nullptr) 
    {
        tail = old_head;
    }
}
