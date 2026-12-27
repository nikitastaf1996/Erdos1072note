import re, pathlib

base = pathlib.Path("/home/user/erdos1072")
src = (base / "oeis" / "comment_for_oeis.txt").read_text(encoding="utf-8")

# первые два абзаца (до разделителя "--- OPTIONAL")
main = src.split("--- OPTIONAL")[0].strip()
blocks = [b.strip() for b in re.split(r"\n\s*\n", main) if b.strip()]
assert len(blocks) == 2, len(blocks)

names = ["paste_line_1.txt", "paste_line_2.txt"]
for name, block in zip(names, blocks):
    one = " ".join(line.strip() for line in block.splitlines())
    one = re.sub(r"\s+", " ", one).strip()
    (base / "oeis" / name).write_text(one + "\n", encoding="utf-8")
    print(f"{name}: {len(one)} chars")
    bad = [c for c in one if ord(c) > 127]
    print("  non-ASCII:", bad if bad else "none")

# проверка ASCII во всех файлах, которые копируют в чужую форму
for f in ["oeis/comment_for_oeis.txt", "oeis/paste_line_1.txt",
          "oeis/paste_line_2.txt", "erdos/comment_for_erdos.txt"]:
    t = (base / f).read_text(encoding="utf-8")
    bad = sorted({c for c in t if ord(c) > 127})
    longest = max(len(l) for l in t.splitlines())
    print(f"{f}: non-ASCII {bad if bad else 'none'}, longest line {longest}")
