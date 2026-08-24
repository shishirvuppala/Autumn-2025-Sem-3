# Multi-Layer LFU Cache

### Overview
In this problem, you will implement a **three-layer cache system** in C++.  
Each layer has its own **capacity** (maximum number of keys it can hold) and **access time** (the cost in time units to access a key from that layer).

Your task is to **simulate the behavior of this cache** as a sequence of keys is accessed, maintaining the internal structure of the three caches and outputting the **total time** taken for all accesses.

---

## Problem Description

There are **three cache layers**:  
- **Level 1 (L1)**
- **Level 2 (L2)**
- **Level 3 (L3)**

Each layer has:
- A **capacity** (number of keys it can hold)
- An **access cost** (time taken to access a key from that layer)

###  Access Rules
When a key `k` is accessed:
1. Check if it exists in **L1**.  
   - If found → **hit at L1**, cost = `T1`.
2. Otherwise, check **L2**.  
   - If found → **hit at L2**, cost = `T2`.
3. Otherwise, check **L3**.  
   - If found → **hit at L3**, cost = `T3`.
4. If not found in any layer → **cache miss** → cost = `T3` (the cost of fetching from “main memory”).

---

###  Promotion after Access
After each access (hit or miss):
- The accessed key **must be present in L1** after the operation.
- If the key was found in L2 or L3, **remove it from that layer** and **insert it into L1**.
- If the key was a **miss**, insert it directly into L1 (simulating loading from main memory).

---

###  Eviction Policy (LFU + LRU)
Each layer uses **LFU (Least Frequently Used)** as its eviction policy.  
- On ties (multiple keys with same frequency), **LRU (Least Recently Used)** is used to break the tie.

If a layer is **full** when inserting:
- Evict one key from that layer.
- The evicted key is **demoted** to the next lower layer (L1 → L2, L2 → L3).
- If the next layer is also full, repeat the same eviction policy.
- If the key is evicted from L3, it is **dropped completely**.

---

### Frequency and Recency
- Every time a key is accessed (hit or miss), its **frequency increases by 1**.
- For ties in frequency, the least recently used key is chosen for eviction.
- If a key moves between layers (promotion or demotion), its frequency is **retained**.

---

### Cost Model
| Event | Cost |
|--------|------|
| Hit in L1 | `T1` |
| Hit in L2 | `T2` |
| Hit in L3 | `T3` |
| Miss (not found) | `T3` |

> **Important:**  
> Cost is based on **where the key was found** before promotion.

---

## Example

#### Input

cap1=2,  cap2=2,  cap3=2

T1=1,  T2=10,  T3=100

Sequence: 1 2 1 3 4 1 2 5


#### Step-by-step (simplified)
| Access | Found in | Cost | Action |
|---------|-----------|------|--------|
| 1 | miss | 100 | insert 1 in L1 |
| 2 | miss | 100 | insert 2 in L1 |
| 1 | L1 | 1 | freq(1)=2 |
| 3 | miss | 100 | L1 full → evict 2 (freq=1) → demote to L2, insert 3 |
| 4 | miss | 100 | L1 full → evict 3 → demote to L2, insert 4 |
| 1 | L1 | 1 | freq(1)=3 |
| 2 | L2 | 10 | promote 2 to L1, evict 4 →demote to L2 |
| 5 | miss | 100 | L1 full → evict 2→demote to L2 (L2 full → evict 3 (LRU) →demote to L3), insert 5 |

#### Total Cost = `100 + 100 + 1 + 100 + 100 + 1 + 10 + 100 = 512`

---

## Program Specification

You will implement the class **`ThreeLayerCache`** in two files:

### `lfu-cache.h` and `lfu-cache.cpp`

---

## Notes & Clarifications

1. Each access increases the frequency of that key by 1.

2. On promotion/demotion, a key retains its frequency count.

3. If a layer has zero capacity, you can just skip that layer as if it doesn't exist. Atleast one layer will have a non zero capacity. (If a layer has 0 cap, all layers farther than it will also have 0 cap)

4. On miss, insert into L1 with frequency = 1.

5. On promotion, remove from old layer before inserting into L1. (No need to do promotion from bottom layers - for example if L1 is at cap-1, L2 is at cap, L3 is at cap, and an element from L2 is accessed, new config would be L1 at cap, L2 at cap-1 and L3 at cap)

6. On eviction, always demote to next layer (if any).

7. Use efficient structures to ensure average O(1) access.

8. You must use atmost linear amount of space in the order of O(sum of capacities)

9. Assume N ≤ 10^5, and keys are integers.