# Incremental Kernel Sieve (IKS)
===============================

IKS generates prime numbers incrementally.

Each discovered prime gets its own kernel.
A kernel tracks the next multiple of its prime (`alpha`) using a counter (`K`).

    K * alpha

When `delta` matches a kernel's target, it is marked as composite and the kernel advances.

If no kernel matches `delta`, it is prime.
A new kernel is then created for it.

The sieve keeps its kernels in a dynamically allocated array.
The array grows when needed.

IKS does not test candidates by dividing them by previously discovered primes.
It tracks their multiples instead.

===============================