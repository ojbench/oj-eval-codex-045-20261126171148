#include <cstdio>

namespace {
constexpr int MAX_OPERATIONS = 500000;
int floors[MAX_OPERATIONS], scratch[MAX_OPERATIONS];
int arguments[MAX_OPERATIONS], tree[MAX_OPERATIONS + 1];
char operations[MAX_OPERATIONS];
int floor_count;

void merge_sort(int left, int right) {
    if (right - left <= 1) return;
    const int middle = (left + right) / 2;
    merge_sort(left, middle);
    merge_sort(middle, right);
    int i = left, j = middle;
    for (int k = left; k < right; ++k) {
        if (j == right || (i < middle && floors[i] <= floors[j])) {
            scratch[k] = floors[i++];
        } else {
            scratch[k] = floors[j++];
        }
    }
    for (int k = left; k < right; ++k) floors[k] = scratch[k];
}

int floor_index(int value) {
    int left = 0, right = floor_count;
    while (left < right) {
        const int middle = (left + right) / 2;
        if (floors[middle] < value) left = middle + 1;
        else right = middle;
    }
    return left + 1;
}

void update(int index, int delta) {
    for (; index <= floor_count; index += index & -index) {
        tree[index] += delta;
    }
}

int prefix_count(int index) {
    int result = 0;
    for (; index > 0; index -= index & -index) result += tree[index];
    return result;
}

// Return the one-based coordinate of the request with the given rank.
int select_request(int rank) {
    int index = 0;
    int step = 1;
    while (step <= floor_count / 2) step *= 2;
    for (; step > 0; step /= 2) {
        const int next = index + step;
        if (next <= floor_count && tree[next] < rank) {
            index = next;
            rank -= tree[next];
        }
    }
    return index + 1;
}
}  // namespace

int main() {
    int n;
    if (std::scanf("%d", &n) != 1) return 0;
    int added_count = 0;
    for (int i = 0; i < n; ++i) {
        char command[8];
        if (std::scanf("%7s", command) != 1) return 0;
        if (command[0] == 'a' && command[1] == 'd') {
            operations[i] = '+';
            if (std::scanf("%d", &arguments[i]) != 1) return 0;
            floors[added_count++] = arguments[i];
        } else if (command[0] == 'c') {
            operations[i] = '-';
            if (std::scanf("%d", &arguments[i]) != 1) return 0;
        } else {
            operations[i] = command[0];
        }
    }
    merge_sort(0, added_count);
    for (int i = 0; i < added_count; ++i) {
        if (floor_count == 0 || floors[i] != floors[floor_count - 1]) {
            floors[floor_count++] = floors[i];
        }
    }

    int position = 0, position_index = 0, pending = 0;
    bool upward = true;
    for (int i = 0; i < n; ++i) {
        if (operations[i] == '+' || operations[i] == '-') {
            const int delta = operations[i] == '+' ? 1 : -1;
            update(floor_index(arguments[i]), delta);
            pending += delta;
        } else if (operations[i] == 'l') {
            std::printf("%d\n", position);
        } else if (pending != 0) {
            // The current floor never has a pending request, so this also
            // counts precisely the requests strictly below the elevator.
            const int below = prefix_count(position_index);
            if (upward && below == pending) upward = false;
            else if (!upward && below == 0) upward = true;
            position_index = select_request(upward ? below + 1 : below);
            position = floors[position_index - 1];
            update(position_index, -1);
            --pending;
        }
    }
}
