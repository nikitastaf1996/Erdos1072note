import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from math import factorial as fact
from matplotlib.ticker import FuncFormatter

def comma(x, pos=None):
    return f"{x:.3f}".replace(".", ",")

plt.rcParams.update({"font.family": "DejaVu Serif", "font.size": 11, "axes.grid": True,
                     "grid.alpha": 0.25, "figure.dpi": 170, "axes.unicode_minus": False})

# ---------- Рис. 1 ----------
fig, ax = plt.subplots(1, 2, figsize=(11, 4.2))

N = np.array([2e4, 1e5, 3e5, 1e6])
obs = np.array([0.36295, 0.35790, 0.35640, 0.35380])
cnt = np.array([2262, 9592, 25996, 78497])
err = np.sqrt(0.354 * (1 - 0.354) / cnt)
ax[0].errorbar(N, obs, yerr=err, fmt="o-", color="#1f4e79", capsize=3,
               label="измерено (все простые до $N$)")
ax[0].axhline(0.75 * np.exp(-0.75), color="#a83232", lw=2,
              label="модель: $\\frac{3}{4}e^{-3/4} = 0{,}35427$")
ax[0].axhline(np.exp(-1), color="#777777", lw=2, ls="--",
              label="наивно: $1/e = 0{,}36788$")
ax[0].set_xscale("log")
ax[0].set_xlabel("$N$")
ax[0].set_ylabel(r"доля $p$ с $f(p) = p-1$")
ax[0].set_title("Сходимость к модели, а не к $1/e$")
ax[0].legend(loc="center right", fontsize=9)
ax[0].set_ylim(0.348, 0.372)
ax[0].yaxis.set_major_formatter(FuncFormatter(comma))

lab = ["все p", "$p\\equiv 1\\ (\\mathrm{mod}\\ 4)$", "$p\\equiv 3\\ (\\mathrm{mod}\\ 4)$"]
o = [0.3538, 0.4707, 0.2373]
m = [0.35427, np.exp(-0.75), 0.5 * np.exp(-0.75)]
x = np.arange(3)
w = 0.36
ax[1].bar(x - w / 2, o, w, color="#1f4e79", label="измерено (10⁶)")
ax[1].bar(x + w / 2, m, w, color="#c98b2e", label="модель")
ax[1].set_xticks(x)
ax[1].set_xticklabels(lab, fontsize=10)
ax[1].set_title("Один класс простых — вдвое реже")
ax[1].legend(fontsize=9)
ax[1].set_ylim(0, 0.55)
fig.tight_layout()
fig.savefig("fig1.png")
plt.close(fig)

# ---------- Рис. 2 ----------
def model(h, three):
    tot = 0.0
    for e in range(h + 1):
        for q in range(h + 1):
            t = (np.exp(-0.5) * 0.5 ** e / fact(e)) * (np.exp(-0.25) * 0.25 ** q / fact(q))
            if e + 2 * q == h:
                tot += t * (0.5 if three else 1.0)
            if three and e + 2 * q + 1 == h:
                tot += 0.5 * t
    return tot

obs1 = [47.07, 23.70, 17.83, 6.98, 2.94, 0.97, 0.37, 0.10]
obs3 = [23.73, 35.30, 20.64, 12.42, 5.02, 1.93, 0.64, 0.25]

fig, ax = plt.subplots(1, 2, figsize=(11, 4.2), sharey=True)
h = np.arange(len(obs1))
for a, o, three, ttl in zip(ax,
                            [obs1, obs3],
                            [False, True],
                            ["$p\\equiv 1\\ (\\mathrm{mod}\\ 4)$   (39 175 простых)",
                             "$p\\equiv 3\\ (\\mathrm{mod}\\ 4)$   (39 322 простых)"]):
    a.bar(h, o, 0.62, color="#1f4e79", label="измерено, %")
    a.plot(h, [100 * model(k, three) for k in h], "o--", color="#c98b2e",
           lw=2, ms=6, label="модель, %")
    a.set_title(ttl)
    a.set_xlabel("число попаданий $h(p)$")
ax[0].set_ylabel("доля простых, %")
ax[0].legend(fontsize=9)
fig.tight_layout()
fig.savefig("fig2.png")
plt.close(fig)
print("figs ok")
