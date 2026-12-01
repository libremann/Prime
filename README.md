# Incremental Kernel Sieve (IKS)
===============================

IKS generates prime numbers incrementally.

Each discovered prime gets its own kernel.

A kernel tracks the next multiple of its prime (`alpha`) using a counter (`K`).

    K * alpha

Initially, `K` is set to 2.

When `delta` matches a kernel's target, it is marked as composite and the kernel advances by incrementing `K`.

A candidate is composite if at least one kernel matches it.

If no kernel matches `delta`, it is prime.
A new kernel is then created for it.

The algorithm processes candidates sequentially, starting from 2.

All kernels are stored in a dynamically allocated array.
The array grows when its capacity is reached.

Each kernel maintains its own state independently.

IKS does not test candidates by dividing them by previously discovered primes.
It tracks their multiples instead.

The process continues incrementally, generating primes as new candidates are examined.

===============================