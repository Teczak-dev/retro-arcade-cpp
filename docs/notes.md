## Błędy kompilacji na Windowsie (Clang na macOS vs MSVC na Windows)

### Co się stało

Podczas testowania budowania projektu na Windowsie (Visual Studio / `MSVC`) wysypała się kompilacja, mimo że na macOS pod `clang++` wszystko budowało się bez jednego ostrzeżenia. Okazało się, że w projekcie wygenerowanym dla Visual Studio domyślnie włączona jest flaga `/WX` (_Treat Warnings As Errors_), która traktuje każdy warning jak błąd kompilacji.

Konkretnie poleciały dwa ostrzeżenia:

- **`C4244` (`src/MainMenu.cpp`)** – niejawna konwersja między `int` a `float` (przy przypisywaniu wyniku `MeasureText()` do pól struktury `Rectangle` z `raylib` oraz przy przekazywaniu `bounds.y` do `DrawText()`).
- **`C4267` (`src/ScoreManager.cpp`)** – niejawna konwersja z 64-bitowego `size_t` (z `std::vector::size()`) na 32-bitowy `int` przy liczeniu pozycji wierszy tabeli.

### Jak to rozwiązałem

Zamiast wyłączać `/WX` w ustawieniach kompilatora, dodałem jawne rzutowania przez `static_cast<float>(...)` i `static_cast<int>(...)` w miejscach zgłaszanych przez MSVC. Dzięki temu projekt buduje się czysto na obu systemach bez wyciszania ostrzeżeń.
