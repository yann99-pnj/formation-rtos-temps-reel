"""Leçon Redondance : que gagne-t-on à doubler ou tripler ?"""
from math import exp

LAMBDA = 1e-4                                            # une panne pour 10 000 heures
for h in (100, 1000, 10_000):
    r = exp(-LAMBDA * h)
    print(f"{h:6d} h : un seul {r:.4f}   deux au choix {1 - (1 - r)**2:.4f}   vote 2 sur 3 {3 * r**2 - 2 * r**3:.4f}")
r = exp(-LAMBDA * 1000)
beta = 0.05                                              # 5 % de pannes communes aux trois
ri, rc = exp(-LAMBDA * (1 - beta) * 1000), exp(-LAMBDA * beta * 1000)
print(f"vote 2 sur 3 avec 5 % de causes communes, 1000 h : {(3 * ri**2 - 2 * ri**3) * rc:.4f}")

def vote(a, b, c):
    """La valeur médiane : une mesure folle ne peut jamais gagner."""
    return sorted((a, b, c))[1]
print("médiane de 20,1 ; 20,3 ; 250,0 :", vote(20.1, 20.3, 250.0), "  moyenne :", round((20.1 + 20.3 + 250) / 3, 1))
