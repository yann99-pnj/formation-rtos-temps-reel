"""Leçon Ordonnancement : priorités fixes (RM) contre échéance la plus proche (EDF)."""
from math import lcm

def simuler(taches, regle, duree=None):
    """taches : (nom, calcul C, période T). Un pas = 1 ms. Renvoie les échéances ratées et le tracé."""
    duree = duree or lcm(*[t[2] for t in taches])
    reste, rates, trace = [0] * len(taches), 0, ""
    for t in range(duree):
        for i, (_, c, p) in enumerate(taches):
            if t % p == 0:
                rates += reste[i] > 0                    # la précédente n'a pas fini
                reste[i] = c
        prets = [i for i in range(len(taches)) if reste[i] > 0]
        if prets:
            cle = (lambda i: taches[i][2]) if regle == "RM" else (lambda i: taches[i][2] - t % taches[i][2])
            i = min(prets, key=cle)
            reste[i] -= 1; trace += taches[i][0]
        else:
            trace += "."
    return rates + sum(r > 0 for r in reste), trace

for jeu in ([("A", 1, 4), ("B", 2, 6), ("C", 1, 12)], [("A", 2, 5), ("B", 4, 7)], [("A", 3, 5), ("B", 4, 8)]):
    u, n = sum(c / t for _, c, t in jeu), len(jeu)
    print(f"charge {u:.2f}   borne RM {n * (2 ** (1 / n) - 1):.2f}")
    for r in ("RM", "EDF"):
        rates, trace = simuler(jeu, r)
        print(f"  {r:3s} : {rates} échéance(s) ratée(s)   {trace[:48]}")
