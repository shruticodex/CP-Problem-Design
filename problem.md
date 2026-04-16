# The XOR-Basis of Cyclic Shifts

**Time Limit:** 2.0 seconds
**Memory Limit:** 256 MB

## Problem Statement
You are given two binary strings $S$ and $T$, both of length $n$. 
Let $C(S) = \{s_0, s_1, \dots, s_{n-1}\}$ be the set of all $n$ cyclic shifts of $S$, where $s_i$ is string $S$ rotated to the right by $i$ positions.

A subset of these cyclic shifts is called **Harmonic** if their bitwise XOR sum equals $T$. 
Find the total number of distinct Harmonic subsets. Since the result can be very large, output it modulo $998,244,353$.

## Input
- The first line contains an integer $n$ ($1 \le n \le 10^5$).
- The second line contains string $S$.
- The third line contains string $T$.

## Output
- A single integer: the number of Harmonic subsets modulo $998,244,353$.

## Example
**Input:**
4
1010
0000

**Output:**
4

**Explanation:**
The shifts are: `1010`, `0101`, `1010`, `0101`.
Subsets that XOR to `0000`:
1. Empty set $\emptyset$.
2. $\{s_0, s_2\}$ (since $1010 \oplus 1010 = 0000$).
3. $\{s_1, s_3\}$ (since $0101 \oplus 0101 = 0000$).
4. $\{s_0, s_1, s_2, s_3\}$.
Total = 4.

**Hint:**
 Each cyclic shift can be viewed as a vector in a vector space over $GF(2)$. The problem reduces to counting subsets of these vectors whose XOR sum equals $T$.
 
 **Note on Multiplicity:**
  If $S$ contains internal periodicity (e.g., $S = 1010$), the set of cyclic shifts will contain duplicates. For the purpose of counting subsets, each of the $n$ shifts is treated as a distinct, unique element based on its shift index $i \in \{0, \dots, n-1\}$.