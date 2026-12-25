// Time: O(n)
// Space: O(1)
// Topic: Linked List
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        int length = 0;
        for (const ListNode* node = head; node; node = node->next) ++length;
        ListNode dummy(0, head);
        ListNode* before = &dummy;
        for (int groups = length / k; groups > 0; --groups) {
            // Reverse a group by moving the node after `last` to its front k - 1 times.
            ListNode* last = before->next;
            for (int i = 1; i < k; ++i) {
                ListNode* moved = last->next;
                last->next = moved->next;
                moved->next = before->next;
                before->next = moved;
            }
            before = last;
        }
        return dummy.next;
    }
};
