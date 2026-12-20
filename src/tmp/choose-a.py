#!.venv/bin/python3

import random

p = [3, 5, 7, 9, 11, 13, 17, 19, 23, 29]
F = []
a = 1

for _ in range(7):
    v = p[random.randint(0, len(p) - 1)]
    F.append(v)
    a *= v

print(f"a = {a}, factors = {", ".join([str(f) for f in F])}")
print(f"bin a = {a:032b}")
print(f"hex a = {a:08x}")
