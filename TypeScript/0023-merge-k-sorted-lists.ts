// Time: O(n log k) for n nodes in k lists
// Space: O(k)
// Topic: Linked List, Merge Sort
function mergeKLists(lists: Array<ListNode | null>): ListNode | null {
  const merge = (a: ListNode | null, b: ListNode | null): ListNode | null => {
    const head = new ListNode();
    let tail = head;
    while (a && b) {
      if (a.val <= b.val) {
        tail = tail.next = a;
        a = a.next;
      } else {
        tail = tail.next = b;
        b = b.next;
      }
    }
    tail.next = a ?? b;
    return head.next;
  };

  // Merging neighbours in rounds involves every node in only log k merges.
  let round = lists;
  while (round.length > 1) {
    const merged: Array<ListNode | null> = [];
    for (let i = 0; i < round.length; i += 2) merged.push(merge(round[i], round[i + 1] ?? null));
    round = merged;
  }
  return round[0] ?? null;
}
