"""Integer checks for the two tabulated ten-event cases. Python 3.11."""
from itertools import combinations


# The columns of (A9), (A10) of Bu, Wu and Xu, arXiv:2612.27917v1.
# For H3 we only use ranks, so we drop its invertible left factor.
# For H4 the omitted factor is scalar.
h3 = list(zip(
    [2, 1, 2, 0, 0, -1, 0, 1, 0, 1],
    [0, 3, 2, 4, 0, 1, 2, -1, -2, -1],
    [0, 0, 2, 1, 3, 1, -1, 2, 1, -1],
    [0, 0, 0, 1, 1, 1, 1, 0, 1, 1]))
h4 = list(zip(
    [2, 2, 2, 0, 0, -1, 0, 1, 0, 1],
    [0, 2, 0, 2, 0, 1, 2, -1, 0, 1],
    [0, 0, 2, 2, 2, 1, 0, 1, 0, -1],
    [0, 0, 0, 0, 2, 1, 0, 1, 2, 1]))


def require(test):
    if not test:
        raise ArithmeticError("failed geometric check")


def det(a):
    if not a:
        return 1
    return sum((-1)**i * x * det([r[:i] + r[i+1:] for r in a[1:]])
               for i, x in enumerate(a[0]))


def cols(matrix, labels):
    return [matrix[int(u, 16)-1] for u in labels]


def dot(x, y):
    return sum(a*b for a, b in zip(x, y, strict=True))


def pairs(matrix, labels):
    total = 0
    for s, t in combinations(labels, 2):
        require(any(det(list(m)) for m in combinations(cols(matrix, s+t), 4)))
        total += 1
    return total


q = [(0, 0, -1, 1), (0, -1, 1, 0), (-1, 0, 1, 0),
     (0, -1, 0, 1), (-1, 0, 0, 1)]
t3 = ["157", "149", "379", "25A", "36A", "48A"]
t4 = ["157", "149", "379", "36A", "48A"]
for s in t3:
    require(any(det([r[:i] + r[i+1:] for r in cols(h3, s)])
                for i in range(4)))
for s, normal in zip(t4, q, strict=True):
    require(all(dot(a, b) == 0 for a, b in combinations(cols(h4, s)+[normal], 2)))
    require(det(cols(h4, s)+[normal]))
require(not dot(q[1], q[4]) and not dot(q[2], q[3]))
r, s = cols(h4, "25")
z = (1, -1, 0, 0)
require(det([r, s, q[0], z]))
require(all(not dot(a, b) for a, b in combinations([r, s, q[0], z], 2)))
require(all(dot(a, b) for a in q[1:] for b in (r, s, z)))
print("Full-rank triple pairs in H3 and H4:", pairs(h3, t3), pairs(h4, t4))
print("H4 normals, orthogonal pairs and final line verified.")
