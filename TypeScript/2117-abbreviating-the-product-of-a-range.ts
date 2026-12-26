// Time: O(M(D) log n) for D digits, where M(D) is the cost of multiplying such numbers
// Space: O(D)
// Topic: Math, Divide and Conquer
function abbreviateProduct(left: number, right: number): string {
  // The exact product has at most 35660 digits; balanced halves keep the factors of equal size.
  const product = (from: number, to: number): bigint => {
    if (from === to) return BigInt(from);
    const middle = (from + to) >> 1;
    return product(from, middle) * product(middle + 1, to);
  };
  const digits = product(left, right).toString();
  let end = digits.length;
  while (digits[end - 1] === "0") end--;
  const shown = end > 10 ? `${digits.slice(0, 5)}...${digits.slice(end - 5, end)}` : digits.slice(0, end);
  return `${shown}e${digits.length - end}`;
}
