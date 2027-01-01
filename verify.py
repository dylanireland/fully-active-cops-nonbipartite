# Checks the theorem of paper.tex on small cases. Python 3.8 or later, no other packages.
#
# Part 1 tests the two lemmas behind the robber's strategy, for all grids K_m box K_n with
#        3 <= m <= n <= 6: from every allowed position and after every move of two cops the
#        robber has an allowed answer.
# Part 2 solves the games completely on small blowups (all positions, computed backwards from
#        the captures) and compares the cop numbers with the theorem.
# Part 3 looks at the two graphs with 9 vertices that shadow.cpp finds.
#
# Games: "passive" (everybody may stay), "active" (everybody must move), "sneaky" (everybody
# must move, and only a cop who steps onto the robber catches him).
from itertools import product

good = True


def report(text, ok):
    global good
    good = good and ok
    print(("ok    " if ok else "WRONG ") + text)


def grid(m, n):
    """Neighbour lists of K_m box K_n; the vertex (i, j) has the number i*n + j."""
    pts = list(product(range(m), range(n)))
    return [[b for b, y in enumerate(pts) if (x[0] == y[0]) != (x[1] == y[1])] for x in pts]


def blowup(nb, t):
    """Vertex v becomes the t independent copies v*t, ..., v*t + t - 1."""
    return [[w * t + i for w in nb[v // t] for i in range(t)] for v in range(len(nb) * t)]


def cops_win(nb, k, game):
    """Do k cops win? Sets of robber vertices are bit masks; cop places are ordered k-tuples."""
    n = len(nb)
    full = (1 << n) - 1
    moves = [sorted(nb[v] + [v]) if game == "passive" else nb[v] for v in range(n)]
    steps = [sum(1 << w for w in moves[v]) for v in range(n)]
    size = n ** k
    place = [[c // n ** i % n for i in range(k)] for c in range(size)]
    here = [0] * size
    reach = [0] * size
    for c in range(size):
        for v in place[c]:
            here[c] |= 1 << v
            for w in nb[v]:
                reach[c] |= 1 << w
    sneaky = game == "sneaky"
    # cop_turn[c], rob_turn[c]: robber places lost for him when the cops, or he, are to move
    cop_turn = reach[:] if sneaky else [here[c] | reach[c] for c in range(size)]
    rob_turn = [0] * size if sneaky else here[:]
    while True:
        for c in range(size):
            lost, mask = cop_turn[c], rob_turn[c]
            for r in range(n):
                if not mask >> r & 1 and not steps[r] & ~lost:
                    mask |= 1 << r
            rob_turn[c] = mask
        best = rob_turn
        for i in range(k):                      # move the cops one after the other
            p = n ** i
            new = [0] * size
            for c in range(size):
                base = c - place[c][i] * p
                mask = 0
                for w in moves[place[c][i]]:
                    mask |= best[base + w * p]
                new[c] = mask
            best = new
        changed = False
        for c in range(size):
            mask = cop_turn[c] | best[c]
            if mask != cop_turn[c]:
                cop_turn[c] = mask
                changed = True
        if not changed:
            return full in cop_turn


def number(nb, game, top=3):
    for k in range(1, top + 1):
        if cops_win(nb, k, game):
            return k
    return top + 1


def lemma(m, n):
    """Part 1. For m = n = 3 the allowed positions are the safe ones, for three copies. In the
    other cases no cop is next to the robber, and the cops are not both on his vertex."""
    nb = grid(m, n)
    near = [set(x) for x in nb]
    size = m * n

    def allowed(v, p, q):
        if p in near[v] or q in near[v]:
            return False
        if (m, n) != (3, 3):
            return not p == q == v
        if p == v or q == v:
            return True
        a = ((p // 3 - v // 3) % 3, (p - v) % 3)
        b = ((q // 3 - v // 3) % 3, (q - v) % 3)
        return b != a and b != (-a[0] % 3, -a[1] % 3)

    for p, q in product(range(size), repeat=2):
        if not any(allowed(v, p, q) for v in range(size)):
            return False
    for v, p, q in product(range(size), repeat=3):
        if p <= q and allowed(v, p, q):
            for p2, q2 in product(nb[p], nb[q]):
                if not any(allowed(u, p2, q2) for u in nb[v]):
                    return False
    return True


def graph6(text):
    n = ord(text[0]) - 63
    bits = "".join(format(ord(c) - 63, "06b") for c in text[1:])
    nb = [[] for _ in range(n)]
    pos = 0
    for j in range(1, n):
        for i in range(j):
            if bits[pos] == "1":
                nb[i].append(j)
                nb[j].append(i)
            pos += 1
    return nb


print("Part 1: the robber always has an answer")
for m in range(3, 7):
    for n in range(m, 7):
        report("K_%d box K_%d" % (m, n), lemma(m, n))

print("Part 2: cop numbers c (passive) and c_a (fully active) of the t-blowup of K_m box K_n")
for m, n, t in [(3, 3, 1), (3, 3, 2), (3, 3, 3), (3, 3, 4), (3, 4, 1), (3, 4, 2), (3, 4, 3),
                (3, 5, 1), (3, 5, 2), (4, 4, 1), (4, 4, 2)]:
    g = blowup(grid(m, n), t)
    c, ca = number(g, "passive"), number(g, "active")
    want = 3 if t >= 3 or (t == 2 and n >= 4) else 2
    note = "" if want == 3 else "   (not covered by the theorem)"
    report("m=%d n=%d t=%d: %d vertices, c=%d, c_a=%d%s" % (m, n, t, len(g), c, ca, note),
           c == 2 and ca == want)
report("sneaky-active cop number of K_3 box K_3 is 3", number(grid(3, 3), "sneaky") == 3)

print("Part 3: the two graphs with 9 vertices")
for name in ["HEhethk", "HEhbtjK"]:
    nb = graph6(name)
    near = [set(x) for x in nb]
    common = [sorted({len(near[u] & near[v]) for u in range(9) for v in range(u)
                      if (u in near[v]) == adjacent}) for adjacent in (True, False)]
    is_grid = all(len(x) == 4 for x in nb) and common == [[1], [2]]
    c, cs = number(nb, "passive"), number(nb, "sneaky")
    b = blowup(nb, 3)
    report("%s: degrees %s, K_3 box K_3: %s, c=%d, sneaky-active %d; 3-blowup c=%d, c_a=%d" % (
        name, sorted(len(x) for x in nb), "yes" if is_grid else "no", c, cs,
        number(b, "passive"), number(b, "active")), c == 2 and cs == 3)

print("CONFIRMED" if good else "NOT CONFIRMED")
