// Time: O(n log k)
// Space: O(k)
// Topic: Linked List, Heap
class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        const auto later = [](const ListNode* a, const ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(later)> heads(later);
        for (ListNode* head : lists) {
            if (head) heads.push(head);
        }

        // Existing nodes are relinked; none are allocated or freed.
        ListNode dummy;
        ListNode* tail = &dummy;
        while (!heads.empty()) {
            ListNode* node = heads.top();
            heads.pop();
            if (node->next) heads.push(node->next);
            tail->next = node;
            tail = node;
        }
        return dummy.next;
    }
};
