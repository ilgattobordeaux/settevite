# Step 2: NumPy (working on 1 million numbers without a `for`)

**Goal:** by the end, you can read the first half of `step0_call_mc.py`.
**How to use:** run `python learning/step2_numpy.py` and read this page next to the output.

---

## 1. List vs array

In step 1, `prices - K` fails because `prices` is a **list**. A Python list is flexible
(it can mix numbers, text, anything), but it cannot do arithmetic.

A **NumPy array** is what you know from C++: a contiguous block of memory holding numbers of one type,
like a `double v[1000000]`. With an array, arithmetic applies **to every element at once**:

```python
prices = np.array([130, 115, 105, 90])
prices - K                 # [ 30  15   5 -10]
np.maximum(prices - K, 0)  # [30 15  5  0]   <- the payoff, for all of them at once
```

**Careful:** Python's `max` compares **two numbers**. `np.maximum` compares **element by element**.
With arrays, always use `np.maximum`.

`import numpy as np` at the top of the file is like an `#include`, and `as np` gives it a short alias.

## 2. Comparisons give True/False arrays

```python
prices > 110                       # [ True  True False False]
np.count_nonzero(prices > 110)     # 2   (counts the True values)
```

This is how `step0_pi.py` counts the points inside the circle: `np.count_nonzero(... <= 1)`.

## 3. Random numbers

```python
rng = np.random.default_rng(42)    # like std::mt19937 gen(42);
finals = rng.normal(100, 20, n)    # n draws from a normal with mean 100 and standard deviation 20
```

- The **seed** (42) makes the numbers the same on every run, which is essential for testing.
- This is a **toy** price model, only meant for practising NumPy. The real one
  (geometric Brownian motion) is Mission 2.

## 4. Why avoid the `for`

On my computer: **`for` loop ≈ 84 ms, NumPy ≈ 1 ms, about 74× faster.**

Python interprets every iteration of the loop (reads it, checks types, creates a new object for
each number...). NumPy runs **a single** compiled C loop over the block of `double`s. It is the
loop you would write in C++, already written for you.

Rule of thumb: **if you are looping over the elements of an array, there is almost always
a NumPy operation that does the same.**

## 5. Summarising an array

```python
gains.mean()        # mean
gains.std(ddof=1)   # standard deviation (with n-1 in the denominator)
gains.size          # number of elements
```

---

## Exercise: `step2_exercise.py`

Fill in the 4 `TODO(human)` parts **without any `for`**. Expected values:

| | expected |
|---|---|
| Mean profit | −2.4694 |
| Fraction of scenarios with a profit | 0.3009 |

## Questions

1. Why does `max(finals - K, 0)` fail while `np.maximum(finals - K, 0)` works?
2. The mean profit is **negative**. In this toy model, is the option expensive or cheap at €10.45?
   What would be its fair price? (Hint: look at point 5 of the output.)
3. If you change the seed from 42 to 7, do the results change? By a lot or a little? Why?
