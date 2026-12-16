// Time: O(N * log(k))
// Space: O(k)
// Topic: Heap and Priority Queue

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto larger = [](const ListNode* a, const ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(larger)> heap(larger);
        for (ListNode* head : lists) {
            if (head) {
                heap.push(head);
            }
        }

        ListNode dummy;
        ListNode* tail = &dummy;
        while (!heap.empty()) {
            ListNode* node = heap.top();
            heap.pop();
            tail->next = node;
            tail = node;
            if (node->next) {
                heap.push(node->next);
            }
        }
        return dummy.next;
    }
};
