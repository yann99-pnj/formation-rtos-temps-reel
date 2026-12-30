"""Projet 2 : prouver qu'un jeu de tâches tient ses échéances, avant d'écrire la moindre ligne."""
from math import ceil

# nom, calcul au pire C, période T, échéance D, plus longue section critique
TACHES = [("asservissement", 2, 10, 10, 0.5), ("capteurs", 4, 20, 20, 1), ("navigation", 25, 100, 100, 3), ("télémétrie", 40, 500, 500, 2)]

def reponse(i, taches, facteur=1.0, bus=True):
    """Temps de réponse au pire : R = C + B + somme des interruptions par les plus prioritaires."""
    _, c, _, d, _ = taches[i]
    b = max([t[4] for t in taches[i + 1:]], default=0) if bus else 0     # mutex avec héritage
    r = c * facteur + b
    while True:
        n = c * facteur + b + sum(ceil(r / t[2] - 1e-9) * t[1] * facteur for t in taches[:i])
        if n > 10 * d: return float("inf")
        if abs(n - r) < 1e-9: return n
        r = n

def verdict(taches, facteur=1.0):
    return all(reponse(i, taches, facteur) <= t[3] for i, t in enumerate(taches))

if __name__ == "__main__":
    taches = sorted(TACHES, key=lambda t: t[3])                          # échéance courte = priorité haute
    print(f"charge du processeur : {100 * sum(t[1] / t[2] for t in taches):.0f} %")
    for i, t in enumerate(taches):
        r = reponse(i, taches)
        print(f"{t[0]:15s} C={t[1]:3} T={t[2]:3}   réponse au pire {r:6.1f} ms / {t[3]} ms   {'tient' if r <= t[3] else 'RATE'}")
    f = 1.0
    while verdict(taches, f + 0.01): f += 0.01
    print(f"marge : tous les calculs peuvent s'allonger de {100 * (f - 1):.0f} % avant la première échéance ratée")
    lourde = [t if t[0] != "navigation" else (t[0], 45, *t[2:]) for t in taches]
    print(f"si la navigation passe à 45 ms : {['%.0f ms' % reponse(i, lourde) for i in range(4)]} -> {'tient' if verdict(lourde) else 'RATE'}")
