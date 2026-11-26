import random
import subprocess
import sys
import time


def check(executable, commands, expected):
    data = str(len(commands)) + '\n' + '\n'.join(commands) + '\n'
    result = subprocess.run([executable], input=data, text=True,
                            capture_output=True, check=True)
    actual = [int(value) for value in result.stdout.split()]
    assert actual == expected, (commands, expected, actual)


def randomized(executable):
    for seed in range(150):
        rng = random.Random(seed)
        pending = set()
        position, direction = 0, 1
        commands, expected = [], []
        for _ in range(2000):
            operation = rng.randrange(4)
            if operation == 0:
                floor = rng.choice([0, 10**9, rng.randrange(100)])
                if floor == position or floor in pending:
                    continue
                pending.add(floor)
                commands.append(f'add {floor}')
            elif operation == 1 and pending:
                floor = rng.choice(sorted(pending))
                pending.remove(floor)
                commands.append(f'cancel {floor}')
            elif operation == 2:
                commands.append('action')
                if pending:
                    candidates = [x for x in pending
                                  if (x - position) * direction > 0]
                    if not candidates:
                        direction = -direction
                        candidates = list(pending)
                    position = min(candidates) if direction == 1 else max(candidates)
                    pending.remove(position)
            else:
                commands.append('locate')
                expected.append(position)
        check(executable, commands, expected)


def stress(executable):
    commands = [f'add {x}' for x in range(249999, 0, -1)]
    commands += ['action'] * 249999 + ['locate', 'locate']
    start = time.monotonic()
    check(executable, commands, [249999, 249999])
    print(f'500000-operation stress passed in {time.monotonic() - start:.3f}s')


if __name__ == '__main__':
    executable = sys.argv[1] if len(sys.argv) > 1 else './code'
    check(executable, ['action', 'locate', 'action', 'locate'], [0, 0])
    check(executable, ['locate', 'add 1', 'add 2', 'add 3', 'cancel 1',
                      'action', 'locate', 'add 0', 'action', 'locate',
                      'locate', 'action', 'locate'], [0, 2, 3, 3, 0])
    randomized(executable)
    print('Sample, empty-request, and 150 randomized reference tests passed')
    stress(executable)
