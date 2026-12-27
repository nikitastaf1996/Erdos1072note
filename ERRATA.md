# ERRATA — 27.12.2026 (поздний вечер / late)
# Erdős #1072 · OEIS A154554 · правки редактора Stefano Spezia, приняты и применены

**EN summary.** Same day the draft went to OEIS (status `editing`), the editor Stefano Spezia
reviewed it and demanded three changes. All three are applied, and the two corrected
numbers were **independently reproduced** with a fixed instrument before this file was
written (see §3). Nothing is submitted anywhere; A154554 is in `editing`. The two note
PDFs cannot be rebuilt here (no LaTeX in this environment) and are excluded from the
review archive until rebuilt from the corrected sources. GitHub was not modified.

**Context.** 27.12.2026, comment #6 by Stefano Spezia (11:32 EST): (1) new comments need
`From _Nikita Stafeev_, date: (Start) … (End)`; (2) χ² = 8.75 not reproduced as stated —
pooled classes with bins |H(p)| = 0..11 and ≥12 give **7.23**; state the binning or
correct the value; (3) 1/e − 0.35377 over sqrt((1/e)(1−1/e)/78497) = **8.2**, not 10.7σ;
and the heading should read **"Heuristic:"**, not "Reason:" (the argument assumes an
independence-style behaviour it does not prove).

## 1. Что исправлено / What was corrected

1. **σ против 1/e.** Инструмент `pebble5.c` считал знаменатель как `sqrt(p²/N)` вместо
   `sqrt(p(1−p)/N)` — отсюда «10.7 сигма». Правильно (биномиальная модель): **≈ 8.2σ**
   (z = (1/e − 0.35377)/sqrt((1/e)(1−1/e)/78497) ≈ 8.20). Формула в `pebble5.c`
   исправлена в обоих местах (корень и handdown-архив).
2. **χ² = 8.75** — зависела от биннинга: 8 младших бинов в каждом классе отдельно,
   фильтр E > 10, две нормализации классов, df = бинов − 2 → 12. Объединённая
   (pooled) оценка редактора: 13 бинов (0..11 и ≥12), классы объединены, закон без
   параметров → df = 13 − 1 = 12, **χ² = 7.23**. По всему тексту цитируется
   объединённое значение; per-class 8.75 остаётся только как исторический вывод
   прибора (подпись сохранена).
3. **«Reason:» → «Heuristic:»** во всех текстах комментариев (EN/RU note, README,
   OEIS/erdosproblems/MO-черновики, пасты для вставки). Добавлена строка:
   «independence-style assumption, not a proof».
4. **Подпись OEIS.** Новые комментарии требуют блок
   `From _Nikita Stafeev_, date: (Start) … (End)` — отмечено в файлах комментариев.
5. **Сырые выводы инструмента** (`data/raw_1e6.txt`, `outputs/density_1e6_table.txt`,
   `камешек_1072_данные.txt`) не переписаны: в начало добавлен баннер об исправлении.

## 2. Где исправлено / Files corrected

`erdos1072_note_en.tex`, `zadacha_1072.tex` (обе копии + note1072), `README.md`,
`CHANGELOG.md` (запись v2.1), `TROUBLESHOOTING.md`, `comment_for_oeis.txt`,
`comment_for_erdos.txt`, `paste_line_2.txt`, `paste_lines_both.txt`,
`draft_discussion_note.txt`, `outreach/email_oeis.txt`, `outreach/email_erdosproblems.txt`,
`outreach/mathoverflow_question.md`, `oeis_paste_both.txt`, `OEIS_две_строки.txt`,
`камешек_1072.md`, `twitter/drafts.txt`, `twitter/twitter_1072.md`,
`horizon_engine_protocol_spec_27.12.md`, `pebble5.c` (+ handdown-копии всего перечисленного).

## 3. Независимая проверка / Independent verification

Новый прибор `pebble5_pooled.c` (тот же счёт хитов, исправленная σ-формула, добавлен
блок pooled-χ², бины 0..11 и ≥12, df = 12). Запуск 27.12.2026, N = 10⁶,
78 497 нечётных простых (39 175 / 39 322 по классам):

- P(f=p−1): 0.3538 (модель 0.35427); 0.4707 (модель 0.47237); 0.2373 (модель 0.23618);
- среднее попаданий 1.2497 (модель 1.25) — без изменений;
- σ против 1/e: **8.20** — совпадает с пересчётом редактора;
- per-class χ² (как печатал прибор): **8.75 @ 12 df** — воспроизведено;
- pooled χ² (13 бинов, классы объединены): **7.23 @ 12 df** — совпадает с редактором
  точно; вклад хвоста ≥12: ожидаемо 0.2, наблюдено 0.

Вывод: обе исправленные цифры редактора воспроизводятся инструментом, а не принимаются
на веру. Сырой вывод: `pooled_chi2_check_27.12.txt`.

## 4. Не сделано / Not done (нужно слово пользователя)

- **PDF не пересобраны** (в среде нет LaTeX). `note/erdos1072_note_en.pdf` и
  `note_ru/zadacha_1072.pdf` в архиве переименованы в `*.stale-27.12` и **исключены**
  из zip. Пересобрать из исправленных `.tex` (XeLaTeX + polyglossia для RU) до передачи
  архива ревьюеру. PDF в `note1072/` и `erdos1072/note/*/` тоже устарели.
- **GitHub** (`erdos1071note`): правки лежат только локально; push — по слову автора.
- **Drive**: обновление файла `erdos1072_handdown_27.12.zip` (id `1DLEsjjgKqmhprM5VB49_khLzZ1IsThOG`)
  и копии спеки — по слову автора.
- **OEIS**: ответ редактору подготовлен (`oeis_reply_draft_27.12.md`), не отправлен;
  кнопку submit не нажимать без явного слова.
- Журнал (`журнал.md`): строка об исправлении ждёт слова автора (предложена отдельно).

## 5. Что осталось верным / What survives

- Модель без свободных параметров и расщепление по классам (e^{−3/4} / ½·e^{−3/4}).
- Проверка на всех 78 497 нечётных простых < 10⁶: 0.3538 / 0.4707 / 0.2373, mean 1.2497.
- Отражение m!(p−1−m)! ≡ (−1)^{m+1} (mod p) и половинное тождество Вилсона —
  элементарные, доказаны; зеркальные пары 4488, нарушений 0.
- Статус задачи #1072: **открыта**. Это гипотеза о плотности, не теорема.
