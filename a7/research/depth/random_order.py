"""Lower bound of DEPTH.md, Theorem 13. The integrand decreases in t, so right endpoints give a true lower bound."""
def bound(B, Q=0, n=200000, end=1.0):
    s = 0.0
    for i in range(1, n + 1):
        t = end * i / n; h = 2 * t - t * t; v = (1 - t) ** (2 * Q / 74)
        for b, m in B.items(): v *= (1 - h ** (b - 1)) ** (2 * b * m / 74)
        s += v
    return 74 * s * end / n
if __name__ == "__main__":
    print("W: %.4f" % bound({2: 3, 3: 14, 4: 43, 5: 50, 6: 58, 7: 50, 8: 27, 9: 10, 11: 8, 12: 5, 13: 1}))
    for b in (2, 3, 4, 5): print("all 269 cells with b = %d: %.4f" % (b, bound({b: 269})))
    for x in (3, 20, 40, 80): print("B_2 = %d, the rest b = 3: %.4f" % (x, bound({2: x, 3: 269 - x})))
    print("truncated at t = 2/5: %.4f (B_2 = 3, rest b = 3), %.4f (all b = 2)" % (bound({2: 3, 3: 266}, end=.4), bound({2: 269}, end=.4)))
