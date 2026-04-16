#  Competitive Programming Problem Design  
### XOR-Basis of Cyclic Shifts (Turing Assessment)

---

##  Overview

This repository contains an original, high-difficulty competitive programming problem designed to test **advanced algorithmic thinking, algebraic insight, and performance-oriented C++ implementation**.

The core challenge transforms a seemingly combinatorial XOR problem into an **algebraic problem over polynomial rings**, specifically:

\[
GF(2)[x] / (x^n - 1)
\]

It evaluates the ability to:
- Recognize hidden mathematical structure in bitwise operations
- Reduce problems using algebraic abstractions
- Implement efficient solutions under strict constraints

---

##  Problem Insight

Given all cyclic shifts of a binary string \( S \), we need to count the number of subsets whose XOR equals a target string \( T \).

###  Key Transformation

- Each cyclic shift → vector in a vector space over \( GF(2) \)  
- XOR operation → vector addition  
- Set of all XOR combinations → **linear span / ideal**

👉 The problem reduces to:

> Counting the number of solutions to a linear system over \( GF(2) \)

---

##  Algebraic Reduction

Represent strings as polynomials:

- \( S \rightarrow P_S(x) \)
- \( T \rightarrow P_T(x) \)

Cyclic shifts correspond to multiplication by \( x^k \mod (x^n - 1) \)

### Core Result:

\[
G(x) = \gcd(P_S(x), x^n - 1)
\]

- \( T \) is reachable **iff** \( G(x) \mid P_T(x) \)
- Number of valid subsets:

\[
2^{\text{nullity}} = 2^{\deg(G(x))}
\]

---

## ⚙️ Implementation Details

###  High-Performance GCD

- Uses `std::bitset<100005>` for polynomial operations
- Implements Euclidean algorithm via:
  - Bitwise XOR
  - Bit shifts

### ⏱ Complexity

\[
O(n^2 / 64)
\]

Despite theoretical bounds, performance is optimized due to:
- SIMD-level bit operations (XOR, shift)
- Fast degree reduction in practice
- Cache-friendly memory layout

---

##  Test Case Design

The repository includes:
- Edge cases (periodic strings, all zeros/ones)
- Adversarial cases (maximum constraints \( n = 10^5 \))
- Random large inputs to validate performance

---

##  LLM Benchmarking (Key Highlight)

This problem is intentionally designed to **break modern LLMs** by exploiting common weaknesses:

### ❌ 1. Algorithmic Reduction Failure
- LLMs default to XOR Basis / Gaussian Elimination  
- Fail to detect **circulant matrix → polynomial structure**

---

### ❌ 2. Memory Explosion
- Naively store all cyclic shifts  
- Leads to:

\[
O(n^2) \text{ memory } \approx 10^{10} \text{ scale}
\]

→ **Memory Limit Exceeded**

---

### ❌ 3. Mathematical Precision Errors
- Incorrect nullity computation  
- Off-by-one mistakes in:
  - rank
  - polynomial degree  
- Leads to wrong answers

---

## 📁 Repository Structure

```text
.
├── qwen/
│   ├── conversations.md    # Links to Qwen model runs
│   ├── solution_01.cpp     # Qwen attempt 1 (fail)
│   ├── solution_02.cpp     # Qwen attempt 2 (fail)
│   └── solution_03.cpp     # Qwen attempt 3 (fail)
├── test_cases/
│   ├── 1.in                # Input test case
│   ├── 1.out               # Expected output
│   └── ...                 # 5 more testcases
├── idea.md                 # Described how the problem idea was developed
├── problem.md              # Full problem statement with input/output specs
├── solution.md             # Explanation of efficient solution
├── solution.cpp            # Optimal accepted solution
├── requirements.json       # Time/memory limits (e.g., { "time": 2, "space": 256 })
├── README.md               # Additional notes
├── solution_bf.cpp         # Brute-force solution for testing
└── generator.cpp           # Test case generator
```

---

## Key Takeaways

- Bitwise problems can hide **deep algebraic structure**
- Circulant matrices ↔ polynomial rings
- Performance matters as much as correctness in CP
- Real-world AI systems still struggle with:
  - abstraction
  - optimization
  - mathematical rigor

---

## Final Note

This project demonstrates the intersection of:

> **Competitive Programming × Abstract Algebra × Systems-Level Optimization**

It is designed not just to be solved — but to **differentiate strong engineers from average ones**.

---

## 👩‍💻 Author

**Shruti**  
B.Tech CSE | Systems & ML Enthusiast
