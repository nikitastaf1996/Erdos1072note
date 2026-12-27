# Erdős #1072: f(p) = наименьшее k с k! ≡ -1 (mod p).
# Вопрос: бесконечно ли много p, для которых f(p) = p-1?
# Честно считаем ВСЕ простые до N и смотрим, что выходит.
N = 20000

def primes_upto(n):
    s = bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2,int(n**0.5)+1):
        if s[i]: s[i*i::i] = bytearray(len(s[i*i::i]))
    return [i for i in range(n+1) if s[i]]

def f(p):
    prod = 1
    for k in range(1, p):
        prod = prod * k % p
        if prod == p-1:
            return k
    return None   # по Вильсону невозможно

full = []            # f(p) = p-1
hist = {}
for p in primes_upto(N):
    k = f(p)
    hist[k] = hist.get(k,0)+1
    if k == p-1:
        full.append(p)

print("N =", N, "| простых:", len(primes_upto(N)))
print("f(p) = p-1 для", len(full), "из них:", (100*len(full)/len(primes_upto(N))), "%")
print("первые 30:", full[:30])
print("\nраспределение f(p) — первые значения k по частоте:")
for k,v in sorted(hist.items(), key=lambda t:-t[1])[:10]:
    print(f"  f={k:3d}: {v}")
