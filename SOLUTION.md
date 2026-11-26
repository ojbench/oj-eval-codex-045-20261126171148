# Elevator solution

Read and retain the operations, then merge-sort and deduplicate all floors
mentioned by `add`. Every requested or cancelled floor is in this list.
Compression preserves floor order without allocating a billion entries.

A Fenwick tree stores 1 for each pending floor and 0 otherwise. Insertion
and cancellation are point updates. Maintain the number of pending requests,
the current position, and the direction (initially up).

For an action, let b be the number of pending requests at or below the
current position. There is never a request at the current position: add
forbids it and action immediately removes the request it serves. Thus b
is also the number strictly below. If travelling up, rank b+1 is the
nearest higher request; it exists exactly when b is less than the total.
If travelling down, rank b is the nearest lower request; it exists exactly
when b is positive. Reverse direction only if the required rank does not
exist. Fenwick binary lifting finds the selected rank in logarithmic time.
If there are no requests, leave both position and direction unchanged.

Initially the position index is 0, before all compressed floors. This is
valid even if floor 0 appears in a future add: no request can be added at
floor 0 before the elevator has left it. After the first action, the index
always represents the actual current floor.

These invariants show that each action serves exactly the nearest request
in the required direction, and locate therefore prints the correct floor.
The overall time is O(n log n), with O(n) memory. The implementation uses
only the permitted `cstdio` header.

## Local validation

Build with `cmake . && make`, then run `python3 tests/test_solution.py`.
The suite checks the statement sample, empty actions, 150 deterministic
randomized traces against a direct set-based simulator, and a 500,000-operation
case. Random traces cover cancellations, repeated floors, direction changes,
and the floor bounds 0 and 1,000,000,000.
The sample-data directory referenced in README.md was unavailable.
