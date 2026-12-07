# Zasady gier i sterowanie — Retro Arcade (C++ & raylib)

Dokument pomocniczy opisujący reguły rozgrywki, sterowanie oraz system punktacji w poszczególnych modułach aplikacji.

---

## Sterowanie globalne (cała aplikacja)

- **Mysz (Lewy Przycisk Myszy - LPM):** wybór opcji w menu głównym oraz interakcja z planszą w grach.
- **`TAB`:** powrót z dowolnej gry lub ekranu statystyk (`SCORES`) do menu głównego (resetuje bieżącą rozgrywkę).
- **`ESC`:** zamknięcie aplikacji.

---

## 1. Kółko i krzyżyk (`Tic Tac Toe`)

### Zasady gry

- Klasyczna gra logiczna dla dwóch graczy (`1v1`) lub przeciwko komputerowi (`1vCPU`).
- Na początku partii losowany jest znak rozpoczynający (`X` lub `O`), a w trybie `1vCPU` losowany jest również symbol przypisany do gracza.
- **Warunek zwycięstwa:**
  - Na planszy **`3x3`**: ułożenie **3** swoich znaków w jednej linii (poziomo, pionowo lub na ukos).
  - Na planszy **`5x5`**: ułożenie **4** swoich znaków w jednej linii (poziomo, pionowo lub na ukos).
- Jeśli wszystkie pola na planszy zostaną zapełnione bez wyłonienia zwycięzcy, partia kończy się **remisem**.

### Sterowanie w grze

- **LPM na wolne pole planszy:** postawienie swojego znaku (`X` lub `O`).
- **`R`:** natychmiastowy restart partii (ponowne losowanie znaków i wyczyszczenie planszy).
- **`M`:** przełączenie trybu gry między **`1v1` (PvP)** a **`1vCPU` (PvC)**.
- **`B`:** przełączenie rozmiaru planszy między **`3x3`** a **`5x5`**.

### Punktacja (`data/scores.csv`)

- **Wygrana gracza:** `+100 pkt` (zwiększa licznik `wins` oraz `played`).
- **Remis:** `+50 pkt` (zwiększa licznik `played`).
- **Przegrana:** `0 pkt` (zwiększa licznik `played`).

---

### Punktacja (`data/scores.csv`)

- **Wygrana:** `+100 pkt` oraz inkrementacja licznika zwycięstw (`wins`).
