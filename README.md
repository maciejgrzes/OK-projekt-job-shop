# Lista zadań — Projekt Job-Shop Scheduling

## 1. Wczytywanie danych

- [x] Zaimplementować wczytywanie instancji OR-Library (`jobshop1.txt`).
- [x] Zaimplementować wczytywanie instancji Taillarda.
- [x] Odczytywać liczbę zadań i maszyn.
- [ ] Zapisywać kolejność operacji w każdym zadaniu.
- [ ] Zapisywać dla każdej operacji numer maszyny i czas wykonania.
- [ ] Obsłużyć operacje o czasie wykonania równym `0`.
- [ ] Obsłużyć przypadki, w których zadanie wraca na wcześniej odwiedzoną maszynę.
- [ ] Dodać możliwość przetwarzania tylko pierwszych `N` zadań.

## 2. Wspólna reprezentacja harmonogramu

- [ ] Opracować strukturę przechowującą harmonogram.
- [ ] Zapisywać czasy rozpoczęcia i zakończenia operacji.
- [ ] Zaimplementować obliczanie długości harmonogramu (*makespan*).
- [ ] Zaimplementować sprawdzanie poprawności harmonogramu:
  - [ ] Operacje w każdym zadaniu zachowują kolejność technologiczną.
  - [ ] Dwie operacje nie wykonują się jednocześnie na tej samej maszynie.
  - [ ] Czasy rozpoczęcia operacji są nieujemne.
  - [ ] Operacje o czasie wykonania `0` są uwzględnione w wyniku.
- [ ] Przygotować wspólny format zapisu wyników dla obu algorytmów.

## 3. Algorytm zachłanny (Greedy)

- [ ] Określić, które operacje mogą zostać w danym momencie zaplanowane.
- [ ] Wybrać regułę priorytetu operacji, np. najkrótszy czas wykonania.
- [ ] Wyznaczać najwcześniejszy możliwy czas rozpoczęcia operacji.
- [ ] Aktualizować dostępność maszyn i postęp realizacji zadań.
- [ ] Powtarzać proces, aż wszystkie operacje zostaną zaplanowane.
- [ ] Sprawdzić poprawność wygenerowanego harmonogramu.
- [ ] Zmierzyć czas działania i długość harmonogramu.

## 4. Symulowane wyżarzanie (Simulated Annealing, SA)

- [ ] Wykorzystać algorytm zachłanny do wygenerowania rozwiązania początkowego.
- [ ] Opracować reprezentację rozwiązania umożliwiającą jego modyfikowanie.
- [ ] Zaimplementować operator sąsiedztwa, który zmienia kolejność operacji lub ich priorytety.
- [ ] Zapewnić, że wygenerowane rozwiązania respektują ograniczenia problemu.
- [ ] Obliczać długość harmonogramu dla nowych rozwiązań.
- [ ] Akceptować rozwiązania poprawiające wynik.
- [ ] Umożliwić probabilistyczną akceptację gorszych rozwiązań.
- [ ] Ustalić temperaturę początkową.
- [ ] Zaimplementować schemat obniżania temperatury.
- [ ] Ustalić warunek zakończenia algorytmu.
- [ ] Zapamiętywać najlepsze znalezione rozwiązanie.
- [ ] Przetestować różne parametry algorytmu.
- [ ] Zmierzyć czas działania i długość najlepszego harmonogramu.

## 5. Uruchamianie programu i format wyników

- [ ] Umożliwić uruchamianie programu z poziomu terminala.
- [ ] Obsłużyć argumenty wiersza poleceń, np. nazwę pliku i liczbę zadań.
- [ ] Wypisywać długość harmonogramu (*makespan*) w pierwszej linii.
- [ ] Wypisywać po jednej linii na każde zadanie.
- [ ] W każdej linii wypisywać czasy rozpoczęcia operacji w kolejności technologicznej.
- [ ] Uwzględnić wszystkie operacje, również te o czasie wykonania `0`.
- [ ] Nie modyfikować plików wejściowych.
- [ ] Zapewnić kompilację za pomocą `g++` w systemie Linux lub Cygwin.

## 6. Testowanie i pomiary

- [ ] Przetestować wczytywanie danych dla obu formatów.
- [ ] Sprawdzić poprawność harmonogramów na instancjach `fs1`, `fs2` i `fs3`.
- [ ] Przetestować rozwiązanie dla instancji `Tai70`.
- [ ] Sprawdzić, czy dla `Tai70` długość harmonogramu spełnia wymaganie pierwszego kwartylu: **3387**.
- [ ] Zmierzyć czas działania i jakość rozwiązań dla instancji `ta20`–`ta25`.
- [ ] Zmierzyć czas działania dla kolejnych wartości `N = 1, 2, ..., 20` na instancji `ta25`.
- [ ] Porównać wyniki algorytmu zachłannego i symulowanego wyżarzania.
- [ ] Zebrać czasy wykonania i długości uzyskanych harmonogramów.
- [ ] Przygotować tabele z wynikami pomiarów.
- [ ] Opisać wykorzystane parametry i konfiguracje algorytmów.
- [ ] Sformułować wnioski dotyczące jakości rozwiązań i czasu działania.

## 7. Sprawozdanie

- [ ] Opisać problem szeregowania zadań (*Job-Shop Scheduling Problem*).
- [ ] Opisać zastosowany algorytm zachłanny.
- [ ] Opisać algorytm symulowanego wyżarzania.
- [ ] Wyjaśnić sposób reprezentacji rozwiązań i generowania sąsiednich harmonogramów.
- [ ] Przedstawić wyniki testów i pomiarów.
- [ ] Porównać oba algorytmy pod względem czasu działania i jakości rozwiązań.
- [ ] Podsumować wyniki i wskazać możliwe usprawnienia.
